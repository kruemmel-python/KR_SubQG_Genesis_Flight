#include "../src/planetera.hpp"
#include <iostream>
#include <chrono>
#include <stdexcept>
using P=Planetera;
static std::string snapshot(const P& p){std::ostringstream s;p.write(s);return s.str();}
static void check(bool ok,const std::string& msg){
 if(!ok)throw std::runtime_error(msg);
 std::cout<<"PASS "<<msg<<std::endl;
}
static constexpr auto A="PL-01-1",B="PL-02-2";
int main(){
 P p;p.reset(42);
 auto reg=[&]{return p.registerPlanet(A,"TERRAN-I","GAL-01","ST-01","PLANET",0,0,0);};
 check(reg()&&!reg()&&p.markets.size()==1,"registration");
 p.registerPlanet(B,"KRYO-II","GAL-02","ST-02","EISWELT",2300,0,1500);
 long long pirate=0,delivery=0;
 for(auto& j:p.jobs)if(j.origin==A){
  std::cout<<"job "<<j.id<<" type="<<j.type<<" item="<<P::goods[j.good].name<<" qty="<<j.qty<<" reward="<<j.reward<<" risk="<<j.risk<<"\n";
  if(j.type==5)pirate=j.id;
  if(j.type==0)delivery=j.id;
 }
 check(pirate&&delivery,"escort and delivery offered");
 auto& m=p.markets.at(A);
 int cash=120;auto before=snapshot(p);
 check(!p.trade(A,false,0,cash,14,1,true)&&!p.trade(A,true,0,cash,14,-1,true)&&!p.trade(A,true,0,cash,14,0,true)&&
       !p.trade(A,true,0,cash,14,241,true)&&!p.trade(A,true,0,cash,14,1,false)&&!p.trade(A,true,0,cash,14,220,true)&&
       !p.trade(A,true,0,cash,14,80,true)&&
       snapshot(p)==before&&cash==120,"invalid trade atomicity");
 int poor=0; check(!p.trade(A,true,0,poor,14,1,true),"insufficient credits");
 int count=m.stock[14],price=m.ask[14];
 check(p.trade(A,true,1,cash,14,14,true)&&cash==120-14*price&&p.used(1)==14&&m.stock[14]==count-14&&
       !p.trade(A,true,1,cash,14,1,true)&&!p.used(0)&&p.cargo[1][14]==14,"full hold and per-hull inventory");
 P restored;std::stringstream wire; p.write(wire);wire<<"NEXT";std::string next;
 check(restored.read(wire)&&snapshot(restored)==snapshot(p)&&bool(wire>>next)&&next=="NEXT","purchase round-trip and framed stream");
 check(p.trade(A,true,1,cash,14,14,false)&&cash==120-14*(price-m.bid[14])&&m.stock[14]==count&&!p.used(1),"sale and spread");
 int rich=10000;
 check(p.trade(A,true,0,rich,14,36,true)&&m.ask[14]==price,"tick cache");
 int expected=P::quote(m,14,m.stock[14]);
 check(expected>price,"scarcity and surplus");
 P sim=p;sim.advance(30);
 check(sim.markets.at(A).ask[14]>price&&sim.tick==1,"reprice at 30 s");
 P::Market plant=p.initial("PL-01-2","ARID-II","GAL-01","ST-01","PLANET",0,0,0);
 plant.stock.fill(0);plant.stock[2]=3;plant.stock[7]=2;
 P::produce(plant);
 check(plant.produced[8]==4&&plant.stock[2]==0&&plant.stock[7]==0&&plant.stock[15]==0,"recipe and consumption floor");
 plant.stock[2]=3;P::produce(plant);
 check(plant.produced[8]==0&&plant.stock[2]==3,"missing power stops full recipe");
 auto d=*p.job(delivery);
 check(p.accept(A,true,0,delivery)&&!p.accept(A,true,0,delivery)&&!p.deliver(A,true,0,rich,delivery)&&!p.deliver(B,true,3,rich,delivery),"wrong target, missing goods, one acceptance");
 check(p.trade(A,true,2,rich,d.good,d.qty,true)&&p.trade(A,true,2,rich,d.good,d.qty,false)&&!p.deliver(B,true,2,rich,delivery)&&p.trade(A,true,2,rich,d.good,d.qty,true),"ordinary sale distinct from handover");
 P loaded;std::istringstream active(snapshot(p));check(loaded.read(active)&&loaded.job(delivery)->status==1,"active delivery after load");
 int cr=rich,n=loaded.markets.at(B).stock[d.good];
 check(loaded.deliver(B,true,2,rich,delivery)&&rich==cr+d.reward&&loaded.markets.at(B).stock[d.good]==n+d.qty&&
       !loaded.deliver(B,true,2,rich,delivery)&&rich==cr+d.reward&&!loaded.used(2),"single reward and material transfer");
 check(p.accept(A,true,2,pirate)&&p.escort(A,B),"escort active");
 P lost=p;lost.defeat(A,B);check(!lost.escort(A,B)&&lost.job(pirate)->status==3,"escort failure");
 auto j=*p.job(pirate);
 check(p.trade(A,true,2,rich,j.good,j.qty,true)&&!p.deliver(B,true,2,rich,pirate),"pirate gate");
 p.victory(A,B);check(p.deliver(B,true,2,rich,pirate),"escort cleared");
 auto bad=snapshot(p);bad[bad.size()/2]^=1;std::istringstream damaged(bad);
 before=snapshot(p);check(!p.read(damaged)&&snapshot(p)==before,"damaged save rejected atomically");
 P npc=restored;
 npc.advance(30);check(!npc.transit.empty(),"NPC departs");
 auto tr=npc.transit.front();
 auto total=[&]{int n=0;for(auto& [id,city]:npc.markets)n+=city.stock[tr.good];for(auto& f:npc.transit)if(f.good==tr.good)n+=f.qty;return n;};
 int sum=total();npc.tick=tr.due;npc.freight();check(sum==total(),"conserved in transit");
 P reference;reference.reset(42);
 reference.registerPlanet(A,"TERRAN-I","GAL-01","ST-01","PLANET",0,0,0);
 reference.registerPlanet(B,"KRYO-II","GAL-02","ST-02","EISWELT",2300,0,1500);
 auto& src=reference.markets.at(A);auto& dst=reference.markets.at(B);
 src.stock[14]=52;src.ask[14]=5;src.bid[14]=4;
 int wallet=120;
 check(reference.trade(A,true,1,wallet,14,14,true)&&wallet==50&&reference.used(1)==14&&src.stock[14]==38&&
       !reference.trade(A,true,1,wallet,14,1,true)&&reference.trade(A,true,1,wallet,14,14,false)&&wallet==106&&src.stock[14]==52,
       "Hanse control 14 units grain 5/4 cash=106");
 std::cout<<"grain ask stock 0/240 "<<P::quote(src,14,0)<<"/"<<P::quote(src,14,240)<<"\n";
 for(int i=0;i<P::N;i++){if(i!=14)src.stock[i]=src.need[i];dst.stock[i]=dst.need[i];}
 dst.stock[14]=10;dst.bid[14]=12;
 reference.freight();
 check(reference.transit.size()==1&&src.stock[14]==48&&dst.stock[14]==10&&reference.transit[0].qty==4,"Hanse control NPC 52->48 / 10 + 4 in transit");
 reference.tick=2;src.stock[14]=src.need[14];reference.freight();
 check(dst.stock[14]==14,"Hanse control NPC arrival 10->14");
 P profiles=p;
 profiles.registerPlanet("PL-01-2","ARID-II","GAL-01","ST-01","PLANET",0,0,0);
 profiles.registerPlanet("PL-02-1","PYRO-I","GAL-02","ST-02","GESTEIN",2300,0,1500);
 profiles.registerPlanet("PL-02-4","AETHER-IV","GAL-02","ST-02","PLANET",2300,0,1500);
 profiles.registerPlanet("PL-01-3","BOREAS-III","GAL-01","ST-01","GASRIESE",0,0,0);
 profiles.registerPlanet("PL-GAL-04-1","PROTO-I-4","GAL-04","STAR-GAL-04","PLANET",5000,0,900);
 std::set<int> types,sites;
 for(auto& entry:profiles.markets)sites.insert(entry.second.profile);
 for(auto& order:profiles.jobs)types.insert(order.type);
 check(types.size()==6&&sites.size()==7,"all profiles and order types generated");
 auto expiring=*std::find_if(profiles.jobs.begin(),profiles.jobs.end(),[](auto& q){return q.status==0;});
 profiles.advance(60);profiles.advance(30);
 check(!profiles.accept(expiring.origin,true,0,expiring.id),"offer expiration");
 for(int i=0;i<P::N;i++){
  int profile=0;while(profile<7&&!P::makes(profile,i))++profile;
  if(profile==7)throw std::runtime_error("good has no producer");
  auto& r=P::lines[i];P::Market line{};line.profile=profile;line.stock.fill(50);
  P::produce(line);
  if(line.produced[i]!=r.units)throw std::runtime_error("missing output");
  if(r.a>=0){
   line.stock.fill(0);if(r.b>=0)line.stock[r.b]=r.nb;
   if(P::ready(line,i))throw std::runtime_error("free production");
  }
 }
 check(true,"all 18 outputs and recipe gates");
 P same=restored;
 for(int i=0;i<120;i++)same.advance(.25);
 restored.advance(30);
 check(snapshot(same)==snapshot(restored),"deterministic split elapsed time");
 for(int n=0;n<130;n++)same.registerPlanet("PL-GAL-"+std::to_string(n),"PROTO","GAL-"+std::to_string(n),"ST","PLANET",n*500,0,0);
 auto start=std::chrono::steady_clock::now();
 same.advance(1e14);
 check(same.tick==3&&same.seconds>0,"two ticks per frame");
 for(int i=0;i<499;i++)same.advance(0);
 auto end=std::chrono::steady_clock::now();
 std::cout<<"markets="<<same.markets.size()<<" ticks=1000 ms="<<std::chrono::duration<double,std::milli>(end-start).count()<<" saveBytes="<<snapshot(same).size()<<"\n";
 std::istringstream longSave(snapshot(same));
 check(loaded.read(longSave)&&snapshot(same)==snapshot(loaded)&&same.markets.size()==132,"long simulation and exact reload");
}
