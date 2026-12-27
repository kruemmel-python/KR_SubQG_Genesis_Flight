#pragma once
// V17. All distances are local game units. Render and combat share these sockets.
struct Yard17 {
    struct Hull {
        const char *id,*name,*model;
        int price,hull,shield;
        double accel,turn,mass,camera,radius;
        int capacity;
    };
    static inline const Hull hulls[4]={
        {"arc","ARC   /   Forschung","spaceship",0,100,60,1,1,1,14,3.1,10},
        {"lynx","LYNX   /   Jäger","fighter17",480,72,48,1.32,1.36,.74,11,2.7,6},
        {"atlas","ATLAS   /   Korvette","corvette17",1450,190,115,.83,.76,1.9,21,5.1,16},
        {"orion","ORION   /   Schlachtschiff","titan17",3200,355,210,.59,.48,3.6,34,8.7,24}
    };
    struct Item { const char *id,*model,*name; int price; };
    static inline const Item items[8]={
        {"pulse","pulse17","Pulslaser",95},{"ion","heavy17","Schwerer Laser",230},
        {"photon","photonrack17","Photonenrohr",130},{"seeker","seekerack17","Sucher-Rampe",270},
        {"flux","shield17","Flux-Schild",105},{"prism","shield17","Prisma-Schild",300},
        {"drift","boost17","Drift-Booster",85},{"nova","boost17","Nova-Booster",245}
    };
    struct Slot {
        const char* id;
        int type;
        Vec3 pos;
        double scale;
        Vec3 muzzle;
        Vec3 rotation{},direction{0,0,-1};
        Slot(const char* key,int t,Vec3 p,double s):id(key),type(t),pos(p),scale(s),
            muzzle(p+Vec3{0,.34,t==3?.92:-1.32}*s) {
            if(type==3)direction={0,0,1};
        }
    };
    static const std::vector<Slot>& slots(int h){
        static const std::vector<Slot> list[4]={
            {{"L1",0,{-1.8,.47,.90},1},{"R1",1,{1.8,.47,.90},1},{"S1",2,{0,.70,.78},1},{"B1",3,{0,.69,1.86},1}},
            {{"L1",0,{-1.2,.26,.1},.85},{"R1",1,{1.2,.26,.1},.85},{"B1",3,{0,.37,1.55},.85}},
            {{"L1",0,{-2.4,.65,-.6},1.3},{"L2",0,{2.4,.65,-.6},1.3},{"R1",1,{0,.96,-1.7},1.3},
             {"S1",2,{0,1.10,1.45},1.3},{"B1",3,{-2.4,.65,2.7},1.3},{"B2",3,{2.4,.65,2.7},1.3}},
            {{"L1",0,{-3.4,1.12,-4.2},1.8},{"L2",0,{3.4,1.12,-4.2},1.8},
             {"R1",1,{-3.4,1.12,-.9},1.8},{"R2",1,{3.4,1.12,-.9},1.8},
             {"S1",2,{-3.4,1.12,2.3},1.8},{"S2",2,{3.4,1.12,2.3},1.8},
             {"B1",3,{-3.4,1.12,5.5},1.8},{"B2",3,{3.4,1.12,5.5},1.8}}
        };
        return list[h];
    }
    struct Boat {
        bool owned=false;
        int ammo[2]{};
        int gear[10]={-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
        double hull=0,shield=0,energy=100;
    };
    Boat boats[4]{};
    int stock[8]{},active=0,preview=0;
    bool open=false,confirm=false,swapPending=false;
    int tab=0,row=0,slot=0;
    double angle=24;
    std::string note;
    Yard17(){commission(0);}
    void commission(int h){
        auto& b=boats[h]; b=Boat{}; b.owned=true;
        b.hull=hulls[h].hull;b.shield=hulls[h].shield;
        b.gear[0]=0;
        for(int i=0;i<int(slots(h).size());++i)if(slots(h)[i].type==1){b.gear[i]=2;break;}
        b.ammo[0]=4;
    }
    int capacity()const{return hulls[active].capacity;}
    int first(int type)const{
        for(int i=0;i<int(slots(active).size());++i)
            if(slots(active)[i].type==type&&boats[active].gear[i]>=0)return i;
        return -1;
    }
    double shieldBonus(int h)const{
        double n=0; for(int item:boats[h].gear)n+=item==4?35:item==5?80:0; return n;
    }
    double shieldBonus()const{return shieldBonus(active);}
    double boost()const{
        double n=1.;for(int item:boats[active].gear)n+=item==6?.18:item==7?.38:0.;return n;
    }
    void apply(Ship& s)const{
        auto& h=hulls[active];s.mass=h.mass;s.radius=h.radius;
        s.upgrades.hullBonus=h.hull-100;
        s.upgrades.shieldBonus=h.shield-60+shieldBonus();
        s.hull=std::min(s.hull,s.upgrades.max_hull());
        s.shield=std::min(s.shield,s.upgrades.max_shield());
    }
    bool fail(const std::string& msg){note=msg;return false;}
    bool buyShip(int h,Ship& s){
        if(h<0||h>=4||boats[h].owned)return fail("Schiff bereits im Hangar");
        if(s.credits<hulls[h].price)return fail("Zu wenig Credits");
        s.credits-=hulls[h].price;commission(h);note="Im Hangar   /   E zum Wechseln";return true;
    }
    bool select(int h,Ship& s){
        if(h<0||h>=4||!boats[h].owned)return fail("Zuerst kaufen");
        if(active==h)return fail("Schiff bereits aktiv");
        auto& old=boats[active];old.hull=s.hull;old.shield=s.shield;old.energy=s.energy;
        active=preview=h;slot=0;
        s.hull=boats[h].hull;s.shield=boats[h].shield;s.energy=boats[h].energy;
        apply(s);note="Schiff gewechselt";return true;
    }
    bool fits(int i,int item)const{
        return i>=0&&i<int(slots(active).size())&&item>=0&&item<8&&slots(active)[i].type==item/2;
    }
    bool buy(int item,Ship& s){
        if(item<0||item>=8)return fail("Unbekanntes Modul");
        if(stock[item]>=99)return fail("Lager voll");
        if(s.credits<items[item].price)return fail("Zu wenig Credits");
        s.credits-=items[item].price;++stock[item];note="Im Lager   /   E montiert das Modul";return true;
    }
    bool mount(int i,int item,Ship& s){
        if(!fits(i,item))return fail("Unpassender Slot");
        int& before=boats[active].gear[i];
        if(before==item)return fail("Bereits montiert");
        if(!stock[item])return fail("Zuerst kaufen");
        if(before>=0)++stock[before];
        before=item;--stock[item];apply(s);note="Montiert";return true;
    }
    bool unmount(int i,Ship& s){
        if(i<0||i>=int(slots(active).size()))return fail("Unbekannter Slot");
        int& old=boats[active].gear[i];if(old<0)return fail("Slot ist leer");
        ++stock[old];old=-1;apply(s);note="Ausgebaut und eingelagert";return true;
    }
    bool refill(int kind,Ship& s){
        if(kind<0||kind>1)return fail("Unbekannte Munition");
        int& ammo=boats[active].ammo[kind];int cost=kind?28:16;
        if(ammo>=capacity())return fail("Magazin voll");
        if(s.credits<cost)return fail("Zu wenig Credits");
        ++ammo;s.credits-=cost;note="Magazin aufgefüllt";return true;
    }
    bool repair(Ship& s){
        if(s.hull>=s.upgrades.max_hull()&&s.shield>=s.upgrades.max_shield())return fail("Keine Schäden");
        if(s.credits<50)return fail("Zu wenig Credits");
        s.credits-=50;s.hull=s.upgrades.max_hull();s.shield=s.upgrades.max_shield();note="Reparatur abgeschlossen";return true;
    }
    int listing()const{
        if(tab==1)return row;
        if(tab==2&&row<2)return 2+row;
        if(tab==3||tab==4)return (tab-1)*2+row;
        return -1;
    }
    int rows()const{return tab==0||tab==2?4:tab==5?1:tab==6?int(slots(active).size()):2;}
    void focus(){
        preview=tab==0?row:active;
        if(tab==6){slot=row;return;}
        int item=listing();
        // Each module row suggests an empty compatible socket first. Never move
        // the cursor between the player's explicit slot choice and installation.
        if(item<0){if(tab!=2)slot=0;return;}
        int firstFit=-1,same=-1;
        for(int i=0;i<int(slots(active).size());++i){
            if(!fits(i,item))continue;
            if(firstFit<0)firstFit=i;
            int part=boats[active].gear[i];
            if(part<0){slot=i;return;}
            if(part==item&&same<0)same=i;
        }
        slot=same>=0?same:firstFit>=0?firstFit:0;
    }
    void enter(){open=true;tab=0;row=active;confirm=swapPending=false;note.clear();focus();}
    void key(SDL_Keycode k,Ship& s){
        if(!open)return;
        if(k==SDLK_A||k==SDLK_D){angle=std::fmod(angle+(k==SDLK_A?-12:12)+360.,360.);return;}
        bool pending=confirm,swapping=swapPending;confirm=swapPending=false;note.clear();
        if(k==SDLK_ESCAPE){if(!pending&&!swapping)open=false;return;}
        if(k==SDLK_TAB||(k>=SDLK_1&&k<=SDLK_7)){
            tab=k==SDLK_TAB?(tab+1)%7:int(k-SDLK_1);row=tab==0?active:0;focus();return;
        }
        if(k==SDLK_UP||k==SDLK_DOWN){row=(row+rows()+(k==SDLK_UP?-1:1))%rows();focus();return;}
        if(k==SDLK_LEFT||k==SDLK_RIGHT){
            int n=int(slots(active).size()),item=listing();
            if(item<0&&tab!=6)return;
            for(int step=1;step<=n;++step){
                int next=(slot+n+(k==SDLK_LEFT?-step:step))%n;
                if(tab==6||fits(next,item)){slot=next;break;}
            }
            if(tab==6)row=slot;
            return;
        }
        int item=listing();
        if(k==SDLK_X&&tab>0){
            if(tab==6||fits(slot,item))unmount(slot,s);
            else note="Zum Ausbau einen Modulplatz wählen";
            return;
        }
        if(k==SDLK_E){
            if(tab==0)select(row,s);
            else if(item>=0){
                int old=boats[active].gear[slot];
                if(fits(slot,item)&&old>=0&&old!=item&&stock[item]>0&&!swapping){
                    swapPending=true;
                    note=std::string(slots(active)[slot].id)+"   /   "+items[old].name+" geht ins Lager";
                }else if(mount(slot,item,s)){
                    note=std::string("Montiert   /   ")+slots(active)[slot].id+"   "+items[item].name;
                    // Continue on the next empty socket for a second copy.
                    for(int i=0;i<int(slots(active).size());++i)
                        if(fits(i,item)&&boats[active].gear[i]<0){slot=i;break;}
                }
            }
            else note="Einbau über die Modulseite";
            return;
        }
        if(k!=SDLK_RETURN&&k!=SDLK_KP_ENTER)return;
        if(tab==6){unmount(row,s);return;}
        if(tab==0&&boats[row].owned){select(row,s);return;}
        if(item>=0&&!fits(slot,item)){note="Kein passender Slot ausgewählt";return;}
        if(!pending){confirm=true;return;}
        if(tab==0)buyShip(row,s);
        else if(tab==5)repair(s);
        else if(item>=0)buy(item,s);
        else if(tab==2)refill(row-2,s);
    }
    // Canonical records use names to reject shifted catalogs and duplicate slots.
    void write(std::ostream& out,const Ship& s)const{
        out<<"YARD17 1 "<<hulls[active].id<<'\n';
        for(int i=0;i<8;i++)out<<items[i].id<<" "<<stock[i]<<'\n';
        for(int h=0;h<4;h++){
            auto& b=boats[h];
            out<<hulls[h].id<<" "<<int(b.owned)<<'\n';
            if(!b.owned)continue;
            out<<(h==active?s.hull:b.hull)<<" "<<(h==active?s.shield:b.shield)<<" "<<(h==active?s.energy:b.energy)
               <<" photon17 "<<b.ammo[0]<<" seeker17 "<<b.ammo[1]<<'\n';
            for(int j=0;j<int(slots(h).size());++j){
                int item=b.gear[j];out<<slots(h)[j].id<<" "<<(item<0?"-":items[item].id)<<'\n';
            }
        }
        out<<"ENDYARD17\n";
    }
    bool read(std::istream& in,Ship& s){
        Yard17 q;std::string word;
        auto expect=[&](const char* id){return (in>>word)&&word==id;};
        if(!expect("YARD17")||!expect("1")||!(in>>word)||s.credits<0)return false;
        int h=0;while(h<4&&word!=hulls[h].id)h++;if(h==4)return false;
        q.active=q.preview=h;
        for(int i=0;i<8;i++){
            int& n=q.stock[i];if(!expect(items[i].id)||!(in>>n)||n<0||n>110)return false;
        }
        for(int k=0;k<4;k++){
            int owned;
            if(!expect(hulls[k].id)||!(in>>owned)||owned<0||owned>1)return false;
            if(!owned){if(k==0||k==h)return false;continue;}
            Boat& b=q.boats[k];b.owned=true;
            if(!(in>>b.hull>>b.shield>>b.energy)||!expect("photon17")||!(in>>b.ammo[0])||!expect("seeker17")||!(in>>b.ammo[1]))return false;
            for(int n:b.ammo)if(n<0||n>hulls[k].capacity)return false;
            for(int j=0;j<int(slots(k).size());j++){
                if(!expect(slots(k)[j].id)||!(in>>word))return false;
                b.gear[j]=-1;if(word=="-")continue;
                int item=0;while(item<8&&word!=items[item].id)item++;
                if(item==8||item/2!=slots(k)[j].type)return false;
                b.gear[j]=item;
            }
            if(!(b.hull>=0&&b.hull<=hulls[k].hull+25.*s.upgrades.hullLvl&&
                 b.shield>=0&&b.shield<=hulls[k].shield+25.*s.upgrades.shieldLvl+q.shieldBonus(k)&&
                 b.energy>=0&&b.energy<=100))return false;
        }
        if(!expect("ENDYARD17"))return false;
        *this=q;apply(s);s.hull=boats[h].hull;s.shield=boats[h].shield;s.energy=boats[h].energy;return true;
    }
};
