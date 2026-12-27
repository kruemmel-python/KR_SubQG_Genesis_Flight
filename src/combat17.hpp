// Universe member functions. HUD selection is independent of navigation.
    struct Missile17 {
        Vec3 pos{},vel{},dir{};
        std::string target;
        int kind=0,serial=0;
        double life=0;
    };
    std::vector<Missile17> missiles17;
    std::string targetId17,loss17,lockedSlot17;
    double battle17=0;
    double lock17=0,shieldHit17=0,missileCd17=0,lossTime17=0;
    int serial17=0,preferredRack17=0,rackCursor17=0;
    bool autoTarget17=false;
    static constexpr int limit17=8;

    static Vec3 enemyPos17(const gameplay::EnemyShip& e){return {e.px,e.py,e.pz};}
    gameplay::EnemyShip* enemy17(const std::string& id){
        if(!id.empty())for(auto& e:enemies)if(e.id==id&&!e.destroyed&&e.hull>0)return &e;
        return nullptr;
    }
    gameplay::EnemyShip* target17(){return enemy17(targetId17);}
    void release17(){targetId17.clear();lock17=0;loss17.clear();lossTime17=0;}
    void clear_combat17(){
        battle17=0;release17();missiles17.clear();projectiles.clear();explosions.clear();
        shieldHit17=missileCd17=0;rackCursor17=0;lockedSlot17.clear();
    }
    // Entry time, not closest approach. Values above one mean no hit.
    static double entry17(Vec3 a,Vec3 b,Vec3 c,double r){
        Vec3 d=b-a,m=a-c;
        double h=vec3_dot(d,m),s=vec3_len2(d),k=vec3_len2(m)-r*r;
        if(k<=0)return 0;
        if(s<1e-14||h>=0||h*h<s*k)return 2;
        double t=k/(-h+std::sqrt(std::max(0.,h*h-s*k)));
        return t<=1?t:2;
    }
    double cover17(Vec3 a,Vec3 b,double radius=0){
        double t=entry17(a,b,stationPos,7.+radius);
        for(auto& obj:bodies)t=std::min(t,entry17(a,b,obj.worldPos,obj.radius+radius));
        for(auto& rock:sysAsteroids)t=std::min(t,entry17(a,b,rock.pos,rock.radius+radius));
        return t;
    }
    bool acquire17(bool next=false){
        std::vector<gameplay::EnemyShip*> seen;
        auto score=[&](const gameplay::EnemyShip* e){
            Vec3 delta=enemyPos17(*e)-ship.pos;
            return vec3_len(delta)+180.*(1.-vec3_dot(ship.forward(),vec3_norm(delta)));
        };
        bool blocked=false;
        for(auto& e:enemies){
            if(e.destroyed||e.hull<=0||vec3_len(enemyPos17(e)-ship.pos)>450)continue;
            if(cover17(ship.pos,enemyPos17(e))<=1){blocked=true;continue;}
            seen.push_back(&e);
        }
        if(seen.empty()){
            fx.play(fx.Deny,.27f);release17();lossTime17=2;
            loss17=blocked?"Sicht verdeckt":"Kein Gegner in 450 u";
            return false;
        }
        std::sort(seen.begin(),seen.end(),[&](auto a,auto b){
            return next?a->id<b->id:(score(a)==score(b)?a->id<b->id:score(a)<score(b));
        });
        auto best=seen.front();
        if(next)for(size_t i=0;i<seen.size();i++)if(seen[i]->id==targetId17)best=seen[(i+1)%seen.size()];
        if(best->id!=targetId17)lock17=0;
        fx.play(fx.Ping,.35f,1.25f);targetId17=best->id;lossTime17=0;
        return true;
    }
    int rackSlot17(){
        auto& boat=yard.boats[yard.active];
        int fallback=-1;
        int n=int(Yard17::slots(yard.active).size());
        for(int j=0;j<n;j++){
            int i=(rackCursor17+j)%n;
            int g=boat.gear[i];
            if(g==2+preferredRack17)return int(i);
            if(fallback<0&&(g==2||g==3))fallback=int(i);
        }
        return fallback;
    }
    int rackKind17(){int i=rackSlot17();return i<0?-1:yard.boats[yard.active].gear[i]-2;}
    Vec3 muzzle17(int i){return ship.pos+q_rotate(ship.orient,Yard17::slots(yard.active)[i].muzzle);}
    void cycleRack17(){
        int k=rackKind17();
        if(k<0){set_status("Kein Werfer");return;}
        preferredRack17=1-k;
        if(k==rackKind17()){preferredRack17=k;set_status("Nur ein Raketentyp montiert");return;}
        fx.play(fx.Latch);lock17=0;
    }
    std::string inhibit17(){
        auto e=target17();
        if(!e)return lossTime17>0?loss17:"Kein Ziel";
        Vec3 p=enemyPos17(*e);
        int k=rackKind17();
        if(k<0)return "Kein Werfer";
        if(vec3_len(p-ship.pos)>(k?330.:240.))return "Außer Reichweite";
        if(cover17(muzzle17(rackSlot17()),p,.32)<=1)return "Sicht verdeckt";
        if(yard.boats[yard.active].ammo[k]<=0)return "Keine Munition";
        return "";
    }
    std::string targetStatus17(){
        auto reason=inhibit17();
        if(!reason.empty())return reason;
        if(lock17<1)return "Erfasst · Lock "+std::to_string(int(100*lock17))+" %";
        if(missileCd17>0)return "Werfer lädt";
        if(missiles17.size()>=limit17)return "Raketenlimit";
        return "Rakete bereit";
    }
    void updateTarget17(double dt){
        lossTime17=std::max(0.,lossTime17-dt);
        if(targetId17.empty())return;
        auto e=target17();
        std::string reason;
        if(!e)reason="Ziel zerstört";
        else if(vec3_len(enemyPos17(*e)-ship.pos)>450)reason="Ziel verloren · Reichweite";
        else if(cover17(ship.pos,enemyPos17(*e))<=1)reason="Ziel verloren · verdeckt";
        if(!reason.empty()){
            release17();
            if(autoTarget17&&acquire17()){set_status(reason+" · Wechsel zu "+target17()->name);return;}
            if(reason!="Ziel zerstört")fx.play(fx.Deny,.24f,.8f);lossTime17=3;loss17=reason;return;
        }
        std::string slot=std::to_string(yard.active)+"/"+std::to_string(rackSlot17())+"/"+std::to_string(rackKind17());
        if(slot!=lockedSlot17){lock17=0;lockedSlot17=slot;}
        bool wasLocked=lock17>=1;
        lock17=inhibit17().empty()?std::min(1.,lock17+dt/(rackKind17()?.70:.45)):0.;
        if(!wasLocked&&lock17>=1)fx.play(fx.Lock,.35f);
    }
    bool fire_player_weapon(){
        if(ship.fireCooldown>0)return false;
        auto& boat=yard.boats[yard.active];
        int count=0;double cost=0,cd=0;
        auto& slots=Yard17::slots(yard.active);
        for(size_t i=0;i<slots.size();i++){
            int g=boat.gear[i];if(g!=0&&g!=1)continue;
            count++;cost+=g?10:4;cd=std::max(cd,g?.43:.20);
        }
        if(!count){fx.play(fx.Deny,.25f,1,0,500);set_status("Kein Laser");return false;}
        if(ship.energy<cost){fx.play(fx.Deny,.24f,1,0,500);set_status("Zu wenig Energie");return false;}
        if(target17())battle17=6;
        fx.play(cd>.3?fx.Ion:fx.Zap,.48f);ship.energy-=cost;ship.fireCooldown=cd;
        for(size_t i=0;i<slots.size();i++){
            int g=boat.gear[i];if(g!=0&&g!=1)continue;
            Vec3 start=muzzle17(int(i)),aim=ship.forward();
            double speed=g?260.:210.;
            if(auto e=target17()){
                Vec3 offset=enemyPos17(*e)-start;
                Vec3 drift=Vec3{e->vx,e->vy,e->vz}-ship.vel;
                Vec3 lead=vec3_norm(offset+drift*std::min(.55,vec3_len(offset)/speed));
                if(vec3_dot(aim,vec3_norm(offset))>.65&&vec3_dot(aim,lead)>.65)aim=lead;
            }
            Vec3 v=ship.vel+aim*speed;
            gameplay::Projectile p;p.active=true;p.ownerId=-1;
            p.px=start.x;p.py=start.y;p.pz=start.z;p.vx=v.x;p.vy=v.y;p.vz=v.z;
            p.damage=(g?52.:22.)*(1.+ship.upgrades.weaponLvl*.4);
            p.radius=g?1.6:1.;p.maxLife=(g?420.:300.)/speed;
            if(projectiles.size()>=MAX_PROJECTILES)projectiles.erase(projectiles.begin());
            projectiles.push_back(p);
        }
        return true;
    }
    bool launch17(){
        updateTarget17(0);
        if(!inhibit17().empty()||lock17<1||missileCd17>0||missiles17.size()>=limit17){
            fx.play(fx.Deny,.28f);set_status(targetStatus17(),1.7);return false;
        }
        int k=rackKind17();
        Missile17 m;m.kind=k;m.target=targetId17;m.serial=++serial17;
        m.pos=muzzle17(rackSlot17());m.dir=ship.forward();m.vel=ship.vel+m.dir*(k?82.:95.);
        battle17=6;fx.play(fx.Launch,.66f,k?1.18f:.92f);missiles17.push_back(m);
        --yard.boats[yard.active].ammo[k];
        missileCd17=k?1.6:1.;lock17=0;rackCursor17=rackSlot17()+1;
        return true;
    }
    void damage17(gameplay::EnemyShip& e,double dmg){
        battle17=6;spatial17(e.shield>0?fx.Glass:fx.Hull,enemyPos17(e),.34f,1.32f);e.hitFlash = 0.16;
        hitMarker.timer = 0.18; hitMarker.isKill = false;
        if (e.shield > 0.0) { double ab = std::min(e.shield, dmg); e.shield -= ab; dmg -= ab; }
        e.hull -= dmg;
        if (e.hull <= 0.0) {
            e.hull = 0.0; e.destroyed = true; e.state = gameplay::AIState::DESTROYED;
            hitMarker.isKill = true; ++enemiesKilled;
            spawn_explosion({e.px, e.py, e.pz}, e.type == gameplay::EnemyType::HEAVY_CORVETTE ? 2.2 : 1.3);
            ship.credits += (e.type == gameplay::EnemyType::HEAVY_CORVETTE ? 220 : 120);
            set_status("GEGNER ZERSTOERT: " + e.name, 3.0);
            for (auto& m : missions) {
                if (m.status != gameplay::MissionStatus::ACTIVE) continue;
                if (m.type == gameplay::MissionType::COMBAT && (m.targetId == e.id || (m.id == "M-02" && e.galaxyIdx == 0 && e.type == gameplay::EnemyType::INTERCEPTOR))) {
                    m.progress = std::min(m.goal, m.progress + 1);
                    if (m.progress >= m.goal) complete_mission(m);
                }
            }
        }
    }
    bool sweep17(Vec3 a,Vec3 b,double radius,double damage,bool rocket,double dt){
        double t=cover17(a,b,radius);
        gameplay::EnemyShip* victim=nullptr;
        for(auto& e:enemies)if(!e.destroyed){
            Vec3 delta={e.vx*dt,e.vy*dt,e.vz*dt};
            double s=entry17(a+delta,b,enemyPos17(e),e.hitRadius+radius);
            if(s<t){victim=&e;t=s;}
        }
        if(t>1)return false;
        if(victim)damage17(*victim,damage);
        if(rocket||!victim)spawn_explosion(a+(b-a)*t,rocket?.83:.2);
        return true;
    }
    void step_ordnance17(double dt){
        missileCd17=std::max(0.,missileCd17-dt);
        shieldHit17=std::max(0.,shieldHit17-dt);
        for(auto& pr:projectiles){
            if(!pr.active)continue;
            double h=std::min(dt,pr.maxLife-pr.life);
            if(h<=0){pr.active=false;continue;}
            Vec3 p0{pr.px,pr.py,pr.pz},v{pr.vx,pr.vy,pr.vz};
            if(pr.affectedByGravity&&gravityEnabled)v+=sample_field(p0).accTotal*h;
            Vec3 p1=p0+v*h;
            pr.px=p1.x;pr.py=p1.y;pr.pz=p1.z;pr.vx=v.x;pr.vy=v.y;pr.vz=v.z;
            pr.life+=h;
            if(pr.life>=pr.maxLife)pr.active=false;
            if(pr.ownerId<0){
                if(sweep17(p0,p1,pr.radius,pr.damage,false,h))pr.active=false;
            }else{
                double cover=cover17(p0,p1,pr.radius);
                if(cover<=1)pr.active=false;
                double t=entry17(p0+ship.vel*h,p1,ship.pos,ship.radius+pr.radius);
                if(t<=1&&t<cover){
                    if(!ship.invulnerable&&ship.shield>0)shieldHit17=.35;
                    pr.active = false;
                    if (!ship.invulnerable) {
                        battle17=6;fx.play(ship.shield>0?fx.Glass:fx.Hull,.6f,1,0,120);ship.shieldDelay = 2.6;
                        double dmg = pr.damage;
                        if (ship.shield > 0.0) { double ab = std::min(ship.shield, dmg); ship.shield -= ab; dmg -= ab; }
                        ship.hull -= dmg;
                        if (ship.hull <= 0.0) {
                            spawn_explosion(ship.pos, 1.8);
                            ship.reset_safe(stationPos + Vec3{0, 8, 28});
                            set_status("SCHIFF ZERSTOERT! Rueckkehr zu SQG-OUTPOST-01", 4.0);
                        }
                    }
                }
            }
        }
        for(auto& m:missiles17){
            double h=std::min(dt,(m.kind?5.5:3.6)-m.life);
            if(h<=0)continue;
            auto e=enemy17(m.target);
            if(!e||vec3_len2(enemyPos17(*e)-m.pos)>450.*450.)m.target.clear();
            else{
                Vec3 toward=vec3_norm(enemyPos17(*e)-m.pos);
                double angle=std::acos(std::clamp(vec3_dot(m.dir,toward),-1.,1.));
                Vec3 axis=vec3_cross(m.dir,toward);
                if(vec3_len2(axis)<1e-10)axis=vec3_cross(m.dir,std::abs(m.dir.y)<.9?Vec3{0,1,0}:Vec3{1,0,0});
                double turn=std::min(angle,(m.kind?4.8:2.9)*h);
                m.dir=vec3_norm(q_rotate(q_axis_angle(axis,turn),m.dir));
            }
            double speed=m.kind?82.:95.;
            m.vel=m.dir*speed+(m.vel-m.dir*speed)*std::exp(-10*h);
            if(gravityEnabled)m.vel+=sample_field(m.pos).accTotal*h;
            Vec3 next=m.pos+m.vel*h;
            m.life+=h;
            if(sweep17(m.pos,next,.32,m.kind?88:68,true,h))m.life=10;
            m.pos=next;
        }
        std::erase_if(missiles17,[](const Missile17& m){return m.life>=(m.kind?5.5:3.6);});
        updateTarget17(dt);
    }
