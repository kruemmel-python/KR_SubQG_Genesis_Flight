"""Cross-check runtime geometry, sockets and GLB inspection receipts."""
from pathlib import Path
import math,json
root=Path(__file__).resolve().parents[1]
folder=root/'docs/korsar19'
spec=json.loads((folder/'models.json').read_text())
assert len(spec)==5
for (name,model),mounts in zip(spec.items(),[1,3,4,4,11]):
    obj=root/'assets/exported'/(name+'.obj')
    lines=obj.read_text().splitlines()
    mtl=obj.with_suffix('.mtl').read_text()
    verts=[list(map(float,x.split()[1:])) for x in lines if x.startswith('v ')]
    normals=[x for x in lines if x.startswith('vn ')]
    faces=[x.split()[1:] for x in lines if x.startswith('f ')]
    assert len(faces)==model['triangles']<=16000
    assert all(len(f)==3 for f in faces)
    assert all(1<=int(c.split('/')[0])<=len(verts) and 1<=int(c.split('/')[-1])<=len(normals) for f in faces for c in f)
    assert all(math.isfinite(a) for v in verts for a in v)
    assert abs(max(math.hypot(*v) for v in verts)-model['radius'])<.001
    assert all('newmtl '+x[7:] in mtl for x in lines if x.startswith('usemtl '))
    assert sum(k.startswith('Muzzle') for k in model['attachments'])==mounts
    receipt=json.loads((folder/(name+'.inspection.json')).read_text())
    assert receipt['ok'] and receipt['data']['triangleCount']==len(faces)
    print('PASS',name,len(faces),'triangles',len(verts),'vertices',mounts,'guns')
