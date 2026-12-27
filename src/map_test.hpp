// Included before SDL_PollEvent. Only active under --map-test.
auto key=[&](SDL_Keycode k){
    SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=k;SDL_PushEvent(&e);
};
auto click=[&](float x,float y){
    SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
    e.button.x=x/pixelX;e.button.y=y/pixelY;e.button.clicks=1;
    SDL_PushEvent(&e);e.type=SDL_EVENT_MOUSE_BUTTON_UP;SDL_PushEvent(&e);
};
auto pick=[&](std::string id){
    for(auto& p:mapPicks)if(p.id==id){click(p.sx,p.sy);return true;}
    return false;
};
auto press=[&](SDL_Keycode k){
    for(auto& b:mapButtons)if(b.key==k){click(b.x+b.w/2,b.y+b.h/2);return true;}
    return false;
};
bool ok=true;
if(totalFrames==1){inMenu=false;key(SDLK_M);}
if(totalFrames==2)ok=world.mapOpen&&world.mapLevel==0&&pick("GAL-01");
if(totalFrames==3)ok=world.mapCursor=="GAL-01"&&press(SDLK_RETURN);
if(totalFrames==4)ok=world.mapLevel==2&&pick("PL-01-1");
if(totalFrames==5)ok=world.mapCursor=="PL-01-1"&&world.map_index()!=world.selectedTarget&&press(SDLK_T);
if(totalFrames==6)ok=world.map_index()==world.selectedTarget&&press(SDLK_M);
if(totalFrames==7){ok=!world.mapOpen&&world.navTargets[world.selectedTarget].id=="PL-01-1";key(SDLK_N);}
if(totalFrames==8){
    auto& goal=world.navTargets[world.selectedTarget];
    double distance=vec3_len(world.ship.pos-goal.pos);
    auto file=rootDir/"saves"/"map_test.subqgsave";
    ok=distance>world.bodies[goal.bodyIdx].radius&&distance<goal.safeDist+60&&world.save_state(file);
    world.selectedTarget=0;
    ok=ok&&world.load_state(file)&&world.navTargets[world.selectedTarget].id=="PL-01-1";
    key(SDLK_M);
}
if(totalFrames==9){
    ok=world.mapOpen&&world.mapCursor=="PL-01-1"&&world.mapLevel==2;
    key(SDLK_F4);key(SDLK_D);key(SDLK_UP);key(SDLK_KP_PLUS);
}
if(totalFrames==10){
    ok=world.mapPanX>0&&world.mapZoomGoal>1&&world.mapPitch>.44;
    key(SDLK_HOME);key(SDLK_BACKSPACE);key(SDLK_TAB);
}
if(totalFrames==11){
    ok=world.mapLevel==0&&world.mapPanX==0&&world.mapCursor=="GAL-02";
    key(SDLK_RETURN);
}
if(totalFrames==12){
    ok=world.mapLevel==2&&world.mapFocusGalaxy==1;
    key(SDLK_M);key(SDLK_H);
}
if(totalFrames==13){
    ok=false;
    for(auto& row:panelHits)if(row.action==Mission+2){
        auto b=row.bounds;click(b.x+b.w/2,b.y+b.h/2);ok=true;break;
    }
}
if(totalFrames==14){
    ok=world.missionOpen && world.missions.at(2).status==gameplay::MissionStatus::ACTIVE
        && world.navTargets.at(world.selectedTarget).id=="PL-02-2";
    if(ok){std::cout<<"MAP_TEST PASS SDL mouse keyboard jump save reload mission scale="<<world.uiScaleIdx<<" pixelRatio="<<pixelX<<"\n";running=false;}
}
if(!ok){
    std::cerr<<"MAP_TEST FAIL frame="<<totalFrames<<" cursor="<<world.mapCursor<<" picks="<<mapPicks.size()<<"\n";
    SDL_GL_DestroyContext(glCtx);SDL_DestroyWindow(window);SDL_Quit();return 5;
}
