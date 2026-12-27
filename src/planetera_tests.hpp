// Run real world/scan/combat/save code on a private test profile.
static int checkPlanetera(const fs::path& root, const fs::path& fixture){
    int failures=0;
    auto check=[&](bool ok,const std::string& text){
        std::cout<<(ok?"PASS ":"FAIL ")<<text<<std::endl;
        if(!ok)++failures;return ok;
    };
    fs::create_directories(root/"saves");
    auto file=root/"saves"/"planetera-test.subqgsave";
    auto world=std::make_unique<UniverseV4>();
    auto& w=*world;
    auto& p=w.economy;
    auto& cr=w.ship.credits;
    const std::string a="PL-01-1",b="PL-02-2";
    if(!fixture.empty()){
        if(!check(w.load_state(fixture),"legacy import"))return 49;
        std::ostringstream before,after;
        w.yard.write(before,w.ship);auto count=p.markets.size();
        int cash=cr;auto orbit=w.ship.pos;double elapsed=w.cosmicTime;size_t galaxies=w.galaxies.size();
        check(count==w.scanLog.size(),"migrated unique markets "+std::to_string(count));
        std::cout<<"profile credits="<<cr<<" ship="<<w.yard.active<<" galaxies="<<galaxies<<" scans="<<w.scanLog.size()<<std::endl;
        if(!check(w.save_state(file)&&w.load_state(file),"import round trip"))return 49;
        w.yard.write(after,w.ship);
        check(before.str()==after.str()&&p.markets.size()==count&&cr==cash&&v3_len(orbit-w.ship.pos)<1.e-7&&w.galaxies.size()==galaxies&&elapsed==w.cosmicTime,"hangar credits universe");
    }
    w.populate(42,0);
    auto scan=[&](std::string id){
        if(!w.target18(id))return false;
        w.warp_to_selected();
        for(int i=0;i<4;i++)w.try_scan_nearest(.35);
        return p.markets.count(id)&&w.has_scanned(id);
    };
    if(!check(scan(a)&&cr==430&&p.markets.size()==1,"TERRAN-I registration and M-01"))return 49;
    // With an overlapping moon the scanner must prefer the selected body.
    int moon=w.body18("MN-01-1");
    if(moon<0)return 49;
    auto oldMoon=w.bodies[moon].worldPos;
    w.bodies[moon].worldPos=w.ship.pos+Vec3{0,0,w.bodies[moon].radius+1};
    for(int count=0;count<4;count++)w.try_scan_nearest(.35);
    check(p.markets.size()==1&&!w.has_scanned("MN-01-1"),"selected planet before overlapping moon");
    w.bodies[moon].worldPos=oldMoon;
    auto initial=p.markets.at(a).stock;
    check(w.try_scan_nearest(.35)&&p.markets.size()==1&&cr==430&&initial==p.markets.at(a).stock,"idempotent repeat");
    if(!check(scan(b)&&p.markets.size()==2,"KRYO-II registration"))return 49;
    w.target18(a);w.warp_to_selected();
    if(!check(w.near18()==a,"real port in interaction radius"))return 49;
    Planetera::Job job{};
    for(auto& j:p.jobs)if(j.origin==a&&j.target==b&&j.type==5)job=j;
    if(!check(job.id>0&&p.accept(a,true,0,job.id),"escort contract"))return 49;
    int start=cr,price=p.markets.at(a).ask[job.good]*job.qty;
    if(!check(p.trade(w.near18(),true,0,cr,job.good,job.qty,true)&&cr==start-price,"purchase and debit"))return 49;
    auto freight=p.cargo[0];
    if(!check(w.save_state(file)&&w.load_state(file)&&p.cargo[0]==freight&&cr==start-price&&p.escort(a,b),"post-purchase reload with active contract"))return 49;
    if(!check(w.deploy19(0),"accept bounty while escort pending"))return 49;
    w.damage17(w.enemies.back(),9999);w.step18(.016);
    if(!check(p.escort(a,b)&&p.cargo[0]==freight&&w.departure18==a&&w.career.contracts==1,"bounty preserves cargo and escort"))return 49;
    cr+=480;check(w.yard.buyShip(1,w.ship)&&w.yard.select(1,w.ship)&&p.used(1)==0&&w.yard.select(0,w.ship)&&p.cargo[0]==freight,"cargo per hull");
    w.target18(b);w.warp_to_selected();
    if(!check(w.raid18&&w.acquire17()&&w.targetId17=="PLN-RAIDER","pirate interception and lock"))return 49;
    if(!check(w.save_state(file)&&w.load_state(file)&&w.raid18&&w.acquire17(),"pirate checkpoint"))return 49;
    w.ship.pos+=Vec3{0,0,240};w.step18(.016);
    check(!w.raid18&&p.job(job.id)&&p.job(job.id)->status==3&&p.cargo[0]==freight,"escape without theft, failed protection");
    if(!w.load_state(file)||!w.acquire17())return 49;
    for(int f=0;f<900&&w.raid18;f++){
        if(w.lock17>=1&&w.missileCd17<=0)w.launch17();
        w.fire_player_weapon();w.tick_simulation(1./60.,{},0,0,0,false,true);
    }
    if(!check(!w.raid18&&p.job(job.id)&&p.job(job.id)->protectedRoute&&cr>start-price,"pirate combat and secured route"))return 49;
    check(w.pirateCooldown18>0&&w.chance18(b)==0,"cooldown");
    w.warp_to_selected();int old=cr,stock=p.markets.at(b).stock[job.good];
    check(w.near18()==b&&p.deliver(b,true,0,cr,job.id)&&cr==old+job.reward&&p.markets.at(b).stock[job.good]==stock+job.qty&&p.used(0)==0,"handover increases market and pays");
    check(!p.deliver(b,true,0,cr,job.id)&&cr==old+job.reward,"no duplicate");
    check(w.save_state(file)&&w.load_state(file)&&p.job(job.id)&&p.job(job.id)->status==2,"completion persists");
    std::ofstream(file,std::ios::trunc)<<"SUBQG_GENESIS_SAVE 18\n42";
    check(!w.load_state(file)&&cr==old+job.reward&&p.markets.size()==2,"reject truncated save atomically");
    for(int i=0;i<10;i++){w.cosmicTime=16+22*i;w.check_emergence();}
    const std::string proto="PL-GAL-09-1";
    if(!check(w.target18(proto)&&!w.allowed19(8),"Platin required"))return 49;
    w.career.rep=560;w.migrate19();
    if(!check(scan(proto)&&w.galaxies.size()>8,"emergent body registered outside initial pool"))return 49;
    w.warp_to_selected();check(w.near18()==proto,"proto port approach");
    for(auto& body:w.bodies)if(!body.isStar&&!p.markets.count(body.id)){
        w.scanLog.push_back({body.id,body.name,body.kind,body.radius,body.gm,body.orbitRadius,0,"PERF"});
        w.register18(w.body18(body.id));
    }
    for(int t=0;t<200;t++)p.advance(30.);
    auto n=p.markets.size();
    check(n>20&&w.save_state(file)&&w.load_state(file)&&p.markets.size()==n&&p.markets.at(a).last==p.tick,"distant market progression and reload");
    w.target18(a);w.warp_to_selected();
    std::cout<<"arrival "<<w.near18()<<" "<<w.statusMsg<<std::endl;
    check(w.near18()==a&&p.markets.size()==n,"return to initial market");
    std::cout<<"PLANETERA failures="<<failures<<" markets="<<n<<" tick="<<p.tick<<std::endl;
    return failures?49:0;
}
