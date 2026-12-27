// The combat overlay never refers to the navigation selection.
{
    auto enemy=world.target17();
    auto& yard=world.yard;
    float s=std::min({uS,winW/1040.f,winH/610.f});
    float px=16,py=22+128*uS,width=304*s;
    int rack=world.rackKind17();
    bool ready=world.lock17>=1 && world.targetStatus17()=="Rakete bereit";
    auto row=[&](int i,const std::string& value,float r,float g,float b){
        float size=14*s;
        float len=uiFont.measure_width(value,size);
        if(len>width-22*s)size*=(width-22*s)/len;
        drawTxt(px+11*s,py+(7+i*19)*s,size/uS,value,r,g,b);
    };
    draw_hud_rect(px,py,width,(enemy?110:88)*s,.008f,.026f,.055f,.9f);
    draw_hud_rect(px,py,3*s,(enemy?110:88)*s,ready?.22f:1,ready?1:.64f,.35f,1);
    row(0,std::string("KAMPF   /   ")+(enemy?enemy->name:pad17.nintendo()?"[Y] Erfassen":pad17.dev?"[X] Erfassen":"[L] Erfassen")+(world.autoTarget17?"    AUTO":""),1,.8f,.45f);
    row(1,world.targetStatus17(),ready?.34f:1,ready?1:.89f,ready?.73f:.64f);
    auto& boat=yard.boats[yard.active];
    std::string ammo=rack<0?"Kein Werfer":std::string(rack?"Sucher  ":"Photon  ")+std::to_string(boat.ammo[rack]);
    int power=0;
    for(int g:boat.gear)power+=g==0?4:g==1?10:0;
    row(2,std::string(!power?"Laser aus":world.ship.fireCooldown>0?"Laser lädt":world.ship.energy<power?"Energie fehlt":"Laser bereit")+"   /   "+ammo,.68f,.9f,1);
    row(3,pad17.nintendo()?"[X] Wechsel   [A] Lösen   [B] Start":pad17.dev?"[Y] Wechsel   [B] Lösen   [A] Start":"[Z] Wechsel   [U] Lösen   [1] Start",.68f,.79f,.89f);
    if(enemy){
        Vec3 delta=world.enemyPos17(*enemy)-origin-camEye;
        row(4,f1(vec3_len(world.enemyPos17(*enemy)-world.ship.pos))+" u    Hülle "+std::to_string(int(std::ceil(enemy->hull)))+
            "    Schild "+std::to_string(int(std::ceil(enemy->shield))),.93f,.96f,1);
        draw_hud_rect(px,py+107*s,width*float(world.lock17),3*s,.24f,1,.75f,1);
        double z=vec3_dot(delta,camFwd),f=.5*winH/std::tan(.471238898);
        double x=vec3_dot(delta,camRight),y=-vec3_dot(delta,camTrueUp);
        if(z<=0 && std::abs(x)+std::abs(y)<1.e-5)y=1.;
        double k=std::min({f/std::max(.0001,z),(.5*winW-36*s)/std::max(.0001,std::abs(x)),(.5*winH-44*s)/std::max(.0001,std::abs(y))});
        bool edge=z<=0||k*z<f-.001;
        float cx=float(.5*winW+x*k),cy=float(.5*winH+y*k);
        float radius=edge?12*s:std::clamp(float(enemy->hitRadius*f/z)+6*s,16*s,74*s);
        if(cx-radius<px+width&&cy-radius<py+110*s){
            cy=py+128*s+radius;
            edge=true;
        }
        if(cx+radius>rx&&cy-radius<16+rh){
            cy=32+rh+radius;
            edge=true;
        }
        for(int pass=0;pass<2;pass++)for(int dx:{-1,1})for(int dy:{-1,1}){
            float w=(pass?2:5)*s,l=radius*.48f;
            float r=pass?(ready?.18f:1.f):.01f,g=pass?(ready?1.f:.47f):.01f,b=pass?(ready?.68f:.2f):.02f;
            draw_hud_rect(cx+dx*radius-w/2,cy+dy*radius-(dy>0?l:0),w,l,r,g,b,1);
            draw_hud_rect(cx+dx*radius-(dx>0?l:0),cy+dy*radius-w/2,l,w,r,g,b,1);
        }
        if(edge){
            float left=std::clamp(cx-62*s,6.f,winW-130*s),top=std::min(cy+radius+2,winH-56*s);
            draw_hud_rect(left,top,124*s,18*s,.01f,.025f,.045f,.94f);
            drawTxt(left+5*s,top,12*s/uS,z<0?"Hinter dir":"Zielrichtung",1,.83f,.44f);
        }
    }
}
