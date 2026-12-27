// Inside UniverseV4. Only saved facts determine the rank and insignia.
    struct Career19 {
        int rep=0,contracts=0,guards=0,deliveries=0,hunt=-1;
        int laser[4]{};
        int rank=0,wins=0,wave=0;
    } career;
    static constexpr int threshold19[]={0,300,1300,3700,8500};
    static constexpr int minimum19[]={8,20,40,65};
    static constexpr const char* ranks19[]={"Abenteurer","Bronze","Silber","Gold","Platin"};
    static constexpr const char* calls19[]={"Wespe","Hornisse","Jagdfalke","Belagerer","Dreadnought"};
    static constexpr int pay19[]={100,205,345,545,820};
    int rank19()const{
        return career.rank;
    }
    void migrate19(){
        constexpr int previous[]={0,60,160,320,560};
        int k=0;while(k<4&&career.rep>=previous[k+1])++k;
        int offset=career.rep-previous[k];
        career.rank=k;
        if(k==4){career.rep=std::min(9999999,threshold19[4]+offset);return;}
        int span=previous[k+1]-previous[k];
        career.wins=std::min(career.contracts,minimum19[k]*offset/span);
        career.rep=threshold19[k]+offset*(threshold19[k+1]-threshold19[k])/span;
    }
    int escorts19(int k)const{
        if(k!=rank19()||!k)return 0;
        int order=career.wins+1;
        if(k>=2&&order%5==0)return 2;
        return order%3==0?1:0;
    }
    int opponent19()const{return std::max(0,career.hunt-career.wave);}
    bool wave19(){
        int i=body18("PL-01-1");
        if(i<0||!interdict18(i,opponent19()>=3?2:0))return false;
        raidFrom18="WARRANT";paused=false;
        set_status(std::string(career.wave?"Vorhut   /   ":"Kopfgeld   /   ")+enemies.back().name+"   /   "+styles19[tactic19()]+"   /   L K 1",4);
        return true;
    }
    static int gate19(int g){return std::clamp(g-2,0,4);}
    static bool guard19(const v7::EnemyShip& e){return e.id.starts_with("WARD-");}
    bool allowed19(int g){
        if(rank19()>=gate19(g))return true;
        mapOpen=false;
        if(!statusTimer||statusMsg.find("Rang fehlt")==std::string::npos)fx.play(fx.Deny,.4f);
        set_status("Rang fehlt   /   "+galaxies[g].id+"   /   Erreiche erst "+ranks19[gate19(g)]+"   [4] Einsätze",5);
        return false;
    }
    void border19(){
        if(rank19()==4)return;
        for(int i=3;i<int(galaxies.size());++i){
            if(rank19()>=gate19(i))continue;
            auto c=galaxies[i].systemCenter;
            Vec3 d=ship.pos-c;
            if(v3_len2(d)>=320.*320.)continue;
            Vec3 n=v3_len2(d)>.001?v3_norm(d):Vec3{0,1,0};
            ship.pos=prevPos=c+n*324.;ship.vel=n*6.;ship.throttle=0;
            allowed19(i);refreshPorts18();
        }
    }
    void earn19(int points,const std::string& reason){
        int old=rank19();career.rep=std::min(9999999,career.rep+points);
        std::string text=reason+"   +"+std::to_string(points)+" Ruf";
        if(old<4&&career.rep>=threshold19[old+1]&&career.wins>=minimum19[old]){++career.rank;career.wins=0;text+="   /   Aufstieg: ";text+=ranks19[rank19()];fx.play(fx.Research);}
        set_status(text,4.5);
    }
    int bountyXP19(int k)const{return k<rank19()?5:30+10*k;}
    int gearCost19()const{constexpr int cost[]={600,2400,7500,18000,0};return cost[career.laser[yard.active]];}
    bool tune19(){
        int& level=career.laser[yard.active];
        if(level>=rank19()||ship.credits<gearCost19()||raid18)return false;
        ship.credits-=gearCost19();++level;fx.play(fx.Research);return true;
    }
    void scale19(v7::EnemyShip& e,int k){
        static constexpr double armour[]={0,38,86,120,216},shield[]={0,20,45,79,132};
        static constexpr double interval[]={1.32,1.22,1.04,1.12,1.06};
        e.maxHull+=armour[k];e.maxShield+=shield[k];e.hull=e.maxHull;e.shield=e.maxShield;
        e.thrust+=2*k;e.maxSpeed+=3*k;e.boltDamage=6+1.6*k;
        e.fireInterval=interval[k];e.fireCooldown=1.6-.24*k;
        e.name=std::string("KORSAR / ")+calls19[k];
    }
    int pirateTier19(const v7::EnemyShip& e)const{
        if(guard19(e))return gate19(e.galaxyIdx);
        return pirate18(e)?(career.hunt>=0?opponent19():std::max(rank19(),gate19(e.galaxyIdx))):0;
    }
    void spawnGuard19(int i){
        int level=gate19(i);
        v7::EnemyShip e;configure18(e,level>=3);scale19(e,level);
        // Veterans gain up to 50% durability beyond the first platinum system.
        double veteran=1.+.01*std::clamp(i-6,0,50);
        e.hull=e.maxHull*=veteran;e.shield=e.maxShield*=veteran;e.boltDamage*=veteran;
        e.id="WARD-"+galaxies[i].id;e.galaxyIdx=i;
        e.name=galaxies[i].id+" / "+calls19[level];
        const Vec3 home=galaxies[i].systemCenter+Vec3{0,98,28};
        e.homeX=e.px=home.x;e.homeY=e.py=home.y;e.homeZ=e.pz=home.z;
        e.detectRange=510;e.attackRange=174;e.fireCooldown=2.2;
        enemies.insert(enemies.end()-int(raid18),e);
    }
    bool deploy19(int k){
        if(k<0||k>rank19()||raid18||ship.invulnerable)return false;
        career.hunt=k;career.wave=escorts19(k);
        if(wave19())return true;
        career.hunt=-1;career.wave=0;return false;
    }
    void write19(std::ostream& out)const{
        out<<"CAREER19B "<<career.rank<<" "<<career.wins<<" "<<career.wave<<" "<<career.rep<<" "<<career.contracts<<" "<<career.guards<<" "<<career.deliveries<<" "<<career.hunt;
        for(int n:career.laser)out<<" "<<n;
        out<<"\n";
    }
    bool read19(std::istream& in,int version){
        if(version<19){
            career.rep=10*std::min(56,enemiesKilled);migrate19();
            return true;
        }
        std::string tag;
        if(!(in>>tag)||(tag!="CAREER19B"&&tag!="CAREER19"))return false;
        if(tag=="CAREER19B"&&!(in>>career.rank>>career.wins>>career.wave))return false;
        if(!(in>>career.rep>>career.contracts>>career.guards>>career.deliveries>>career.hunt)||
           career.rep<0||career.rep>9999999||career.contracts<0||career.guards<0||
           career.contracts>enemiesKilled||career.guards>emergedCount||career.deliveries<0||career.deliveries>200000||
           career.rank<0||career.rank>4||career.rep<threshold19[career.rank]||
           career.wins<0||career.wins>career.contracts||career.wave<0||career.wave>2)return false;
        if(tag=="CAREER19")migrate19();
        if(career.hunt< -1||career.hunt>rank19()||career.wave>std::max(0,career.hunt)||
            (career.wave&&career.wave>escorts19(career.hunt)))return false;
        for(int i=0;i<4;i++)if(!(in>>career.laser[i])||career.laser[i]<0||career.laser[i]>rank19()||
            (career.laser[i]&&!yard.boats[i].owned))return false;
        return true;
    }
    // Local muzzle coordinates are exported from the same Blender assemblies as the OBJ.
    #include "muzzles19.hpp"
    // Tactics are determined by saved contract/route data. Wingmen use a different doctrine.
    int tactic19()const{
        if(career.hunt<0)return int(journeys18%6);
        unsigned n=unsigned(career.contracts);
        return int((n+2*(n/6)+3*career.hunt+2*career.wave)%6);
    }
    static constexpr const char* styles19[]={"Kreisflug","Nahsturm","Scharfschütze","Scherenflug","Vertikalangriff","Stoß und Rückzug"};
    Vec3 tactics19(v7::EnemyShip& e,Vec3 to,double dist,Vec3 normal,double dt){
        int mode=free19(e)?model19(e)+1:tactic19();
        Vec3 f=v3_norm(to),side=v3_norm(v3_cross(f,std::abs(f.y)<.98?Vec3{0,1,0}:Vec3{1,0,0}));
        e.patrolPhase+=dt;
        if(dist<22)return f*(-1.);
        switch(mode){
        case 1:return v3_norm(f*(dist>40?1.:-.6)+side*.32);
        case 2:return v3_norm(f*std::clamp((dist-129.)/30.,-1.,1.)-side*.45);
        case 3:return v3_norm(side*std::cos(e.patrolPhase*1.65)+f*(dist>67?.34:-.34));
        case 4:return v3_norm(v3_cross(side,f)+f*(dist>86?.55:-.44));
        case 5:return v3_norm(side*.42+f*(dist>134||std::sin(e.patrolPhase*1.2)>0?1.:-.86));
        default:return normal;
        }
    }
    void pirateVolley19(const v7::EnemyShip& e,int owner,Vec3 ep,Vec3 aim){
        const int k=pirateTier19(e);
        const Vec3 right=v3_norm(v3_cross(aim,std::abs(aim.y)<.999?Vec3{0,1,0}:Vec3{0,0,1}));
        const Vec3 up=v3_cross(right,aim);
        int model=model19(e);
        const double scale=e.hitRadius/(model>=0?flightRadii19[model]:(k>=3?5.4:3.8));
        auto shoot=[&](int i,double speed,double damage,double prediction,double drift,double radius){
            const auto m=model>=0?flightGuns19[model][i]:ports19[k][i];
            if(pirate18(e)){
                switch(tactic19()){
                case 1:speed*=.88;radius*=1.24;break;
                case 2:speed*=1.26;prediction=.91;radius*=.8;break;
                case 3:drift+=i%2?-1.4:1.4;break;
                case 4:prediction=.6;break;
                case 5:speed*=1.12;break;
                }
            }
            Vec3 start=ep+(right*m.x+up*m.y-aim*m.z)*scale;
            Vec3 d=ship.pos-start;
            Vec3 v=v3_norm(d+ship.vel*(prediction*std::min(1.5,v3_len(d)/speed))+right*drift)*speed;
            v7::Projectile p;p.active=true;p.ownerId=owner;
            p.px=start.x;p.py=start.y;p.pz=start.z;p.vx=v.x;p.vy=v.y;p.vz=v.z;
            p.maxLife=2.6;p.damage=e.boltDamage*damage;p.radius=radius;
            if(projectiles.size()>=MAX_PROJECTILES)projectiles.erase(projectiles.begin());
            projectiles.push_back(p);
        };
        if(model>=0){
            switch(model){
            case 0:for(int i=0;i<2;++i)shoot(i,156,.55,.3,i?1:-1,.85);break;
            case 1:for(int i=0;i<3;++i)shoot(i,i?164:212,i?.28:.65,i?.4:.9,0,.8);break;
            case 2:for(int i=0;i<4;++i)shoot(i,134,.36,.65,(i-1.5)*1.6,1.35);break;
            case 3:for(int i=0;i<6;++i)shoot(i,154+i*7,.24,(i%3)*.48,(i/3?1:-1)*(i%3),.82);break;
            }
        }else switch(k){
        case 0:shoot(0,115,1,0,0,1);break;
        case 1:
            shoot(0,148,.65,.25,0,.9);
            for(int i=1;i<=2;++i)shoot(i,122,.35,0,i==1?-2:2,.7);
            break;
        case 2:
            for(int i=0;i<4;i++)shoot(i,172,.36,i%2?.85:.25,(i-1.5)*.8,.72);
            break;
        case 3:
            for(int i=0;i<4;i++)shoot(i,i%2?108:146,.48,i%2?1:.45,i<2?-1:1,1.52);
            break;
        default:
            shoot(0,215,.85,.86,0,1.3);
            for(int i=1;i<11;++i)shoot(i,128+9*(i%3),.15,(i%3)*.5,(i<=5?-1:1)*((i-1)%5)*1.12,.8);
        }
        spatial17(fx.Zap,ep,.38f,1.12f-.13f*k);
    }
