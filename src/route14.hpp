// SDL test seam, invoked at the same point as the legacy map test.
// Separate writer and reader processes use only the test-specific save.
auto key14=[&](SDL_Keycode key){
    SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=key;
    return SDL_PushEvent(&e);
};
auto click14=[&](float x,float y){
    if(pixelX<=0||pixelY<=0)return false;
    SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
    e.button.x=x/pixelX;e.button.y=y/pixelY;e.button.clicks=1;
    if(!SDL_PushEvent(&e))return false;
    e.type=SDL_EVENT_MOUSE_BUTTON_UP;return SDL_PushEvent(&e);
};
auto pick14=[&](const std::string& id){
    for(auto& p:mapPicks)if(p.id==id)return click14(p.sx,p.sy);
    return false;
};
auto button14=[&](SDL_Keycode key){
    for(auto& b:mapButtons)if(b.key==key)return click14(b.x+b.w/2,b.y+b.h/2);
    return false;
};
auto panel14=[&](int action){
    for(auto& p:panelHits)if(p.action==action){
        auto b=p.bounds;
        return click14(b.x+b.w/2,b.y+b.h/2);
    }
    return false;
};
auto selected14=[&](){return world.navTargets.at(world.selectedTarget).id;};
auto safe14=[&](const std::string& id){
    if(world.mapOpen||selected14()!=id||!v3_finite(world.ship.pos))return false;
    const auto& t=world.navTargets.at(world.selectedTarget);
    Vec3 p=world.ship.pos;
    const auto& g=world.galaxies.at(t.galaxyIdx);
    if(!g.discovered||g.particles.empty()||v3_len(p-world.stationPos)<23)return false;
    for(const auto& b:world.bodies){
        double r=v3_len(p-b.worldPos);
        if(!std::isfinite(r)||r<=b.radius+world.ship.radius||(b.isStar&&950*b.starLuminosity/(r*r)>.65))return false;
    }
    for(const auto& a:world.sysAsteroids)if(v3_len(p-a.pos)<=a.radius+world.ship.radius)return false;
    for(const auto& e:world.enemies)if(!e.destroyed&&v3_len(p-Vec3{e.px,e.py,e.pz})<=e.hitRadius+world.ship.radius)return false;
    Vec3 pos=t.bodyIdx>=0?world.bodies.at(t.bodyIdx).worldPos:g.center;
    double distance=v3_len(p-pos);
    std::cout<<"ARRIVAL "<<g.name<<" / "<<t.name<<" "<<id<<" distance="<<distance<<" nominal="<<t.safeDist<<"\n";
    return std::abs(distance-t.safeDist)<28;
};
auto persisted14=[&](){
    if(world.galaxies.size()!=10||world.emergedCount!=7||world.missions.size()<3)return false;
    const auto& g=world.galaxies.at(8);
    int sets=0;
    for(const auto& region:world.galaxies)if(!region.particles.empty())++sets;
    int members=0;
    for(const auto& b:world.bodies){
        if(!v3_finite(b.worldPos)||!v3_finite(b.vel)||!v3_finite(b.acc))return false;
        if(b.galaxyIdx==8)++members;
    }
    std::cout<<"SNAPSHOT id="<<g.id<<" born="<<g.bornAtTime<<" E="<<g.sourceEnergy
             <<" pool="<<sets<<" bodies09="<<members<<" credits="<<world.ship.credits
             <<" steps="<<world.subqg.stepCount<<"\n";
    return members==3&&g.id=="GAL-09"&&g.bornAtTime==126&&g.sourceEnergy>.25&&g.discovered
        &&sets==8&&world.has_scanned("PL-02-2")&&world.missions[2].status==v7::MissionStatus::COMPLETED
        &&world.ship.credits==690&&world.ship.upgrades.scannerLvl==1&&world.subqg.stepCount>0
        &&std::isfinite(world.subqg.total_energy())&&selected14()=="GAL-09";
};
bool success14=true;
if(routeResume){
    switch(totalFrames){
        case 1:success14=fs::exists(saveFile)&&key14(SDLK_2);break;
        case 2:success14=!inMenu&&persisted14()&&safe14("GAL-09")&&key14(SDLK_M);break;
        case 3:success14=world.mapCursor=="GAL-09"&&pick14("GAL-02");break;
        case 4:success14=world.mapCursor=="GAL-02"&&key14(SDLK_T)&&key14(SDLK_N);break;
        case 5:success14=safe14("GAL-02")&&world.galaxies.at(8).particles.empty()&&key14(SDLK_M);break;
        case 6:success14=pick14("GAL-09");break;
        case 7:success14=world.mapCursor=="GAL-09"&&key14(SDLK_T)&&key14(SDLK_N);break;
        case 8:
            success14=safe14("GAL-09")&&persisted14()&&key14(SDLK_M);break;
        case 9:success14=button14(SDLK_RETURN);break;
        case 10:success14=world.mapFocusGalaxy==8&&pick14("PL-GAL-09-1");break;
        case 11:success14=world.mapCursor=="PL-GAL-09-1"&&key14(SDLK_T)&&key14(SDLK_N);break;
        case 12:
            success14=safe14("PL-GAL-09-1");
            if(success14)std::cout<<"ROUTE_RESUME PASS M-03 GAL-09 eviction revisit planet\n";
            running=false;break;
    }
}else{
    int stage=totalFrames;
    if(routeVideo)stage=totalFrames<=108?((totalFrames-1)%12==0?(totalFrames-1)/12+1:0):totalFrames-99;
    switch(stage){
        case 1:success14=key14(SDLK_1)&&key14(SDLK_M);break;
        case 2:success14=world.mapOpen&&pick14("GAL-02");break;
        case 3:success14=world.mapCursor=="GAL-02"&&button14(SDLK_RETURN);break;
        case 4:success14=world.mapLevel==2&&world.mapFocusGalaxy==1&&pick14("PL-02-4");break;
        case 5:success14=world.mapCursor=="PL-02-4"&&selected14()!="PL-02-4"&&button14(SDLK_T);break;
        case 6:success14=selected14()=="PL-02-4"&&button14(SDLK_N);break;
        case 7:success14=safe14("PL-02-4");break;
        case 10:success14=key14(SDLK_H);break;
        case 11:success14=world.missionOpen&&world.missions.at(2).status==v7::MissionStatus::AVAILABLE&&panel14(Mission+2);break;
        case 12:success14=world.missions.at(2).status==v7::MissionStatus::ACTIVE&&key14(SDLK_M);break;
        case 13:success14=world.mapOpen&&pick14("PL-02-2");break;
        case 14:success14=world.mapCursor=="PL-02-2"&&key14(SDLK_T)&&key14(SDLK_N);break;
        case 15:success14=safe14("PL-02-2")&&key14(SDLK_B);break;
        case 16:case 17:case 18:success14=key14(SDLK_B);break;
        case 19:
            success14=world.has_scanned("PL-02-2")&&world.missions.at(2).status==v7::MissionStatus::COMPLETED
                &&world.ship.credits==830&&key14(SDLK_H);break;
        case 20:success14=panel14(Upgrade+3);break;
        case 21:success14=world.ship.credits==690&&world.ship.upgrades.scannerLvl==1&&key14(SDLK_M)&&key14(SDLK_BACKSPACE);break;
        case 22:{
            // Controlled thresholds. The actual field, gate and spawn logic run unmodified.
            for(int i=0;i<7;++i){
                world.tick_simulation(1./60.,{},0,0,0,false,false);
                auto before=world.bodies;
                world.cosmicTime=16+22*i;
                world.check_emergence();
                success14=success14&&world.bodies.size()==before.size()+3&&world.galaxies.size()==size_t(i+4);
                for(size_t j=0;j<before.size();++j)
                    success14=success14&&v3_len(before[j].worldPos-world.bodies[j].worldPos)==0
                        &&v3_len(before[j].vel-world.bodies[j].vel)==0;
            }
            success14=success14&&selected14()=="PL-02-2"&&world.mapOpen&&world.galaxies.at(8).particles.empty();
            break;
        }
        case 23:world.career.rep=560;world.migrate19();success14=pick14("GAL-09");break;
        case 24:success14=world.mapCursor=="GAL-09"&&key14(SDLK_T)&&key14(SDLK_N);break;
        case 25:success14=safe14("GAL-09")&&persisted14()&&key14(SDLK_F5);break;
        case 26:
            success14=fs::exists(saveFile)&&world.statusMsg.find("Gespeichert")!=std::string::npos;
            if(success14)std::cout<<"ROUTE_TEST PASS VELA AETHER-IV M-03 KRYO-II scanner GAL-09 save "<<saveFile<<" pixelRatio="<<pixelX<<"\n";
            running=false;break;
    }
}
if(!success14){
    std::cerr<<"ROUTE FAIL resume="<<routeResume<<" frame="<<totalFrames<<" cursor="<<world.mapCursor
             <<" target="<<selected14()<<" status="<<world.statusMsg<<"\n";
    SDL_GL_DestroyContext(glCtx);SDL_DestroyWindow(window);SDL_Quit();return 14;
}
