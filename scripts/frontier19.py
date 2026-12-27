"""Genesis Flight. Run in Blender with --factory-startup --python scripts/frontier19.py."""
import sys
sys.dont_write_bytecode=True
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import planetera_art as a
from planetera_art import *
a.doc=base/'docs/frontier19'
a.doc.mkdir(exist_ok=True,parents=True)
anchors=json.loads((base/'scripts/frontier_anchors.json').read_text())
names=list(anchors)
radii=[3.4,4,4.7,5.6,14,12,16]
# Match ARC's cold rolled metal, smoked cockpit and ceramic tiles.
slate,alloy,edge,glass,gold,scar,hot,nav,red,petrol,oxide,dust,iris=(
 'Hull_Slate','Hull_Titanium','Machined','Canopy_SmokedGlass','Warn_Stripe','Abrasion',
 'Arc','Nav_Stbd_Cyan','Nav_Port_Red','Verdigris','Oxide','Sand','Indigo')
palette.update(dict(zip((slate,alloy,edge,glass,gold,scar,hot,nav,red,petrol,oxide,dust,iris),
 ((.225,.266,.318),(.54,.59,.65),(.38,.435,.5),(.018,.054,.099),(.64,.37,.09),(.45,.46,.44),
 (.046,.61,1),(.1,.8,.69),(.94,.15,.07),(.065,.19,.175),(.32,.078,.049),(.43,.285,.119),(.142,.116,.21)))))
glowing.extend([hot,nav,red])
def finish():
    rough={glass:.12,edge:.24,slate:.46,alloy:.34,scar:.64,D:.5,K:.68}
    for m in bpy.data.materials:
        if not m.use_nodes:continue
        s=m.node_tree.nodes.get('Principled BSDF')
        if not s:continue
        s.inputs['Roughness'].default_value=rough.get(m.name,.39)
        s.inputs['Metallic'].default_value=.79 if m.name in (edge,slate,D,scar) else .26
        if m.name in glowing:s.inputs['Emission Strength'].default_value=1.2

# Cross-sections with chamfered chines, variable sweep and dihedral.
def span(label,i,sections,m):
    return shell(label,[[(x*i,y+dy*l,z+dz*h) for dy,dz in [
        (-1,-.38),(-.78,-1),(.68,-.68),(1,0),(.71,.64),(-.36,1),(-.88,.8)]]
        for x,y,z,l,h in sections],m)
def band(label,rows,m,n=16,vertical=False):
    return shell(label,[[(x+r*cos(tau*j/n),y+r*sin(tau*j/n),z) if vertical else
        (x+r*cos(tau*j/n),y,z+r*sin(tau*j/n)) for j in range(n)] for x,y,z,r in rows],m)
def pipe(p,q,r,m,n=7):
    p,q=Vector(p),Vector(q);d=(q-p).normalized()
    u=d.orthogonal().normalized();v=d.cross(u)
    shell('Hydraulic link',[[org+(u*cos(tau*j/n)+v*sin(tau*j/n))*r for j in range(n)] for org in (p,q)],m)
def hatch(x,y,z,w,l,metal=edge):
    for dz,shrink,m in [(0,1,K),(.017,.87,metal)]:
        box((x,y,z+dz),(w*shrink,l*shrink,.026),m,c=.42,tag='Service hatch')
    box((x,y+.22*l,z+.036),(.47*w,.057*l,.021),D)
    for i in [-1,1]:
        box((x+i*.31*w,y-.23*l,z+.034),(.08*w,.21*l,.016),scar)
    for j in range(3):
        box((x+w*(.23-.04*j),y+l*(-.37+.027*j),z+.033),(.13*w/(j+1),.012*l,.009),scar,.19)
def vents(x,y,z,w,l,n):
    box((x,y,z),(w,l,.04),K,c=.4,tag='Heat sink')
    for j in range(n):
        box((x,y+l*((j+.5)/n-.5),z+.034),(w*(.74 if j in [0,n-1] else .9),.48*l/n,.04),edge,tag='Louvre')
def drive(x,y,z,r):
    def stack(rows,m):
        band('Exhaust bell',[(x,y+d*r,z,w*r) for d,w in rows],m,20)
    stack([(.18,.84),(.5,1.04),(1.2,1.08),(1.92,.74)],D)
    stack([(.29,1.01),(.65,1.09),(.71,1.05)],edge)
    stack([(.05,.94),(.13,1.01),(.33,1.01)],K)
    stack([(.04,.79),(.065,.82)],hot)
    stack([(.018,.56),(.045,.59)],D)
    stack([(.008,.44),(.02,.48)],C)
    for j in range(10):
        t=tau*j/10
        x1=x+r*.94*cos(t);z1=z+r*.94*sin(t)
        pipe((x1,y+.09*r,z1),(x1,y+.78*r,z1),.103*r,gold if j%5==0 else slate,5)
def cannon(x,y,z,r,k):
    for rows,m in [
        ([(-7,1.56),(-4.2,1.8),(-3.6,1.36),(-3.2,1.36)],slate),
        ([(-4,1.12),(-.13,1.02)],K),([(-3.4,1.46),(-2.87,1.46)],gold),
        ([(-1.61,1.12),(-.7,1.26),(-.19,1.26),(-.1,1.06)],edge),
        ([(-.12,.84),(-.066,.84)],K),([(-.07,.51),(-.04,.51)],O if k==2 else hot)]:
        band('Accelerator',[(x,y+d*r,z,w*r) for d,w in rows],m,12)
    box((x,y-2.27*r,z+1.07*r),(.62*r,1.86*r,.22*r),alloy,tag='Barrel rail')
def bridge(w,l,h,paint):
    def deck(label,rows,m):
        loft(label,[(0,y*l,z*h,b*w,d*h) for y,z,b,d in rows],m)
    deck('Keel',[(-.93,-.1,.64,.48),(-.62,-.13,.91,.72),(.15,-.20,.88,.67),(.85,-.29,.34,.25),(1,-.28,.19,.13)],D)
    deck('Monocoque',[(-.88,.07,.63,.62),(-.42,.09,1,.92),(.12,.06,.86,.88),(.7,-.14,.47,.45),(.95,-.22,.24,.21)],slate)
    deck('Dorsal cowl',[(-.81,.68,.45,.21),(-.49,.79,.69,.36),(-.12,.84,.59,.31),(.49,.41,.3,.2)],alloy)
    deck('Cockpit gasket',[(-.24,.96,.46,.28),(-.05,1.1,.47,.41),(.45,.5,.34,.22),(.64,.26,.23,.09)],K)
    deck('Armoured glass',[(-.21,1,.42,.26),(-.05,1.15,.42,.39),(.42,.55,.3,.19),(.59,.31,.2,.08)],glass)
    for i in (-1,1):
        pipe((i*.31*w,-.08*l,1.49*h),(i*.22*w,.59*l,.34*h),.026,edge)
        loft('Cheek',[(i*x*w,y*l,z*h,b*w,d*h) for x,y,z,b,d in [
            (.62,-.59,.41,.26,.34),(.78,-.31,.32,.28,.46),(.61,.26,.3,.24,.36),(.29,.83,-.1,.09,.13)]],paint)
        pipe((i*.81*w,-.34*l,.76*h),(i*.59*w,.34*l,.59*h),.032,edge)
        box((i*.22*w,.74*l,.09*h),(.16*w,.13,.06),hot)
    vents(0,-.45*l,1.15*h,w*.81,.32*l,6)
    box((0,-.67*l,h),(.64*w,.1,.11),gold)
def raider(k):
    paint=[petrol,oxide,dust,iris][k]
    bridge([.76,.97,1.34,1.28][k],[2.46,2.38,3.18,3.28][k],[.55,.65,.82,.87][k],paint)
    for i in (-1,1):
        if k==0:
            # Sickle-shaped lifting body with inward-canted mandibles.
            span('Sickle',i,[(.34,-.68,0,1.42,.31),(1.09,-.26,.1,1.07,.24),(1.78,.44,.33,1.33,.29),(2.14,1.1,.4,.68,.11)],slate)
            span('Leading edge',i,[(.59,.38,.16,.29,.12),(1.19,.67,.23,.22,.11),(1.81,1.58,.44,.24,.12)],alloy)
            loft('Mandible',[(i*x,y,z,w,h) for x,y,z,w,h in [
                (1.825,-1,.36,.33,.32),(1.72,.24,.32,.48,.46),(1.78,1.52,.34,.38,.34),
                (1.82,2.24,.25,.23,.21)]],petrol)
            loft('Talons',[(i*x,y,z,w,h) for x,y,z,w,h in [
                (1.84,.46,.62,.34,.12),(1.83,1.45,.64,.27,.12),(1.4,2.47,.5,.17,.08),(1.01,2.8,.34,.033,.031)]],alloy)
            pipe((i*1.98,-.84,.56),(i*2.08,1.27,.56),.05,edge)
            hatch(i*1.75,.71,.764,.43,.65)
            span('Pinstripe',i,[(1.31,-.08,.332,.74,.025),(1.43,.04,.364,.76,.024)],gold)
        elif k==1:
            # Four swept nacelles tied into a ventral railgun cradle.
            for j in (-1,1):
                span('Scissor',i,[(.49,-.13,.15*j,1.56,.35),(1.43,-.66,.68*j,1.1,.24),(2.72,-1.36,1.46*j,.59,.2)],slate)
                span('Wing skin',i,[(.78,-.13,.56*j,1.16,.11),(1.45,-.66,.91*j,.99,.085),(2.68,-1.33,1.62*j,.56,.05)],oxide)
                span('Spar',i,[(1.1,.53,.74*j,.13,.1),(2.71,-.89,1.58*j,.11,.08)],alloy)
                loft('Vectored engine',[(i*x,y,j*z,w,h) for x,y,z,w,h in [
                    (2.714,-1.94,1.46,.32,.34),(2.62,-1.21,1.44,.41,.44),(2.32,-.28,1.33,.16,.22),(2.24,.09,1.31,.068,.07)]],edge)
                span('Wing root collar',i,[(1.24,-.49,.834*j,1.04,.086),(1.39,-.62,.92*j,1.02,.083)],D)
                span('Leading edge stencil',i,[(1.56,-.66,1.012*j,.87,.049),(1.63,-.69,1.045*j,.84,.042)],gold)
                for a1 in range(3):
                    pipe((i*(1.68+.13*a1),-1.32,1.12*j+.063*j*a1),
                         (i*(1.77+.13*a1),-.71,1.12*j+.063*j*a1),.033,slate)
                pipe((2.71*i,-1.8,1.8*j),(2.34*i,-.37,1.52*j),.045,gold)
            loft('Sponson',[(i*1.32,y,0,w,h) for y,w,h in [(-1.13,.39,.61),(.33,.31,.46),(1.11,.22,.24)]],D)
            hatch(i*1.31,-.2,.53,.41,.51)
        elif k==2:
            span('Armoured crossbeam',i,[(.8,-.4,0,1.84,.58),(2.47,.04,0,1.37,.55),(3.43,.18,0,1.04,.53)],D)
            span('Mantlet',i,[(.94,.27,.42,1.29,.29),(2.48,.65,.37,.89,.24)],edge)
            loft('Twin casemate',[(i*3.057,y,z,w,h) for y,z,w,h in [
                (-1.88,0,.64,.64),(-.63,.02,.97,.85),(.76,0,.91,.76),(1.93,0,.68,.53),(2.24,0,.55,.34)]],slate)
            loft('Ablative shroud',[(i*3.057,y,z,w,h) for y,z,w,h in [
                (-1.49,.5,.62,.19),(-.43,.66,.85,.29),(.86,.61,.8,.24),(1.85,.46,.6,.11)]],dust)
            vents(3.045*i,-.18,.941,1.07,.88,6)
            hatch(1.78*i,.41,.683,.87,1.04,alloy)
            for s in (-1,1):
                pipe((i*(3.057+s*.56),-1.42,.61),(i*(3.057+s*.54),1.53,.61),.065,edge)
            pipe((i*3.92,-.55,.14),(i*3.9,.98,.14),.125,D)
            box((i*3.86,.64,.32),(.19,.62,.17),gold)
        else:
            span('Delta keel',i,[(.68,-.08,0,2.67,.67),(2.1,-.51,.1,2.13,.52),(4.13,-1.17,.57,1.52,.39),(4.59,-2.24,.98,.62,.078)],D)
            span('Delta shield',i,[(.8,-.98,.52,1.72,.23),(2.68,-1.43,.7,1.08,.16),(4.51,-2.04,.97,.71,.11)],iris)
            for j,(x,z) in enumerate([(1.496,0),(2.802,.313),(4.108,.625)]):
                y=3.17-j*.815
                loft('Battery spine',[(i*x,d,h+z,b,c) for d,h,b,c in [
                    (-2.82,0,.42,.42),(-1.68,0,.65,.59),(.11,-.04,.54,.42),(y-.92,-.21,.36,.27),(y-.57,-.224,.23,.22)]],slate if j!=1 else edge)
                loft('Crest',[(i*x,d,h+z,b,c) for d,h,b,c in [
                    (-2.51,.35,.37,.15),(-1.32,.52,.45,.18),(y-1.14,.08,.23,.09)]],alloy if j==0 else iris)
                pipe((i*(x+.28),-2.21,z+.49),(i*(x+.21),y-1.22,z+.17),.041,edge)
                vents(x*i,-1.58,z+.7,.59,.62,4)
            span('Rudder',i,[(3.76,-1.61,.91,.93,.19),(4.51,-2.26,1.92,.44,.072)],edge)
        x,y,z=[(2.07,1.12,.58),(2.78,-1.23,1.81),(3.92,.38,.29),(4.49,-1.41,.84)][k]
        tube((i*x,y,z),.066,.093,red if i<0 else nav,8)
        # Recessed belly runners, exposed fasteners and abraded gunmetal.
        w=[.76,.97,1.34,1.28][k]
        l=[2.46,2.38,3.18,3.28][k]
        h=[.55,.65,.82,.87][k]
        pipe((i*.41*w,-.72*l,-.61*h),(i*.27*w,.42*l,-.67*h),.074,edge)
        for t in range(4):
            pipe((i*(.5+.047*t)*w,(-.63+.04*t)*l,.9*h),
                 (i*(.54+.044*t)*w,(-.56+.04*t)*l,.95*h),.018,scar)
        if k==2:
            loft('Armored visor',[(i*x,y,z,b,d) for x,y,z,b,d in [
                (.79,-.67,1.02,.22,.21),(.73,.09,1.08,.17,.14),(.48,1.3,.52,.06,.05)]],edge)
            for j in range(3):
                box((i*(3.46+.085*j),.34,.874),(.048,.36,.038),gold,-i*.18)
        if k==3:
            loft('Heat vane',[(i*x,y,z,b,d) for x,y,z,b,d in [
                (.76,-2.61,.62,.16,.12),(.72,-2.43,1.14,.095,.64),(.66,-1.69,1.01,.077,.32),(.6,-.84,.82,.04,.14)]],slate)
            pipe((i*.54,-.74,1.02),(i*.64,-1.92,1.22),.05,gold)
    for label,p in anchors[names[k]].items():
        attach(label,p)
        if label.startswith('Muzzle'):cannon(*p,[.111,.15,.142,.154][k],k)
        else:drive(*p,([.505,.57,.726,.82] if p[0]==0 else [.32,.325,.69,.431])[k])
    # Keep outer barrel lips and fins inside the legacy collision sphere.
    for o in bpy.context.scene.objects:
        if o.type=='MESH':
            for v in o.data.vertices:
                if v.co.length>radii[k]:
                    assert v.co.length-radii[k]<.07,(o.name,v.co.length)
                    v.co.length=radii[k]
    finish()

def arc(r,z,w,h,t,u,m,n=12):
    # Closed, bevelled pressure compartments with a continuous inner foundation.
    shell('Pressure drum',[[((r+w*a)*cos(theta),(r+w*a)*sin(theta),z+h*b)
        for a,b in [(-1,-.64),(-.74,-1),(.72,-1),(1,-.5),(1,.49),(.7,1),(-.64,1),(-1,.52)]]
        for theta in [t+(u-t)*j/n for j in range(n+1)]],m)
def drum(rows,m,n=20):
    band('Habitat',[(0,0,z,r) for z,r in rows],m,n,True)
def mast(x,y,z,h):
    for a,b,c,m in [(0,.18,.11,slate),(.16,.33,.06,edge),(.44,.55,.022,D),(.96,.04,.034,red)]:
        tube((x,y,z+h*(a+b*.5)),h*c,h*b,m,8)
def hangar(y,z,w):
    # A recessed dark throat, stepped gasket, threshold and landing guidance.
    for offset,b,h,m in [(0,1,.48,slate),(-.14,.94,.421,edge),(-.22,.84,.355,K),(-.245,.72,.26,glass)]:
        loft('Transfer lock',[(0,y+w*offset,z,w*b,w*h),(0,y+w*(offset+.31),z,w*b*.96,w*h*.97)],m)
    for i in [-1,1]:
        box((i*.795*w,y-.244*w,z),(.062*w,.05*w,.36*w),nav)
        pipe((i*.76*w,y-.19*w,z-.38*w),(i*.62*w,y-1.11*w,z-.38*w),w*.05,edge)
        for j in range(4):box((i*.43*w,y-w*(.37+j*.2),z-.329*w),(.06*w,.09*w,.044*w),hot)
    loft('Landing deck',[(0,y-1.15*w,z-.42*w,w*.61,w*.05),(0,y,z-.43*w,w*.85,w*.1)],D)
    box((0,y-.235*w,z+.31*w),(.83*w,.04*w,.046*w),gold)
def dock(k):
    if k==0:
        # Aegis. Variable length arc armour around two linked pressure rings.
        for half in [0,pi]:
            for r,z,w,h,m in [(4.16,0,.68,.39,D),(4.18,-.34,.52,.24,edge),(4.78,.06,.113,.11,glass),(3.54,.18,.13,.11,edge)]:
                arc(r,z,w,h,half,half+pi,m,36)
        for j in range(12):
            t=tau*j/12;u=t+tau/12
            arc(4.17,.23,.69,.34,t+.008,u-.008,alloy if j%3 else petrol,6)
            arc(4.845,.06,.048,.045,t+.042,u-.042,nav,6)
            arc(4.15,.575,.41,.045,t+.041,u-.091,slate,5)
            arc(4.16,.63,.36,.019,u-.16,u-.105,gold if j%3==0 else edge,2)
            v=(t+u)*.5
            if j%3==0:
                for s in [-1,1]:
                    def polar(r,t,z):return r*cos(t),r*sin(t),z
                    pipe(polar(.71,v,.3),polar(3.84,v+s*.14,0),.165,slate)
                    pipe(polar(.66,v,-.57),polar(3.89,v+s*.14,-.24),.108,edge)
                    pipe(polar(1.72,v+s*.08,.26),polar(3.59,v+s*.12,-.33),.059,gold)
                box(polar(2.26,v,0),(3.44,.28,.59),D,v)
                tube(polar(4.18,v,.6),.32,.19,edge)
                if j==3:mast(*polar(4.18,v,.67),1.26)
            else:
                for t2 in [t+.13,t+.19,t+.25,t+.31]:
                    box((4.19*cos(t2),4.19*sin(t2),.642),(.66,.09,.095),D,t2)
        for s in (-1,1):
            # External mooring collars, lighted transfer tubes and access rails.
            for x,r,m in [(4.76,.33,D),(4.97,.29,alloy),(5.09,.21,K),(5.13,.14,edge)]:
                pipe((s*(x-.16),0,.05),(s*(x+.04),0,.05),r,m,12)
            for j in range(4):
                t=pi*(1.5+s*(.074+.014*j))
                box((4.86*cos(t),4.86*sin(t),.27),(.089,.078,.099),O,t)
        drum([(-1.85,.46),(-1.48,.85),(-.49,1.04),(.09,1.37),(.89,1.14),(1.54,.65)],slate)
        drum([(.83,1.19),(1.12,1.08),(1.31,.91)],alloy)
        drum([(1.31,.92),(1.48,.9)],glass)
        drum([(1.49,.94),(1.67,.76),(1.74,.61)],edge)
        for j in range(14):
            t=tau*j/14
            box((.91*cos(t),.91*sin(t),1.401),(.047,.16,.069),hot,t)
        mast(.14,.02,1.72,1.34);hangar(-1.04,.04,.99)
        for i in [-1,1]:
            box((i*.64,-4.13,.77),(.33,1.11,.36),edge)
            box((i*.64,-4.46,.98),(.19,.42,.07),nav)
    elif k==1:
        # Market. A longitudinal cargo terminal with protected external tankage,
        # two freight galleries and a glazed bridge offset to port.
        loft('Concourse',[(0,y,z,w,h) for y,z,w,h in [(-2.41,.03,1.16,.75),(-1.54,0,1.48,.93),(.8,0,1.28,1.13),(2.77,.25,.71,.59)]],slate)
        hangar(-2.45,.06,1.12)
        for i in [-1,1]:
            span('Truss keel',i,[(.86,0,-.17,2.01,.64),(2.77,.12,-.17,1.48,.55),(4.31,.31,-.17,.88,.34)],D)
            for j in range(3):
                x=i*(1.71+1.02*j);l=2.26-.38*j
                band('Tank',[(x,.17+l*t,.15,r) for t,r in [(-1,.16),(-.94,.39),(-.79,.52),(.79,.52),(.94,.39),(1,.16)]],alloy if j!=1 else dust)
                for t in [-.73,.61]:
                    tube((x,.17+l*t,.15),.567,.19,slate,16,'Y')
                    tube((x,.17+l*t+.11,.15),.56,.049,gold,16,'Y')
                tube((x,.15-l,.15),.16,.08,D,10,'Y')
                pipe((x,.14-l,.15),(x,.02-l,-.48),.078,edge)
                pipe((x,.02-l,-.48),(i*1.04,-1.47,-.48),.078,edge)
            for j in [-1,1]:
                span('Gallery',i,[(.61,j*1.11,.54,.39,.33),(2.31,j*.91,.72,.29,.17),(4.16,j*.58,.64,.31,.16)],edge)
                pipe((i*1.19,j*1.24,.82),(i*4.07,j*.66,.84),.063,D)
                pipe((i*4.14,j*.59,.7),(i*4.15,j*.69,-.61),.106,slate)
            box((i*4.14,0,-.43),(.51,1.92,.52),dust)
            tube((i*4.14,0,-.74),.17,.29,D,10)
            box((i*4.29,-.18,.55),(.19,1.59,.23),D)
            box((i*4.29,-.59,.71),(.09,.42,.094),red if i<0 else nav)
        for z,w,l,h,m in [(1.08,1.81,2.14,.61,D),(1.43,2.23,1.72,.38,edge),(1.76,2.16,1.64,.34,glass),(1.98,2.31,1.73,.19,alloy)]:
            box((-.24,.55,z),(w,l,h),m,c=.49)
        for j in range(7):
            box((-.24+(j-3)*.199,-.278,1.74),(.136,.04,.092),O)
        hatch(-.24,.36,2.076,1.23,.86);mast(-.78,1,2.067,1.36);mast(.17,1,2.067,.73)
        # Aft logistics airlock and fuel return pipes.
        for d,r,m in [(2.75,.52,edge),(2.84,.43,D),(2.9,.33,slate),(2.95,.28,K),(2.99,.23,edge)]:
            tube((0,d,.26),r,.12,m,12,'Y')
        for i in [-1,1]:
            pipe((i*.43,2.47,.73),(i*.64,2.11,1.17),.062,D)
            pipe((i*.64,2.11,1.17),(i*.64,1.11,1.17),.062,edge)
            for j in range(3):
                x=i*(1.71+1.02*j)
                tube((x,2.44-.38*j,.15),.17,.1,D,12,'Y')
                tube((x,2.5-.38*j,.15),.081,.04,gold,12,'Y')
        vents(0,-1.31,.944,1.26,1.17,8)
    else:
        # Forge. Open throated dry dock with a gantry, ribs and crane tracks.
        loft('Foundry',[(0,y,z,w,h) for y,z,w,h in [(1.58,0,2.48,.7),(2.27,.14,3.39,1),(3.82,.12,2.77,1.06),(4.7,0,1.36,.55)]],slate)
        hangar(1.46,.08,1.33)
        for i in [-1,1]:
            loft('Dry dock arm',[(i*x,y,z,w,h) for x,y,z,w,h in [(2.25,-4.12,-.13,.44,.34),(2.55,-3.12,-.15,.81,.82),(2.69,.2,-.12,.92,.89),(2.47,2.89,0,.95,.97),(1.99,4.14,.08,.53,.73)]],D)
            loft('Breakwater',[(i*x,y,z,w,h) for x,y,z,w,h in [(2.31,-3.87,.07,.37,.31),(2.69,-2.62,.49,.68,.44),(2.68,1.32,.52,.77,.53),(2.39,3.91,.56,.47,.37)]],edge)
            for x,z,m in [(2.01,.35,gold),(3.33,-.41,slate),(3.27,.47,alloy)]:
                pipe((i*x,-2.98,z),(i*x,2.91,z),.106,m)
            for j,y in enumerate([-3.09,-1.69,.14,1.68,2.88]):
                h=[1.11,1.84,2.16,1.52,1.32][j]
                span('Dock rib',i,[(1.51,y,h,.16,.108),(2.13,y,h+.12,.28,.265),(2.98,y,h-.05,.34,.29),(3.59,y,.11,.34,.43),(3.66,y,-.6,.23,.12)],oxide if j%2 else slate)
                pipe((i*2.39,y,.42),(i*2.24,y,h),.138,dust)
                pipe((i*2.57,y,.57),(i*2.39,y,h),.079,edge)
                box((i*1.67,y,h-.13),(.23,.24,.14),hot)
                box((i*1.79,y,.05),(.12,.39,.12),O)
                box((i*3.59,y,-.24),(.2,.41,.17),gold)
            for j in [-1.34,.73]:
                pipe((1.99*i,j-1.12,-.47),(1.15*i,j,-1.31),.17,edge)
                pipe((1.15*i,j,-1.31),(0,j,-1.31),.17,slate)
            hatch(i*2.72,-.78,1.015,.72,.94)
            mast(i*2.79,3.63,.88,1.38)
        for z,w,h,m in [(1.19,3.11,.61,edge),(1.67,2.78,.36,D),(1.94,3.38,.29,alloy)]:
            box((0,2.84,z),(w,1.73,h),m,c=.39)
        for j in range(8):box(((j-3.5)*.24,1.958,1.68),(.18,.05,.106),O)
        # Recessed furnace outlets, independent of the forward landing deck.
        for i in [-1,1]:
            x=i*.76
            band('Heat exchanger',[(x,y,.04,r) for y,r in [(4.17,.57),(4.65,.58),(4.8,.47)]],edge)
            tube((x,4.83,.04),.41,.12,K,16,'Y')
            for j in range(5):
                box((x,4.899,.04+(j-2)*.125),(.55 if j%2==0 else .7,.088,.05),oxide if j%2 else gold)
            pipe((x,4.59,.47),(i*1.1,3.54,1.08),.09,slate)
            pipe((i*1.46,4.28,.52),(i*1.9,3.41,1.19),.073,edge)
            for j in range(3):
                box((i*1.27,3.723,1.31-.16*j),(.28,.11,.061),D)
        box((0,4.67,.08),(.39,.21,1.14),D)
        box((0,4.787,.08),(.069,.038,.74),O)
        vents(0,2.85,2.1,1.37,1.14,7)
    finish()
def views(name,r,folder):
    sc=bpy.context.scene
    cam=sc.camera
    sc.render.resolution_percentage=185
    side=1 if name.startswith('pirate') or name=='spaceship' else -1
    cam.data.ortho_scale=r*2.52
    for key,d in [('bow',(3,5*side,3)),('aft',(-3,-5*side,2.1)),('beam',(5,-.4,.85)),('plan',(.01,.01,6))]:
        cam.location=Vector(d).normalized()*r*3.5
        cam.rotation_euler=(-cam.location).to_track_quat('-Z','Y').to_euler()
        sc.render.filepath=str(folder/(name+'_'+key+'.png'))
        bpy.ops.render.render(write_still=True)

for k,name in enumerate(names):
    if '--ships' in sys.argv and k>=4:continue
    if '--docks' in sys.argv and k<4:continue
    r=radii[k]
    item=results[name]=build(name,r,lambda:raider(k) if k<4 else dock(k-4),native_size=k<4)
    print('ASSEMBLY',name,item['mesh_radius'],item['triangles'],len(item['materials']),flush=True)
    assert item['mesh_radius']<=r+.0001 and item['triangles']<=20000
    assert item['attachments']=={tag:[round(x,4),round(z,4),round(-y,4)] for tag,(x,y,z) in anchors[name].items()}
    views(name,r,a.doc)
if len(results)==7:
    (a.doc/'models.json').write_text(json.dumps(results,indent=2))
    rows=[]
    for item in list(results.values())[:4]:
        rows.append('{'+','.join('{'+','.join(map(str,v))+'}' for key,v in item['attachments'].items() if key.startswith('Muzzle'))+'}')
    header='// Generated by scripts/frontier19.py\nstatic constexpr const char* craft19[]={'+','.join('"'+key+'"' for key in names)+'};\nstatic inline const Vec3 flightGuns19[4][6]={'+',\n'.join(rows)+'};\n'
    assert header==(base/'src/flightguns19.hpp').read_text()
