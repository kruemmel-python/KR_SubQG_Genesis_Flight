#pragma once
struct RenderBridge {
    using P=RayTree::Pixel;
    using Dispatch=int(*)(const void*,const void*,int,const void*,void*);
    using Release=void(*)();
    HMODULE library=nullptr;
    Dispatch dispatch=nullptr;
    bool enabled=true,required=false,attempted=false;
    GLuint fxTex=0,input=0;
    int frames=0;
    std::vector<P> fx,pixels;
    // FX texels 0..255, octahedral sky 256..65791, then soft occluders.
    static constexpr int side=256, cells=side*side, proxies=286+cells;
    std::vector<P> args=std::vector<P>(proxies+256);
    void resetSky(){
        std::fill(args.begin()+286,args.end(),P{});
    }
    void star(Vec3 v,float r,float g,float b,float opacity){
        if(opacity<=0)return;
        double l=std::abs(v.x)+std::abs(v.y)+std::abs(v.z);
        if(l<1.e-6)return;
        double x=v.x/l,y=v.y/l;
        if(v.z<0){
            double old=x;
            x=std::copysign(1.-std::abs(y),x);
            y=std::copysign(1.-std::abs(old),y);
        }
        x=128*(1+x)-.5;y=128*(1+y)-.5;
        int ix=int(std::floor(x)),iy=int(std::floor(y));
        float invDist=1.f/float(std::max(1.,vec3_len(v)));
        for(int j=0;j<2;j++)for(int i=0;i<2;i++){
            int u=ix+i,t=iy+j;
            float w=float((1.-std::abs(x-u))*(1.-std::abs(y-t)))*opacity*.008f;
            if(u<0||u>255){u=std::clamp(u,0,255);t=255-t;}
            if(t<0||t>255){t=std::clamp(t,0,255);u=255-u;}
            auto& cell=args[286+t*side+u];
            cell[0]+=r*w;cell[1]+=g*w;cell[2]+=b*w;
            cell[3]+=(r+g+b)*w*invDist;
        }
    }
    void occluders(){
        int n=0;
        for(auto& obj:RayTree::instances){
            if(n>=255)break;
            auto& proxy=args[proxies+1+n++];
            for(int k=0;k<3;k++)proxy[k]=(obj.hi[k]+obj.lo[k])*.5f;
            // Equivalent radius of a compact silhouette instead of its full box.
            float a=obj.hi[0]-obj.lo[0],b=obj.hi[1]-obj.lo[1],c=obj.hi[2]-obj.lo[2];
            proxy[3]=.25f*std::sqrt((a*b+b*c+c*a)/3.f);
        }
        args[proxies][0]=float(n);
    }
    ~RenderBridge(){
        if(library){
            auto release=(Release)GetProcAddress(library,"releaseRenderer");
            if(release)release();
            FreeLibrary(library);
        }
    }
    void particle(Vec3 pos,double r,float red,float green,float blue,float power){
        if(power<=0||r<=0||fx.size()>=256)return;
        fx.push_back({float(pos.x),float(pos.y),float(pos.z),float(r)});
        fx.push_back({red*power,green*power,blue*power,0});
    }
    static void send(GLuint& texture,int w,int h,const P* data){
        if(!texture)glGenTextures(1,&texture);
        glBindTexture(GL_TEXTURE_2D,texture);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D,0,0x8814,w,h,0,GL_RGBA,GL_FLOAT,data);
    }
    void bindPathInputs(){
        RayTree::active(0x84C4);
        send(fxTex,256,258,args.data()+30);
        RayTree::active(0x84C0);
    }
    void prepare(GLuint path){
        if(!attempted){
            attempted=true;
            std::string renderer=(const char*)glGetString(GL_RENDERER);
            if(enabled&&(required||renderer!="AMD Radeon(TM) Graphics")){
                auto file=fs::path(SDL_GetBasePath())/"GenesisDXR.dll";
                library=LoadLibraryW(file.c_str());
                if(library)dispatch=(Dispatch)GetProcAddress(library,"traceFrame17");
            }
            if(!dispatch)std::cout<<"PATH_BACKEND OpenGL\n";
        }
        auto loc=[&](const std::string& n){return p_glGetUniformLocation(path,n.c_str());};
        p_glUniform1f(loc("uFxCount"),float(fx.size()/2));
        RayTree::setInt(loc("uFx"),4);
        std::copy(fx.begin(),fx.end(),args.begin()+30);
        occluders();
        // DXR consumes args directly. Avoid a second upload on every live frame.
        if(!dispatch||RayTree::instances.empty()){bindPathInputs();return;}
        static auto get=(void(APIENTRY*)(GLuint,GLint,float*))gl_sym("glGetUniformfv");
        auto read=[&](std::string name,int i,int k=0){
            GLint id=loc(name);
            if(id>=0)get(path,id,&args[i][k]);
        };
        read("uCount",0,3);read("uKeyDir",1);read("uRight",2);read("uUp",3);
        read("uForward",4);read("uRingN",5);
        read("uStarClock",2,3);
        for(int i=0;i<int(args[0][3]);i++){
            auto suffix="["+std::to_string(i)+"]";
            read("uCenter"+suffix,6+i);read("uRadius"+suffix,6+i,3);
            read("uTint"+suffix,14+i);read("uRing"+suffix,22+i);
        }
        args[1][3]=float(fx.size()/2);

    }
    bool trace(int w,int h,int sample){
        if(!dispatch||RayTree::instances.empty())return false;
        args[0][0]=float(w);args[0][1]=float(h);args[0][2]=float(sample);
        pixels.resize(size_t(w)*h);
        static_assert(sizeof(RayTree::Instance)==5*sizeof(P));
        if(!dispatch(RayTree::data.data(),RayTree::instances.data(),int(RayTree::instances.size()),args.data(),pixels.data())){
            dispatch=nullptr;bindPathInputs();
            std::cout<<"PATH_BACKEND OpenGL fallback\n";return false;
        }
        if(!frames++)std::cout<<"PATH_BACKEND DXR 1.1 inline rays, instances="<<RayTree::instances.size()<<" particles="<<fx.size()/2<<"\n";
        return true;
    }
};
