"""Planetera asset foundry • Blender 5.3, background factory startup."""
import bpy,bmesh,json,sys,math
from mathutils import Vector,Matrix
from math import sin,cos,tau,pi
from pathlib import Path
base=Path(__file__).resolve().parents[1]
native=base/'assets/blender'
export=base/'assets/exported'
doc=base/'docs/planetera_art'
for folder in [native,export,doc]:folder.mkdir(exist_ok=True,parents=True)
radii=dict(trade_hub=8,trade_rig=7,trade_post=5,pirate_barge=5.4,pirate_wasp=3.8,cargo_food=1,cargo_ore=1,cargo_gas=1,cargo_tech=1)
radii.update({key+'_lod':v for key,v in list(radii.items()) if key.startswith('trade')})
palette=dict(Graphite=(.065,.092,.13),Ceramic=(.55,.61,.68),Ochre=(.94,.33,.047),Solar=(.026,.11,.25),Carbon=(.012,.018,.03),Teal=(.011,.32,.32),Copper=(.51,.123,.028),Citrine=(1,.66,.041),Aubergine=(.185,.033,.15),Wine=(.43,.017,.087),Leaf=(.112,.57,.125),Cyan=(.03,.86,.98),Flare=(1,.045,.009),Sulfur=(1,.86,.112),Amber=(1,.4,.06),Ice=(.42,.84,.96),Lime=(.55,1,.06))
glowing=['Cyan','Flare','Sulfur','Amber','Lime','Ice']
D,W,Y,P,K,T,U,A,V,R,G,C,F,S,O,I,L=palette
def material(key):
    if key in bpy.data.materials:return bpy.data.materials[key]
    m=bpy.data.materials.new(key)
    m.use_nodes=True
    shader=m.node_tree.nodes.get('Principled BSDF')
    m.diffuse_color=shader.inputs['Base Color'].default_value=(*palette[key],1)
    shader.inputs['Metallic'].default_value=.22 if key in [R,G,W,A,V] else .63
    shader.inputs['Roughness'].default_value=.25 if key in [P,K] else .42
    if key in glowing:
        shader.inputs['Emission Color'].default_value=(*palette[key],1)
        shader.inputs['Emission Strength'].default_value=1.6
    return m
def add(label,verts,faces,m):
    geo=bpy.data.meshes.new(label)
    geo.from_pydata(verts,[],faces)
    geo.materials.append(material(m))
    bm=bmesh.new();bm.from_mesh(geo)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    assert all(e.is_manifold for e in bm.edges),label
    assert min(f.calc_area() for f in bm.faces)>1e-8 and bm.calc_volume(signed=True)>0,label
    bm.to_mesh(geo);bm.free()
    geo.update()
    obj=bpy.data.objects.new(label,geo)
    bpy.context.collection.objects.link(obj)
    return obj
def axis(p,a):
    return Matrix.Rotation(a,3,'Z')@Vector(p)
def shell(name,loops,m):
    n=len(loops[0]); k=n*(len(loops)-1)
    faces=[tuple(range(n)),tuple(range(k,k+n))]
    for i in range(0,k,n):
        for j in range(n):
            l=(j+1)%n
            faces.append((i+j,i+l,i+n+l,i+n+j))
    return add(name,sum(loops,[]),faces,m)
def box(p,d,m,a=0,c=.18,tag='Panel'):
    x,y,z=[v/2 for v in d]
    r=min(x,y)*c
    coords=[(-x+r,-y),(x-r,-y),(x,-y+r),(x,y-r),(x-r,y),(-x+r,y),(-x,y-r),(-x,-y+r)] if c else [(-x,-y),(x,-y),(x,y),(-x,y)]
    return shell(tag,[[axis((u,v,w),a)+Vector(p) for u,v in coords] for w in (-z,z)],m)
def tube(p,r,h,m,n=12,along='Z',tag='Coupler'):
    rot=Matrix.Rotation(pi/2 if along=='Y' else 0,3,'X')
    return shell(tag,[[rot@Vector((r*cos(tau*i/n),r*sin(tau*i/n),w))+Vector(p) for i in range(n)] for w in (-h/2,h/2)],m)
def loft(label,sects,m):
    return shell(label,[[(x+dx*w,y,z+dz*h) for dx,dz in [(-1,-.38),(-.65,-1),(.65,-1),(1,-.38),(1,.38),(.65,1),(-.65,1),(-1,.38)]] for x,y,z,w,h in sects],m)
def attach(label,p):
    o=bpy.data.objects.new(label,None);o.empty_display_size=.18;o.location=p
    bpy.context.collection.objects.link(o)
def hall(p,sz,m):
    box(p,sz,m,c=.48,tag='Bulkhead')
    x,y,z=p;w,h,d=sz
    box((x,y,z+d*.52),(w*.76,h*.8,.08),D)
    box((x,y,z+d*.52+.045),(w*.66,h*.72,.055),W)
def gate(y):
    # Recessed chevron-lined docking throat with runway and twin beacons.
    for i,(w,h,d,m) in enumerate([(2.56,1.63,.8,D),(2.3,1.42,.32,W),(2.02,1.2,.25,T),(1.83,1.05,.17,C),(1.68,.92,.16,K)]):
        loft('Dock',[(0,y-1.08-i*.1+d,0,w/2,h/2),(0,y-1.08-i*.1,0,w/2,h/2)],m)
    for i in [-1,1]:
        box((i*1.12,y-.85,0),(.22,.88,1.52),Y)
        box((i*1.12,y-1.305,.23),(.12,.06,.74),I)
        for j in range(3):box((i*.76,y-1.28-j*.36,-.45),(.09,.24,.055),C)
    box((0,y-1.50,-.58),(1.84,1.68,.2),D)
    for i in [-1,1]:box((i*.15,y-1.98,-.463),(.10,.43,.045),C,i*.8)
    attach("DockApproach",(0,y-2.37,0))
def solar(x,y,z,w,h):
    box((x,y,z),(w,h,.12),D,c=0)
    for i in [-1,1]:
        for j in [-1,1]:
            box((x+i*w*.245,y+j*h*.247,z+.081),(w*.46,h*.456,.065),P,c=0)
        box((x+i*w*.48,y,z+.055),(.045,h,.055),W,c=0)
def station(name,lod):
    hub=name.startswith('trade_hub');post=name.startswith('trade_post')
    r=1.7 if hub else 1.18
    tube((0,0,0),r,3.55,D,16)
    tube((0,0,.12),r*1.11,1.54,W,16)
    tube((0,0,1.25),r*1.18,.67,T if hub else Y,16)
    if not lod:
        for z,rad,h,m in [(-2,.83,.68,W),(-2.44,.58,.29,K),(-2.64,.52,.11,C),(1.58,1.16,.11,C),(1.84,1.06,.36,W),(2.15,.85,.23,D),(2.28,.6,.1,C)]:
            tube((0,0,z),r*rad,h,m,16)
        for i in range(8):
            a=tau*i/8
            box(axis((0,r*1.06,1.26),a),(.63,.39,.39),K,a)
            box(axis((0,r*1.267,1.29),a),(.5,.04,.16),I,a)
            box(axis((0,r*.78,2.24),a),(.11,.11,.66 if i%2 else 1.25),W,a)
        tube((0,0,3.02),.09,1.55,W,8)
        tube((0,0,3.83),.105,.18,O,8)
    if hub:
        for i in range(6):
            a=tau*i/6
            box(axis((0,3,-.17),a),(.52,3.45,.42),D,a)
            if not lod:box(axis((0,2.99,.062),a),(.21,3.25,.04),Y,a)
        for i in range(12):
            a=tau*i/12
            box(axis((0,4.36,0),a),(2.36,1.23,.90),T if i%3==0 else W,a)
            if not lod:
                box(axis((0,4.36,.5),a),(1.89,.9,.13),W if i%3==0 else D,a)
                for k in [-1,0,1]:
                    box(axis((k*.58,4.36,.6),a),(.42,.81,.11),T if i%2 else Y,a)
                    box(axis((k*.58,4.98,0),a),(.49,.08,.28),K,a)
                    box(axis((k*.58,5.04,0),a),(.38,.05,.106),C,a)
        if not lod:gate(-4.49)
    elif post:
        box((0,0,0),(7.22,.44,.38),Y)
        for i in [-1,1]:
            if lod:box((i*3.23,0,0),(3.34,2.24,.15),P)
            else:
                solar(i*3.23,0,.23,3.34,2.24)
                tube((i*1.65,0,-.52),.47,2.23,W)
                tube((i*1.65,0,-1.62),.44,.19,Y)
        if not lod:gate(-1.04)
    else:
        for i in [-1,1]:
            box((i*2.35,.8,.0),(3.91,1.52,.62),Y)
            for j in [0,1]:
                x=i*(2.06+j*1.46);z=-.4-j*.57
                tube((x,.68,z),.7,4.87,W if j else Y)
                if not lod:
                    for dz,m in [(-2.42,D),(-1.72,U),(1.84,D),(2.4,Y)]:
                        tube((x,.68,z+dz),.76,.29,m)
                    tube((x,.68,z-2.62),.45,.14,O)
                    for k in [-1,1]:box((x+k*.30,-.02,z),(.15,.16,3.62),D)
            if not lod:
                box((i*2.3,1.82,1.64),(.33,.31,4.16),D)
                box((i*2.3,.14,3.61),(.35,3.62,.39),Y)
                box((i*2.3,-1.66,3.61),(.43,.21,.31),O)
        if not lod:gate(-1.06)
def pirate(big):
    # Triangular prow with contrasting hot knife edges, segmented heat vents.
    w=1.28 if big else .64
    loft('Citadel',[(0,-2.16,0,w*.74,.37),(0,-1.02,0,w,.54),(0,.91,.06,w*.87,.46),(0,2.38,-.16,w*.21,.19)],D)
    loft('Beak',[(0,.47,.23,w*.88,.28),(0,2.14,-.02,w*.46,.22),(0,2.76,-.22,w*.17,.09)],A if big else V)
    loft('Visor',[(0,-.96,.5,.5,.26),(0,-.24,.57,.45,.28),(0,.79,.41,.32,.13)],K)
    loft('Eyes',[(0,.48,.56,.342,.075),(0,.78,.48,.292,.041)],F)
    for i in [-1,1]:
        if big:
            x=i*1.65
            loft('Grapple',[(x,-2.36,0,.58,.48),(x,.74,.12,.76,.58),(i*1.51,2.63,0,.51,.34),(i*1.18,3.54,.18,.18,.19)],V)
            loft('Guard',[(x,-1.75,.41,.63,.24),(x,.48,.55,.55,.24),(x,2.04,.34,.32,.13)],D)
            for j in range(5):box((x,-1.72+j*.49,.73+j*.026),(1.04,.28,.09),Y if j==3 else A,i*.19)
            loft('Keel',[(i*1.98,-1.98,1.14,.11,.73),(i*2.03,-.57,.66,.08,.23)],V)
            for j in range(3):box((i*2.34,-.81+j*.52,.06),(.19,.32,.46),Y if j==0 else D)
            box((x,1.51,.51),(.77,.23,.22),Y)
            gunx=i*1.48;gy=3.36;gx=x
        else:
            with bpy.data.libraries.load(str(native/'WaspBlade.blend'),link=False) as (src,dst):
                dst.objects=['Blade']
            blade=dst.objects[0];bm=bmesh.new();bm.from_mesh(blade.data)
            bmesh.ops.transform(bm,matrix=Matrix.Diagonal((i,1,1,1)),verts=list(bm.verts))
            bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
            bm.to_mesh(blade.data);bm.free()
            bpy.context.collection.objects.link(blade)
            loft('Blade spine',[(i*1.04,-.6,.15,.25,.12),(i*1.39,.07,.29,.21,.08),(i*2.53,.81,.41,.08,.055)],Y)
            loft('Scimitar',[(i*2.69,.52,.33,.13,.12),(i*3.,1.16,.52,.14,.12),(i*3.1,1.91,.56,.045,.045)],R)
            loft('Rudder',[(i*.61,-2.18,.72,.08,.53),(i*.57,-.61,.37,.09,.16)],V)
            gunx=i*1.33;gy=.89;gx=i*.63
        r=.58 if big else .38
        for y,scale,h,m in [(-1.32,1.16,2.26,A),(-1.77,1.23,.37,D),(-2.39,1.06,.35,K),(-2.61,.91,.14,Y),(-2.76,.86,.27,D),(-2.91,.72,.076,F),(-2.97,.41,.06,S)]:
            tube((gx,y,0),r*scale,h,m,12,'Y','Reactor')
        attach('Drive',(gx,-3.04,0))
        for dy,rad,h,m in [(-.55,.22,1.26,K),(-.21,.23,.24,Y),(.18,.134,.74,D),(.49,.16,.17,K),(.57,.104,.04,F)]:
            tube((gunx,gy+dy,.125),rad,h,m,8,'Y','Cannon')
        attach('Muzzle',(gunx,gy+.61,.125))
        for k in range(3):box((i*.31,1.02+k*.25,.50-k*.053),(.26,.11,.064),Y,i*.45)
    if big:
        for i in [-1,1]:tube((i*.45,-2.1,0),.37,1.25,D,10,'Y');tube((i*.45,-2.74,0),.31,.06,F,10,'Y')
def cargo(name):
    if name=='cargo_gas':
        for i in [-1,1]:
            x=i*.51
            tube((x,0,0),.5,2.27,P)
            tube((x,0,1.18),.38,.22,W)
            tube((x,0,1.41),.14,.27,K)
            tube((x,0,1.53),.24,.065,O)
            for z in [-.87,-.53,.79]:tube((x,0,z),.515,.16,C)
        for z in [-1.12,.52]:box((0,0,z),(2.28,1.31,.22),D)
        box((0,-.565,-.06),(.29,.2,.96),W)
        box((0,-.71,-.06),(.12,.08,.71),F)
        return
    ore=name=='cargo_ore'; food=name=='cargo_food'
    tone=Y if ore else G if food else P
    box((0,0,-.21),(2.48,1.58,1.26),tone)
    for z in [-.83,.41 if ore else .72]:box((0,0,z),(2.6,1.71,.19),D)
    for s in [-1,1]:
        for i in [-1,1]:box((i*1.16,s*.73,-.08),(.24,.26,1.57),W)
        for j in range(5):box((-.84+j*.42,s*.79,-.29),(.19,.12,.77),D if ore else W)
    if ore:
        for i in range(-2,3):
            for j in [-1,1]:
                x=i*.433;y=j*.325;z=.72+.21*sin(i*7+j)
                loft('Nugget',[(x,y-.32,.45,.18,.19),(x,y,z,.32,.32),(x+.07,y+.3,.45,.18,.16)],U if (i+j)%3 else Y)
    else:
        box((0,0,.54),(2.39,1.49,.37),W if food else D)
        box((0,0,.86),(2.28,1.38,.18),tone)
        if food:
            for i in [-1,1]:
                box((0,i*.828,.09),(1.18,.12,.29),L)
                box((i*.27,0,.99),(.57,.29,.11),W,i*.75,.85)
            tube((0,.36,1),.13,.13,L)
        else:
            for i in range(5):
                box((-.83+i*.41,0,1),(.2,1.11,.12),D)
                box((-.83+i*.41,-.22,1.08),(.12,.52,.06),C)
            for i in [-1,1]:box((0,i*.835,.22),(1.22,.11,.29),P);box((0,i*.90,.23),(.86,.06,.12),I)
def build(name,r,custom=None,native_size=False):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.preferences.filepaths.save_version=0
    if custom:custom()
    elif name.startswith('trade'):station(name,name.endswith('_lod'))
    elif name.startswith('pirate'):pirate(name.endswith('barge'))
    else:cargo(name)
    meshes=[o for o in bpy.context.scene.objects if o.type=='MESH']
    scale=1.0 if native_size else r/max(v.co.length for o in meshes for v in o.data.vertices)
    if name.endswith('_lod'):scale=scales[name[:-4]]
    scales[name]=scale
    points={}
    for o in bpy.context.scene.objects:
        if o.type=='MESH':
            for v in o.data.vertices:v.co*=scale
            o.data.update()
        else:
            o.location*=scale
            points[o.name]=[round(t,4) for t in (o.location.x,o.location.z,-o.location.y)]
    bpy.ops.wm.obj_export(filepath=str(export/(name+'.obj')),export_materials=True,export_pbr_extensions=True,export_triangulated_mesh=True,export_uv=False,export_normals=True,forward_axis='NEGATIVE_Z',up_axis='Y')
    if custom:bpy.ops.export_scene.gltf(filepath=str(doc/(name+'.glb')),export_format='GLB',export_animations=False)
    sc=bpy.context.scene
    sc.view_settings.exposure=0.8
    sc.render.engine='BLENDER_WORKBENCH'
    sc.display.shading.light='STUDIO'
    sc.display.shading.color_type='MATERIAL'
    sc.display.shading.show_cavity=True
    sc.display.shading.cavity_type='WORLD'
    sc.display.shading.show_specular_highlight=True
    sc.display.shading.show_shadows=True
    sc.display.render_aa='8'
    sc.render.resolution_x=520;sc.render.resolution_y=390
    sc.render.resolution_percentage=175 if custom else 100
    sc.world=bpy.data.worlds.new("Midnight")
    sc.world.color=(.013,.026,.049)
    bpy.ops.object.camera_add()
    cam=sc.camera=bpy.context.object
    cam.data.type='ORTHO';cam.data.ortho_scale=r*2.83
    for key,d in [('three_quarter',(3,5,3) if name.startswith('pirate') else (3,-5,2.98)),('front',(0,5 if name.startswith('pirate') else -5,.45)),('side',(5,0,.6))]:
        cam.location=Vector(d).normalized()*r*3.5
        cam.rotation_euler=(-cam.location).to_track_quat('-Z','Y').to_euler()
        if key=='three_quarter':bpy.ops.wm.save_as_mainfile(filepath=str(native/(name+'.blend')))
        if '--fast' not in sys.argv and (not custom or key=='three_quarter'):
            sc.render.filepath=str(doc/(name+'_'+key+'.png'))
            bpy.ops.render.render(write_still=True)
    return dict(radius=r,mesh_radius=round(max(v.co.length for o in meshes for v in o.data.vertices),4),objects=len(meshes),attachments=points,triangles=sum(len(o.data.loop_triangles) for o in meshes),materials=sorted({o.data.materials[0].name for o in meshes}))
scales={}
results={}
if __name__=="__main__":
  for name,r in radii.items():
    results[name]=build(name,r)
    (doc/'models.json').write_text(json.dumps(results,indent=2))
