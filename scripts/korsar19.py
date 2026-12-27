"""Original procedural pirate hulls. Blender -b --factory-startup -P scripts/korsar19.py"""
import sys
sys.dont_write_bytecode=True
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import planetera_art as a
from planetera_art import *
a.doc=base/'docs'/'korsar19'
a.doc.mkdir(exist_ok=True,parents=True)
def core(x,y,z,w,l,h,skin,light):
    loft('Citadel',[(x,y+l*t,z+h*dz,w*u,h*v) for t,dz,u,v in [(-1,0,.7,.64),(-.58,.08,1,.96),(.22,.03,.87,1),(.85,-.16,.47,.51),(1,-.28,.13,.21)]],skin)
    loft('Canopy',[(x,y+l*t,z+h*dz,w*u,h*v) for t,dz,u,v in [(-.28,1,.47,.22),(.02,1.1,.42,.46),(.48,.68,.26,.23)]],P)
    for i in [-1,1]:
        box((x+i*w*.62,y-.3*l,z+h),(.19*w,.62*l,.12*h),light,-i*.09)
    for j in range(5):box((x,y-l*(.43+.097*j),z+h*(1.08-.07*j)),(w*.87,.057*l,.1),K)
def jet(x,y,z,r,light):
    for j,(d,b,m) in enumerate([(0,1,D),(-.45,1.07,U),(-.69,.99,K),(-.83,.81,light),(-.91,.54,I)]):
        tube((x,y+d*r,z),b*r,r*(1 if not j else .16),m,16,'Y','Plasma')
    attach('Exhaust',(x,y-r,z))
def gun(x,y,z,r,n,light):
    tube((x,y-.5,z),r*1.72,1.18,D,12,'Y','Breech')
    tube((x,y-.12,z),r*1.83,.16,U,12,'Y')
    for j in range(n):
        X=x+(j-(n-1)*.5)*1.12*r
        b=r if n==1 else r*.51
        tube((X,y+.43,z),b,1.18,K,10,'Y','Barrel')
        for d in [.12,.29,.88]:tube((X,y+d,z),1.14*b,.09,W,10,'Y')
        tube((X,y+1.03,z),b*.75,.04,light,10,'Y','Emitter')
        attach('Muzzle',(X,y+1.06,z))
def wing(i,x,y,z,w,l,h,sweep,skin,light):
    def strip(t,T,d,m,off=0):
        loops=[]
        for q in [t,T]:
            u=x+i*w*q;v=y+sweep*q;b=l*(1-.71*q)
            loops.append([(u,v+b*f,z+q*h+off+d*g) for f,g in [(-1,-1),(.68,-1),(1,0),(.68,1),(-1,1)]])
        shell('Blade',loops,m)
    strip(0,1,.13,skin);strip(.07,.55,.04,D,.14)
    strip(.63,.69,.14,light);strip(.85,.98,.14,K)
def ship(k):
    skin=[Y,V,T,W,A][k];light=[S,F,C,O,L][k]
    if k==0: # Three swept delta planes, belly cannon
        core(0,0,0,.63,2.52,.5,D,light)
        jet(0,-2.16,0,.57,light);gun(0,1.46,-.32,.19,1,light)
        for i in [-1,1]:
            wing(i,i*.32,.18,0,2.86,1.26,-.37,-1.47,skin,light)
            wing(i,i*.39,-1,.18,.64,.79,1.11,-.66,skin,light)
            jet(i*.97,-1.39,-.06,.29,light)
    if k==1: # twin prongs and dorsal lance
        core(0,-.51,0,.69,1.76,.49,skin,light)
        gun(0,.41,.72,.18,1,light);jet(0,-2.02,0,.49,light)
        for i in [-1,1]:
            wing(i,i*.18,-.56,0,1.56,1,.08,.28,D,light)
            loft('Sting',[(i*x,y,z,w,h) for x,y,z,w,h in [(1.72,-1.85,.2,.34,.44),(1.56,-.56,.04,.57,.53),(1.32,1.6,-.18,.39,.24),(.89,3.54,.08,.05,.05)]],skin)
            jet(i*1.7,-1.65,.18,.45,light)
            for j in range(5):box((i*1.57,-1.16+j*.22,.59),(.64,.12,.08),light if j==3 else K,i*.13)
            gun(i*1.24,1.89,-.35,.14,1,light)
    if k==2: # forward swept falcon, split wings
        core(0,-.21,0,.74,2.83,.62,W,light)
        for i in [-1,1]:
            wing(i,i*.33,-1.03,0,3.13,1.25,.39,2.35,skin,light)
            wing(i,i*.39,-.85,-.24,2.27,.87,-.72,1.24,D,light)
            wing(i,i*.37,-1.49,.18,1,.78,1.49,-.69,skin,light)
            jet(i*.54,-2.18,.03,.5,light)
            gun(i*2.83,1.16,.34,.18,2,light)
            box((i*1.09,-.51,.19),(.72,.93,.35),W,-i*.5)
    if k==3: # twin siege pontoons
        core(0,-.61,0,1.13,2.9,.83,D,light)
        for i in [-1,1]:
            wing(i,i*.36,-.38,0,2.54,2.13,.12,-.46,U,light)
            core(i*2.06,-.34,.1,.84,3.2,.84,skin,light)
            jet(i*2.06,-3.22,.08,.78,light)
            jet(i*.69,-2.97,0,.59,light)
            gun(i*2.06,2.86,.13,.42,2,light)
            for j in range(4):box((i*2.88,-1.82+j*.56,.17),(.51,.43,.98),D if j!=2 else Y)
            box((i*.6,-.42,1.1),(.4,1.39,.51),D)
            for j in range(3):tube((i*.6,-.9+j*.45,1.38),.165,.1,light,10)
    if k==4: # layered flying fortress with dorsal rail cannon
        core(0,-.24,0,1.44,4.07,1.07,D,light)
        gun(0,2.52,.91,.35,1,light)
        for i in [-1,1]:
            wing(i,i*.48,-.52,0,3.98,2.39,.27,-1.2,skin,light)
            core(i*1.96,-.55,.18,.86,2.94,.76,skin,light)
            jet(i*1.96,-3.19,.18,.75,light)
            jet(i*.65,-3.75,0,.67,light)
            wing(i,i*1.91,-1.38,.68,.59,1.24,1.78,-.94,W,light)
            wing(i,i*.58,-.06,-.53,2.8,1.54,-.74,1.48,D,light)
            gun(i*3.13,1.37,-1.08,.29,3,light)
            gun(i*1.84,2.34,.13,.28,2,light)
            for j in range(6):
                box((i*(2.76+j*.24),-1.42-j*.12,.37),(.19,1.83-.17*j,.38),U if j%2 else W)
                box((i*(2.76+j*.24),-1.42-j*.12,.57),(.09,1.21-.15*j,.04),light)
if __name__=='__main__':
    for k,name in enumerate(['wespe','hornisse','jagdfalke','belagerer','dreadnought']):
        key='pirate_'+name
        results[key]=build(key,3.8 if k<3 else 5.4,lambda:ship(k))
        assert results[key]['triangles']<16000
    (a.doc/'models.json').write_text(json.dumps(results,indent=2))

    ids=','.join('"'+key+'"' for key in results)
    rows=[]
    for item in results.values():
        rows.append('{'+','.join('{'+','.join(map(str,v))+'}' for key,v in item['attachments'].items() if key.startswith('Muzzle'))+'}')
    (base/'src/muzzles19.hpp').write_text('// Generated by scripts/korsar19.py\nstatic constexpr const char* hull19[]={'+ids+'};\nstatic inline const Vec3 ports19[5][11]={'+',\n'.join(rows)+'};\n')
