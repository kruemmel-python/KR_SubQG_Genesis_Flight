#pragma once
static const char* kLighting=R"(
uniform sampler2D uTree;
uniform sampler2D uBRDF;
uniform vec3 uCenter[8];
uniform vec3 uTint[8];
uniform float uRadius[8];
uniform float uCount;
uniform sampler2D uScene;
uniform float uHeight,uEnd,uBounces;
vec2 coord(float i,float height){
    return (vec2(mod(i,512.),floor(i/512.))+.5)/vec2(512.,height);
}
vec4 node(float i){return texture2D(uTree,coord(i,uHeight));}
vec4 top(float i){return texture2D(uScene,coord(i,ceil(uEnd/512.)));}
struct Hit {float t; vec3 n; vec3 base; vec3 emission; float rough; float metal; float id;};
vec3 inverseDir(vec3 d){
    return mix(vec3(-1.),vec3(1.),step(vec3(0.),d))/max(abs(d),vec3(1.e-12));
}
bool boxMiss(vec3 o,vec3 inv,vec3 lo,vec3 hi,float t){
    vec3 a=(lo-o)*inv,b=(hi-o)*inv,l=min(a,b),h=max(a,b);
    return max(max(l.x,l.y),max(l.z,0.))>min(min(h.x,h.y),min(h.z,t));
}
// Instance transform preserves view-space ray parameter even with scaled models.
bool intersectLimited(vec3 o,vec3 d,bool shadow,bool skipBodies,out Hit hit){
    hit=Hit(12000.,vec3(0.),vec3(0.),vec3(0.),1.,0.,-1.);
    for(int i=0;i<8;i++){
        if(skipBodies||float(i)>=uCount)break;
        float radius=uRadius[i];
        if(shadow && radius<0.)continue;
        vec3 delta=uCenter[i]-o;
        float along=dot(delta,d);
        vec3 perp=delta-d*along;
        float disc=radius*radius-dot(perp,perp);
        if(disc<=0.)continue;
        float t=along-sqrt(disc);
        if(t<.001 || t>=hit.t)continue;
        vec3 n=normalize(d*t-delta);
        hit=Hit(t,n,uTint[i],radius<0.?uTint[i]*5.:vec3(0.),.85,0.,-2.-float(i));
        if(shadow)return true;
    }
    vec3 inv=inverseDir(d);
    float at=0.;
    while(at<uEnd){
        vec4 lo=top(at),hi=top(at+1.);
        if(lo.w<=at)break;
        if(boxMiss(o,inv,lo.xyz,hi.xyz,hit.t)){at=lo.w;continue;}
        if(hi.w==0.){at+=2.;continue;}
        float id=top(at+5.).x;
        vec4 x=top(at+2.),y=top(at+3.),z=top(at+4.);
        at=lo.w;
        mat3 basis=mat3(x.xyz,y.xyz,z.xyz);
        vec3 ro=(o-vec3(x.w,y.w,z.w))*basis,rd=d*basis,ri=inverseDir(rd);
        float k=hi.w-1.,end=node(k).w;
        while(k<end){
            vec4 low=node(k),high=node(k+1.);
            if(low.w<=k)break;
            if(boxMiss(ro,ri,low.xyz,high.xyz,hit.t)){k=low.w;continue;}
            if(high.w==0.){k+=2.;continue;}
            vec4 p=node(k+2.),e=node(k+3.),f=node(k+4.);
            k=low.w;
            vec3 q=cross(rd,f.xyz);
            float det=dot(e.xyz,q);
            if(abs(det)<1.e-10)continue;
            vec3 s=ro-p.xyz,r=cross(s,e.xyz);
            float u=dot(s,q)/det,v=dot(rd,r)/det,t=dot(f.xyz,r)/det;
            if(u<0. || v<0. || u+v>1. || t<.001 || t>=hit.t)continue;
            vec3 n=normalize(basis*cross(e.xyz,f.xyz));
            vec4 mat=node(k-1.);
            hit=Hit(t,dot(n,d)<0.?n:-n,vec3(p.w,e.w,f.w),mat.xyz,high.w,mat.w,id);
            if(shadow)return true;
        }
    }
    return hit.id!=-1.;
}
bool intersectScene(vec3 o,vec3 d,bool shadow,out Hit hit){
    return intersectLimited(o,d,shadow,false,hit);
}
vec3 schlick(vec3 f0,float cosine){
    return f0+(1.-f0)*pow(1.-clamp(cosine,0.,1.),5.);
}
vec3 directLight(vec3 N,vec3 V,vec3 L,vec3 base,vec3 f0,float metal,float a2){
    vec3 H=normalize(V+L);
    float nl=max(dot(N,L),0.), nv=max(dot(N,V),.0001);
    float nh=clamp(dot(N,H),0.,1.);
    float d=nh*nh*(a2-1.)+1.;
    float D=a2/(3.14159265*d*d);
    float visibility=.5/max(.00001,nl*sqrt(nv*nv*(1.-a2)+a2)+nv*sqrt(nl*nl*(1.-a2)+a2));
    vec3 F=schlick(f0,dot(V,H));
    return nl*((1.-F)*(1.-metal)*base/3.14159265+D*visibility*F);
}
vec3 linearToDisplay(vec3 c){
    c=max(c,vec3(0.));
    c=clamp((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14),0.,1.);
    return mix(12.92*c,1.055*pow(c,vec3(1./2.4))-.055,step(vec3(.0031308),c));
}
)";
