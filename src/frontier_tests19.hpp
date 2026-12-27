static int checkFlight19(const fs::path& root){
    auto world=std::make_unique<UniverseV4>();auto& w=*world;
    auto check=[](bool pass,const char* name){std::cout<<(pass?"PASS ":"FAIL ")<<name<<std::endl;return pass;};
    w.populate(42,0);w.gravityEnabled=false;
    for(int k=0;k<3;k++){
        auto r=w.closest19(k);if(!check(r!=nullptr,"relay in deep space"))return 52;
        w.ship.pos=r->pos+Vec3{0,30,0};w.ship.credits=100;w.offer19=0;
        if(!k)w.ship.hull=2;
        if(k==2)w.yard.boats[0].ammo[0]=0;
        w.service19();
        if(!check(w.ship.credits==(k==0?50:k==1?92:84),"relay transaction"))return 52;
        if(k==1){
            w.economy.cargo[0][2]=1;w.offer19=1;w.service19();
            if(!check(w.ship.credits==104&&!w.economy.cargo[0][2],"sell ore"))return 52;
        }
        w.ship.pos=r->pos;w.stepFree19(.01,0,false);
        if(!check(v3_len(w.ship.pos-r->pos)>r->radius,"station collision"))return 52;
    }
    for(int k=0;k<4;k++){
        auto e=w.interceptor19(k,0,w.ship.pos+Vec3{0,0,180});
        w.projectiles.clear();w.pirateVolley19(e,0,w.enemyPos17(e),{0,0,-1});
        if(!check(w.projectiles.size()==(k==3?6:k+2),"pirate battery"))return 52;
    }
    auto file=root/"saves"/"flight-test.subqgsave";
    for(int rank:{0,4}){
        w.populate(42,0);w.gravityEnabled=false;
        w.career.rank=rank;w.career.rep=w.threshold19[rank];
        if(rank)w.economy.cargo[0][1]=1;
        w.ship.pos={9000,9000,9000};w.ship.orient={};w.ship.vel={};
        for(int i=0;i<720;i++)w.tick_simulation(1./60,{},0,0,0,false,true);
        if(!check(!w.freeCount19()&&!w.flight19.wave,"idle safe"))return 52;
        bool fired=false,saved=false;int largest=0;
        for(int i=0;i<3600;i++){
            w.tick_simulation(1./60,{0,0,1},0,0,0,rank==4,true);
            largest=std::max(largest,int(w.freeCount19()));
            if(w.freeCount19()&&!saved){
                if(!check(w.save_state(file)&&w.load_state(file)&&w.freeCount19()==largest,"save active pack"))return 52;
                saved=true;w.gravityEnabled=false;
            }
            for(auto& p:w.projectiles)if(p.active&&p.ownerId>=0&&p.ownerId<int(w.enemies.size())&&w.free19(w.enemies[p.ownerId]))fired=true;
        }
        std::cout<<"travel "<<w.flight19.distance<<" rest "<<w.flight19.rest<<" speed "<<v3_len(w.ship.vel)<<" position "<<w.ship.pos.x<<","<<w.ship.pos.y<<","<<w.ship.pos.z<<" hp "<<w.ship.hull<<" 60s rank "<<rank<<" waves "<<w.flight19.wave<<" largest "<<largest<<" fired "<<fired<<std::endl;
        if(!check(fired&&saved&&w.ship.pos.x>8000&&w.flight19.wave>=2&&(rank?largest==4:largest>=1&&largest<=2),"manual flight intercept"))return 52;
        w.clear_combat17();
        if(!check(!w.freeCount19()&&!w.flight19.distance,"jump clears pursuit"))return 52;
    }
    w.populate(42,0);std::set<int> tactics,models;
    for(int j=0;j<24;j++){
        w.career.rank=3;w.career.contracts=w.career.wins=j;
        if(!w.deploy19(3))return 52;
        while(w.raid18){
            tactics.insert(w.tactic19());if(w.career.wave)models.insert(w.model19(w.enemies.back()));
            w.damage17(w.enemies.back(),9999);w.finish18(true);
        }
    }
    if(!check(tactics.size()==6&&models.size()==4,"six tactics and four vanguard variants"))return 52;
    fs::remove(file);return 0;
}
