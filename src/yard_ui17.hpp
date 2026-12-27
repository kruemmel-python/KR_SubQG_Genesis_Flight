#pragma once
// Right-hand console. Parent renders the actual ship in the left half.
template<class Text,class Rect>
static void yardPanel17(const Yard17& y,const Ship& s,int w,int h,Text txt,Rect rect){
    using Y=Yard17;
    static const char* tabs[]={"Schiffe","Laser","Raketen","Schilde","Antrieb","Service","Montage"};
    static const char* types[]={"Laser","Werfer","Schild","Booster"};
    auto& hull=Y::hulls[y.preview];auto& boat=y.boats[y.preview];
    auto& sockets=Y::slots(y.preview);
    int gear=y.listing(),sel=y.row;
    auto str=[](int n){return std::to_string(n);};
    auto pct=[&](double v){return str(int(std::round(v*100)))+" %";};
    auto count=[&](int t){int n=0;for(auto& slot:sockets)n+=slot.type==t;return str(n);};
    float u=std::min(w/1280.f,h/720.f),left=(w*.5f-610*u)*.5f,right=w*.75f-304*u,top=(h-680*u)*.5f;
    auto box=[&](float x,float yy,float width,float height,float r,float g,float b,float a=1.f){
        rect(x,top+yy*u,width*u,height*u,r,g,b,a);
    };
    auto label=[&](float x,float yy,float size,const std::string& text,int style=0){
        static const float ink[][3]={{.86f,.93f,1},{.36f,.98f,.85f},{.58f,.73f,.84f},{1,.82f,.42f},{.06f,.13f,.19f}};
        auto col=ink[style];txt(x,top+yy*u,size*u,text,col[0],col[1],col[2]);
    };
    auto line=[&](float yy,float size,const std::string& text,int style=0){label(right+22*u,yy,size,text,style);};
    // Left half contains only the preview caption and socket tags.
    box(left,0,610,86,.018f,.045f,.084f,.94f);
    label(left+18*u,10,15,boat.owned?(y.preview==y.active?"AKTIV   /   HANGAR":"IM HANGAR"):"AUSSTELLUNG   /   BASISRUMPF",1);
    label(left+18*u,35,28,hull.name);
    label(left+435*u,44,16,"A / D   Drehen",2);
    box(left,562,610,118,.018f,.045f,.084f,.97f);
    label(left+18*u,571,16,"Ausrüstung   /   "+str(int(sockets.size()))+" Außenplätze",1);
    for(int j=0;j<int(sockets.size());j++){
        float x=left+(18+(j%4)*145)*u,yy=601+(j/4)*34;
        bool marked=y.tab>0&&y.slot==j;
        if(marked)box(x-5*u,yy-3,142,27,.12f,.29f,.36f);
        int part=boat.gear[j];
        static const char* tag[]={"Puls","Schwer","Photon","Sucher","Flux","Prisma","Drift","Nova"};
        label(x,yy,16,std::string(sockets[j].id)+"   "+(part<0?"Frei":tag[part]),part<0?2:marked?1:0);
    }
    box(right,0,608,680,.012f,.032f,.066f,.985f);
    box(right,0,608,3,.32f,.92f,.85f);
    line(18,26,"Schiffswerft");
    label(right+430*u,20,22,str(s.credits)+" CR",3);
    for(int j=0;j<7;j++){
        float x=right+(18+j*82)*u;
        if(y.tab==j)box(x,66,79,34,.36f,.98f,.85f);
        label(x+6*u,73,14,str(j+1)+" "+tabs[j],y.tab==j?4:2);
    }
    auto row=[&](int n,const std::string& title,const std::string& info){
        float yy=116+n*(y.tab==6?28:51);
        bool chosen=sel==n;
        if(chosen){
            box(right+16*u,yy,576,y.tab==6?27:46,.064f,.20f,.28f);
            box(right+16*u,yy,3,y.tab==6?27:46,.36f,.98f,.85f);
        }
        yy+=y.tab==6?3:11;
        label(right+30*u,yy,y.tab==6?16:18,title,chosen?1:0);
        label(right+365*u,yy,y.tab==6?16:17,info,chosen?0:2);
    };
    for(int j=0;j<y.rows();j++){
        if(y.tab==0)row(j,Y::hulls[j].name,j==y.active?"Aktiv":y.boats[j].owned?"Im Hangar":str(Y::hulls[j].price)+" CR");
        else if(y.tab==5)row(j,"Hülle und Schild auffüllen","50 CR");
        else if(y.tab==6){
            int t=boat.gear[j];
            row(j,std::string(sockets[j].id)+"    "+types[sockets[j].type],t<0?"Leer":Y::items[t].name);
        }else if(y.tab==2&&j>=2){
            row(j,j==2?"1 Photonenrakete":"1 Suchrakete",str(j==2?16:28)+" CR    "+str(boat.ammo[j-2])+" / "+str(hull.capacity));
        }else{
            int i=(y.tab-1)*2+j;
            std::string title=Y::items[i].name;
            for(int a=0;a<int(sockets.size());a++)if(boat.gear[a]==i)title+="   "+std::string(sockets[a].id);
            row(j,title,str(Y::items[i].price)+" CR    Lager "+str(y.stock[i]));
        }
    }
    box(right+20*u,352,568,1,.19f,.32f,.41f);
    std::string action;
    if(y.tab==0){
        line(369,17,"Basis   /   Hülle "+str(hull.hull)+"     Schild "+str(hull.shield)+"     Magazin "+str(hull.capacity)+" je Typ",1);
        line(402,17,"Beschleunigung "+pct(hull.accel)+"     Wendigkeit "+pct(hull.turn));
        line(434,17,"Laser "+count(0)+"     Werfer "+count(1)+"     Schild "+count(2)+"     Booster "+count(3));
        line(466,16,boat.owned?"Montierte Teile bleiben beim Wechsel erhalten.":"Enthalten   /   Puls, Photonenrohr und 4 Photonenraketen",2);
        action=boat.owned?"E   Schiff aktivieren":"Enter   Schiff kaufen";
    }else if(gear>=0){
        static const char* stats[]={"22 Schaden   /   0,20 s   /   300 u   /   4 Energie","52 Schaden   /   0,43 s   /   420 u   /   10 Energie",
            "Photon   /   68 Schaden   /   240 u   /   Lock 0,45 s","Sucher   /   88 Schaden   /   330 u   /   Lock 0,70 s",
            "+35 maximale Schildpunkte","+80 maximale Schildpunkte","+18 % Boost bei gedrückter Umschalttaste","+38 % Boost bei gedrückter Umschalttaste"};
        bool ok=y.fits(y.slot,gear);auto& slot=sockets[y.slot];
        int was=boat.gear[y.slot];
        line(369,18,stats[gear],1);
        std::string places;
        for(int i=0;i<int(sockets.size());++i)if(y.fits(i,gear)){
            if(!places.empty())places+="     /     ";
            places+=std::string(sockets[i].id)+"   "+(boat.gear[i]<0?"Frei":Y::items[boat.gear[i]].name);
        }
        line(402,17,ok?places:"Kein Platz für diesen Modultyp",ok?0:3);
        line(434,17,ok?std::string("Ziel   ")+slot.id+"    /    "+(was<0?"Frei":was==gear?"Bereits montiert":"Belegt   ·   Austausch bestätigen"):"Anderes Schiff auswählen",ok&&was<0?1:3);
        line(466,16,ok&&count(gear/2)=="2"?"Links / Rechts   Platz wählen     ·     Freie Plätze zuerst":"Ein Modul pro Platz",2);
        std::string fit=pad17.nintendo()?"Y":pad17.dev?"X":"E";
        action=std::string(pad17.nintendo()?"B":pad17.dev?"A":"Enter")+"   Kaufen";
        if(ok&&was!=gear)action+="       "+fit+(was<0?"   Einbauen":"   Ersetzen");
        if(ok&&was>=0)action+=pad17.nintendo()?"       X   Ausbauen":pad17.dev?"       Y   Ausbauen":"       X   Ausbauen";
        if(y.swapPending)action=fit+"   Austausch bestätigen     /     "+(pad17.nintendo()?"A":pad17.dev?"B":"Esc")+"   Abbrechen";
    }else if(y.tab==6){
        line(369,18,"Aktive Ausrüstung",1);
        line(402,17,"Schildbonus   +"+str(int(y.shieldBonus()))+"     Boostfaktor   "+pct(y.boost()));
        line(434,17,"Photon   "+str(boat.ammo[0])+" / "+str(hull.capacity)+"     Sucher   "+str(boat.ammo[1])+" / "+str(hull.capacity));
        line(466,16,"Einbau über Seiten 2 bis 5   /   Interne Upgrades an der Station",2);
        action="X   Modul ausbauen";
    }else if(y.tab==5){
        line(369,18,"Wartung   /   aktives Schiff",1);
        line(402,17,"Hülle   "+str(int(s.hull))+" / "+str(int(s.upgrades.max_hull()))+"     Schild   "+str(int(s.shield))+" / "+str(int(s.upgrades.max_shield())));
        action="Enter   Reparieren";
    }else{
        line(369,18,sel==2?"1 Ladung   /   Photonenrohr":"1 Ladung   /   Sucher-Rampe",1);
        line(402,17,"Magazin für dieses Schiff   /   "+str(boat.ammo[sel-2])+" von "+str(hull.capacity));
        line(434,16,"Munition bleibt beim Schiff. Werfer separat montieren.",2);
        action="Enter   Munition kaufen";
    }
    box(right+16*u,506,576,49,.05f,.135f,.19f);
    line(518,18,y.confirm?(pad17.nintendo()?"B   Kauf bestätigen     /     A   Abbrechen":pad17.dev?"A   Kauf bestätigen     /     B   Abbrechen":"Enter   Kauf bestätigen     /     Esc   Abbrechen"):action,y.confirm||y.swapPending?3:1);
    if(pad17.dev&&y.note=="Im Lager   /   E montiert das Modul")
        line(567,17,pad17.nintendo()?"Im Lager   /   Y zum Einbauen":"Im Lager   /   X zum Einbauen",3);
    else line(567,17,y.note,3);
    line(611,16,pad17.nintendo()?"Plus   Seite     Kreuz   Zeile / Slot     L/R   Drehen":pad17.dev?"Start   Seite     Kreuz   Zeile / Slot     LB/RB   Drehen":"Tab   Seite       Hoch / Runter   Auswahl       Links / Rechts   Slot",2);
    line(641,16,pad17.nintendo()?"B   OK     Y   Einbau / Wechsel     X   Ausbau     A   Zurück":pad17.dev?"A   OK     X   Einbau / Wechsel     Y   Ausbau     B   Zurück":"1 bis 7   Direktwahl       Esc   Werft verlassen",2);
}
