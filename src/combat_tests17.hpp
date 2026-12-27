{
    // Isolate weapons from enemy AI, orbit drift and unrelated encounters.
    UniverseV4 duel;
    duel.gravityEnabled=false;
    duel.ship.pos={};duel.ship.vel={};duel.ship.orient={};
    duel.stationPos={500,500,500};duel.selectedTarget=3;
    auto opponent=[](const char* id,double x,double z){
        v7::EnemyShip e;e.id=e.name=id;e.px=x;e.py=0;e.pz=z;
        e.shield=0;e.hull=e.maxHull=100;return e;
    };
    auto reset=[&](){
        duel.clear_combat17();duel.autoTarget17=false;
        duel.enemies={opponent("A",0,-60)};
        duel.ship.fireCooldown=0;duel.ship.energy=100;
        duel.yard=Yard17{};duel.ship=Ship{};duel.ship.pos={};duel.ship.vel={};duel.ship.orient={};
        duel.stationPos={500,500,500};
    };
    check("V17_NoTarget",!duel.acquire17()&&!duel.launch17()&&duel.yard.boats[0].ammo[0]==4,"empty sector");
    reset();
    bool one=duel.acquire17()&&duel.targetId17=="A"&&!duel.launch17()&&duel.yard.boats[0].ammo[0]==4;
    duel.enemies.push_back(opponent("B",35,0));
    bool best=duel.acquire17()&&duel.targetId17=="A";
    std::swap(duel.enemies[0],duel.enemies[1]);
    bool stable=duel.target17()==&duel.enemies[1]&&duel.acquire17(true)&&duel.targetId17=="B";
    duel.release17();
    check("V17_TargetIDs",one&&best&&stable&&!duel.target17()&&duel.selectedTarget==3,"best cycle reorder unlock navigation");
    duel.acquire17();duel.autoTarget17=true;
    duel.enemies[1].destroyed=true;duel.step_ordnance17(.02);
    bool replaced=duel.targetId17=="B"&&duel.lock17==0;
    duel.enemies[0].px=385;duel.updateTarget17(.9);
    bool outsideRange=duel.target17()&&!duel.launch17();
    duel.enemies[0].px=500;duel.updateTarget17(.1);
    check("V17_AutoTarget",replaced&&outsideRange&&!duel.target17()&&duel.yard.boats[0].ammo[0]==4,"destroyed weapon range sensor range");
    reset();duel.acquire17();duel.stationPos={0,0,-30};
    duel.updateTarget17(1);
    bool hidden=!duel.target17()&&!duel.acquire17();
    duel.fire_player_weapon();duel.step_ordnance17(.5);
    check("V17_Cover",hidden&&!duel.projectiles.front().active&&duel.enemies[0].hull==100,"station blocks laser and sensor");
    for(int laser=0;laser<2;laser++){
        bool valid=true;
        for(int hz:{30,60,144}){
            reset();duel.yard.boats[0].gear[0]=laser;
            duel.ship.orient=q_axis_angle({0,1,0},.2);duel.acquire17();
            Vec3 start=duel.ship.pos+q_rotate(duel.ship.orient,Yard17::slots(0)[0].muzzle);
            if(!duel.fire_player_weapon()||duel.fire_player_weapon()){valid=false;continue;}
            auto& bolt=duel.projectiles.front();
            valid=valid&&v3_len(start-Vec3{bolt.px,bolt.py,bolt.pz})<1e-8&&duel.ship.energy==(laser?90:96);
            for(int i=0;i<hz;i++)duel.step_ordnance17(1./hz);
            valid=valid&&duel.enemies[0].hull==(laser?48:78);
        }
        check(laser?"V17_Ion":"V17_Pulse",valid,"muzzle damage cooldown 30/60/144");
    }
    reset();duel.enemies[0].px=12;duel.fire_player_weapon();duel.step_ordnance17(.5);
    check("V17_Miss",duel.enemies[0].hull==100,"off axis");
    reset();duel.acquire17();duel.updateTarget17(.6);duel.ship.vel={5,0,0};
    bool launch=duel.launch17()&&duel.missiles17.size()==1;
    if(launch){
        auto m=duel.missiles17.front();
        launch=v3_len(m.pos-duel.muzzle17(duel.rackSlot17()))<1e-8&&v3_len(m.vel-Vec3{5,0,-95})<1e-8;
        duel.enemies.front().destroyed=true;duel.step_ordnance17(.05);
        launch=launch&&!duel.missiles17.empty()&&duel.missiles17.front().target.empty()&&!duel.target17();
        for(int t=0;t<240;t++)duel.step_ordnance17(1./60);
    }
    check("V17_ShotLost",launch&&duel.missiles17.empty()&&duel.yard.boats[0].ammo[0]==3,"origin velocity target destroyed expiry");
    for(int k=0;k<2;k++){
        reset();duel.enemies[0].px=17;
        auto& boat=duel.yard.boats[0];
        boat.gear[duel.rackSlot17()]=2+k;boat.ammo[k]=2;
        duel.acquire17();duel.updateTarget17(.8);
        bool fired=duel.launch17()&&boat.ammo[k]==1&&!duel.launch17()&&boat.ammo[k]==1;
        duel.step_ordnance17(1./60);
        bool turn=!duel.missiles17.empty()&&duel.missiles17.front().dir.x>0&&duel.missiles17.front().dir.x<.09;
        for(int t=0;t<110;t++)duel.step_ordnance17(1./60);
        check(k?"V17_Seeker":"V17_Photon",fired&&turn&&duel.missiles17.empty()&&duel.enemies[0].hull==(k?12:32),"turn rate impact ammo");
    }
    reset();duel.acquire17();duel.updateTarget17(.6);
    duel.missiles17.resize(duel.limit17);
    bool limit=!duel.launch17()&&duel.yard.boats[0].ammo[0]==4;
    duel.missiles17.clear();duel.launch17();
    if(!duel.missiles17.empty()){
        duel.missiles17.front().vel={0,0,-9000};
        duel.step_ordnance17(1./60);
    }
    check("V17_MissileCCD",limit&&duel.enemies[0].hull==32&&duel.missiles17.empty(),"cap 8 + swept impact");
    reset();duel.acquire17();duel.updateTarget17(.6);duel.launch17();
    duel.stationPos={0,0,-28};
    for(int t=0;t<50;t++)duel.step_ordnance17(1./60);
    check("V17_MissileCover",duel.missiles17.empty()&&duel.enemies[0].hull==100,"intervening station");

    reset();duel.yard.commission(3);duel.yard.select(3,duel.ship);
    auto& titan=duel.yard.boats[3];
    int firstRack=duel.rackSlot17(),secondRack=-1;
    auto& sockets=Yard17::slots(3);
    for(int i=0;i<int(sockets.size());i++)if(sockets[i].type==1&&i!=firstRack)secondRack=i;
    if(secondRack>=0)titan.gear[secondRack]=3;
    duel.acquire17();duel.updateTarget17(.7);duel.cycleRack17();
    bool selected=secondRack>=0&&duel.rackSlot17()==secondRack&&duel.lock17==0&&!duel.launch17();
    titan.ammo[1]=1;duel.updateTarget17(.9);
    check("V17_RackSelect",selected&&duel.launch17()&&titan.ammo[1]==0&&titan.ammo[0]==4,"empty rack swap lock type");
    // Use real hangar key events instead of directly populating the mounts.
    reset();auto& shop=duel.yard;duel.ship.credits=50000;
    shop.commission(3);shop.select(3,duel.ship);shop.enter();
    auto press=[&](SDL_Keycode key){shop.key(key,duel.ship);};
    for(auto page:{SDLK_2,SDLK_3}){
        press(page);press(SDLK_DOWN);press(SDLK_RETURN);press(SDLK_RETURN);press(SDLK_E);
    }
    auto& outfit=shop.boats[3];auto& g=outfit.gear;
    bool mixed=g[0]==0&&g[1]==1&&g[2]==2&&g[3]==3&&!shop.stock[1]&&!shop.stock[3];
    press(SDLK_RIGHT);bool wraps=shop.slot==2;press(SDLK_LEFT);wraps=wraps&&shop.slot==3;
    check("V19_OrionMixed",mixed&&wraps,"L1 pulse L2 heavy R1 photon R2 seeker");
    press(SDLK_2);press(SDLK_DOWN);press(SDLK_RETURN);press(SDLK_RETURN);press(SDLK_LEFT);press(SDLK_E);
    bool safe=shop.swapPending&&g[0]==0&&shop.stock[1]==1;
    press(SDLK_ESCAPE);safe=safe&&shop.open&&!shop.swapPending&&g[0]==0;
    press(SDLK_E);press(SDLK_E);
    bool twin=g[0]==1&&g[1]==1&&shop.stock[0]==1;
    press(SDLK_UP);press(SDLK_RIGHT);press(SDLK_E);press(SDLK_E);
    check("V19_OrionSwap",safe&&twin&&g[0]==1&&g[1]==0&&!shop.stock[0]&&shop.stock[1]==1,"cancel and exchange L2");
    shop.refill(1,duel.ship);press(SDLK_ESCAPE);
    std::ostringstream saved;shop.write(saved,duel.ship);
    std::istringstream input(saved.str());bool loaded=shop.read(input,duel.ship);
    duel.preferredRack17=0;duel.rackCursor17=0;
    check("V19_OrionLoad",loaded&&shop.active==3&&g[0]==1&&g[1]==0&&g[2]==2&&g[3]==3,"all four mounts survive loading");
    bool both=loaded&&duel.fire_player_weapon()&&duel.projectiles.size()==2&&
        duel.projectiles[0].damage==52&&duel.projectiles[1].damage==22;
    check("V19_DualLaser",both,"heavy and pulse in one volley");
    duel.acquire17();duel.updateTarget17(.9);
    bool photon=duel.rackKind17()==0&&duel.launch17();
    check("V19_Photon",photon&&duel.missiles17.back().kind==0,"photon launch");
    duel.cycleRack17();duel.missileCd17=0;duel.updateTarget17(.9);
    check("V19_MixedFire",both&&photon&&duel.rackKind17()==1&&duel.launch17()&&
          shop.boats[3].ammo[0]==3&&shop.boats[3].ammo[1]==0,"reload, both lasers and both launchers");
    // All four classes against real AI in a controlled empty arena.
    for(int h=0;h<4;h++){
        UniverseV4 arena;
        arena.populate(42,0);
        auto enemy=arena.enemies[h>=2?2:0];
        enemy.px=enemy.py=0.;enemy.pz=-62.;
        arena.enemies={enemy};
        arena.sysAsteroids.clear();arena.bodies.clear();arena.stationPos={500,500,500};
        arena.ship.pos={};arena.ship.vel={};arena.ship.orient={};
        arena.gravityEnabled=false;arena.ship.invulnerable=false;
        if(h){arena.yard.commission(h);arena.yard.select(h,arena.ship);}
        if(h>=2){arena.yard.stock[1]=1;arena.yard.mount(0,1,arena.ship);}
        bool acquired=arena.acquire17(),laser=false,rocket=false,shield=false;
        int previous=arena.ship.credits;
        for(int tick=0;tick<600&&!arena.enemies.front().destroyed;tick++){
            if(tick>29&&!rocket)rocket=arena.launch17();
            if(tick==0||tick>=60)laser=arena.fire_player_weapon()||laser;
            arena.step_v7_combat(1./60);
            shield|=arena.shieldHit17>0;
        }
        check(std::string("V17_Duel_")+Yard17::hulls[h].id,
              acquired&&laser&&rocket&&shield&&arena.ship.hull>0&&arena.enemies.front().destroyed&&
              arena.ship.credits>previous&&arena.enemiesKilled==1&&!arena.target17(),
              enemy.id+" laser="+std::to_string(laser)+" missile="+std::to_string(rocket)+
              " shield="+std::to_string(shield)+" enemyHull="+std::to_string(arena.enemies.front().hull));
    }
}
