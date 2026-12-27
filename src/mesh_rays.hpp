#pragma once
// Preorder BVH. Each node stores a forward escape index for stackless traversal.
// A leaf adds four texels with triangle edges, base color, roughness, emission and metalness.
struct RayTree {
    using Pixel=std::array<float,4>;
    static inline GLuint texture=0,sceneTex=0;
    static inline std::vector<Pixel> data,scene;
    static inline bool collecting=false,dirty=false;
    static inline int bounces=3,objectKey=0;
    int root=0;
    struct Instance { Pixel lo,hi,x,y,z; };
    static inline std::vector<Instance> instances;
    int end=0;
    bool attempted=false;
    using Active=void(APIENTRY*)(GLenum);
    using Integer=void(APIENTRY*)(GLint,GLint);
    static inline Active active=nullptr;
    static inline Integer setInt=nullptr;
    static inline bool enabled=true;
    static inline int uploads=0;
    // Integrate the specular BRDF over a uniform sky. Lookup axes are NoV and roughness.
    static GLuint brdf_lut(){
        static GLuint lut=0;
        if(lut)return lut;
        constexpr int size=64,samples=128;
        std::vector<Pixel> table(size*size);
        for(int y=0;y<size;y++){
            double rough=(y+.5)/size,aa=std::pow(rough,4.);
            for(int x=0;x<size;x++){
                double nv=(x+.5)/size,vx=std::sqrt(1-nv*nv);
                auto& p=table[y*size+x];
                for(int i=0;i<samples;i++){
                    double q=(i+.5)/samples;
                    double nh=std::sqrt((1-q)/(1+(aa-1)*q));
                    double vh=nv*nh+vx*std::cos(i*2.39996323)*std::sqrt(1-nh*nh);
                    double nl=2*vh*nh-nv;
                    if(nl<=0)continue;
                    double g=2*nl*vh/(nh*(nl*std::sqrt(nv*nv*(1-aa)+aa)+nv*std::sqrt(nl*nl*(1-aa)+aa)));
                    double fc=std::pow(1-vh,5.);
                    p[0]+=float((1-fc)*g/samples);p[1]+=float(fc*g/samples);
                }
            }
        }
        glGenTextures(1,&lut);glBindTexture(GL_TEXTURE_2D,lut);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,0x812F);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,0x812F);
        glTexImage2D(GL_TEXTURE_2D,0,0x881A,size,size,0,GL_RGBA,GL_FLOAT,table.data());
        return lut;
    }
    static void init(){
        active=(Active)gl_sym("glActiveTexture");
        setInt=(Integer)gl_sym("glUniform1i");
    }
    void upload(const std::vector<std::vector<ObjTri>>& batches,const std::vector<ObjMat>& materials){
        attempted=true;
        std::vector<const ObjTri*> tris;
        for(auto& batch:batches)for(auto& tri:batch)tris.push_back(&tri);
        if(tris.empty())return;
        root=int(data.size());
        auto partition=[&](auto&& recurse,int first,int last)->void{
            Pixel low={1e30f,1e30f,1e30f,0},high={-1e30f,-1e30f,-1e30f,0};
            for(int i=first;i<last;i++)for(auto& v:tris[i]->v)for(int j=0;j<3;j++){
                low[j]=std::min(low[j],v[j]-.0001f);
                high[j]=std::max(high[j],v[j]+.0001f);
            }
            int base=int(data.size());
            data.push_back(low);data.push_back(high);
            if(last-first==1){
                const auto& t=*tris[first];
                const auto& m=materials[t.matIdx];
                float rough=m.rough<0?1.f-std::sqrt(std::max(0.f,m.ns)*.001f):m.rough;
                data[base+1][3]=std::clamp(rough,.09f,1.f);
                for(int k=0;k<3;++k){
                    Pixel p{};
                    for(int j=0;j<3;j++)p[j]=t.v[k][j]-(k?t.v[0][j]:0);
                    p[3]=materials[t.matIdx].kd[k];
                    data.push_back(p);
                }
                data.push_back({m.ke[0],m.ke[1],m.ke[2],std::clamp(m.metal,0.f,1.f)});
            }else{
                int axis=0,mid=(first+last)/2;
                for(int j=1;j<3;j++)if(high[j]-low[j]>high[axis]-low[axis])axis=j;
                auto center=[axis](const ObjTri* t){return t->v[0][axis]+t->v[1][axis]+t->v[2][axis];};
                std::nth_element(tris.begin()+first,tris.begin()+mid,tris.begin()+last,
                    [&](const ObjTri* a,const ObjTri* b){return center(a)<center(b);});
                recurse(recurse,first,mid);recurse(recurse,mid,last);
            }
            data[base][3]=float(data.size());
        };
        partition(partition,0,int(tris.size()));
        end=int(data.size());dirty=true;++uploads;
    }
    // The render list uses rigid transforms with positive uniform scale.
    void collect(const std::vector<std::vector<ObjTri>>& batches,const std::vector<ObjMat>& materials){
        if(!attempted)upload(batches,materials);
        if(!end)return;
        float m[16];
        static auto get=(void(APIENTRY*)(GLenum,GLfloat*))gl_sym("glGetFloatv");
        get(GL_MODELVIEW_MATRIX,m);
        float s2=m[0]*m[0]+m[1]*m[1]+m[2]*m[2];
        if(s2<1.e-12f)return;
        Instance inst{};
        for(int i=0;i<3;i++){
            float c=m[12+i],r=.002f;
            for(int j=0;j<3;j++){
                c+=.5f*m[4*j+i]*(data[root][j]+data[root+1][j]);
                r+=.5f*std::abs(m[4*j+i])*(data[root+1][j]-data[root][j]);
            }
            inst.lo[i]=c-r;inst.hi[i]=c+r;
            inst.x[i]=m[i]/s2;inst.y[i]=m[4+i]/s2;inst.z[i]=m[8+i]/s2;
        }
        inst.x[3]=m[12];inst.y[3]=m[13];inst.z[3]=m[14];
        inst.hi[3]=float(root+1);
        inst.lo[3]=float(objectKey);
        instances.push_back(inst);
    }
    static void split(int first,int last){
        Pixel lo={1e30f,1e30f,1e30f,0},hi={-1e30f,-1e30f,-1e30f,0};
        for(int i=first;i<last;i++)for(int j=0;j<3;j++){
            lo[j]=std::min(lo[j],instances[i].lo[j]);
            hi[j]=std::max(hi[j],instances[i].hi[j]);
        }
        int base=int(scene.size());
        scene.push_back(lo);scene.push_back(hi);
        if(last-first==1){
            auto& a=instances[first];
            scene[base+1][3]=a.hi[3];
            scene.insert(scene.end(),{a.x,a.y,a.z,Pixel{float(first),0,0,0}});
        }else{
            int axis=0,mid=(first+last)/2;
            for(int j=1;j<3;j++)if(hi[j]-lo[j]>hi[axis]-lo[axis])axis=j;
            std::nth_element(instances.begin()+first,instances.begin()+mid,instances.begin()+last,
                [axis](const Instance& a,const Instance& b){
                    return a.lo[axis]+a.hi[axis]<b.lo[axis]+b.hi[axis];
                });
            split(first,mid);split(mid,last);
        }
        scene[base][3]=float(scene.size());
    }
    static void send(GLuint& tex,std::vector<Pixel>& pixels){
        if(!tex)glGenTextures(1,&tex);
        glBindTexture(GL_TEXTURE_2D,tex);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        size_t used=pixels.size();
        pixels.resize((used+511)/512*512);
        glTexImage2D(GL_TEXTURE_2D,0,0x8814,512,int(pixels.size()/512),0,GL_RGBA,GL_FLOAT,pixels.data());
        pixels.resize(used);
    }
    static void prepare(GLuint program,bool trace){
        auto loc=[&](const char* n){return p_glGetUniformLocation(program,n);};
        active(0x84C2);glBindTexture(GL_TEXTURE_2D,brdf_lut());setInt(loc("uBRDF"),2);
        setInt(loc("uTree"),1);setInt(loc("uScene"),3);
        scene.clear();
        if(trace&&!instances.empty()){
            split(0,int(instances.size()));
            active(0x84C1);
            if(dirty){send(texture,data);dirty=false;}
            glBindTexture(GL_TEXTURE_2D,texture);
            active(0x84C3);send(sceneTex,scene);
        }
        active(0x84C0);
        p_glUniform1f(loc("uEnd"),float(scene.size()));
        p_glUniform1f(loc("uHeight"),float((data.size()+511)/512));
        p_glUniform1f(loc("uBounces"),float(bounces));
    }
};
