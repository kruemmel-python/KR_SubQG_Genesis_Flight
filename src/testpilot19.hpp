// Session-only fork of the live flight. No flag, currency or purchases enter the save file.
struct TestPilot19 {
    std::unique_ptr<UniverseV4> original;
    bool active()const{return bool(original);}
    static bool chord(const SDL_KeyboardEvent& e){
        return e.key==SDLK_3&&(e.mod&SDL_KMOD_CTRL)&&(e.mod&SDL_KMOD_SHIFT);
    }
    void restore(UniverseV4& w){
        if(!active())return;
        w=std::move(*original);
        original.reset();
    }
    bool handle(UniverseV4& w,const SDL_KeyboardEvent& key){
        if(active()&&(key.key==SDLK_F5||key.key==SDLK_F9)){
            w.set_status("Testflug   /   Speichern und Laden gesperrt",3);return true;
        }
        if(key.key!=SDLK_3)return false;
        if(key.repeat||w.paused||w.showHelp)return true;
        if(chord(key)){
            if(active()){
                restore(w);w.set_status("Test beendet   /   Flug wiederhergestellt",3);
            }else if(!w.raid18){
                original=std::make_unique<UniverseV4>(w);
                w.eventLogPath.clear();
                int grant=std::min(50000,1000000000-w.ship.credits);
                w.ship.credits+=grant;
                w.set_status("Testflug   +"+std::to_string(grant)+" CR   /   Y Werft   /   3 Patrouille",4);
            }else w.set_status("Erst die Begegnung beenden",2);
        }else if(active()&&!w.raid18)w.sortie17();
        return true;
    }
};
static int checkTestPilot19(){
    auto flight=std::make_unique<UniverseV4>();auto& w=*flight;w.populate(42,0);
    TestPilot19 t;SDL_KeyboardEvent key{};key.key=SDLK_3;
    auto press=[&](SDL_Keymod mod){key.mod=mod;return t.handle(w,key);};
    auto combo=SDL_Keymod(SDL_KMOD_LCTRL|SDL_KMOD_RSHIFT);
    auto pos=w.ship.pos;int cash=w.ship.credits;
    for(auto mod:{SDL_KMOD_NONE,SDL_KMOD_LCTRL,SDL_KMOD_LSHIFT})press(SDL_Keymod(mod));
    if(t.active()||w.ship.credits!=cash||v3_len(w.ship.pos-pos)>0)return 57;
    w.paused=true;press(combo);w.paused=false;if(t.active())return 57;
    press(combo);key.repeat=true;press(combo);key.repeat=false;
    if(!t.active()||w.ship.credits!=cash+50000||!w.yard.buyShip(3,w.ship))return 57;
    key.key=SDLK_F5;if(!press(SDL_KMOD_NONE))return 57;
    key.key=SDLK_F9;if(!press(SDL_KMOD_NONE))return 57;
    key.key=SDLK_3;
    w.enemies[0].destroyed=w.enemies[1].destroyed=true;
    press(SDL_KMOD_NONE);
    if(w.enemies[0].destroyed||std::abs(v3_len(w.ship.pos-w.enemyPos17(w.enemies[0]))-68)>.01)return 57;
    w.damage17(w.enemies[0],9999);if(!w.enemiesKilled)return 57;
    press(combo);
    if(t.active()||w.ship.credits!=cash||w.yard.boats[3].owned||w.career.rep||w.enemiesKilled||
       v3_len(w.ship.pos-pos)>0||w.enemies[0].destroyed)return 57;
    press(SDL_KMOD_NONE);if(v3_len(w.ship.pos-pos)>0)return 57;
    std::cout<<"TESTPILOT PASS locked, chord, repeat, shop, save lock, patrol, rollback\n";
    return 0;
}
