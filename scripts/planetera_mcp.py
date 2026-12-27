"""KR Blender Studio 1.0.0 • isolated JSON-RPC driver for Wasp's swept blade."""
import os,subprocess,json,shutil,sys,tempfile
from pathlib import Path
base=Path(__file__).resolve().parents[1]
src=Path(sys.argv[1])
(base/'tmp').mkdir(exist_ok=True)
job=Path(tempfile.mkdtemp(dir=base/'tmp'))
out=base/'docs/planetera_art'
out.mkdir(parents=True,exist_ok=True)
for f in ['worker.py','mcp_server.py']:shutil.copy(src/f,job/f)
shutil.copytree(src/'kr_blender',job/'kr_blender',ignore=shutil.ignore_patterns('__pycache__'))
cfg=json.loads((src/'runtime.json').read_text(encoding="utf-8-sig"))
cfg['workspace']=str(job/'projects')
(job/'runtime.json').write_text(json.dumps(cfg))
env=dict(os.environ,TMP=str(job),TEMP=str(job),APPDATA=str(job),LOCALAPPDATA=str(job))
p=subprocess.Popen([cfg['python'],'-B',str(job/'mcp_server.py')],stdin=subprocess.PIPE,stdout=subprocess.PIPE,cwd=job,env=env)
def rpc(method,**params):
    p.stdin.write((json.dumps(dict(jsonrpc="2.0",id=1,method=method,params=params))+'\n').encode())
    p.stdin.flush()
    return json.loads(p.stdout.readline())['result']
trace=[]
def call(name,/,**args):
    print(name,flush=True)
    data=rpc("tools/call",name=name,arguments=dict(project="Wasp",**args))
    msg=data['content'][0]['text']
    if data['isError']:raise RuntimeError(msg)
    r=json.loads(msg)
    trace.append(dict(tool=name,params=args,result=r['result']))
    (out/'plugin.json').write_text(json.dumps(trace,indent=2))
    if name=='render_preview':shutil.copy(r['result']['image'],out/('Blade_'+args['view']+'.png'))
    return Path(r['scene'])
rpc('initialize',protocolVersion='2025-06-18')
(job/'schema.json').write_text(json.dumps(rpc('tools/list')))
call('new_scene')
v=[(x,y+d*j,z+h*k) for x,y,z,d,h in [(.48,-.42,.02,.92,.19),(1.38,-.09,.15,.68,.14),(2.65,.77,.33,.32,.08),(3.10,1.58,.51,.06,.035)] for j,k in [(-1,-1),(1,-1),(1,1),(-1,1)]]
f=[[3,2,1,0],[12,13,14,15]]+[[i+j,i+(j+1)%4,i+4+(j+1)%4,i+j+4] for i in [0,4,8] for j in range(4)]
call('create_mesh',kind='custom',name='Blade',vertices=v,faces=f)
call('inspect_scene')
call('mesh_modifier',object='Blade',kind='BEVEL',amount=.016,apply=True)
call('create_material',object='Blade',name='Aubergine',color=[.185,.033,.15,1],metallic=.62,roughness=.38)
call('setup_scene')
scene=call('inspect_scene')
dest=base/'assets/blender'
dest.mkdir(exist_ok=True,parents=True)
shutil.copy(scene,dest/'WaspBlade.blend')
call('validate_mesh',object='Blade')
call('export_asset',format='obj')
for view in ['front','side','three_quarter']:call('render_preview',view=view,resolution=256)
p.stdin.close()
p.wait()
