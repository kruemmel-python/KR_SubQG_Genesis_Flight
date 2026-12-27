// Isolated render fixtures. Do not write to the pilot's save.
const int pose=fleetBench?16:pathSamples?8:totalFrames;
auto& pilot=world.ship;
auto& shop=world.yard;
int h=pose<=2?0:pose<=4?1:pose<=6?2:3;
Vec3 base=world.galaxies[0].systemCenter+Vec3{0,55,155};
double distance=Yard17::hulls[h].camera;
if(!fleetBench||totalFrames==1){
    world.clear_combat17();
    shop=Yard17{};
    pilot.pos=world.prevPos=base;
    pilot.orient={};pilot.vel={};pilot.credits=12000;
    pilot.shieldDelay=0;
    shop.apply(pilot);
    if(h&&(!shop.buyShip(h,pilot)||!shop.select(h,pilot)))return 31;
    if(pose!=1){
        int i=0;
        for(auto& slot:Yard17::slots(h)){
            int g=slot.type*2+1;
            if(h==3&&i==2)g=2;
            if(shop.boats[h].gear[i]!=g&&(!shop.buy(g,pilot)||!shop.mount(i,g,pilot)))return 32;
            ++i;
        }
        shop.refill(1,pilot);
        shop.repair(pilot);
    }
    world.smoothCamLocal=Vec3{0,3.8,14}*(distance/14.);
    pilot.throttle=(pose==4||pose==6||pose==10)?1.:0.;
    pilot.lastThrustAcc={0,0,-80*pilot.throttle};
    for(auto& e:world.enemies)e.destroyed=true;
    if(pose==11){shop.enter();shop.angle=142;}
    if(pose==15){
        gameplay::Projectile hit{};
        hit.active=true;hit.ownerId=0;hit.damage=12;hit.maxLife=1;
        hit.px=base.x;hit.py=base.y;hit.pz=base.z-11;hit.vz=240;
        pilot.invulnerable=false;
        world.projectiles.push_back(hit);
    }
    if(pose>=12){
        for(int i=0;i<2;++i){
            auto& e=world.enemies[i];
            e.destroyed=false;e.px=base.x+(i?18:-12);e.py=base.y+3;e.pz=base.z-49;
            e.vx=e.vy=e.vz=0;
        }
        world.preferredRack17=pose==14;
        if(!world.acquire17())return 33;
        world.updateTarget17(1.);
        if(!world.launch17())return 34;
        if(pose==16){
            world.cycleRack17();world.acquire17(true);
            world.missileCd17=0;world.updateTarget17(1.);
            if(!world.launch17())return 35;
        }
        for(int t=0;t<(pose==13?17:pose==16?11:pose==15?1:5);++t)world.step_ordnance17(1./60.);
        if(world.missiles17.size()!=(pose==16?2:1))return 36;
        if(pose==15&&world.shieldHit17<=0)return 37;
        if(pose==16)std::cout<<"Fleet scene: ORION, 2 raiders, 2 missiles, fixed pose\n";
    }
}
overrideCam=pose!=4&&pose!=6&&pose!=10;
overTarget=base;
overEye=base+(pose==8?Vec3{-.42,.37,-.63}:pose==9?Vec3{.01,.85,.1}:Vec3{.47,.38,.56})*distance;
if(pose>=12&&pose<=14){
    overTarget=world.missiles17.front().pos;
    overEye=overTarget+Vec3{-1.45,.82,1.35};
}
if(pose==16){overEye=base+Vec3{0,12,25};overTarget=base+Vec3{0,0,-13};}
