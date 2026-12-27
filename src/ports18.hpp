// Included in UniverseV4. All positions are in world coordinates, not render space.
    Planetera economy;
    std::set<std::string> visited18;
    std::string departure18, raidFrom18, raidTo18;
    uint32_t journeys18=0;
    double pirateCooldown18=0;
    bool raid18=false;
    static constexpr double portRange18=48;
    static bool pirate18(const v7::EnemyShip& e){return e.id=="PLN-RAIDER";}
    int body18(const std::string& id)const{
        for(int i=0;i<int(bodies.size());++i)if(bodies[i].id==id)return i;
        return -1;
    }
    bool target18(const std::string& id){
        for(int i=0;i<int(navTargets.size());++i)if(navTargets[i].id==id){
            selectedTarget=i;return true;
        }
        return false;
    }
    bool register18(int i){
        if(i<0||i>=int(bodies.size())||bodies[i].isStar)return false;
        auto& b=bodies[i];auto& g=galaxies[b.galaxyIdx];
        visited18.insert(b.id);g.discovered=true;
        for(auto& star:bodies)if(star.isStar&&star.galaxyIdx==b.galaxyIdx)
            return economy.registerPlanet(b.id,b.name,g.id,star.id,b.kind,g.systemCenter.x,g.systemCenter.y,g.systemCenter.z);
        return false;
    }
    struct Orbital18 {int body,kind;Vec3 pos;double radius;};
    std::vector<Orbital18> localPorts18;
    // Keep only nearby port transforms. Economic identities never depend on this list.
    Vec3 portPos18(int i)const{
        const auto& b=bodies[i];
        return b.worldPos+Vec3{0,b.radius+42.,0};
    }
    void refreshPorts18(){
        refreshRelays19();
        localPorts18.clear();
        for(int i=0;i<int(bodies.size());i++){
            auto& b=bodies[i];
            if(b.isStar||rank19()<gate19(b.galaxyIdx)||v3_len2(b.worldPos-ship.pos)>1300.*1300.)continue;
            if(v3_len(b.worldPos-ship.pos)-b.radius<=95)visited18.insert(b.id);
            auto it=economy.markets.find(b.id);if(it==economy.markets.end())continue;
            int k=it->second.station;
            localPorts18.push_back({i,k,portPos18(i),k==0?8.:k==1?5.:7.});
        }
    }
    std::string near18(double radius=portRange18)const{
        std::string id;
        for(auto& port:localPorts18){
            double d=v3_len(port.pos-ship.pos);
            if(d<=radius){radius=d;id=bodies[port.body].id;}
        }
        return id;
    }
    void face18(Vec3 p,Vec3 at){
        ship.pos=prevPos=p;ship.vel={};ship.lastLocalInput={};ship.throttle=0;
        Vec3 f=v3_norm(at-p);
        ship.orient=q_norm(q_mul(q_axis_angle({0,1,0},std::atan2(-f.x,-f.z)),q_axis_angle({1,0,0},std::asin(std::clamp(f.y,-1.,1.)))));
        ship.lastGravAcc=compute_gravity(p);
        mapOpen=missionOpen=freeCamera=false;
        clear_combat17();refresh_particles();refreshPorts18();
    }
    int chance18(const std::string& destination)const{
        if(departure18.empty()||destination==departure18||!economy.markets.count(destination))return 0;
        if(pirateCooldown18>0)return 0;
        if(economy.escort(departure18,destination))return 100;
        int value=economy.value(yard.active);
        if(!value)return 0;
        return std::min(80,economy.risk(departure18,destination)+std::min(25,value/60));
    }
    void configure18(v7::EnemyShip& e,bool heavy){
        e.id="PLN-RAIDER";e.name=heavy?"KORSAR / BASTION":"KORSAR / WESPE";
        e.type=heavy?v7::EnemyType::HEAVY_CORVETTE:v7::EnemyType::INTERCEPTOR;
        e.hull=e.maxHull=heavy?118:51;e.shield=e.maxShield=heavy?52:19;
        e.hitRadius=heavy?5.4:3.8;e.thrust=heavy?17:28;e.maxSpeed=heavy?31:47;
        e.fireInterval=heavy?1.55:1.13;e.boltDamage=heavy?11:6;
        e.fireCooldown=2.;e.detectRange=260;e.attackRange=157;e.minRange=36;
        e.destroyed=false;e.state=v7::AIState::ATTACK;
    }
    bool interdict18(int i,uint32_t roll){
        int style=career.hunt>=0?tactic19():int((journeys18+1)%6);
        int host=bodies[i].galaxyIdx;
        if(career.hunt>=0)host=(unsigned(career.contracts)/3) % std::min(int(galaxies.size()),3+rank19());
        double angle=.97*style+.38*(career.contracts%13);
        Vec3 p=galaxies[host].systemCenter+Vec3{470*std::sin(angle),540,470*std::cos(angle)};
        for(int attempt=0;attempt<16;attempt++,p.y+=60){
            constexpr double ranges[]={84,61,143,98,114,127};
            Vec3 q=p+v3_norm(Vec3{std::sin(angle),style==4?.66:0.,-std::cos(angle)})*ranges[style];
            if(!clearPoint17(p,10)||!clearPoint17(q,7)||cover17(p,q,3)<=1)continue;
            face18(p,q);
            v7::EnemyShip e;configure18(e,roll%3==2);
            e.galaxyIdx=bodies[i].galaxyIdx;
            scale19(e,career.hunt>=0?opponent19():std::max(rank19(),gate19(e.galaxyIdx)));
            e.px=e.homeX=q.x;e.py=e.homeY=q.y;e.pz=e.homeZ=q.z;
            auto look=v3_norm(p-q);e.fx=look.x;e.fy=look.y;e.fz=look.z;
            enemies.push_back(e);
            raidFrom18=departure18;raidTo18=bodies[i].id;raid18=true;nameRaider19();
            battle17=6;fx.play(fx.Alert,.6f);
            set_status(std::string("Piraten   /   ")+styles19[style]+"   /   L K 1   /   Flucht ab 200 u",5);
            return true;
        }
        return false;
    }
    // Called after projectile iteration; never invalidate the enemy vector inside damage handling.
    void finish18(bool win){
        if(!raid18)return;
        int hunt=career.hunt;career.hunt=-1;
        if(hunt<0){if(win) economy.victory(raidFrom18,raidTo18);
        else economy.defeat(raidFrom18,raidTo18);}
        raid18=false;if(hunt<0)pirateCooldown18=60;
        raidFrom18.clear();raidTo18.clear();
        if(!enemies.empty()&&pirate18(enemies.back()))enemies.pop_back();
        release17();projectiles.clear();missiles17.clear();
        set_status(win?"Route gesichert   /   N zum Ziel":"Begegnung beendet   /   Schutz gescheitert   /   N weiter",4);
        if(hunt>=0){
            if(win&&career.wave>0){
                --career.wave;career.hunt=hunt;
                if(wave19())return;
                career.hunt=-1;win=false;
            }
            career.wave=0;
            if(win){
                if(hunt==rank19())++career.wins;
                ++career.contracts;ship.credits=std::min(1000000000,ship.credits+pay19[hunt]);
                earn19(bountyXP19(hunt),"Kopfgeld +"+std::to_string(pay19[hunt])+" CR");
            }else set_status("Kopfgeld verfallen   /   [4] Neuer Einsatz",4);
        }else if(win&&!ship.invulnerable)earn19(20,"Route gesichert   /   N zum Ziel");
    }
    void step18(double dt){
        economy.advance(dt);
        pirateCooldown18=std::max(0.,pirateCooldown18-dt);
        if(raid18){
            auto& e=enemies.back();
            if(e.destroyed||v3_len(ship.pos-enemyPos17(e))>=200.)finish18(e.destroyed);
        }
        refreshPorts18();
        if(auto id=near18();!id.empty())departure18=id;
        for(auto& port:localPorts18){
            Vec3 d=ship.pos-port.pos;double len=v3_len(d);

            if(len<port.radius+ship.radius+.4){
                Vec3 n=len>1.e-6?d*(1./len):Vec3{0,0,1};
                ship.pos=port.pos+n*(port.radius+ship.radius+.4);
                ship.vel-=n*std::min(0.,v3_dot(n,ship.vel));
            }
        }
    }
    bool arrive18(int i){
        if(i<0||i>=int(bodies.size())||!allowed19(bodies[i].galaxyIdx))return false;
        const auto& id=bodies[i].id;
        Vec3 c=portPos18(i);
        Vec3 p;
        bool found=false;
        for(int a=0;a<64;++a){
            double ang=2.4*a;
            p=c+v3_norm({std::sin(ang),.25+.3*std::sin(ang*3),std::cos(ang)})*(31+a/8);
            if(!clearPoint17(p,ship.radius)||cover17(p,c+v3_norm(p-c)*11.,.5)<=1)continue;
            // A moon can share the interaction volume. Require unambiguous approach.
            bool closer=false;
            for(int j=0;j<int(bodies.size());++j)if(i!=j&&!bodies[j].isStar&&
                economy.markets.count(bodies[j].id)&&v3_len(portPos18(j)-p)<=v3_len(c-p)+1.){closer=true;break;}
            if(closer)continue;
            found=true;break;
        }
        if(!found){set_status("Terminal blockiert   /   später erneut anfliegen",3);return false;}
        int risk=chance18(id);
        if(economy.escort(departure18,id)&&pirateCooldown18>0){
            set_status("Geleitschutz in "+std::to_string(int(std::ceil(pirateCooldown18)))+" s verfügbar",3);return false;
        }
        if(risk){
            uint32_t roll=uint32_t(economy.seed)*747796405u+(journeys18+1)*2891336453u;
            for(unsigned char letter:departure18+id)roll=(roll^letter)*16777619u;
            roll^=roll>>16;
            if(int(roll%100)<risk){
                if(!interdict18(i,roll/100)){set_status("Sprungkorridor blockiert",2);return false;}
                ++journeys18;nameRaider19();return true;
            }
            ++journeys18;
        }
        face18(p,c);departure18=id;
        fx.play(fx.Dock,.45f);set_status(bodies[i].name+"   /   Planetera   [6] Markt   [7] Fracht",3);
        return true;
    }
    bool restore18(std::istream& in,int version){
        std::set<std::string> unique;
        for(auto& scan:scanLog){
            int i=body18(scan.bodyId);
            if(i<0||bodies[i].isStar||!unique.insert(scan.bodyId).second)return false;
            if(version<18&&!register18(i))return false;
        }
        scannedCount=int(unique.size());
        if(version>=18){
            std::string tag;size_t n=0;
            if(!economy.read(in)||economy.seed!=subqg.seed||economy.markets.size()!=unique.size())return false;
            if(!(in>>tag>>n)||tag!="PORTS18"||n>bodies.size())return false;
            visited18.clear();
            for(size_t j=0;j<n;++j){std::string id;if(!(in>>id)||body18(id)<0||!visited18.insert(id).second)return false;}
            for(const auto& id:unique){
                const auto& b=bodies[body18(id)];auto it=economy.markets.find(id);
                if(it==economy.markets.end()||!visited18.count(id))return false;
                const auto& m=it->second;const auto& g=galaxies[b.galaxyIdx];int si=body18(m.star);
                if(m.name!=b.name||m.kind!=b.kind||m.galaxy!=g.id||si<0||!bodies[si].isStar||bodies[si].galaxyIdx!=b.galaxyIdx||
                   m.x!=g.systemCenter.x||m.y!=g.systemCenter.y||m.z!=g.systemCenter.z)return false;
            }
            for(int i=0;i<4;i++)if(!yard.boats[i].owned&&economy.used(i))return false;
            if(!(in>>std::quoted(departure18)>>journeys18>>pirateCooldown18>>raid18)||pirateCooldown18<0||pirateCooldown18>60||
              (!departure18.empty()&&!unique.count(departure18)))return false;
            if(career.hunt>=0&&(!raid18||ship.invulnerable))return false;
            if(raid18){
                bool heavy;
                if(!(in>>raidFrom18>>raidTo18>>heavy)||
                   (career.hunt>=0?(raidFrom18!="WARRANT"||raidTo18!="PL-01-1"||heavy!=(opponent19()>=3)):
                    (!unique.count(raidFrom18)||!unique.count(raidTo18)||raidFrom18==raidTo18||raidFrom18!=departure18||pirateCooldown18!=0)))return false;
                v7::EnemyShip e;configure18(e,heavy);
                e.galaxyIdx=bodies[body18(raidTo18)].galaxyIdx;
                scale19(e,career.hunt>=0?opponent19():std::max(rank19(),gate19(e.galaxyIdx)));
                if(!(in>>e.hull>>e.shield>>e.px>>e.py>>e.pz>>e.vx>>e.vy>>e.vz>>e.fireCooldown)||
                   e.hull<=0||e.hull>e.maxHull||e.shield<0||e.shield>e.maxShield||e.fireCooldown<0||e.fireCooldown>3||
                   !v3_finite(enemyPos17(e))||!v3_finite({e.vx,e.vy,e.vz})||v3_len(ship.pos-enemyPos17(e))>201)return false;
                e.homeX=e.px;e.homeY=e.py;e.homeZ=e.pz;
                enemies.push_back(e);nameRaider19();
            }
            for(auto& beacon:sysBeacons){if(!(in>>beacon.scanned))return false;scannedCount+=beacon.scanned;}
            if(!(in>>tag))return false;
            if(tag=="FLIGHT19"&&(!readFree19(in)||!(in>>tag)))return false;
            if(tag!="END18")return false;
        }
        refreshPorts18();return true;
    }
    void write18(std::ostream& out)const{
        economy.write(out);
        out<<"\nPORTS18 "<<visited18.size();
        for(auto& id:visited18)out<<" "<<id;
        out<<"\n"<<std::quoted(departure18)<<" "<<journeys18<<" "<<pirateCooldown18<<" "<<raid18<<"\n";
        if(raid18){
            const auto& e=enemies.back();
            out<<raidFrom18<<" "<<raidTo18<<" "<<(e.type==v7::EnemyType::HEAVY_CORVETTE)<<" "
               <<e.hull<<" "<<e.shield<<" "<<e.px<<" "<<e.py<<" "<<e.pz<<" "<<e.vx<<" "<<e.vy<<" "<<e.vz<<" "<<e.fireCooldown<<"\n";
        }
        for(const auto& beacon:sysBeacons)out<<beacon.scanned<<" ";
        writeFree19(out);out<<"END18\n";
    }
