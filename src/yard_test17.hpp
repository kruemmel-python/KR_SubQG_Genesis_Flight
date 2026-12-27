#pragma once
static bool yardSelfTest17(){
    Ship s;
    Yard17 y;
    auto check=[](bool pass,const char* name){
        std::cout<<"YARD17 "<<(pass?"PASS ":"FAIL ")<<name<<"\n";
        return pass;
    };
    y.enter();
    y.key(SDLK_5,s);
    y.key(SDLK_RETURN,s);
    if(!check(y.confirm&&s.credits==120&&!y.stock[6],"confirmation"))return false;
    y.key(SDLK_ESCAPE,s);
    if(!check(y.open&&!y.confirm&&s.credits==120,"cancel"))return false;
    y.key(SDLK_RETURN,s);
    y.key(SDLK_RETURN,s);
    y.key(SDLK_RETURN,s);
    if(!check(s.credits==35&&y.stock[6]==1&&y.first(3)<0,"single debit / inventory"))return false;
    y.key(SDLK_ESCAPE,s);
    if(!check(!y.mount(0,6,s)&&y.stock[6]==1&&!y.buy(7,s)&&!y.buyShip(3,s)&&s.credits==35,"compatibility / insufficient credits"))return false;
    y.key(SDLK_E,s);
    if(!check(y.boats[0].gear[3]==6&&y.boost()>1.17&&!y.stock[6],"fit"))return false;
    s.credits=12000;
    if(!check(y.buy(7,s)&&y.mount(3,7,s)&&y.stock[6]==1&&y.boost()>1.37&&
              y.unmount(3,s)&&!y.unmount(3,s)&&y.stock[7]==1&&y.boost()==1,"replace / remove"))return false;
    if(!check(y.buy(4,s)&&y.mount(2,4,s)&&s.upgrades.max_shield()==95&&y.buy(5,s)&&
              y.mount(2,5,s)&&s.upgrades.max_shield()==140,"shield variants"))return false;
    s.hull=2;
    int cr=s.credits;
    if(!check(y.repair(s)&&!y.repair(s)&&s.credits==cr-50&&s.hull==100&&s.shield==140,"repair once"))return false;
    if(!check(y.buy(1,s)&&y.mount(0,1,s)&&y.buy(3,s)&&y.mount(1,3,s)&&y.refill(1,s),"heavy / seeker / ammo"))return false;
    s.hull=77;s.shield=135;s.energy=13;
    for(int h=1;h<=3;h++){
        int before=s.credits;
        if(!check(y.buyShip(h,s)&&!y.buyShip(h,s)&&s.credits==before-Yard17::hulls[h].price&&y.select(h,s)
               &&y.first(0)>=0&&y.first(1)>=0&&s.radius==Yard17::hulls[h].radius&&s.hull==Yard17::hulls[h].hull,Yard17::hulls[h].id))return false;
        if(h==1&&!check(!y.mount(0,4,s),"fighter no shield socket"))return false;
        while(y.boats[h].ammo[0]<y.capacity())if(!y.refill(0,s))return false;
        int full=s.credits;if(!check(!y.refill(0,s)&&s.credits==full,"magazine cap"))return false;
        for(auto& slot:Yard17::slots(h))if(slot.type<2&&!(slot.muzzle.z<slot.pos.z))return false;
    }
    std::ostringstream data;y.write(data,s);
    Yard17 restored;std::istringstream input(data.str());int balance=s.credits;
    if(!check(restored.read(input,s)&&restored.active==3&&restored.select(0,s)&&s.hull==77&&s.energy==13&&s.shield==135&&
        restored.boats[0].gear[0]==1&&restored.boats[0].gear[1]==3&&restored.boats[0].ammo[1]==1&&s.credits==balance,"round trip / return"))return false;
    auto reject=[&](std::string value){
        std::istringstream bad(value);
        return !restored.read(bad,s)&&restored.active==0&&s.hull==77&&s.credits==balance;
    };
    std::string bad=data.str();bad.replace(bad.find("L1 ion"),6,"L1 missing");
    return check(reject(bad)&&reject(data.str().substr(0,data.str().size()/2)),"reject unknown ID / corruption");
}
