"""Audit exported Planetera meshes independently from Blender, Python 3.10+."""
from pathlib import Path
from math import dist,isfinite
from collections import Counter
import json
root=Path(__file__).resolve().parents[1]
folder=root/'assets/exported'
doc=root/'docs/planetera_art'
models=json.loads((doc/'models.json').read_text())
assert len(models)==12
for name,item in models.items():
    vertices=[None];normals=[None];faces=0;edges=Counter();materials=set()
    for line in (folder/(name+'.mtl')).read_text().splitlines():
        if line.startswith('newmtl '):materials.add(line.split()[1])
    for line in (folder/(name+'.obj')).read_text().splitlines():
        if not line.strip():continue
        kind,*data=line.split()
        if kind in ('v','vn'):
            xyz=list(map(float,data));assert all(map(isfinite,xyz))
            if kind=='v':vertices.append(xyz)
            else:
                normals.append(xyz)
                assert abs(dist(xyz,[0]*3)-1)<.001
        if kind=='usemtl':assert data[0] in materials
        if kind!='f':continue
        assert len(data)==3
        ids=[int(p.split('/')[0]) for p in data]
        assert min(ids)>0
        a,b,c=(vertices[j] for j in ids)
        u=[x-y for x,y in zip(b,a)];v=[x-y for x,y in zip(c,a)]
        cr=[u[i-2]*v[i-1]-u[i-1]*v[i-2] for i in range(3)]
        assert dist(cr,[0]*3)>1e-8
        for i,p in enumerate(data):
            normal=normals[int(p.split('/')[-1])]
            assert sum(x*y for x,y in zip(cr,normal))>0,(name,p,normal,cr)
            edges[ids[i-1],ids[i]]+=1
        faces+=1
    assert all(n==1 and edges[b,a]==1 for (a,b),n in edges.items())
    r=max(dist(p,[0]*3) for p in vertices[1:])
    assert abs(r-item['mesh_radius'])<.0002 and r<=item['radius']+.0002,(name,r)
    assert faces==item['triangles']
    print(f'PASS {name:16} {faces:5} triangles   r={r:.4f}   {len(materials)} materials')
