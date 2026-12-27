#pragma once
static const char* photoVS=R"(#version 330 compatibility
void main(){gl_Position=gl_Vertex;}
)";
static const std::string pathFS=std::string("#version 330 compatibility\n")+kLighting+R"(
uniform vec3 uKeyDir,uFrame,uRight,uUp,uForward,uRingN,uRing[8];
uniform sampler2D uFx;
uniform float uFxCount;
uniform float uStarClock;
vec4 fx(int i){return texelFetch(uFx,ivec2(i%256,i/256),0);}
uint rng;

float random01(){
    rng=rng*747796405u+2891336453u;
    uint word=((rng>>((rng>>28u)+4u))^rng)*277803737u;
    return float((word>>22u)^word)*(1./4294967296.);
}
float grain(vec3 p){
    p=fract(p*vec3(.1031,.103,.0973));
    p+=dot(p,p.yzx+33.33);
    return fract((p.x+p.y)*p.z);
}
float spaceNoise(vec3 p){
    vec3 a=floor(p),f=fract(p);
    f=f*f*(3.-2.*f);
    vec3 x=vec3(1,0,0),y=x.zxy,z=x.yzx;
    return mix(mix(mix(grain(a),grain(a+x),f.x),mix(grain(a+y),grain(a+x+y),f.x),f.y),
               mix(mix(grain(a+z),grain(a+x+z),f.x),mix(grain(a+y+z),grain(a+x+y+z),f.x),f.y),f.z);
}
float clouds(vec3 p){
    return .51*spaceNoise(p)+.28*spaceNoise(p*2.15)+.15*spaceNoise(p*4.3)+.06*spaceNoise(p*9.);
}
vec3 worldDir(vec3 d){return uRight*d.x+uUp*d.y-uForward*d.z;}
vec4 skyTap(int x,int y){
    if(x<0||x>255){x=clamp(x,0,255);y=255-y;}
    if(y<0||y>255){y=clamp(y,0,255);x=255-x;}
    return fx(256+y*256+x);
}
vec4 skyMap(vec3 w){
    vec2 p=w.xy/max(.000001,abs(w.x)+abs(w.y)+abs(w.z));
    if(w.z<0.)p=(1.-abs(p.yx))*vec2(p.x<0.?-1.:1.,p.y<0.?-1.:1.);
    vec2 uv=128.*(p+1.)-.5;
    int x=int(floor(uv.x)),y=int(floor(uv.y));
    return mix(mix(skyTap(x,y),skyTap(x+1,y),fract(uv.x)),
               mix(skyTap(x,y+1),skyTap(x+1,y+1),fract(uv.x)),fract(uv.y));
}
vec3 galaxyLight(vec3 w,vec3 origin){
    vec4 cell=skyMap(w);
    float energy=cell.x+cell.y+cell.z;
    if(energy<.000001)return cell.rgb;
    // Approximate parallax using the radiance-weighted inverse distance.
    vec3 lateral=origin-w*dot(origin,w);
    vec3 shift=lateral*(cell.w/energy);
    return skyMap(w+shift/max(1.,length(shift)*6.)).rgb;
}
vec3 environment(vec3 d,vec3 origin){
    vec3 w=worldDir(d);
    float band=exp(-10.*pow(abs(dot(w,vec3(.36,.86,-.35))),2.));
    vec3 cell=floor(w*540.);
    float star=fract(sin(dot(cell,vec3(12.9898,78.233,37.719)))*43758.5453);
    float dust=clouds(w*6.);
    // Keep an indirect blue fill for glossy reflections without painting
    // a camera-visible blue lobe across empty space.
    return galaxyLight(w,worldDir(origin))+vec3(.001,.0016,.003)+mix(vec3(.002,.003,.006),vec3(.017,.014,.021),dust*dust)*band
           +vec3(.47,.67,1.)*smoothstep(.998,1.,star);
}
vec3 solarHalo(vec3 d,float visible){
    for(int i=0;i<int(uCount);i++){
        float radius=-uRadius[i];
        if(radius<=0.)continue;
        vec3 delta=uCenter[i];
        float t=dot(delta,d);
        if(t<=0.||t>=visible)continue;
        vec3 side=(delta-d*t)/radius;
        float impact=length(side);
        if(impact<=1.||impact>=1.55)continue;
        vec3 radial=worldDir(side/impact);
        float rays=spaceNoise(radial*19.+vec3(.23,-.15,.12)*uStarClock);
#ifdef uRight
        vec3 tint=params[14+i].xyz;
#else
        vec3 tint=uTint[i];
#endif
        return tint*(.015+.072*rays)*exp(-9.*(impact-1.))*(1.-smoothstep(1.34,1.55,impact));
    }
    return vec3(0.);
}
vec3 localSun(vec3 center){
    for(int i=0;i<int(uCount);i++)
        if(uRadius[i]<0. && length(uCenter[i]-center)>.001)return normalize(uCenter[i]-center);
    return uKeyDir;
}
// Integrate thin dust as a continuous layer in flight. Offline paths sample
// the same extinction probability and can scatter from individual grains.
bool closest(vec3 o,vec3 d,bool shadow,bool planetLight,out Hit h,out float transmission,out vec3 dust){
    bool found=false;
    if(planetLight){
        h=Hit(12000.,vec3(0.),vec3(0.),vec3(0.),1.,0.,-1.);
    }else found=intersectLimited(o,d,shadow,false,h);
    transmission=1.;dust=vec3(0.);
    float den=dot(d,uRingN);
    if(abs(den)<1.e-6)return found;
    for(int i=0;i<int(uCount);i++){
        if(uRing[i].x<=0.)continue;
        vec3 delta=uCenter[i]-o;
        float t=dot(delta,uRingN)/den;
        if(t<=.001||t>=h.t)continue;
        vec3 p=(t*d-delta)/uRadius[i];
        float f=(length(p)-1.32)/.93;
        if(f<=0.||f>=1.)continue;
        float bands=.54+.26*sin(f*22.)+.16*sin(f*46.+1.1)+.08*cos(f*70.);
        float gaps=(.14+.86*smoothstep(.012,.045,abs(f-.58)))*(.35+.65*smoothstep(.008,.028,abs(f-.84)));
        float alpha=.78*clamp(bands*gaps*smoothstep(0.,.10,f)*(1.-smoothstep(.88,1.,f)),0.,1.);
        // Integrate primary and direct-light extinction analytically in
        // photos too. Secondary scattering keeps its probability estimator.
        if(uFrame.z<0. || shadow || dot(o,o)<.000001){
            if(!shadow){
                vec3 sun=localSun(uCenter[i]);
                float along=dot(p,sun);
                float lit=along<0.?smoothstep(.92,1.08,length(p-along*sun)):1.;
                dust+=transmission*alpha*uRing[i]*(.62+.54*bands)*(.008+.33*lit);
            }
            transmission*=1.-alpha;
        }else if(random01()<alpha){
            h=Hit(t,den>0.?-uRingN:uRingN,uRing[i],vec3(0.),.91,0.,-20.-float(i));
            found=true;
        }
    }
    return found;
}
void main(){
    bool live=uFrame.z<0.;
    rng=uint(gl_FragCoord.x)+uint(gl_FragCoord.y)*uint(uFrame.x)+uint(abs(uFrame.z))*2654435761u;
    float cameraZ=12000.,sky=0.; vec3 primary=vec3(0.); bool scatter=false;
    float jx=random01(),jy=random01();
    if(live){jx=.5;jy=.5;}
    else{
        float rotation=grain(vec3(floor(gl_FragCoord.xy),.321));
        jx=fract(rotation+.754877666*uFrame.z);
        jy=fract(rotation*.618034+.569840296*uFrame.z);
    }
    vec2 pixel=(floor(gl_FragCoord.xy)+vec2(jx,jy)-.5*uFrame.xy)/uFrame.y;
    vec3 d=normalize(vec3(pixel*(2.*tan(radians(27.))),-1.)),o=vec3(0.);
    vec3 radiance=vec3(0.),weight=vec3(1.);
    float depth=0.,crossShadow=0.;
    for(int i=0;i<16;++i){
        Hit h,shadow;
        float trans;
        vec3 layer;
        bool surface=closest(o,d,false,false,h,trans,layer);
        if(i==0)radiance+=solarHalo(d,h.t);

        // Integrate emissive particle kernels only on the visible ray segment.
        for(int j=0;j<int(uFxCount);j++){
            vec4 source=fx(j*2);
            vec3 delta=source.xyz-o;
            float t=dot(delta,d);
            if(t<=0.||t>=h.t)continue;
            vec3 offset=delta-d*t;
            float r2=dot(offset,offset)/(source.w*source.w);
            if(r2<1.)radiance+=weight*fx(j*2+1).rgb*.64*exp(-7.*r2);
        }
        radiance+=weight*layer;
        weight*=trans;
        if(!surface){
            if(i==0)sky=trans;
            else radiance+=weight*environment(d,o);
            if(i>0)radiance+=weight*vec3(.09,.14,.24)*pow(max(0.,dot(worldDir(d),normalize(vec3(-.2,.92,.35)))),5.);
            break;
        }
        depth+=1.;
        if(i==0){
            cameraZ=max(.4,-h.t*d.z);
            // Negative values carry a TLAS index and depth for local models.
            if(h.id>=0. && cameraZ<2048.)cameraZ=-(2048.*(1.+h.id)+cameraZ);
        }
        vec3 key=uKeyDir;
        if(h.id<=-2. && h.id>-20.){
            vec3 w=worldDir(h.n);
            if(any(greaterThan(h.emission,vec3(0.)))){
                vec3 drift=vec3(.24,-.19,.14)*uStarClock;
                float current=clouds(3.2*w+drift);
                float coarse=clouds(5.1*w+1.6*current-drift*.53);
                float fine=clouds(17.*w+2.7*coarse+drift*1.6);
                float heat=smoothstep(.25,.78,.58*coarse+.42*fine);
                vec3 tint=h.base*h.base;
                vec3 plasma=mix(tint*.16,mix(tint,vec3(1.),.24)*1.48,heat);
                float limb=sqrt(clamp(dot(-d,h.n),0.,1.));
                radiance+=weight*plasma*(.56+.44*limb)*(.50+.50*smoothstep(.23,.43,current));
                break;
            }
            key=localSun(uCenter[int(-h.id-2.)]);
            float field=clouds(w*9.);
            if(uRing[int(-h.id-2.)].x>0.){
                float y=w.y*11.5+(field-.5)*2.1;
                y+=.22*sin(8.*y+6.*field)+.085*sin(17.*y);
                float b1=.5+.5*sin(y),b2=.5+.5*cos(y*1.9+field*2.2);
                if(h.base.b>h.base.r){
                    h.base=mix(mix(vec3(.16,.26,.42),vec3(.38,.56,.76),b1),vec3(.62,.76,.88),b2*.42);
                }else h.base=mix(mix(vec3(.46,.39,.32),vec3(.70,.59,.44),b1),vec3(.30,.35,.42),b2*.46);
                radiance+=weight*vec3(.55,.62,.78)*.16*pow(1.-clamp(dot(h.n,-d),0.,1.),4.);
            }else h.base=mix(h.base*(.33+.87*field),vec3(.78,.83,.88),smoothstep(.59,.76,field));
        }
        radiance+=weight*h.emission;
        vec3 v=-d,n=h.n;
        o+=d*h.t+n*.002;
        vec3 f0=mix(vec3(.04),h.base,h.metal);
        float a2=pow(h.rough,4.);
        // Explicit directional key and fill are delta lights.
        for(int light=0;light<2;light++){
            vec3 l=light==0?key:normalize(vec3(-.55,.76,.35));
            if(dot(n,l)<=0.)continue;
            float visibility;
            vec3 unused;
            bool planet=h.id<=-2. && h.id>-20.;
            if(closest(o,l,true,planet,shadow,visibility,unused)){
                if(i==0 && light==0 && h.id>=0. && shadow.id>=0. && h.id!=shadow.id)crossShadow=1.;
                continue;
            }
            vec3 power=light==0?vec3(3.6,3.28,2.95):vec3(.72,1.02,1.52);
            if(planet){
                // Directional fill approximates the ambient sky. Compute the
                // finite stellar disk separately from hard triangle shadows.
                if(light==0){
                    float distanceSun=12000.,radiusSun=0.;
                    for(int i=0;i<int(uCount);i++)if(uRadius[i]<0.){
                        distanceSun=length(uCenter[i]-o);radiusSun=-uRadius[i];break;
                    }
                    // A small craft can only block a fraction of a broad sun.
                    // Cloud decks also blur nearby silhouettes.
                    int proxies=int(fx(65792).x);
                    for(int k=0;k<proxies;k++){
                        vec4 proxy=fx(65793+k);
                        vec3 delta=proxy.xyz-o;
                        float t=dot(delta,l);
                        if(t<=0.||t>=distanceSun-radiusSun)continue;
                        float span=max(.4,radiusSun*t/distanceSun);
                        float separation=length(delta-l*t);
                        // Approximate convolution of solar disk, compact blocker
                        // and atmospheric scattering. Keep integrated area stable.
                        float variance=span*span+proxy.w*proxy.w+1.;
                        visibility*=1.-(proxy.w*proxy.w/variance)*exp(-separation*separation/variance);
                    }
                    for(int i=0;i<int(uCount);i++){
                        if(uRadius[i]<=0. || h.id==-2.-float(i))continue;
                        vec3 delta=uCenter[i]-o;
                        float t=dot(delta,l);
                        if(t<=0.||t>=distanceSun-radiusSun)continue;
                        float span=max(.001,radiusSun*t/distanceSun);
                        float separation=length(delta-l*t);
                        float cover=min(1.,uRadius[i]/span);
                        visibility*=1.-cover*cover*(1.-smoothstep(abs(uRadius[i]-span),uRadius[i]+span,separation));
                    }
                }
                power=light==0?vec3(2.52,2.4,2.18):vec3(.055,.078,.112);
            }
            radiance+=weight*visibility*power*directLight(n,v,l,h.base,f0,h.metal,a2);
        }
        if(i==0){primary=radiance;scatter=true;}
        // Sample a mixture of cosine diffuse and GGX half vectors.
        vec3 tangent=normalize(cross(abs(n.z)<.99?vec3(0,0,1):vec3(0,1,0),n));
        vec3 bitangent=cross(n,tangent);
        float p=.28+.64*h.metal;
        bool spec=random01()<p;
        float u=min(.99999994,random01()),phi=6.2831853*random01();
        float z=sqrt(spec?(1.-u)/(1.+(a2-1.)*u):1.-u);
        vec3 sampled=n*z+sqrt(max(0.,1.-z*z))*(cos(phi)*tangent+sin(phi)*bitangent);
        d=spec?reflect(-v,sampled):sampled;
        float nl=dot(n,d);
        if(nl<=0.)break;
        vec3 halfV=normalize(v+d);
        float nh=clamp(dot(n,halfV),0.,1.),vh=max(dot(v,halfV),1.e-7);
        float den=nh*nh*(a2-1.)+1.;
        float pdf=((1.-p)*nl+p*a2*nh/(4.*vh*den*den))/3.14159265;
        weight*=directLight(n,v,d,h.base,f0,h.metal,a2)/max(pdf,1.e-12);
        if(i>=3){
            float survive=clamp(max(weight.x,max(weight.y,weight.z)),.05,.95);
            if(random01()>=survive)break;
            weight/=survive;
        }
    }
    // Restrict single-sample indirect spikes only. Preserve primary light,
    // emissive surfaces and the unbounded progressive photo estimator.
    if(live && scatter){
        vec3 indirect=max(vec3(0.),radiance-primary);
        float peak=max(indirect.r,max(indirect.g,indirect.b));
        float limit=.045+.38*max(primary.r,max(primary.g,primary.b));
        radiance=primary+indirect*(limit/(limit+max(.0,peak-.5*limit)));
    }
    float stats=uFrame.z==65536.?depth+32.*crossShadow:sky;
    gl_FragColor=live?vec4(linearToDisplay(radiance),cameraZ+sky):vec4(radiance,stats);
}
)";
static const std::string resolveFS=std::string("#version 330 compatibility\n")+kLighting+R"(
uniform sampler2D uSum,uHistory,uSky,uMotion;
int model(float tag){return int(max(0.,-tag)/2048.);}
float depthZ(float tag){return abs(tag)-2048.*float(model(tag));}
uniform vec3 uFrame;
uniform vec3 uDx,uDy,uDz,uOffset;
vec3 backdrop(){
    return texture2D(uSky,gl_FragCoord.xy/uFrame.xy).rgb;
}
uniform float uReuse;
void main(){
    gl_FragDepth=.9999999;
    if(uFrame.z<0.){
        // Depth-aware spatial reconstruction for a single live sample.
        ivec2 pixel=ivec2(gl_FragCoord.xy);
        vec4 c=texelFetch(uSum,pixel,0);
        if(c.a>=12000.){
            gl_FragColor=vec4(c.rgb+backdrop()*(c.a-12000.),c.a);
            return;
        }
        int object=model(c.a);
        float z=depthZ(c.a);
        vec3 low=c.rgb,high=c.rgb;
        vec3 sum=vec3(0.);
        float norm=0.;
        for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
            ivec2 at=clamp(pixel+ivec2(x,y),ivec2(0),ivec2(uFrame.xy)-1);
            vec4 q=texelFetch(uSum,at,0);
            if(model(q.a)!=object)continue;
            float dz=(depthZ(q.a)-z)/(.009*z);
            vec3 diff=c.rgb-q.rgb;
            float w=exp(-.28*float(x*x+y*y)-dz*dz)/(1.+10.*dot(diff,diff));
            if(abs(dz)<1. && x*x+y*y<=2){low=min(low,q.rgb);high=max(high,q.rgb);}
            sum+=w*q.rgb;
            norm+=w;
        }
        vec3 current=sum/norm;
        if(uReuse>0.){
            // Project the current world hit into the previous camera.
            float focal=.5*uFrame.y/tan(radians(27.));
            vec2 uv=(gl_FragCoord.xy-.5*uFrame.xy)/focal;
            vec3 prev=uOffset+z*(uDx*uv.x+uDy*uv.y+uDz);
            int expected=0;
            if(object>0){
                int row=object-1;
                expected=int(texelFetch(uMotion,ivec2(3,row),0).x);
                vec4 pos=vec4(uv*z,-z,1.);
                prev=vec3(dot(texelFetch(uMotion,ivec2(0,row),0),pos),
                          dot(texelFetch(uMotion,ivec2(1,row),0),pos),
                         -dot(texelFetch(uMotion,ivec2(2,row),0),pos));
                if(expected==0)prev.z=-1.;
            }
            if(prev.z>.39){
                vec2 at=.5*uFrame.xy+focal*prev.xy/prev.z-.5;
                vec2 fracUV=fract(at);
                float support=0.;
                vec3 old=vec3(0.);
                for(int y=0;y<2;y++)for(int x=0;x<2;x++){
                    ivec2 tap=ivec2(floor(at))+ivec2(x,y);
                    if(any(lessThan(tap,ivec2(0)))||any(greaterThanEqual(tap,ivec2(uFrame.xy))))continue;
                    vec4 q=texelFetch(uHistory,tap,0);
                    vec2 b=mix(1.-fracUV,fracUV,vec2(x,y));
                    if(model(q.a)!=expected)continue;
                    float w=b.x*b.y*(1.-smoothstep(.002,.012,abs(depthZ(q.a)-prev.z)/prev.z));
                    old+=w*q.rgb;support+=w;
                }
                if(support>.1){
                    old/=support;
                    float trust=1.-smoothstep(.06,.27,length(old-current));
                    // React to moving light on a stationary surface as well as geometry.
                    if(object==0)trust*=1.-.84*smoothstep(.014,.075,length(old-current));
                    float travel=length(at+.5-gl_FragCoord.xy);
                    trust*=1.-.72*smoothstep(5.,40.,travel);
                    current=mix(current,clamp(old,low-.012,high+.012),uReuse*trust*min(1.,support*1.6));
                }
            }
        }
        gl_FragColor=vec4(current,c.a);
        return;
    }
    ivec2 pixel=ivec2(gl_FragCoord.xy);
    vec4 hdr=texelFetch(uSum,pixel,0)/uFrame.z;
    vec3 color=linearToDisplay(hdr.rgb);
    // Filter the output only. Never feed filtered colors back into the sum.
    if(uFrame.z<32. && hdr.a<.999){
        vec3 total=color;
        float norm=1.;
        float strength=1.-smoothstep(2.,32.,uFrame.z);
        for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
            if(x==0 && y==0)continue;
            ivec2 tap=clamp(pixel+ivec2(x,y),ivec2(0),ivec2(uFrame.xy)-1);
            vec4 h=texelFetch(uSum,tap,0)/uFrame.z;
            vec3 q=linearToDisplay(h.rgb),diff=color-q;
            float w=exp(-.38*float(x*x+y*y)-18.*abs(h.a-hdr.a))
                    /(1.+(9.+uFrame.z)*dot(diff,diff));
            total+=w*q;norm+=w;
        }
        color=mix(color,total/norm,strength);
    }
    gl_FragColor=vec4(color+backdrop()*hdr.a,1.);
}
)";
