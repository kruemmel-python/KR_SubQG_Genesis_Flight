#pragma once
#include "path.glsl.hpp"
#include "render_bridge.hpp"

// Called with a frozen scene and view. Keep simulation and camera untouched.
struct Photo {
    GLuint path=0,resolve=0,transfer=0,buffer=0,sum=0;
    using Gen=void(APIENTRY*)(GLsizei,GLuint*);
    using Bind=void(APIENTRY*)(GLenum,GLuint);
    using Attach=void(APIENTRY*)(GLenum,GLenum,GLenum,GLuint,GLint);
    using Status=GLenum(APIENTRY*)(GLenum);
    Gen gen=(Gen)gl_sym("glGenFramebuffers");
    Bind bind=(Bind)gl_sym("glBindFramebuffer");
    Attach attach=(Attach)gl_sym("glFramebufferTexture2D");
    Status status=(Status)gl_sym("glCheckFramebufferStatus");
    bool init(){
        if(!gen||!bind||!attach||!status)return false;
        if(!path)path=link_program(photoVS,pathFS.c_str(),"Path");
        if(!resolve)resolve=link_program(photoVS,resolveFS.c_str(),"Resolve");
        if(!transfer)transfer=link_program(photoVS,R"(#version 330 compatibility
uniform sampler2D uInput;
void main(){gl_FragColor=texelFetch(uInput,ivec2(gl_FragCoord.xy),0);}
)","DXR transfer");
        if(!buffer)gen(1,&buffer);
        if(!sum)glGenTextures(1,&sum);
        return path&&resolve&&transfer&&buffer&&sum;
    }
    static void screen(GLuint program,int w,int h,int index){
        p_glUseProgram(program);
        p_glUniform3f(p_glGetUniformLocation(program,"uFrame"),float(w),float(h),float(index));
        glBegin(GL_QUADS);
        glVertex2f(-1,-1);glVertex2f(1,-1);glVertex2f(1,1);glVertex2f(-1,1);
        glEnd();
    }
    RenderBridge bridge;
    GLuint history[2]{},sky=0;
    // Keep the full resolution galaxy pass separate from HUD and opaque bodies.
    void captureSky(int w,int h){
        if(w<=0||h<=0)return;
        using Copy=void(APIENTRY*)(GLenum,GLint,GLenum,GLint,GLint,GLsizei,GLsizei,GLint);
        static auto copy=(Copy)gl_sym("glCopyTexImage2D");
        if(!sky)glGenTextures(1,&sky);
        glBindTexture(GL_TEXTURE_2D,sky);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,0x812F);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,0x812F);
        copy(GL_TEXTURE_2D,0,GL_RGBA,0,0,w,h,0);
        glBindTexture(GL_TEXTURE_2D,0);
    }
    int liveW=0,liveH=0,index=0,age=0;
    // Each TLAS build can reorder the leaves. Match stable gameplay IDs
    // and map the current view through model space into the previous view.
    GLuint motion=0;
    std::vector<RayTree::Instance> prior;
    void updateMotion(){
        using P=RayTree::Pixel;
        auto& current=RayTree::instances;
        std::vector<P> rows(4*std::max(size_t(1),current.size()));
        for(size_t i=0;i<current.size();++i){
            auto& c=current[i];
            for(size_t j=0;j<prior.size();++j){
                auto& p=prior[j];
                if(!c.lo[3]||c.lo[3]!=p.lo[3]||c.hi[3]!=p.hi[3])continue;
                float scale=1.f/(p.x[0]*p.x[0]+p.x[1]*p.x[1]+p.x[2]*p.x[2]);
                for(int r=0;r<3;r++){
                    auto& row=rows[4*i+r];
                    for(int k=0;k<3;k++)
                        row[k]=scale*(p.x[r]*c.x[k]+p.y[r]*c.y[k]+p.z[r]*c.z[k]);
                    row[3]=(r==0?p.x[3]:r==1?p.y[3]:p.z[3])
                            -row[0]*c.x[3]-row[1]*c.y[3]-row[2]*c.z[3];
                }
                rows[4*i+3][0]=float(j+1);
                break;
            }
        }
        prior=current;
        RayTree::active(0x84C7);
        RenderBridge::send(motion,4,int(rows.size()/4),rows.data());
        RayTree::active(0x84C0);
        RayTree::setInt(p_glGetUniformLocation(resolve,"uMotion"),7);
    }
    Vec3 lastEye{},lastForward{},lastRight{};
    void camera(Vec3 eye,Vec3 forward,Vec3 right){
        if(vec3_len(eye-lastEye)>40 || vec3_len(forward-lastForward)>.4 || vec3_len(right-lastRight)>.4)age=0;
        p_glUseProgram(resolve);
        Vec3 up=vec3_cross(lastRight,lastForward);
        auto previous=[&](const char* name,Vec3 v){
            p_glUniform3f(p_glGetUniformLocation(resolve,name),vec3_dot(v,lastRight),vec3_dot(v,up),vec3_dot(v,lastForward));
        };
        previous("uDx",right);previous("uDy",vec3_cross(right,forward));
        previous("uDz",forward);previous("uOffset",eye-lastEye);
        RayTree::active(0x84C6);glBindTexture(GL_TEXTURE_2D,sky);RayTree::active(0x84C0);
        RayTree::setInt(p_glGetUniformLocation(resolve,"uSky"),6);
        p_glUseProgram(path);
        lastEye=eye;lastForward=forward;lastRight=right;
    }
    bool flight(int w,int h){
        constexpr GLenum fbo=0x8D40;
        if(w<=0||h<=0)return true;
        bind(fbo,buffer);
        if(w!=liveW||h!=liveH){
            glBindTexture(GL_TEXTURE_2D,sum);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
            glTexImage2D(GL_TEXTURE_2D,0,0x8814,w,h,0,GL_RGBA,GL_FLOAT,nullptr);
            attach(fbo,0x8CE0,GL_TEXTURE_2D,sum,0);
            if(status(fbo)!=0x8CD5){bind(fbo,0);glBindTexture(GL_TEXTURE_2D,0);return false;}
            for(auto& tex:history)RenderBridge::send(tex,w,h,nullptr);
            age=0;liveW=w;liveH=h;
        }
        glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);
        glBindTexture(GL_TEXTURE_2D,0);
        int sample=-1-(index%65535);
        if(bridge.trace(w,h,sample)){
            RenderBridge::send(sum,w,h,bridge.pixels.data());
        }else{
            if(bridge.required){bind(fbo,0);return false;}
            screen(path,w,h,sample);
        }
        // Keep the filtered framebuffer as history for the next sample.
        probe.mark(4);
        int current=index++&1;
        attach(fbo,0x8CE0,GL_TEXTURE_2D,history[current],0);
        p_glUseProgram(resolve);
        updateMotion();
        RayTree::active(0x84C5);glBindTexture(GL_TEXTURE_2D,history[1-current]);RayTree::active(0x84C0);
        RayTree::setInt(p_glGetUniformLocation(resolve,"uHistory"),5);
        p_glUniform1f(p_glGetUniformLocation(resolve,"uReuse"),std::min(.91f,float(age)/(age+1)));
        age=std::min(age+1,32);
        glBindTexture(GL_TEXTURE_2D,sum);
        screen(resolve,w,h,-1);
        // Transfer directly from the floating-point framebuffer to the SDL back buffer.
        using Blit=void(APIENTRY*)(GLint,GLint,GLint,GLint,GLint,GLint,GLint,GLint,GLbitfield,GLenum);
        static auto blit=(Blit)gl_sym("glBlitFramebuffer");
        bind(0x8CA9,0);
        blit(0,0,w,h,0,0,w,h,GL_COLOR_BUFFER_BIT,GL_NEAREST);
        bind(fbo,buffer);
        attach(fbo,0x8CE0,GL_TEXTURE_2D,sum,0);
        bind(fbo,0);
        glEnable(GL_DEPTH_TEST);
        glBindTexture(GL_TEXTURE_2D,0);
        glEnable(GL_BLEND);
        return true;
    }
    bool run(SDL_Window* window,bool& running,const fs::path& root,int target,bool test){
        liveW=liveH=0;
        constexpr GLenum fbo=0x8D40;
        int w=0,h=0,count=0;
        bool ok=true,done=false,save=false,stats=test;
        std::string title=SDL_GetWindowTitle(window);
        glDisable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);
        while(running&&!done){
            SDL_Event e;
            while(SDL_PollEvent(&e)){
                pad17.event(e,Gamepad17::Photo);
                if(e.type==SDL_EVENT_WINDOW_FOCUS_LOST||e.type==SDL_EVENT_WINDOW_FOCUS_GAINED)
                    fx.scene(SDL_GetKeyboardFocus()==window||!fx.tape.empty(),false,false,true,0,false,0);
                if(e.type==SDL_EVENT_QUIT)running=false;
                if(e.type==SDL_EVENT_KEY_DOWN&&!e.key.repeat){
                    if(e.key.key==SDLK_F7||e.key.key==SDLK_ESCAPE)done=true;
                    if(e.key.key==SDLK_F8){fx.play(fx.Shutter);save=true;}
                }
            }
            if(done||!running)break;
            int width,height;
            SDL_GetWindowSizeInPixels(window,&width,&height);
            if(width<=0||height<=0){SDL_Delay(50);continue;}
            bind(fbo,buffer);
            if(w!=width||h!=height){
                w=width;h=height;count=0;
                glViewport(0,0,w,h);
                glBindTexture(GL_TEXTURE_2D,sum);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
                glTexImage2D(GL_TEXTURE_2D,0,0x8814,w,h,0,GL_RGBA,GL_FLOAT,nullptr);
                attach(fbo,0x8CE0,GL_TEXTURE_2D,sum,0);
                if(status(fbo)!=0x8CD5){ok=false;break;}
                glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);
            }
            glBindTexture(GL_TEXTURE_2D,0);
            glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE);
            int sample=stats?65536:count;
            if(bridge.trace(w,h,sample)){
                RenderBridge::send(bridge.input,w,h,bridge.pixels.data());
                screen(transfer,w,h,count);
            }else{
                if(bridge.required){ok=false;break;}
                screen(path,w,h,sample);
            }
            ++count;
            if(stats){
                std::vector<RayTree::Pixel> px(size_t(w)*h);
                glReadPixels(0,0,w,h,GL_RGBA,GL_FLOAT,px.data());
                int shadows=0,multi=0,hits=0;
                for(auto& c:px){
                    for(float v:c)if(!std::isfinite(v))ok=false;
                    if(c[3]>=32){shadows++;c[3]-=32;}
                    if(c[3]>=3)multi++;
                    if(c[3]>0)hits++;
                }
                std::cout<<"PATH_STATS instances="<<RayTree::instances.size()<<" hits="<<hits
                         <<" cross_shadow="<<shadows<<" depth3plus="<<multi<<"\n";
                if(!shadows||!multi||hits<100)ok=false;
                stats=false;count=0;
                glClear(GL_COLOR_BUFFER_BIT);
                continue;
            }
            bind(fbo,0);
            glDisable(GL_BLEND);glBindTexture(GL_TEXTURE_2D,sum);
            screen(resolve,w,h,count);
            if(save || (target && (count==target||count==1))){
                auto file=root/"photos"/("path_"+std::to_string(SDL_GetTicksNS())+"_"+std::to_string(count)+".bmp");
                bool written=save_framebuffer_bmp(file,w,h);
                std::cout<<"PHOTO "<<file.string()<<" saved="<<written<<"\n";
                if(!written&&target)ok=false;
                save=false;
            }
            SDL_SetWindowTitle(window,("Pathtracing  |  "+std::to_string(count)+" spp  |  F8 Speichern  |  F7 Zurück").c_str());
            SDL_GL_SwapWindow(window);
            if(target&&count>=target)done=true;
        }
        bind(fbo,0);glBindTexture(GL_TEXTURE_2D,0);
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);p_glUseProgram(0);
        SDL_SetWindowTitle(window,title.c_str());
        if(target&&count<target)ok=false;
        if(test)std::cout<<"PATH_TEST "<<(ok?"PASS":"FAIL")<<" samples="<<count<<"\n";
        return ok;
    }
};
