// Deep-space services are fixed in world coordinates, independent of planet orbits.
#include "flightguns19.hpp"
struct Relay19 { Vec3 pos; int kind,key; double radius; };
std::vector<Relay19> relays19;
Vec3 relayCell19{1e9,0,0};
int relaySystems19=-1,guide19=-1,offer19=0;
static constexpr const char* services19[]={"Aegis / Reparatur","Kontor / Handel","Schmiede / Munition"};
void refreshRelays19(){
    Vec3 c{std::floor(ship.pos.x/1100),std::floor(ship.pos.y/1100),std::floor(ship.pos.z/1100)};
    if(relaySystems19==int(galaxies.size())&&v3_len2(c-relayCell19)<.5)return;
    relayCell19=c;relaySystems19=int(galaxies.size());relays19.clear();
    for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++){
        Vec3 cell=c+Vec3{double(x),double(y),double(z)};
        uint32_t h=uint32_t(int(cell.x))*73856093u + uint32_t(int(cell.y))*19349663u + uint32_t(int(cell.z))*83492791u;
        h^=h>>16;h*=2246822519u;h^=h>>13;
        int kind=int(h%3);
        Vec3 p=cell*1100.+Vec3{350.+(h&255),350.+((h>>8)&255),350.+((h>>16)&255)};
        if(v3_len2(cell-Vec3{0,0,-1})<.1){p={60,280,-1020};kind=0;}
        bool safe=true;
        for(auto& g:galaxies)if(v3_len2(p-g.systemCenter)<850.*850.){safe=false;break;}
        if(safe)relays19.push_back({p,kind,30000+int(h%10000000),kind==0?14.:kind==1?12.:16.});
    }
}
const Relay19* closest19(int kind=-1)const{
    const Relay19* best=nullptr;
    for(auto& r:relays19)if((kind<0||kind==r.kind)&&(!best||v3_len2(ship.pos-r.pos)<v3_len2(ship.pos-best->pos)))best=&r;
    return best;
}
const Relay19* docked19()const{
    auto r=closest19();return r&&v3_len2(ship.pos-r->pos)<=48.*48.?r:nullptr;
}
std::string relayHint19()const{
    if(auto r=docked19()){
        if(!r->kind)return "[6] Hülle + Schild   50 CR";
        if(r->kind==2)return offer19?"[6] Suchrakete 28 CR   [2] Wechsel":"[6] Photon 16 CR   [2] Wechsel";
        return offer19?"[6] Erz verkaufen 12 CR   [2] Wechsel":"[6] Wasser kaufen 8 CR   [2] Wechsel";
    }
    auto r=closest19(guide19);if(!r)return "[6] Station suchen";
    Vec3 delta=r->pos-ship.pos,d=v3_norm(delta);
    double x=v3_dot(d,ship.right()),y=v3_dot(d,ship.up()),z=v3_dot(d,ship.forward());
    std::string bearing=z<-.95?"Wenden":z>.9997?"Voraus":std::abs(x)>std::abs(y)?(x<0?"Links":"Rechts"):(y<0?"Runter":"Hoch");
    return "[6] "+std::string(services19[r->kind])+" "+std::to_string(int(v3_len(delta)))+" u / "+bearing;
}
void service19(){
    auto r=docked19();
    if(!r){
        guide19=guide19==2?-1:guide19+1;
        set_status(guide19<0?"Nächste Station":services19[guide19],2);return;
    }
    if(!r->kind)yard.repair(ship);
    else if(r->kind==2)yard.refill(offer19,ship);
    else{
        auto& cargo=economy.cargo[yard.active];
        if(offer19){
            if(!cargo[2]||ship.credits>999999988){set_status("Erz fehlt oder Konto voll",2);return;}
            --cargo[2];ship.credits+=12;set_status("Eisenerz verkauft   +12 CR",2);
        }else{
            if(ship.credits<8||economy.used(yard.active)>=Planetera::capacity[yard.active]){set_status("Frachtraum voll oder Credits fehlen",2);return;}
            ++cargo[1];ship.credits-=8;set_status("Wasser geladen   -8 CR",2);
        }
        return;
    }
    set_status(yard.note,2);
}
struct Flight19 {double distance=0,time=0,rest=0;uint32_t wave=0;Vec3 contact{};} flight19;
static bool free19(const v7::EnemyShip& e){return e.id.starts_with("FLY-");}
static constexpr const char* flightNames19[]={"Mantis","Reaver","Hammer","Hydra"};
static constexpr double flightRadii19[]={3.4,4,4.7,5.6};
int model19(const v7::EnemyShip& e)const{
    if(free19(e))return e.id[4]-'0';
    if(!pirate18(e))return -1;
    if(career.wave)return (unsigned(career.contracts)+career.wave)%4;
    if(career.hunt<0&&journeys18%3!=1)return (journeys18/3+journeys18%3)%4;
    return -1;
}
void nameRaider19(){
    auto& e=enemies.back();int k=model19(e);
    if(k>=0)e.name=std::string("KORSAR / ")+flightNames19[k];
}
bool withdrawing19(const v7::EnemyShip& e)const{return free19(e)&&flight19.distance>=420;}

size_t freeCount19()const{return std::count_if(enemies.begin(),enemies.end(),free19);}
void leave19(){
    std::erase_if(enemies,free19);
    if(targetId17.starts_with("FLY-"))release17();
    flight19.distance=flight19.time=0;flight19.rest=5;
}
v7::EnemyShip interceptor19(int k,int i,Vec3 p){
    v7::EnemyShip e;configure18(e,k>=2);

    e.id="FLY-"+std::to_string(k)+"-"+std::to_string(flight19.wave)+"-"+std::to_string(i);
    e.name=flightNames19[k];e.hitRadius=flightRadii19[k];e.galaxyIdx=0;
    e.px=e.homeX=p.x;e.py=e.homeY=p.y;e.pz=e.homeZ=p.z;
    auto d=v3_norm(ship.pos-p);e.fx=d.x;e.fy=d.y;e.fz=d.z;
    e.thrust=97-10*k;e.maxSpeed=125-10*k;e.detectRange=850;e.attackRange=205+12*k;
    e.minRange=32+18*k;e.fireCooldown=.85+.22*i;e.fireInterval=1.58+.13*k;e.boltDamage=4+.65*k;
    return e;
}
void stepFree19(double dt,double travel,bool thrust){
    for(auto& r:relays19){
        Vec3 delta=ship.pos-r.pos;double len=v3_len(delta),limit=r.radius+ship.radius+.4;
        if(len<limit){
            Vec3 n=len>1e-6?delta*(1./len):Vec3{0,0,1};
            ship.pos=r.pos+n*limit;ship.vel-=n*std::min(0.,v3_dot(n,ship.vel));
        }
    }
    auto& f=flight19;
    if(freeCount19()){
        // Net displacement from first contact avoids counting circles or repeated strafing.
        if(f.distance<420){
            f.distance=v3_len(ship.pos-f.contact);
            if(docked19())f.distance=420;
        }
        double limit=f.distance>=420?380.:780.;
        if(f.rest<0||std::none_of(enemies.begin(),enemies.end(),[&](auto& e){
            return free19(e)&&!e.destroyed&&v3_len2(enemyPos17(e)-ship.pos)<limit*limit;
        })){leave19();f.rest=8;}
        return;
    }
    if(f.rest>0){f.rest=std::max(0.,f.rest-dt);return;}
    if(!thrust||travel<8*dt||travel>5||raid18||mapOpen||missionOpen||freeCamera)return;
    f.distance+=travel;f.time+=dt;
    if(f.distance<240+45*(f.wave%5)||f.time<5||battle17>0||v3_len(ship.pos-stationPos)<140||!near18(115).empty())return;
    if(auto r=closest19();r&&v3_len(ship.pos-r->pos)<130)return;
    Vec3 dir=v3_norm(ship.vel),right=v3_norm(v3_cross(dir,std::abs(dir.y)<.98?Vec3{0,1,0}:Vec3{1,0,0})),up=v3_cross(right,dir);
    int n=std::min(4,1+rank19()/2+int(economy.value(yard.active)>0||f.wave%3==2));
    int count=0;
    for(int i=0;i<n;i++){
        Vec3 p=ship.pos+dir*(190+std::min(105.,v3_len(ship.vel)*.6)+24*i)
            +right*((i+f.wave)%2?1.:-1.)*(36+14*i)+up*(int((f.wave+i)%3)-1)*38.;
        if(!clearPoint17(p,9)||cover17(ship.pos,p,2)<=1)continue;
        enemies.push_back(interceptor19((f.wave+i)%std::min(4,2+rank19()),i,p));++count;
    }
    f.distance=f.time=0;
    if(!count){f.rest=1;return;}
    f.contact=ship.pos;++f.wave;fx.play(fx.Alert,.55f);set_status("Abfangkurs   /   "+std::to_string(count)+" Piraten   /   L erfassen",3);
}
void writeFree19(std::ostream& out)const{
    auto& f=flight19;
    out<<"FLIGHT19 "<<f.wave<<" "<<f.distance<<" "<<f.time<<" "<<f.rest<<" "<<f.contact.x<<" "<<f.contact.y<<" "<<f.contact.z<<" "
       <<std::count_if(enemies.begin(),enemies.end(),[](auto& e){return free19(e)&&!e.destroyed;})<<"\n";
    for(auto& e:enemies)if(free19(e)&&!e.destroyed)
        out<<model19(e)<<" "<<e.hull<<" "<<e.shield<<" "<<e.px<<" "<<e.py<<" "<<e.pz<<" "<<e.vx<<" "<<e.vy<<" "<<e.vz<<" "<<e.fireCooldown<<"\n";
}
bool readFree19(std::istream& in){
    auto& f=flight19;int n;
    if(!(in>>f.wave>>f.distance>>f.time>>f.rest>>f.contact.x>>f.contact.y>>f.contact.z>>n)||!v3_finite(f.contact)||n<0||n>4||(n&&raid18)||f.distance<0||f.time<0||f.rest<0||f.rest>15)return false;
    for(int i=0;i<n;i++){
        int k;double hp,shield;Vec3 p,v;double cd;
        if(!(in>>k>>hp>>shield>>p.x>>p.y>>p.z>>v.x>>v.y>>v.z>>cd)||k<0||k>3||!v3_finite(p)||!v3_finite(v))return false;
        auto e=interceptor19(k,i,p);
        if(hp<=0||hp>e.maxHull||shield<0||shield>e.maxShield||cd<0||cd>3||v3_len(v)>e.maxSpeed+.1)return false;
        e.hull=hp;e.shield=shield;e.vx=v.x;e.vy=v.y;e.vz=v.z;e.fireCooldown=cd;enemies.push_back(e);
    }
    return true;
}
