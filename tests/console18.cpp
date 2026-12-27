#include <iostream>
#include <cassert>
#include <SDL3/SDL.h>
#include "planetera.hpp"
struct Sound{int Click=0,Deny=0,Accept=0,Panel=0;void play(int,float,float=0){}} fx;
struct Vec3{double x,y,z;};
#include "gamepad17.hpp"
#include "trade_ui.hpp"
struct Font{float measure_width(const std::string& str,float h)const{return str.size()*h*.53f;}};
int main(){
 using G=Gamepad17;
 assert(G::key(G::Flight,SDL_GAMEPAD_BUTTON_RIGHT_STICK,true)==SDLK_6);
 assert(G::key(G::Flight,SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,true)==SDLK_7);
 assert(G::key(G::Trade,SDL_GAMEPAD_BUTTON_WEST,false)==SDLK_S);
 assert(G::key(G::Trade,SDL_GAMEPAD_BUTTON_NORTH,false)==SDLK_T);
 assert(G::key(G::Trade,SDL_GAMEPAD_BUTTON_SOUTH,false)==SDLK_RETURN);
 assert(G::key(G::Trade,SDL_GAMEPAD_BUTTON_EAST,false)==SDLK_ESCAPE);
 Planetera p;
 p.reset(42);
 p.registerPlanet("PL-01-1","TERRAN-I","GAL-01","ST-01","PLANET",0,0,0);
 p.registerPlanet("PL-01-2","ARID-II","GAL-01","ST-01","PLANET",50,0,0);
 p.advance(30.);
 int credits=500;
 TradePanel18 t;
 auto render=[&](int w=1280,int h=720){
    auto v=t.preview(w,h,1.56f,p,0);
    t.draw(w,h,1.56f,[&](float x,float y,float a,float b,float,float,float,float){
       assert(a>=0&&b>=0&&x>=0&&y>=0&&x+a<=w&&y+b<=h);
       if(v.model>=0) assert(x+a<=v.x||x>=v.x+v.w||y+b<=v.y||y>=v.y+v.h);
    },[&](float x,float y,float s,std::string name,float,float,float){
       assert(s>0&&x>=0&&y>=0&&x+Font().measure_width(name,s*1.56f)<=w&&y+s<=h);
    },p,0,credits,Font());
 };
 auto press=[&](SDL_Keycode k,bool repeat=false){
   SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=k;e.key.repeat=repeat;t.event(e,1,1,p,0,credits);
 };
 auto click=[&](SDL_Keycode k){
    for(auto z:t.hits)if(z.key==k){
        SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        e.button.x=(z.x+z.w/2)/1.5;e.button.y=(z.y+z.h/2)/1.5;
        t.event(e,1.5,1.5,p,0,credits);e.type=SDL_EVENT_MOUSE_BUTTON_UP;t.event(e,1.5,1.5,p,0,credits);return;
    }
    assert(false);
 };
 t.show("",true);render();press(SDLK_1);render();press(SDLK_RETURN);assert(credits==500);
 t.show("PL-01-1",false);render();
 click(SDLK_RIGHT);click(SDLK_RETURN);assert(t.qty==2&&p.cargo[0][0]==2&&credits<500);
 press(SDLK_RETURN,true);assert(p.cargo[0][0]==2);
 click(SDLK_S);assert(p.cargo[0][0]==0);
 press(SDLK_2);render();
 auto j=TradePanel18::List(t,p,0).job;assert(j);
 auto id=j->id;
 click(SDLK_RETURN);assert(j->status==1);render();
 click(SDLK_S);assert(t.row==j->good&&t.qty==j->qty);
 press(SDLK_RETURN);assert(p.cargo[0][j->good]==j->qty);
 press(SDLK_3);render();press(SDLK_2);press(SDLK_X);press(SDLK_ESCAPE);
 assert(j->status==1&&t.open);press(SDLK_C);assert(t.target==j->origin&&!t.open);
 t.show("",true);press(SDLK_2);press(SDLK_RETURN);assert(j->status==1);
 press(G::key(G::Trade,SDL_GAMEPAD_BUTTON_NORTH,false));
 assert(!t.open&&t.target==j->target);
 t.show(j->target,false);press(SDLK_2);render();
 press(SDLK_RETURN);assert(p.job(id)->status==2);
 int after=credits;press(SDLK_RETURN);assert(after==credits);
 for(int i=0;i<4;i++){t.switchTab(i);for(int k=0;k<18;k++){
    render(1920,1080);render(1024,576);render(1280,720);render(1366,768);press(SDLK_DOWN);
 }}
 std::cout<<"CONSOLE PASS pad-mapping tabs mouse keyboard DPI job delivery preview bounds\n";
}
