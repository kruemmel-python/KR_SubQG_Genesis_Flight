#pragma once
#include <array>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <cstdint>
#include <set>
struct Planetera {
 static constexpr int N=18;
 using Stock=std::array<int,N>;
 struct Good{const char *id,*name,*category;int base,space,model;};
 static inline constexpr Good goods[N]={
 {"ice","Eis","Rohstoff",5,2,0},
 {"water","Wasser","Rohstoff",8,1,3},
 {"ore","Eisenerz","Rohstoff",10,2,0},
 {"copper","Kupfererz","Rohstoff",14,2,0},
 {"crystal","Kristalle","Rohstoff",25,1,0},
 {"gas","Prozessgas","Rohstoff",12,2,3},
 {"bio","Biomasse","Rohstoff",9,1,0},
 {"cell","Energiezellen","Industrie",21,1,3},
 {"bar","Metallbarren","Industrie",28,2,1},
 {"circuit","Elektronik","Industrie",49,1,1},
 {"machine","Maschinenteile","Industrie",66,3,1},
 {"spare","Ersatzteile","Industrie",44,2,1},
 {"medical","Medizintechnik","Industrie",108,2,1},
 {"plate","Rumpfplatten","Industrie",56,3,1},
 {"grain","Getreide","Versorgung",7,1,2},
 {"food","Rationen","Versorgung",14,1,2},
 {"drink","Trinkwasser","Versorgung",13,1,2},
 {"med","Medikamente","Versorgung",38,1,2}
 }; // model 0 raw,1 tech,2 food,3 gas-energy
 static inline constexpr int capacity[4]={36,14,80,144};
 struct Market{
 std::string id,name,galaxy,star,kind;
 double x,y,z;
 int profile,station; // 0 hub 1 post 2 rig
 long long registered,last;
 Stock stock,need,ask,bid,delta,consume,produced; // need is target, delta = ask change since previous quote
 std::string event;
 };
 struct Job{
 long long id;
 std::string origin,target; // accept and buy at origin, deliver to target
 int type,good,qty,reward,risk,status; // type 0..5 pirate=5, status 0 offer 1 active 2 done 3 failed
 long long expires; // offer only
 bool protectedRoute; // pirate kill recorded
 double distance;
 };
 std::map<std::string,Market> markets;
 std::vector<Job> jobs;
 Stock cargo[4]{};
 long long tick=0;
 int seed=42;
 std::string note;

 struct Trader{std::string origin,target; int good,qty,price; long long due;};
 std::vector<Trader> transit;
 long long serial=0;
 double seconds=0;
 static constexpr int limit=240;
 static constexpr int modelVersion=1;
 static constexpr long long maxTick=1000000000000LL;
 static const char* profileName(int p){
  static const char* names[]={"Bergbau","Industrie","Agrarwelt","Eisförderung","Gasförderung","Forschung","Außenposten"};
  return names[p];
 }
 static const char* stationName(int p){
  static const char* names[]={"Orbitalhafen","Automatikterminal","Förderring"};
  return names[p];
 }
 static const char* jobName(int t){
  static const char* names[]={"Lieferung","Beschaffung","Versorgung","Produktion","Handelsroute","Geleitschutz"};
  return names[t];
 }
 struct Recipe{int profiles,units,a,na,b,nb;};
 // Bitmask of eligible profiles. Processing order follows the catalogue.
 static inline constexpr Recipe lines[N]={
  {8,6,-1,0,-1,0},{8,4,0,3,-1,0},{1,6,-1,0,-1,0},{1,5,-1,0,-1,0},{65,3,-1,0,-1,0},{16,7,-1,0,-1,0},{4,5,-1,0,-1,0},
  {16,5,5,3,-1,0},{2,4,2,3,7,1},{32,3,3,2,4,1},{2,3,8,2,9,1},
  {2,3,8,1,7,1},{32,2,9,1,10,1},{2,3,8,2,11,1},
  {4,6,-1,0,-1,0},{4,5,14,2,1,1},{8,4,1,2,-1,0},{32,4,6,2,12,1}
 };
 static bool makes(int p,int i){return (lines[i].profiles&(1<<p))!=0;}
 static bool input(int p,int i){
  for(int j=0;j<N;j++)if(makes(p,j)&&(lines[j].a==i||lines[j].b==i))return true;
  return false;
 }
 static bool ready(const Market& m,int i){
  auto& r=lines[i];
  return makes(m.profile,i)&&m.stock[i]<=limit-r.units&&(r.a<0||m.stock[r.a]>=r.na)&&(r.b<0||m.stock[r.b]>=r.nb);
 }
 static std::string recipe(const Market& m,int i){
  if(!makes(m.profile,i))return input(m.profile,i)?"Zulieferung":"Import";
  auto& r=lines[i];
  std::string text=r.a<0?"Förderung":std::to_string(r.na)+" "+goods[r.a].name;
  if(r.b>=0)text+=" + "+std::to_string(r.nb)+" "+goods[r.b].name;
  return text+" > "+std::to_string(r.units)+(ready(m,i)?"  bereit":m.stock[i]+r.units>limit?"  voll":"  fehlt");
 }
 static std::vector<std::string> production(const Market& m){
  std::vector<std::string> result;
  for(int i=0;i<N;i++)if(makes(m.profile,i))result.push_back(std::string(goods[i].name)+"  "+recipe(m,i));
  return result;
 }
 int used(int h)const{
  int n=0;for(int i=0;i<N;i++)n+=cargo[h][i]*goods[i].space;return n;
 }
 int value(int h)const{
  int n=0;for(int i=0;i<N;i++)n+=cargo[h][i]*goods[i].base;return n;
 }
 unsigned key(const std::string& str)const{
  unsigned k=2166136261u^unsigned(seed);
  for(unsigned char c:str)k=(k^c)*16777619u;
  return k;
 }
 static double distance(const Market& a,const Market& b){
  return std::hypot(a.x-b.x,a.y-b.y,a.z-b.z);
 }
 int risk(const std::string& a,const std::string& b)const{
  if(a==b||!markets.count(a)||!markets.count(b))return 0;
  auto& x=markets.at(a);auto& y=markets.at(b);
  return int(key(a+"|"+b)%28)+(x.galaxy==y.galaxy?5:21)+(y.profile==6?8:0);
 }
 static int quote(const Market& m,int i,int count){
  int adjustment=makes(m.profile,i)?-10:m.need[i]>15?10:0;
  return std::max(2,(goods[i].base*std::clamp(150-count*50/m.need[i]+adjustment,50,180)+50)/100);
 }
 static void reprice(Market& m){
  for(int i=0;i<N;i++){
   int price=quote(m,i,m.stock[i]);
   m.delta[i]=m.ask[i]?price-m.ask[i]:0;m.ask[i]=price;m.bid[i]=std::max(1,price*9/10);
  }
 }
 void reset(int worldSeed){*this=Planetera{};seed=worldSeed;}

 Market initial(std::string id,std::string name,std::string galaxy,std::string star,std::string kind,double x,double y,double z)const{
  Market m{};
  m.id=id;m.name=name;m.galaxy=galaxy;m.star=star;m.kind=kind;m.x=x;m.y=y;m.z=z;
  int p=id.starts_with("PL-GAL-")||kind=="MOND"?6:kind=="GASRIESE"?4:kind=="EISWELT"?3:
        id=="PL-01-1"?2:id=="PL-01-2"?1:id=="PL-02-4"?5:kind=="GESTEIN"?0:int(key(id)%7);
  m.profile=p;m.station=p==6?1:p==1||p==2||p==5?0:2;
  m.registered=m.last=tick;m.event="Markt eröffnet";
  for(int i=0;i<N;i++){
   bool output=makes(p,i);
   m.consume[i]=(i==15||i==16||i==7||i==17||i==11||i==10||i==13)?1:0;
   m.need[i]=output?20:input(p,i)?46:m.consume[i]?32:14;
   int extra=int(key(id+"#"+goods[i].id)%7);
   m.stock[i]=(output?52:m.need[i]/2)+extra;
  }
  reprice(m);
  return m;
 }
 bool registerPlanet(std::string id,std::string name,std::string galaxy,std::string star,std::string kind,double x,double y,double z){
  if(markets.count(id)||markets.size()>=256||id.empty()||galaxy.empty()||star.empty()||kind=="STERN"||kind=="PROTOSTERN"||
     !std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z))return false;
  markets.emplace(id,initial(id,name,galaxy,star,kind,x,y,z));
  // Publish the new connections immediately, retaining existing offer IDs.
  for(auto& [keyId,a]:markets)if(keyId!=id)offer(a,markets.at(id));
  for(auto& [keyId,b]:markets)if(keyId!=id)offer(markets.at(id),b);
  return true;
 }
 static void produce(Market& m){
  m.produced.fill(0);int halted=0;
  for(int i=0;i<N;i++)m.stock[i]=std::max(0,m.stock[i]-m.consume[i]);
  for(int i=0;i<N;i++)if(makes(m.profile,i)){
   if(!ready(m,i)){++halted;continue;}
   auto& r=lines[i];
   if(r.a>=0)m.stock[r.a]-=r.na;
   if(r.b>=0)m.stock[r.b]-=r.nb;
   m.stock[i]+=r.units;m.produced[i]=r.units;
  }
  m.event=halted?"Stillstand: "+std::to_string(halted)+" Linien":"Produktion aktiv";
 }
 int incoming(const std::string& id,int i)const{
  int n=0;for(auto& t:transit)if(t.target==id&&t.good==i)n+=t.qty;
  return n;
 }
 void freight(){
  for(auto it=transit.begin();it!=transit.end();){
   if(it->due>tick){++it;continue;}
   auto& b=markets.at(it->target);
   if(b.stock[it->good]+it->qty<=limit){
    b.stock[it->good]+=it->qty;
    b.event="NPC +"+std::to_string(it->qty)+" "+goods[it->good].name;
    it=transit.erase(it);
   }else{it->due=tick+1;++it;}
  }
  if(markets.size()<2)return;
  // A charter leaves only after picking up the physical surplus.
  for(auto& [id,a]:markets){
   if(transit.size()>=8)break;
   if((key(id)+tick)%3!=0&&markets.size()>8)continue;
   if(std::any_of(transit.begin(),transit.end(),[&](auto& t){return t.origin==id;}))continue;
   Trader best{};int profit=0;
   for(int i=0;i<N;i++)if(a.stock[i]>a.need[i]+4){
    for(auto& [dest,b]:markets){
     if(id==dest||b.stock[i]>=b.need[i])continue;
     int margin=b.bid[i]-a.ask[i];if(margin<=profit)continue;
     int q=std::min({a.stock[i]-a.need[i]-4,4,120/a.ask[i],b.need[i]-b.stock[i]-incoming(dest,i)});
     if(q<1)continue;
     profit=margin;
     best={id,dest,i,q,a.ask[i],tick+(a.galaxy==b.galaxy?1:2)};
    }
   }
   if(profit>0){
    a.stock[best.good]-=best.qty;
    a.event="NPC -"+std::to_string(best.qty)+" "+goods[best.good].name;
    transit.push_back(best);
   }
  }
 }
 static int bounty(int i,int q,int type,int danger,double d){
  return goods[i].base*q*2+30+danger+int(std::min(180.,d/100.))+(type==5?100:0);
 }
 static bool suitable(const Market& a,const Market& b,int t,int i){
  if(t==1)return i<14&&(b.consume[i]||input(b.profile,i));
  if(t==2)return i>=14||i==1;
  if(t==3)return input(b.profile,i);
  if(t==4)return a.ask[i]<b.bid[i];
  return true;
 }
 void offer(const Market& a,const Market& b){
  if(a.id==b.id||serial>9000000000000000LL)return;
  bool pending[6]{};
  for(auto& j:jobs)if(j.origin==a.id&&j.status<2)pending[j.type]=true;
  for(int t=0;t<6;t++){
   if(pending[t])continue;
   int pick=-1,qty=0,best=-1;
   for(int i=0;i<N;i++){
    int q=std::min({a.stock[i]-a.need[i],b.need[i]-b.stock[i],4,14/goods[i].space});
    if(q<1||!suitable(a,b,t,i))continue;
    int score=(b.need[i]-b.stock[i])*4+int(key(a.id+b.id+goods[i].id+std::to_string(t)+std::to_string(tick))%23);
    if(score>best){best=score;pick=i;qty=q;}
   }
   if(pick<0)continue;
   int danger=risk(a.id,b.id);
   double d=distance(a,b);
   jobs.push_back({++serial,a.id,b.id,t,pick,qty,bounty(pick,qty,t,danger,d),danger,0,tick+3,false,d});
  }
 }
 void step(){
  ++tick;
  for(auto& [id,m]:markets){produce(m);m.last=tick;reprice(m);}
  freight();
  for(auto& [id,m]:markets){
   auto old=m.delta;
   reprice(m);
   for(int i=0;i<N;i++)m.delta[i]+=old[i];
  }
  std::erase_if(jobs,[&](auto& j){return j.status==0&&j.expires<=tick;});
  // Stagger contract generation across larger worlds, up to 3 destinations per origin.
  if(markets.size()<2)return;
  std::vector<const Market*> list;for(auto& e:markets)list.push_back(&e.second);
  for(size_t a=0;a<list.size();a++){
   if(list.size()>12&&(a+tick)%3!=0)continue;
   size_t offset=(tick/3+key(list[a]->id))%(list.size()-1);
   for(size_t k=0;k<std::min<size_t>(3,list.size()-1);k++)
    offer(*list[a],*list[(a+1+(offset+k)%(list.size()-1))%list.size()]);
  }
 }
 void advance(double dt){
  if(!std::isfinite(dt)||dt<0)return;
  seconds=std::min(30000000.,seconds+dt);
  for(int i=0;i<2&&seconds>=30.-1e-8&&tick<maxTick;i++){
   step();seconds=std::max(0.,seconds-30.);
  }
 }
 bool fail(const char* msg){note=msg;return false;}
 bool trade(const std::string& site,bool inRange,int h,int& credits,int i,int q,bool buy){
  if(!inRange||!markets.count(site))return fail("Station außer Reichweite");
  if(h<0||h>=4||i<0||i>=N||q<1||q>limit||credits<0||credits>1000000000)return fail("Ungültige Menge oder Buchung");
  auto& m=markets.at(site);
  int price=buy?m.ask[i]:m.bid[i];
  if(price<1||price>216)return fail("Preis ungültig");
  int amount=q*price;
  if(buy){
   if(m.stock[i]<q)return fail("Zu wenig Bestand");
   if(amount>credits)return fail("Credits fehlen");
   if(used(h)+q*goods[i].space>capacity[h])return fail("Frachtraum zu klein");
  }else{
   if(cargo[h][i]<q)return fail("Ware fehlt im Schiff");
   if(m.stock[i]+q>limit)return fail("Marktlager voll");
   if(credits>1000000000-amount)return fail("Creditlimit erreicht");
  }
  int signedQty=buy?q:-q;
  m.stock[i]-=signedQty;cargo[h][i]+=signedQty;credits-=signedQty*price;
  note=m.event=std::to_string(q)+" "+goods[i].name+(buy?"  -":"  +")+std::to_string(amount)+" CR";
  return true;
 }
 Job* job(long long id){for(auto& j:jobs)if(j.id==id)return &j;return nullptr;}
 bool accept(const std::string& site,bool inRange,int h,long long id){
  Job* j=job(id);
  if(!inRange||!j||j->status!=0||tick>=j->expires||j->origin!=site)return fail("Angebot hier nicht verfügbar");
  if(std::count_if(jobs.begin(),jobs.end(),[](auto& x){return x.status==1;})>=12)return fail("Auftragslimit erreicht");
  if(h<0||h>=4||j->qty*goods[j->good].space>capacity[h])return fail("Schiff zu klein");
  j->status=1;note="Angenommen: "+markets.at(j->target).name;
  return true;
 }
 bool deliver(const std::string& site,bool inRange,int h,int& credits,long long id){
  Job* j=job(id);
  if(!inRange||!j||j->status!=1||j->target!=site||h<0||h>=4)return fail("Kein aktiver Auftrag für diese Station");
  if(j->type==5&&!j->protectedRoute)return fail("Erst die Route sichern");
  if(cargo[h][j->good]<j->qty)return fail("Liefermenge fehlt");
  auto& m=markets.at(site);
  if(m.stock[j->good]+j->qty>limit)return fail("Marktlager voll");
  if(credits<0||credits>1000000000-j->reward)return fail("Creditlimit erreicht");
  m.stock[j->good]+=j->qty;cargo[h][j->good]-=j->qty;credits+=j->reward;
  j->status=2;note=m.event="Geliefert +"+std::to_string(j->reward)+" CR";
  return true;
 }
 bool cancel(long long id){
  Job* j=job(id);if(!j||j->status!=1)return fail("Auftrag nicht aktiv");
  j->status=3;note="Abgebrochen";return true;
 }
 bool escort(const std::string& a,const std::string& b)const{
  for(auto& j:jobs)if(j.origin==a&&j.target==b&&j.status==1&&j.type==5&&!j.protectedRoute)return true;
  return false;
 }
 void victory(const std::string& a,const std::string& b){
  for(auto& j:jobs)if(j.origin==a&&j.target==b&&j.status==1&&j.type==5)j.protectedRoute=true;
 }
 void defeat(const std::string& a,const std::string& b){
  for(auto& j:jobs)if(j.origin==a&&j.target==b&&j.status==1&&j.type==5&&!j.protectedRoute)j.status=3;
 }
 static uint64_t digest(const std::string& payload){
  uint64_t d=14695981039346656037ull;
  for(unsigned char c:payload)d=(d^c)*1099511628211ull;
  return d;
 }
 void write(std::ostream& out)const{
  std::ostringstream s;s<<std::setprecision(17)<<seed<<' '<<tick<<' '<<seconds<<' '<<serial<<' '<<markets.size()<<' '<<transit.size()<<' '<<jobs.size()<<'\n';
  auto stock=[&](auto& line){for(int n:line)s<<n<<" ";s<<'\n';};
  for(auto& c:cargo)stock(c);
  for(auto& [id,m]:markets){
   s<<std::quoted(id)<<' '<<std::quoted(m.name)<<' '<<std::quoted(m.galaxy)<<' '<<std::quoted(m.star)<<' '
    <<std::quoted(m.kind)<<' '<<m.x<<' '<<m.y<<' '<<m.z<<' '<<m.registered<<' '<<m.profile<<' '<<m.last<<' '<<std::quoted(m.event)<<'\n';
   stock(m.stock);stock(m.ask);stock(m.delta);stock(m.produced);
  }
  for(auto& t:transit)s<<t.origin<<' '<<t.target<<' '<<t.good<<' '<<t.qty<<' '<<t.price<<' '<<t.due<<'\n';
  for(auto& j:jobs)s<<j.id<<' '<<j.origin<<' '<<j.target<<' '<<j.type<<' '<<j.good<<' '<<j.qty<<' '<<j.reward<<' '<<j.status<<' '<<j.expires<<' '<<j.protectedRoute<<'\n';
  auto body=s.str();
  out<<"PLANETERA "<<modelVersion<<" "<<body.size()<<" "<<digest(body)<<"\n"<<body<<"ENDMARKET\n";
 }
 bool read(std::istream& in){
  Planetera tmp;
  if(!tmp.readPayload(in))return false;
  *this=std::move(tmp);return true;
 }
 private:
 bool readPayload(std::istream& in){
  std::string tag;int version;size_t bytes;uint64_t check;
  if(!(in>>tag>>version>>bytes>>check)||tag!="PLANETERA"||version!=modelVersion||bytes>32*1024*1024||in.get()!='\n')return false;
  std::string data(bytes,' ');
  if(!in.read(data.data(),bytes)||digest(data)!=check||!(in>>tag)||tag!="ENDMARKET")return false;
  std::istringstream s(data);
  size_t nm,nt,nj;
  if(!(s>>seed>>tick>>seconds>>serial>>nm>>nt>>nj)||nm>256||nt>8||nj>200000||tick<0||tick>maxTick||
     seconds<0||seconds>30000000||!std::isfinite(seconds)||serial<0||serial>9000000000000010LL)return false;
  auto stock=[&](Stock& c,int lo,int hi){for(int& n:c)if(!(s>>n)||n<lo||n>hi)return false;return true;};
  for(int h=0;h<4;h++)if(!stock(cargo[h],0,capacity[h])||used(h)>capacity[h])return false;
  for(size_t n=0;n<nm;n++){
   std::string id,name,g,star,k,event;double x,y,z;long long reg,last;int p;
   if(!(s>>std::quoted(id)>>std::quoted(name)>>std::quoted(g)>>std::quoted(star)>>std::quoted(k)>>x>>y>>z>>reg>>p>>last>>std::quoted(event))||
      reg<0||reg>tick||last!=tick||markets.count(id)||id.empty()||id.size()>80||name.size()>80||g.size()>80||star.size()>80||
      k.size()>80||event.size()>256||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z))return false;
   auto m=initial(id,name,g,star,k,x,y,z);
   if(m.profile!=p||!stock(m.stock,0,limit)||!stock(m.ask,2,216)||!stock(m.delta,-216,216)||!stock(m.produced,0,7))return false;
   for(int i=0;i<N;i++){
    if(m.produced[i]&&(!makes(p,i)||m.produced[i]!=lines[i].units))return false;
    if(m.ask[i]<quote(m,i,limit)||m.ask[i]>quote(m,i,0))return false;
    m.bid[i]=std::max(1,m.ask[i]*9/10);
   }
   m.registered=reg;m.event=event;markets.emplace(id,std::move(m));
  }
  std::set<std::string> routes;
  for(size_t n=0;n<nt;n++){
   Trader t{};
   if(!(s>>t.origin>>t.target>>t.good>>t.qty>>t.price>>t.due)||!markets.count(t.origin)||!markets.count(t.target)||t.origin==t.target||
      t.good<0||t.good>=N||t.qty<1||t.qty>4||t.price<2||t.price>120||t.price*t.qty>120||t.due<=tick||t.due>tick+2||!routes.insert(t.origin).second)return false;
   transit.push_back(t);
  }
  long long prior=0;int active=0;
  std::set<std::pair<std::string,int>> offered;
  for(size_t n=0;n<nj;n++){
   Job j{};
   if(!(s>>j.id>>j.origin>>j.target>>j.type>>j.good>>j.qty>>j.reward>>j.status>>j.expires>>j.protectedRoute)||
      j.id<=prior||j.id>serial||!markets.count(j.origin)||!markets.count(j.target)||j.origin==j.target||
      j.type<0||j.type>5||j.good<0||j.good>=N||j.qty<1||j.qty>4||j.status<0||j.status>3||
      (j.protectedRoute&&(j.type!=5||j.status==0))||j.expires>tick+3||j.expires<3||
      (!j.status&&j.expires<=tick)||(j.status<2&&!offered.emplace(j.origin,j.type).second)||(j.status==1&&++active>12))return false;
   prior=j.id;j.risk=risk(j.origin,j.target);j.distance=distance(markets.at(j.origin),markets.at(j.target));
   if(j.reward!=bounty(j.good,j.qty,j.type,j.risk,j.distance))return false;
   jobs.push_back(j);
  }
  s>>std::ws;return s.eof();
 }
};
