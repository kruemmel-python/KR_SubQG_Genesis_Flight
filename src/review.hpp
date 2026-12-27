// Deterministic acceptance poses. Only entered by --review or --clip.
if(clip){
    // Six seconds of actual simulation at 60 Hz with a tracking camera.
    for(int step=0;step<3;step++)
        world.tick_simulation(1./60.,{0,0,.62},.025,.07,0,false,true);
    if(!vec3_finite(world.ship.pos)||!vec3_finite(world.ship.vel))return 19;
    auto pos=world.ship.pos;
    double a=totalFrames*.008;
    overrideCam=true;overEye=pos+Vec3{5*std::cos(a),3.6,9+std::sin(a)};
    overTarget=pos+world.ship.forward()*2.;
    world.prevPos=pos;
}else{
    inMenu=totalFrames==1;
    world.mapOpen=false;world.missionOpen=false;world.statusTimer=0;
    world.ship.vel={};world.ship.orient={};world.ship.throttle=0;
    world.ship.shield=world.ship.upgrades.max_shield();world.ship.hull=world.ship.upgrades.max_hull();
    Vec3 center=world.galaxies[0].systemCenter;
    auto pos=center+Vec3{0,55,155};
    int target=0;
    if(totalFrames==2||totalFrames==3||totalFrames==12){
        for(int i=0;i<int(world.bodies.size());i++)if(world.bodies[i].id=="ST-02")target=i;
        auto& star=world.bodies[target];
        pos=star.worldPos+Vec3{0,2,totalFrames==12?310.:49.};
        world.starAnimTime=totalFrames==3?4.:1.;
    }
    if(totalFrames==4||totalFrames==5){
        target=1;auto& planet=world.bodies[target];pos=planet.worldPos+Vec3{0,1,planet.radius+(totalFrames==4?16.:4.)};
    }
    if(totalFrames==6){world.ship.hull=12;world.ship.shield=5;}
    if(totalFrames==7)world.ship.shield=3;
    if(totalFrames==9)world.ship.throttle=.98;
    if(totalFrames==10&&!world.enemies.empty()){
        auto& enemy=world.enemies.front();
        Vec3 ep=pos+Vec3{3,1,-17};
        enemy.px=ep.x;enemy.py=ep.y;enemy.pz=ep.z;
        world.ship.pos=pos;
        world.fire_player_weapon();
        for(int k=0;k<3;k++)world.tick_simulation(1./60.,{0,0,.32},0,0,0,false,true);
        pos=world.ship.pos;
    }
    world.ship.pos=world.prevPos=pos;
    world.ship.lastGravAcc=world.compute_gravity(pos);
    for(int i=0;i<int(world.navTargets.size());i++)if(world.navTargets[i].bodyIdx==target)world.selectedTarget=i;
    if(!inMenu){
        overrideCam=true;
        overEye=pos+Vec3{5,3.6,9};
        overTarget=pos;
        if(totalFrames<6||totalFrames==12){overEye=pos+Vec3{2,3.6,12};overTarget=pos+Vec3{3,2,-10};}
        if(totalFrames==10){overEye=pos+Vec3{1,3.2,12};overTarget=pos+Vec3{0,0,-12};}
    }
}
