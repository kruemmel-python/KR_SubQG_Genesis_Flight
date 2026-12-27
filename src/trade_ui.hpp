#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>

// This panel is modal. The flight loop owns range checks and freezes the simulation
// until it closes. Planetera owns all validation, pricing, inventories and payments.
struct TradePanel18 {
    using P=Planetera;
    using Job=P::Job;
    bool open=false;
    std::string target,site;
    int tab=0,row=0,qty=1;
    struct Area {int x,y,w,h,model;};
    struct Layout {
        float u,x,y;
        Layout(int w,int h,float scale):u(std::min({std::max(1.f,scale),w/1160.f,h/692.f})),
            x((w-1144*u)*.5f),y((h-676*u)*.5f){}
        int X(float a)const{return int(std::round(x+a*u));}
        int Y(float b)const{return int(std::round(y+b*u));}
    };
    struct Hit {float x,y,w,h;SDL_Keycode key;int item;long long token;};
    std::vector<Hit> hits;
    Hit pressed{};
    long long cancelling=0;
    float mouseX=-100,mouseY=-100;
    std::string message;
    bool bad=false;
    static constexpr int page=9;
    static constexpr const char* hullName[4]={"ARC","LYNX","ATLAS","ORION"};
    static constexpr const char* states[4]={"Angebot","Aktiv","Erledigt","Gescheitert"};
    static std::string num(long long v){return std::to_string(v);}
    static std::string delta(int v){return (v>0?"+":"")+num(v);}
    static std::string planet(const P& p,const std::string& id){
        auto it=p.markets.find(id);
        return it==p.markets.end()?id:it->second.name;
    }
    void resetChoice(){message.clear();bad=false;cancelling=0;pressed={};}
    void switchTab(int n){
        tab=n;row=0;qty=1;resetChoice();hits.clear();
    }
    void show(std::string id,bool cargo){
        open=true;target.clear();site=id;switchTab(cargo?2:0);fx.play(fx.Panel,.3f);
    }
    void close(){
        open=false;pressed={};hits.clear();fx.play(fx.Panel,.27f,1.3f);
    }
    struct List {
        std::vector<int> ids;
        int pos=0,first=0,g=-1;
        const Job* job=nullptr;
        int size()const{return int(ids.size());}
        List(const TradePanel18& panel,const P& p,int h){
            if(panel.tab==1){
                // Local handovers first, then other active jobs and new local offers.
                for(int pass=0;pass<4;++pass){
                    for(int i=0;i<int(p.jobs.size());++i){
                        const auto& j=p.jobs[i];
                        if(j.status==0 && (j.origin!=panel.site || j.expires<=p.tick))continue;
                        if(j.status>=2 && j.origin!=panel.site && j.target!=panel.site)continue;
                        if(pass==(j.status==1?(j.target==panel.site?0:1):j.status==0?2:3))ids.push_back(i);
                    }
                }
            }else if(panel.tab==2 || p.markets.count(panel.site)){
                for(int i=0;i<P::N;++i)if(panel.tab!=2||p.cargo[h][i]>0)ids.push_back(i);
            }
            if(ids.empty())return;
            pos=std::clamp(panel.row,0,size()-1);first=pos/page*page;
            g=ids[pos];
            if(panel.tab==1){job=&p.jobs[g];g=job->good;}
        }
    };
    Area preview(int w,int h,float scale,const P& p,int ship)const{
        Layout l(w,h,scale);List list(*this,p,ship);
        int x=l.X(778),y=l.Y(141);
        return {x,y,l.X(1114)-x,l.Y(279)-y,open&&list.g>=0?P::goods[list.g].model:-1};
    }
    void status(std::string text,bool ok){
        message=text;bad=!ok;fx.play(ok?fx.Accept:fx.Deny,.33f);
    }
    void key(SDL_Keycode k,P& p,int h,int& credits){
        if(!open)return;
        if(k==SDLK_ESCAPE){
            if(cancelling){resetChoice();return;}
            close();return;
        }
        if(k==SDLK_KP_ENTER)k=SDLK_RETURN;
        if(k!=SDLK_X)cancelling=0;
        if((k>=SDLK_1&&k<=SDLK_4)||k==SDLK_E||k==SDLK_Q||k==SDLK_TAB){
            switchTab(k==SDLK_Q?(tab+3)%4:(k==SDLK_E||k==SDLK_TAB)?(tab+1)%4:int(k-SDLK_1));
            fx.play(fx.Click,.3f);return;
        }
        List list(*this,p,h);
        if(!list.size())return;
        if(k==SDLK_UP||k==SDLK_DOWN||k==SDLK_PAGEUP||k==SDLK_PAGEDOWN){
            row=k==SDLK_UP?(list.pos+list.size()-1)%list.size():k==SDLK_DOWN?(list.pos+1)%list.size():
                std::clamp(list.pos+(k==SDLK_PAGEUP?-page:page),0,list.size()-1);
            qty=1;resetChoice();fx.play(fx.Click,.3f);return;
        }
        int g=list.g;
        const bool dock=p.markets.count(site)!=0;
        if(tab==1&&list.job){
            Job j=*list.job;
            if((k==SDLK_T||k==SDLK_C)&&j.status==1){
                target=k==SDLK_T?j.target:j.origin;
                close();return;
            }
            if(k==SDLK_X&&j.status==1){
                if(cancelling!=j.id){
                    cancelling=j.id;message="Auftrag wirklich abbrechen? Erneut X bestätigt, Esc behält den Auftrag.";bad=true;return;
                }
                cancelling=0;
                bool ok=p.cancel(j.id);status(p.note,ok);row=0;return;
            }
            if(k==SDLK_RETURN&&j.status<2){
                bool ok=j.status==0?p.accept(site,dock,h,j.id):p.deliver(site,dock,h,credits,j.id);
                status(p.note,ok);
                List updated(*this,p,h);
                for(int i=0;i<updated.size();i++)if(p.jobs[updated.ids[i]].id==j.id)row=i;
                return;
            }
        }
        if(tab!=0&&g>=0&&(k==SDLK_S||(tab!=1&&k==SDLK_RETURN))){
            if(!dock){status("Erst die Handelsstation anfliegen. Mit 6 im Flug den Zugang prüfen.",false);return;}
            switchTab(0);row=g;
            if(list.job)qty=list.job->qty;
            fx.play(fx.Click,.3f);return;
        }
        if(tab!=0||!dock||g<0)return;
        if(k==SDLK_LEFT||k==SDLK_RIGHT){
            qty=std::clamp(qty+(k==SDLK_RIGHT?1:-1),1,std::max(1,P::capacity[h]/P::goods[g].space));
            resetChoice();fx.play(fx.Click,.24f);return;
        }
        if(k==SDLK_RETURN||k==SDLK_S){
            bool ok=p.trade(site,dock,h,credits,g,qty,k==SDLK_RETURN);
            status(p.note,ok);
        }
    }
    void event(const SDL_Event& ev,float pixelX,float pixelY,P& p,int h,int& credits){
        if(!open)return;
        if(ev.type==SDL_EVENT_WINDOW_FOCUS_LOST||ev.type==SDL_EVENT_WINDOW_RESIZED){
            pressed={};mouseX=mouseY=-100;return;
        }
        if(ev.type==SDL_EVENT_KEY_DOWN){
            auto k=ev.key.key;
            if(!ev.key.repeat||k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_UP||k==SDLK_DOWN)key(k,p,h,credits);
            return;
        }
        if(ev.type==SDL_EVENT_MOUSE_WHEEL){
            float d=ev.wheel.y*(ev.wheel.direction==SDL_MOUSEWHEEL_FLIPPED?-1:1);
            if(d)key(d>0?SDLK_UP:SDLK_DOWN,p,h,credits);
            return;
        }
        if(ev.type==SDL_EVENT_MOUSE_MOTION){mouseX=ev.motion.x*pixelX;mouseY=ev.motion.y*pixelY;return;}
        if((ev.type!=SDL_EVENT_MOUSE_BUTTON_DOWN&&ev.type!=SDL_EVENT_MOUSE_BUTTON_UP)||ev.button.button!=SDL_BUTTON_LEFT)return;
        mouseX=ev.button.x*pixelX;mouseY=ev.button.y*pixelY;
        Hit action{};
        for(auto hit:hits)if(inside(hit))action=hit;
        if(ev.type==SDL_EVENT_MOUSE_BUTTON_DOWN){pressed=action;return;}
        Hit before=pressed;pressed={};
        if(!action.key||action.key!=before.key||action.item!=before.item||action.token!=before.token)return;
        if(action.item>=0){
            row=action.item;qty=1;resetChoice();fx.play(fx.Click,.28f);
        }else key(action.key,p,h,credits);
    }
    bool inside(Hit b)const{
        return mouseX>=b.x&&mouseX<b.x+b.w&&mouseY>=b.y&&mouseY<b.y+b.h;
    }
    template<class Rect,class Text,class Font>
    void draw(int w,int h,float scale,Rect box,Text text,const P& p,int ship,int credits,const Font& font){
        if(!open||w<1||h<1||scale<=0)return;
        Layout l(w,h,scale);
        using Color=unsigned;
        constexpr Color bg=0x060f1e, area=0x0d1d30, ink=0xecf5ff, muted=0xabc3db, mint=0x57f4cc,
            sky=0x74c9ff, gold=0xffce6a, alert=0xff977e, rule=0x23415a, focus=0x12475b;
        auto r=[](Color c){return ((c>>16)&255)/255.f;};
        auto green=[](Color c){return ((c>>8)&255)/255.f;};
        auto blue=[](Color c){return (c&255)/255.f;};
        auto rect=[&](int a,int b,int width,int height,Color c){
            if(width>0&&height>0)box(l.X(a),l.Y(b),l.X(a+width)-l.X(a),l.Y(b+height)-l.Y(b),r(c),green(c),blue(c),1.f);
        };
        auto line=[&](int a,int b,int width,float size,std::string s,Color c=0xecf5ff,int align=0){
            float pixels=size*l.u;
            float span=font.measure_width(s,pixels),maxW=(width-2)*l.u;
            if(span>maxW){pixels*=maxW/span;span=maxW;}
            float offset=align==1?(maxW-span)*.5f:align==2?maxW-span:0.f;
            text(l.X(a)+offset,l.Y(b)+(size*l.u-pixels)*.5f,pixels/scale,s,r(c),green(c),blue(c));
        };
        hits.clear();
        List list(*this,p,ship);
        const auto* job=list.job;
        const auto it=p.markets.find(site);
        const auto* m=it==p.markets.end()?nullptr:&it->second;
        int g=list.g,cap=P::capacity[ship],load=p.used(ship),free=cap-load;
        auto hit=[&](int a,int b,int width,int height,SDL_Keycode key,int item=-1){
            Hit z{float(l.X(a)),float(l.Y(b)),float(l.X(a+width)-l.X(a)),float(l.Y(b+height)-l.Y(b)),key,item,
                item<0?(job?job->id:g):tab==1?p.jobs[list.ids[item]].id:list.ids[item]};
            hits.push_back(z);return inside(z);
        };
        auto button=[&](int a,int b,int width,int height,std::string label,SDL_Keycode k,bool primary=false,bool enabled=true){
            bool hovered=enabled&&hit(a,b,width,height,k);
            rect(a,b,width,height,!enabled?0x152635:primary?(hovered?0xa2ffe3:mint):hovered?focus:rule);
            line(a+5,b+(height-19)/2,width-10,16,label,!enabled?0x8497ae:primary?bg:ink,1);
        };
        // Leave the preview viewport free for the engine's perspective pass.
        int top=l.Y(141),bottom=l.Y(279),left=l.X(778),right=l.X(1114);
        box(0,0,w,top,r(bg),green(bg),blue(bg),1);
        box(0,bottom,w,h-bottom,r(bg),green(bg),blue(bg),1);
        box(0,top,left,bottom-top,r(bg),green(bg),blue(bg),1);
        box(right,top,w-right,bottom-top,r(bg),green(bg),blue(bg),1);
        rect(14,6,1116,2,mint);
        line(22,22,187,27,"PLANETERA",mint);
        rect(205,21,2,34,rule);
        line(224,10,306,23,m?m->name:"Unterwegs",ink);
        line(224,39,306,15,m?std::string(P::stationName(m->station))+"  /  "+P::profileName(m->profile):"Kein Terminal in Reichweite",muted);
        line(554,13,139,14,"GUTHABEN",muted);
        line(554,33,160,20,num(credits)+" CR",gold);
        line(726,13,203,14,std::string(hullName[ship])+"   /   FRACHT",muted);
        line(726,33,203,18,num(load)+" / "+num(cap)+" FE    ·    "+num(free)+" frei",ink);
        rect(726,61,195,3,rule);rect(726,61,195*load/cap,3,free?sky:gold);
        button(955,18,163,36,"Esc    Schließen",SDLK_ESCAPE);
        static constexpr const char* tabs[]={"1   Markt","2   Aufträge","3   Frachtraum","4   Wirtschaft"};
        for(int i=0;i<4;i++){
            int x=16+i*279;
            bool hover=hit(x,76,275,43,SDLK_1+i);
            rect(x,76,275,43,tab==i?focus:hover?rule:area);
            if(tab==i)rect(x,116,275,3,mint);
            line(x+15,86,245,18,tabs[i],tab==i?mint:ink,1);
        }
        rect(16,131,730,461,area);
        rect(757,131,371,10,area);rect(757,141,21,138,area);rect(1114,141,14,138,area);
        rect(757,279,371,313,area);
        std::string hint;
        if(!list.size()){
            rect(778,141,336,138,area);
            line(51,220,655,27,tab==1?"Keine Aufträge":tab==2?"Frachtraum leer":"Station außer Reichweite",ink);
            line(51,274,660,18,tab==1?"Neue Angebote brauchen zwei gescannte Handelspartner.":tab==2?
                "Gekaufte Waren lagern in diesem Schiff.":"Markt und Betriebe sind vor Ort verfügbar.",muted);
            line(51,311,660,18,"Mit B scannen, mit M die Karte öffnen, T setzt das Ziel.",muted);
            line(51,348,660,18,"Mit N reisen. In Stationsnähe öffnet 6 den Markt.",mint);
            line(785,192,300,17,"HANDELSNETZ",mint);
            line(785,233,300,27,num(p.markets.size())+" Standorte");
            line(785,299,300,18,"Wirtschaftstakt   "+num(p.tick),sky);
            line(785,343,300,16,"Schiffswechsel behält die Fracht",muted);
            line(785,366,300,16,"im jeweiligen Frachtraum.",muted);
            hint="Zum Flug zurückkehren, um weitere Planeten anzufliegen.";
        }else{
            int stops[][6]={{35,262,382,476,565,649},{35,203,357,515,616,0},{35,265,448,538,637,0},{35,252,355,452,554,636}};
            const char* titles[][6]={{"Ware","Bestand","Kauf","Verkauf","Bord","FE/Stk."},{"Auftrag","Ziel","Ware","Prämie","Status",""},{"Ladung","Gruppe","Menge","FE/Stk.","Belegt",""},{"Ware","Vorrat","Bedarf","Verbrauch","Ertrag","Preis +/-"}};
            auto cell=[&](int i,int y,const std::string& value,Color tint,float px=16){
                int a=stops[tab][i],end=i==5||!stops[tab][i+1]?735:stops[tab][i+1];
                line(a,y,end-a-7,px,value,tint);
            };
            for(int i=0;i<6&&stops[tab][i];i++)cell(i,146,titles[tab][i],muted,15);
            for(int i=list.first;i<std::min(list.size(),list.first+page);i++){
                int y=176+(i-list.first)*39;
                bool selected=list.pos==i,over=hit(22,y,718,38,SDLK_SPACE,i);
                rect(22,y,718,38,selected?focus:over?rule:(i%2?0x10253b:area));
                if(selected)rect(22,y,4,38,mint);
                y+=8;
                int id=list.ids[i];
                if(tab==1){
                    const auto& j=p.jobs[id];
                    cell(0,y,P::jobName(j.type),selected?mint:ink);
                    cell(1,y,planet(p,j.target),ink);
                    cell(2,y,j.good<0?"Schutz":num(j.qty)+" "+P::goods[j.good].name,muted);
                    cell(3,y,num(j.reward)+" CR",gold);
                    cell(4,y,states[j.status],j.status==1?mint:j.status==3?alert:muted);
                    continue;
                }
                const auto& a=P::goods[id];
                int aboard=p.cargo[ship][id];
                cell(0,y,a.name,selected?mint:ink,17);
                if(tab==2){
                    cell(1,y,a.category,muted);cell(2,y,num(aboard),sky);
                    cell(3,y,num(a.space),muted);cell(4,y,num(aboard*a.space),ink);
                }else if(tab==0){
                    cell(1,y,num(m->stock[id]),m->stock[id]<m->need[id]?gold:ink);
                    cell(2,y,num(m->ask[id]),ink);cell(3,y,num(m->bid[id]),mint);
                    cell(4,y,num(aboard),aboard?sky:muted);cell(5,y,num(a.space),muted);
                }else{
                    cell(1,y,num(m->stock[id]),m->stock[id]<m->need[id]?gold:ink);
                    cell(2,y,num(m->need[id]),ink);cell(3,y,num(m->consume[id]),muted);
                    cell(4,y,num(m->produced[id]),sky);
                    cell(5,y,delta(m->delta[id]),m->delta[id]>0?gold:mint);
                }
            }
            rect(25,531,711,1,rule);
            button(31,540,95,37,"Zurück",SDLK_PAGEUP,false,list.first>0);
            button(137,540,95,37,"Weiter",SDLK_PAGEDOWN,false,list.first+page<list.size());
            line(253,547,145,17,"Seite "+num(list.first/page+1)+" / "+num((list.size()+page-1)/page),muted);
            line(398,547,326,16,tab==0?"Stückpreise in CR   ·   Takt "+num(p.tick):tab==1?"Angebote und Aufträge   ·   "+num(list.size()):tab==2?"FE = Frachteinheit":"Letzte Aktualisierung   ·   Takt "+num(m->last),muted,2);
            auto detail=[&](int y,const std::string& value,Color tint=0xabc3db,float px=16){
                line(778,y,330,px,value,tint);
            };
            const auto& a=P::goods[std::max(g,0)];
            if(g<0)rect(778,141,336,138,area);
            if(tab==0){
                detail(285,a.name,ink,23);
                detail(319,std::string(a.category)+"   /   "+num(a.space)+" FE pro Stück",sky);
                int missing=m->need[g]-m->stock[g];
                detail(348,"Zielbestand "+num(m->need[g])+"   ·   "+(missing>0?"Bedarf "+num(missing):missing<0?"Überschuss "+num(-missing):"Ausgeglichen"),missing>0?gold:mint);
                detail(377,"Preise bis Takt "+num(p.tick+1)+"   /   Basis "+num(a.base)+" CR");
                rect(778,409,330,1,rule);
                button(778,421,55,39,"-",SDLK_LEFT);
                button(1053,421,55,39,"+",SDLK_RIGHT);
                line(838,429,210,18,num(qty)+" Stück    /    "+num(qty*a.space)+" FE",ink,1);
                button(778,473,330,44,"Enter   Kaufen   ·   "+num(1LL*qty*m->ask[g])+" CR",SDLK_RETURN,true);
                button(778,529,330,44,"S   Verkaufen   ·   "+num(1LL*qty*m->bid[g])+" CR",SDLK_S);
                hint="Ein Marktverkauf zählt nicht als Auftragsabgabe. Übergib Lieferungen unter 2 Aufträge.";
            }else if(tab==1&&job){
                const auto& j=*job;
                detail(285,std::string(P::jobName(j.type))+"   /   "+states[j.status],ink,21);
                detail(318,planet(p,j.origin)+"   nach   "+planet(p,j.target),sky);
                detail(345,g<0?"Route sichern":num(j.qty)+" "+a.name+"    /    "+num(p.cargo[ship][g])+" an Bord",mint,17);
                detail(372,num(std::llround(j.distance))+" u    /    Risiko "+num(j.risk)+" %    /    "+num(j.reward)+" CR",gold);
                if(j.type==5)detail(397,j.protectedRoute?"Route gesichert":"Piraten auf der Route besiegen",j.protectedRoute?mint:alert);
                if(!j.status)detail(421,"Annahme vor Takt "+num(j.expires)+"   /   jetzt "+num(p.tick));
                else if(j.status==1)detail(421,j.target==site?"Hier am Terminal abgeben":"T setzt das Ziel. Dann mit N reisen.");
                if(j.status<=1){
                    button(778,451,330,38,j.status?"Enter    Lieferung abgeben":"Enter    Auftrag annehmen",SDLK_RETURN,true,!j.status||j.target==site);
                    button(778,497,160,36,"S   Zur Ware",SDLK_S,false,m&&g>=0);
                    if(j.status==1){
                        button(948,497,160,36,"T   Zum Ziel",SDLK_T);
                        button(778,541,160,36,"C   Zum Start",SDLK_C);
                        button(948,541,160,36,cancelling?"X   Bestätigen":"X   Abbrechen",SDLK_X);
                    }
                }
                hint=j.status>=2?"Auftrag abgeschlossen. Die Buchung bleibt im Verlauf sichtbar.":"Auftrag annehmen, mit S die Ware wählen und kaufen. Mit T Ziel setzen, mit N springen.";
            }else if(tab==2){
                int n=p.cargo[ship][g];
                detail(285,a.name,ink,23);
                detail(322,a.category,sky);
                detail(353,num(n)+" Stück   /   "+num(n*a.space)+" FE belegt",mint,18);
                detail(390,"Basiswert   "+num(1LL*n*a.base)+" CR");
                detail(425,m?"Lokaler Verkauf   "+num(1LL*n*m->bid[g])+" CR":"Verkauf nur an Stationen möglich",gold);
                rect(778,463,330,9,rule);rect(778,463,330*load/cap,9,sky);
                detail(485,num(load)+" von "+num(cap)+" FE auf "+hullName[ship]);
                button(778,530,330,40,"Enter    Zum Markt",SDLK_RETURN,true,m);
                hint="Beim Schiffswechsel bleibt die Ladung an Bord des bisherigen Schiffs.";
            }else if(tab==3){
                detail(285,a.name,ink,23);
                int diff=m->stock[g]-m->need[g];
                detail(323,diff<0?"Knappheit   /   "+num(-diff)+" fehlen":"Vorrat über Bedarf   /   "+num(diff),diff<0?gold:mint,17);
                rect(778,354,330,7,rule);
                rect(778,354,std::min(330,330*m->stock[g]/std::max(1,m->need[g])),7,diff<0?gold:mint);
                detail(374,"Kaufpreis "+num(m->ask[g])+" CR   /   Änderung "+delta(m->delta[g])+" CR");
                detail(408,"BETRIEB   /   PRO TAKT",sky,14);
                detail(435,P::recipe(*m,g),ink,17);
                detail(470,"Verbrauch "+num(m->consume[g])+"    /    Ertrag "+num(m->produced[g]));
                button(778,530,330,40,"Enter    Zum Markt",SDLK_RETURN,true);
                hint=m->event.empty()?"Wirtschaftstakt alle 30 Flugsekunden. Gold markiert Bestände unter dem Bedarf.":m->event;
            }
        }
        rect(16,602,1112,33,bad?0x462728:0x102c38);
        line(32,607,1083,16,message.empty()?hint:message,bad?alert:mint);
        line(23,645,1094,15,pad17.dev?
            (pad17.nintendo()?"L / R   Register     Kreuz   Auswahl und Menge     B   Enter     Y   Verkauf / Ware     X   Ziel     A   Zurück":
            "LB / RB   Register     Kreuz   Auswahl und Menge     A   Enter     X   Verkauf / Ware     Y   Ziel     B   Zurück"):
            "Q / E   Register      Hoch / Runter oder Mausrad   Auswahl      Links / Rechts   Menge      Bild auf / ab   Blättern      Esc   Zurück",muted);
    }
};
