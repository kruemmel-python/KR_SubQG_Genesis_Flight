// Station and sortie commands share a clearance check for the largest hull.
    bool clearPoint17(Vec3 p,double radius){
        if(!v3_finite(p)||v3_len(p-stationPos)<radius+15)return false;
        for(auto& r:relays19)if(v3_len(r.pos-p)<r.radius+radius+6)return false;
        for(auto& b:bodies){
            double d=v3_len(b.worldPos-p);
            if(d<b.radius+radius+7||(b.isStar&&950*b.starLuminosity>.6*d*d))return false;
        }
        for(auto& a:sysAsteroids)if(v3_len(a.pos-p)<a.radius+radius+6)return false;
        for(auto& e:enemies)if(!e.destroyed&&v3_len(enemyPos17(e)-p)<e.hitRadius+radius+6)return false;
        return true;
    }
    void dock17(){
        for(int i=0;i<80;i++){
            double a=2.4*i;
            Vec3 p=stationPos+Vec3{std::sin(a),.25+.35*std::sin(3*a),std::cos(a)}*(35.+i/4.);
            if(!clearPoint17(p,10))continue;
            ship.pos=prevPos=p;ship.vel={};ship.orient={};ship.throttle=0;ship.lastLocalInput={};
            ship.lastGravAcc=compute_gravity(p);paused=freeCamera=missionOpen=mapOpen=false;
            clear_combat17();refresh_particles();refreshPorts18();yard.enter();return;
        }
        set_status("Andockbereich belegt",3);
    }
    // A repeatable patrol uses a cleared raider slot. Never duplicate a live enemy.
    void sortie17(){
        if(enemies.size()<3)return;
        auto& e=enemies[missions[3].status==v7::MissionStatus::ACTIVE&&missions[1].status!=v7::MissionStatus::ACTIVE?2:
                        !enemies[0].destroyed?0:!enemies[1].destroyed?1:0];
        if(e.destroyed){
            e.destroyed=false;e.shield=e.maxShield;e.hull=e.maxHull;e.state=v7::AIState::PATROL;
            e.px=e.homeX;e.py=e.homeY;e.pz=e.homeZ;e.vx=e.vy=e.vz=0;e.fireCooldown=1.;
        }
        for(int i=0;i<96;i++){
            Vec3 delta=v3_norm({std::sin(i*2.4),.15+.6*std::sin(i*1.7),std::cos(i*2.4)});
            Vec3 velocity{e.vx,e.vy,e.vz};
            if(!i&&v3_len(velocity)>1)delta=v3_norm(velocity);
            Vec3 p=enemyPos17(e)+delta*68.;
            if(!clearPoint17(p+delta*Yard17::hulls[yard.active].camera,8))continue;
            if(!clearPoint17(p,ship.radius)||cover17(p,enemyPos17(e),2.)<=1)continue;
            clear_combat17();ship.pos=prevPos=p;ship.vel={};ship.throttle=0;ship.lastLocalInput={};
            ship.orient=q_norm(q_mul(q_axis_angle({0,1,0},std::atan2(delta.x,delta.z)),q_axis_angle({1,0,0},-std::asin(delta.y))));
            ship.lastGravAcc=compute_gravity(p);refresh_particles();refreshPorts18();freeCamera=false;
            fx.play(fx.Warp,.36f,1.75f);set_status("Patrouille  /  L  Erfassen     K  Laser     1  Rakete",3);
            return;
        }
        set_status("Kein freier Anflug zur Patrouille");
    }
