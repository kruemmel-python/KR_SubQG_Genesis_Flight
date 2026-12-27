const float left=(winW-780*uS)/2,top=(winH-388*uS)/2;
auto box19=[&](float x,float y,float w,float h,float r,float g,float b){
    draw_hud_rect(left+x*uS,top+y*uS,w*uS,h*uS,r,g,b,.98f);
};
auto label19=[&](float x,float y,float size,std::string text,int style=0){
    drawTxt(left+x*uS,top+y*uS,size,text,style==1?1.f:style==2?.35f:style==3?.54f:.89f,
        style==1?.8f:style==3?.64f:.94f,style==1?.32f:style==3?.72f:1.f);
};
auto& c19=world.career;
const int rank=world.rank19(),lv=c19.laser[world.yard.active];
auto number=[](int n){return std::to_string(n);};
box19(0,0,780,388,.016f,.042f,.075f);
box19(0,0,780,2,.19f,.86f,1);
label19(20,12,22,"SÖLDNER   /   "+std::string(world.ranks19[rank]),2);
label19(386,16,16,number(c19.rep)+(rank==4?" Ruf   /   Maximum":" / "+number(world.threshold19[rank+1])+" Ruf"));
label19(628,16,16,number(world.ship.credits)+" CR",1);
box19(20,50,740,4,.09f,.21f,.31f);
box19(20,50,740*std::min(1.f,rank==4?1.f:float(c19.rep-world.threshold19[rank])/(world.threshold19[rank+1]-world.threshold19[rank])),4,.23f,.86f,.77f);
label19(20,65,14,rank==4?"PLATIN   /   "+number(c19.wins)+" Aufträge":std::string(world.ranks19[rank])+"   /   "+number(c19.wins)+" von "+number(world.minimum19[rank])+" nötigen Kopfgeldern",1);
for(int j=0;j<5;j++){
    int y=90+43*j;bool sel=tier19==j;
    box19(20,y,438,40,.035f,sel?.21f:.09f,sel?.29f:.145f);
    if(sel)box19(20,y,4,40,1,.78f,.21f);
    label19(32,y+9,16,world.calls19[j],j>rank?3:sel?1:0);
    label19(166,y+10,14,world.ranks19[j],j>rank?3:2);
    label19(274,y+10,14,number(world.pay19[j])+" CR   +"+number(world.bountyXP19(j))+" Ruf",j>rank?3:0);
}
label19(482,65,14,"ABZEICHEN",1);
auto medal=[&](int i,bool earned,std::string title){
    int y=94+23*i;
    box19(484,y+4,10,10,earned?1:.13f,earned?.76f:.22f,earned?.21f:.31f);
    if(earned)box19(487,y+2,4,14,1,.92f,.51f);
    label19(506,y,14,title,earned?1:3);
};
medal(0,world.enemiesKilled>0,"Feuertaufe   /   1 Abschuss");
medal(1,c19.contracts>=1,"Söldner   /   1 Kopfgeld");
medal(2,c19.contracts>=5,"Veteran   /   5 Kopfgelder");
medal(3,c19.guards>0,"Grenzwache   /   1 Systempirat");
medal(4,c19.deliveries>0,"Kurier   /   1 Lieferung");
medal(5,rank==4,"Platin   /   8500 Ruf");
label19(482,244,16,"Bordwaffen   "+number(lv)+"/4   +"+number(lv*15)+" %",2);
label19(482,270,14,lv==4?"Voll ausgebaut":lv==rank?std::string("Weiter ab ")+world.ranks19[lv+1]:"S   Aufrüsten für "+number(world.gearCost19())+" CR",1);
static constexpr const char* guns19[]={"Bauchkanone","Dreifachsalve","Vier Schnellfeuerkanonen","Zwei schwere Zwillinge","Zentralkanone und Flankenfeuer"};
label19(20,315,16,!note19.empty()?note19:tier19>rank?"Erst Rang "+std::string(world.ranks19[tier19])+" erreichen":std::string(world.escorts19(tier19)==2?"Staffel · 3 Ziele":world.escorts19(tier19)?"Geleit · 2 Ziele":"Duell · 1 Ziel")+"   /   "+guns19[tier19]+"   /   Flucht ab 200 u",1);
label19(20,354,15,pad17.dev?(pad17.nintendo()?"Steuerkreuz wählen    B starten    Y aufrüsten    A zurück":"Steuerkreuz wählen    A starten    X aufrüsten    B zurück"):"Pfeile wählen      Enter starten      S aufrüsten      Esc zurück",2);
