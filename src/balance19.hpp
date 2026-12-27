// Automated pilots use live flight, target, projectile, shipyard and career systems.
static int balance19(bool steer,bool maneuver){
 std::cout<<"pilot,seed,tier,attempt,seconds,volleys,missiles,damage,win,rep,credits,spend,hull,level,targets,kills,rank\n";
 for(int style=maneuver?5:0;style<(maneuver?8:5);++style)for(int seed=1;seed<=4;++seed){
    auto u=std::make_unique<UniverseV4>();auto& w=*u;w.populate(41+seed,0);
    auto& s=w.ship;auto& y=w.yard;
    int platinum=0,losses=0;
    for(int n=1;n<=190&&platinum<3&&losses<4;n++){
        int k=w.rank19(),cash=s.credits;
        if(style==3||style==4){
            int h=style==3?1:(y.active==0?2:3);
            if(y.active!=h&&s.credits>=Yard17::hulls[h].price&&y.buyShip(h,s))y.select(h,s);
        }
        if(s.hull<s.upgrades.max_hull()||s.shield<s.upgrades.max_shield())y.repair(s);
        if(style!=0&&(style!=7||k>=3))while(w.tune19()){}
        if(style>=2&&style<=4&&y.boats[y.active].ammo[0]==0)y.refill(0,s);
        int targets=1+w.escorts19(k),kills=w.enemiesKilled;
        int spend=cash-s.credits,shots=0,rockets=0,f=0,old=w.career.contracts;
        if(!w.deploy19(k))return 52;
        double damage=0;
        for(;f<60*60&&w.raid18;f++){
            int delay=(style==0||style==7?80:style==1||style==5?40:18)+seed*6;
            if(f>=delay){
                if(!w.target17())w.acquire17();
                if(style>=2&&style<=4&&!rockets&&w.lock17>=1&&w.missileCd17<=0){w.launch17();rockets=!w.missiles17.empty();}
                if(f%(style==0||style==7?42:style==1||style==5?22:14)==0&&w.fire_player_weapon())++shots;
            }
            double hp=s.shield+s.hull;
            Vec3 dir=v3_norm(w.enemyPos17(w.enemies.back())-s.pos);
            double yaw=0,pitch=0;
            if(steer&&f>=delay){
                yaw=std::clamp(-5.*v3_dot(dir,q_rotate(s.orient,{1,0,0})),-1.,1.);
                pitch=std::clamp(5.*v3_dot(dir,q_rotate(s.orient,{0,1,0})),-1.,1.);
            }
            double strafe=maneuver&&f>=delay?((f/105)%2?-.88:.88):0.;
            w.tick_simulation(1./60.,{strafe,0,0},pitch,yaw,0,false,true);
            damage+=std::max(0.,hp-s.shield-s.hull);
        }
        if(w.raid18)w.finish18(false);
        bool win=w.career.contracts>old;
        losses=win?0:losses+1;
        if(k==4&&win)platinum++;
        std::cout<<style<<","<<seed<<","<<k<<","<<n<<","<<f/60.<<","<<shots<<","<<rockets<<","<<damage<<","<<win<<","<<w.career.rep<<","<<s.credits<<","<<spend<<","<<y.active<<","<<w.career.laser[y.active]<<","<<targets<<","<<w.enemiesKilled-kills<<","<<w.rank19()<<std::endl;
    }
 }
 return 0;
}