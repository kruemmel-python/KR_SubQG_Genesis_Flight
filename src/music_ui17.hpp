// Standalone music panel. Mouse and flight controls are suspended while open.
struct MusicPanel17 {
    bool open=false;
    int row=0;
    void key(SDL_Keycode k){
        auto& m=fx.music;
        if(!open){open=true;row=m.manual+1;fx.play(fx.Panel,.3f);return;}
        if(k==SDLK_ESCAPE||k==SDLK_PERIOD){open=false;fx.play(fx.Panel,.25f,1.3f);return;}
        if(k==SDLK_UP||k==SDLK_DOWN){
            row=(row+(k==SDLK_DOWN?1:6))%7;
            fx.play(fx.Click,.34f);return;
        }
        if(!fx.active)return;
        if(k==SDLK_LEFT||k==SDLK_RIGHT){
            {FlightAudio::Guard g(fx.stream);m.level=std::clamp(m.level+(k==SDLK_RIGHT?5:-5),0,100);}
            m.save();fx.play(fx.Click,.32f);return;
        }
        if(k>=SDLK_1&&k<=SDLK_6)row=int(k-SDLK_1)+1;
        else if(k==SDLK_A)row=0;
        else if(k!=SDLK_RETURN&&k!=SDLK_KP_ENTER)return;
        if(row&&m.tracks[row-1].samples.empty()){fx.play(fx.Deny);return;}
        {
            FlightAudio::Guard g(fx.stream);
            int i=row-1;
            if(i>=0&&i!=m.current&&m.tracks[i].fade==0)m.tracks[i].pos=0;
            m.manual=i;m.select(m.context);
        }
        m.save();fx.play(fx.Accept,.25f);
    }
    template<class Rect,class Text>
    void draw(int w,int h,float scale,Rect box,Text text){
        auto& m=fx.music;
        int now;size_t elapsed=0,duration=0;
        {
            FlightAudio::Guard g(fx.stream);
            now=m.current;
            if(now>=0){elapsed=m.tracks[now].pos;duration=m.tracks[now].samples.size();}
        }
        auto stamp=[](size_t pos){
            int s=int(pos/(Music17::rate*2));
            return std::to_string(s/60)+(s%60<10?":0":":")+std::to_string(s%60);
        };
        float u=std::min({scale,w/630.f,h/503.f}),x=(w-602*u)/2,y=(h-475*u)/2;
        auto rect=[&](float a,float b,float c,float d,float r,float g,float blue){
            box(x+a*u,y+b*u,c*u,d*u,r,g,blue,1.f);
        };
        auto line=[&](float a,float b,float size,std::string str,int tint=0){
            text(x+a*u,y+b*u,size*u/scale,str,tint==1?.36f:tint==2?1.f:tint==3?.56f:.91f,
                tint==1?.98f:tint==2?.82f:tint==3?.72f:.95f,tint==1?.84f:tint==2?.4f:tint==3?.85f:1.f);
        };
        box(0,0,w,h,.001f,.005f,.016f,.72f);
        rect(0,0,602,475,.014f,.035f,.063f);
        rect(0,0,602,2,.26f,.89f,.83f);
        line(24,16,23,"Bordradio");
        line(395,21,15,fx.mute?"Gesamtton aus":"Musik   "+std::to_string(m.level)+" %",2);
        line(24,55,17,!fx.active?"Kein Audiogerät":now<0?"Titel fehlt":Music17::label[now],1);
        line(420,56,14,stamp(elapsed)+"   /   "+stamp(duration),3);
        rect(24,86,554,3,.1f,.2f,.26f);
        if(duration)rect(24,86,554.f*elapsed/duration,3,.32f,.92f,.84f);
        for(int i=0;i<7;i++){
            int top=106+i*39;
            if(row==i){rect(16,top,570,37,.055f,.19f,.26f);rect(16,top,3,37,.4f,1,.84f);}
            line(30,top+8,15,i?std::to_string(i):"A",1);
            line(67,top+7,16,i?Music17::label[i-1]:"Automatisch",i==row?1:0);
            line(329,top+8,14,!i?"Menü / Flug / Kampf":i<3?"Menü":i<5?"Flug":"Kampf",3);
            if(i&&m.tracks[i-1].samples.empty())line(492,top+8,14,"Fehlt",2);
            else if(i==m.manual+1)line(492,top+8,14,"Aktiv",2);
        }
        line(25,390,14,"Hoch / Runter   Auswahl      Links / Rechts   Musiklautstärke",3);
        line(25,417,14,pad17.nintendo()?"B   Abspielen     A   Zurück     1-6   Direktwahl     Esc   Zurück":pad17.dev?"A   Abspielen     B   Zurück     1-6   Direktwahl     Esc   Zurück":"Enter   Abspielen     1-6   Direktwahl     Esc   Zurück",1);
        line(25,443,13,"Manuelle Wahl wiederholt den Titel bis zur Rückkehr auf Automatisch.",3);
    }
};
