static int checkMerc19(const fs::path& root){
    auto world=std::make_unique<UniverseV4>();auto& w=*world;
    fs::create_directories(root/"saves");auto file=root/"saves"/"merc-test.subqgsave";
    auto ok=[](bool pass,const char* s){std::cout<<(pass?"PASS ":"FAIL ")<<s<<std::endl;return pass;};
    w.populate(42,0);
    for(int i=0;i<6;++i)w.spawn_emergent_galaxy(w.subqg.total_energy());
    auto pos=w.ship.pos;
    if(!ok(w.rank19()==0&&!w.deploy19(1)&&!w.tune19()&&w.target18("GAL-04"),"start and locked bounty"))return 51;
    w.warp_to_selected();
    if(!ok(v3_len(w.ship.pos-pos)==0&&w.statusMsg.find("Bronze")!=std::string::npos,"warp denied"))return 51;
    w.ship.pos=w.galaxies[3].systemCenter;w.border19();
    if(!ok(v3_len(w.ship.pos-w.galaxies[3].systemCenter)>320,"manual approach denied"))return 51;
    if(!ok(w.deploy19(0)&&w.save_state(file)&&w.load_state(file)&&w.career.hunt==0&&w.acquire17(),"resume duel"))return 51;
    for(int i=0;i<1200&&w.raid18;i++){
        if(w.lock17>=1&&w.missileCd17<=0)w.launch17();
        w.fire_player_weapon();w.tick_simulation(1./60.,{},0,0,0,false,true);
    }
    if(!ok(w.career.rep==30&&w.career.contracts==1,"live bounty kill"))return 51;
    w.earn19(500,"test");
    if(!ok(w.rank19()==0,"reputation alone cannot promote"))return 51;
    w.career.rep=30;
    double hp=0;
    for(int k=0;k<5;k++){
        w.career.hunt=k;v7::EnemyShip probe;w.configure18(probe,k>=3);w.scale19(probe,k);
        w.projectiles.clear();w.pirateVolley19(probe,0,w.ship.pos+Vec3{0,0,84},{0,0,-1});
        const int counts[]={1,3,4,4,11};
        if(!ok(w.projectiles.size()==counts[k],"weapon mounts"))return 51;
        for(auto& p:w.projectiles)if(!v3_finite({p.vx,p.vy,p.vz})||p.damage<=0)return 51;
        w.projectiles.clear();w.career.hunt=-1;
    }
    for(int k=0;k<5;k++){
        if(!ok(w.deploy19(k)&&w.enemies.back().maxHull>hp,"increasing difficulty"))return 51;
        hp=w.enemies.back().maxHull;
        int rounds=0;
        while(w.rank19()==k){
            if(++rounds>250)return 51;
            if(k==2&&w.career.wins==4&&w.career.wave==2){
                if(!ok(w.save_state(file)&&w.load_state(file)&&w.career.wave==2&&w.opponent19()==0,"resume three targets"))return 51;
            }
            w.damage17(w.enemies.back(),9999);w.finish18(true);
            if(w.raid18)continue;
            if(k==4||w.rank19()>k)break;
            if(!w.deploy19(k))return 51;
        }
        if(k<4&&!ok(w.tune19()&&!w.tune19()&&w.allowed19(k+3),"promotion and weapon limit"))return 51;
    }
    if(!ok(w.career.rep==8570&&w.career.contracts==164&&w.bountyXP19(0)==5,"163 promotions path plus platinum duel"))return 51;
    int rep=w.career.rep;w.deploy19(4);w.finish18(false);
    if(!ok(rep==w.career.rep&&w.rank19()==4&&w.allowed19(8),"escape and platinum"))return 51;
    auto& e=w.enemies.back();if(!w.guard19(e))return 51;
    w.damage17(e,9999);w.damage17(e,9999);
    if(!ok(w.career.guards==1&&w.save_state(file)&&w.load_state(file)&&w.enemies.back().destroyed&&w.career.laser[w.yard.active]==4,"guard and upgrades persist"))return 51;
    fs::remove(file);return 0;
}