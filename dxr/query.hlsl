// The remaining path integrator is generated from the same GLSL as the fallback.
RaytracingAccelerationStructure scene : register(t0);
StructuredBuffer<float4> triangles : register(t1);
StructuredBuffer<float4> params : register(t2);
RWStructuredBuffer<float4> outputImage : register(u0);
#define uFrame params[0].xyz
#define uCount params[0].w
#define uKeyDir params[1].xyz
#define uFxCount params[1].w
#define uRight params[2].xyz
#define uStarClock params[2].w
#define uUp params[3].xyz
#define uForward params[4].xyz
#define uRingN params[5].xyz
#define vec2 float2
#define vec3 float3
#define vec4 float4
#define fract frac
#define mix lerp
#define greaterThan(a,b) ((a)>(b))
float4 fx(int i){return params[30+i];}
struct Hit {float t; float3 n,base,emission; float rough,metal,id;};
Hit makeHit(float t,float3 n,float3 base,float3 emission,float rough,float metal,float id){
    Hit h={t,n,base,emission,rough,metal,id};return h;
}
bool intersectLimited(float3 o,float3 d,bool shadow,bool skipBodies,out Hit hit){
    hit=makeHit(12000,0,0,0,1,0,-1);
    for(int i=0;i<int(uCount)&&!skipBodies;i++){
        float4 sphere=params[6+i];
        if(shadow&&sphere.w<0)continue;
        float3 delta=sphere.xyz-o;
        float along=dot(delta,d);
        float3 perp=delta-d*along;
        float disc=sphere.w*sphere.w-dot(perp,perp);
        if(disc<=0)continue;
        float t=along-sqrt(disc);
        if(t<.001||t>=hit.t)continue;
        float3 color=params[14+i].xyz;
        hit=makeHit(t,normalize(d*t-delta),color,sphere.w<0?5*color:0,.85,0,-2-i);
        if(shadow)return true;
    }
    RayDesc ray={o,.001,d,hit.t};
    RayQuery<RAY_FLAG_FORCE_OPAQUE | RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES> query;
    query.TraceRayInline(scene,shadow?RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH:0,255,ray);
    while(query.Proceed()){}
    if(query.CommittedStatus()==COMMITTED_TRIANGLE_HIT){
        uint index=3*(query.CommittedInstanceID()+query.CommittedPrimitiveIndex());
        float4 normal=triangles[index],base=triangles[index+1],emission=triangles[index+2];
        float3 n=normalize(mul((float3x3)query.CommittedObjectToWorld3x4(),normal.xyz));
        hit=makeHit(query.CommittedRayT(),dot(d,n)<0?n:-n,base.rgb,emission.rgb,normal.w,base.w,query.CommittedInstanceIndex());
        return true;
    }
    return hit.id!=-1;
}
