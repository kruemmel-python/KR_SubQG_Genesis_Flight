#pragma once
#include "version.hpp"
struct FlightAlert {
    bool collision=false,star=false,gravity=false,hull=false,shield=false;
    const char* first() const {
        if(collision)return "KOLLISIONSGEFAHR";
        if(hull)return "HÜLLE KRITISCH";
        if(star)return "STERNNÄHE";
        if(gravity)return "STARKE GRAVITATION";
        if(shield)return "SCHILD KRITISCH";
        return "";
    }
    int count()const{return collision+star+gravity+hull+shield;}
    static FlightAlert read(Universe& world){
        FlightAlert a;
        auto& s=world.ship;
        a.hull=s.hull<=.2*s.upgrades.max_hull();
        a.shield=s.shield<=.15*s.upgrades.max_shield();
        a.gravity=world.gravityEnabled&&rust_classify_hazard(vec3_len(s.lastGravAcc))>=2;
        for(auto& b:world.bodies){
            auto d=s.pos-b.worldPos;
            double distance=vec3_len(d);
            if(b.isStar&&b.starLuminosity*950/std::max(1.,distance*distance)>.65)a.star=true;
            auto approach=d+s.vel*std::clamp(-vec3_dot(d,s.vel)/std::max(.0001,vec3_len2(s.vel)),0.,1.4);
            if(distance-b.radius<6.||vec3_len(approach)<b.radius+(b.isStar?9.:1.8))a.collision=true;
        }
        for(const auto& rock:world.sysAsteroids){
            auto d=s.pos-rock.pos;
            auto approach=d+s.vel*std::clamp(-vec3_dot(d,s.vel)/std::max(.0001,vec3_len2(s.vel)),0.,1.);
            if(vec3_len(approach)<s.radius+rock.radius*.92)a.collision=true;
        }
        return a;
    }
};
// Opt-in diagnostic split. Synchronous timestamp reads intentionally serialize the GPU.
struct FrameProbe {
    using Generate=void(APIENTRY*)(GLsizei,GLuint*);
    using Counter=void(APIENTRY*)(GLuint,GLenum);
    using Read=void(APIENTRY*)(GLuint,GLenum,Uint64*);
    Counter counter=nullptr;
    Read read=nullptr;
    GLuint q[7]{};
    Uint64 t[7]{};
    double cpu[6]{},gpu[6]{};
    int frames=0;
    bool enabled=false;
    void start(){
        auto generate=(Generate)gl_sym("glGenQueries");
        counter=(Counter)gl_sym("glQueryCounter");read=(Read)gl_sym("glGetQueryObjectui64v");
        if(generate&&counter&&read){generate(7,q);enabled=true;}
    }
    void mark(int i){
        if(!enabled)return;
        t[i]=SDL_GetTicksNS();
        counter(q[i],0x8E28);
        if(i!=6)return;
        Uint64 prev=0;
        for(int j=0;j<=6;j++){
            Uint64 stamp=0;read(q[j],0x8866,&stamp);
            if(j&&frames>=30){
                cpu[j-1]+=(t[j]-t[j-1])/1.e6;
                gpu[j-1]+=(stamp-prev)/1.e6;
            }
            prev=stamp;
        }
        if(++frames==180){
            const char* stages[]={"simulation","sky","scene","mesh_or_path","post_fx","ui"};
            for(int j=0;j<6;j++)std::cout<<"PROFILE "<<stages[j]<<" cpu_wall_ms="<<cpu[j]/150<<" gpu_interval_ms="<<gpu[j]/150<<"\n";
        }
    }
};
static FrameProbe probe;
