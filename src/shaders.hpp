#pragma once

#include "pbr.glsl.hpp"
static const char* kMeshVS = R"(
#version 120
uniform vec3 uKeyDir;
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vObjPos;
varying vec3 vColor;
void main() {
    vObjPos = gl_Vertex.xyz;
    gl_TexCoord[0] = gl_MultiTexCoord0;
    vColor = gl_Color.rgb;
    vNormal = normalize(gl_NormalMatrix * gl_Normal);
    vec4 mvPos = gl_ModelViewMatrix * gl_Vertex;
    vViewPos = -mvPos.xyz;
    gl_Position = gl_ProjectionMatrix * mvPos;
}
)";

static const std::string meshSource = std::string(R"(
#version 120
uniform vec3 uKeyDir;
uniform vec3 uFillDir;
uniform vec3 uSpecColor;
uniform float uShininess;
uniform vec3 uEmissive;
uniform float uGrain;
uniform sampler2D uFinish;
uniform vec3 uSurface;
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vObjPos;
varying vec3 vColor;

)" ) + kLighting + R"(
float hash3(vec3 p) {
    p = fract(p * 0.3183099 + vec3(0.13, 0.27, 0.41));
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float snoise3(vec3 x) {
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(
        mix(mix(hash3(i+vec3(0,0,0)), hash3(i+vec3(1,0,0)), f.x),
            mix(hash3(i+vec3(0,1,0)), hash3(i+vec3(1,1,0)), f.x), f.y),
        mix(mix(hash3(i+vec3(0,0,1)), hash3(i+vec3(1,0,1)), f.x),
            mix(hash3(i+vec3(0,1,1)), hash3(i+vec3(1,1,1)), f.x), f.y), f.z);
}
float fbm3(vec3 p) {
    float v = 0.0, a = 0.5;
    for (int i = 0; i < 4; ++i) { v += a * snoise3(p); p *= 2.13; a *= 0.5; }
    return v;
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(vViewPos);
    vec3 L1 = normalize(uKeyDir);
    vec3 L2 = normalize(uFillDir);
    vec3 albedo = vColor;
    float rough = uSurface.x, metal = uSurface.y;
    if (uSurface.z > 2.5) {
        albedo *= texture2D(uFinish, gl_TexCoord[0].xy).rgb;
    } else if (uSurface.z > 0.5 && uGrain < 0.04) {
        vec2 patina = texture2D(uFinish, gl_TexCoord[0].xy * 2.0).rg;
        rough = clamp(rough + 0.28*(patina.x-0.61) + patina.y*0.15,0.06,1.0);
        albedo *= 0.92 + 0.13*patina.x;
        if (uSurface.z > 1.5) albedo += vec3(0.09)*patina.y;
    }

    // For rocky asteroids (uGrain > 0.04): analytic 3D FBM color + micro-bump normal!
    if (uGrain > 0.04) {
        vec3 p = vObjPos * 5.2;
        float n0 = fbm3(p);
        float nx = fbm3(p + vec3(0.08, 0.0, 0.0)) - n0;
        float ny = fbm3(p + vec3(0.0, 0.08, 0.0)) - n0;
        float nz = fbm3(p + vec3(0.0, 0.0, 0.08)) - n0;
        vec3 bump = vec3(nx, ny, nz) * 3.8;
        N = normalize(N - normalize(gl_NormalMatrix * (bump + vec3(0.00001))) * min(length(bump),0.7) * 0.42);
        float strata = fbm3(vObjPos * 2.4 + vec3(1.2, -0.7, 0.5));
        albedo *= mix(0.58, 1.32, clamp(n0 * 0.68 + strata * 0.32, 0.0, 1.0));
        // Subtle dust-crevice darkening
        albedo *= (0.76 + 0.44 * smoothstep(0.25, 0.78, n0));
    } else if (uGrain > 0.005) {
        float g = (snoise3(vObjPos * 12.0) - 0.5) * uGrain * 1.6;
        albedo = clamp(albedo + vec3(g), 0.0, 1.0);
    }

    albedo=clamp(albedo,0.,1.);
    rough=clamp(rough,.09,1.);
    float a2=rough*rough*rough*rough;
    vec3 f0=mix(vec3(.04),albedo,metal);
    vec3 R=reflect(-V,N);
    float nv=clamp(dot(N,V),0.,1.);
    // Analytic approximation of diffuse irradiance and rough sky reflection.
    vec3 sky=mix(vec3(.028,.039,.065),vec3(.39,.55,.81),
                 .5+.5*dot(R,L2)*(1.-rough));
    sky+=vec3(.92,.77,.58)*pow(max(dot(R,L1),0.),mix(70.,3.,rough))*(1.-rough);
    float shadow=1.;
    if(uEnd>0.){
        vec3 start=-vViewPos+N*.003;
        Hit h,blocker;
        if(dot(N,L1)>0. && intersectScene(start,L1,true,blocker))shadow=.025;
        if(rough<.72){
            vec3 ray=R,weight=vec3(1.),lit=vec3(0.);
            for(int i=0;i<6;i++){
                if(float(i)>=uBounces)break;
                if(!intersectScene(start,ray,false,h)){
                    lit+=weight*(i==0?sky:mix(vec3(.03,.04,.07),vec3(.39,.55,.81),.5+.5*dot(ray,L2)));
                    break;
                }
                start+=h.t*ray+h.n*.003;
                vec3 f=mix(vec3(.04),h.base,h.metal);
                vec3 light=h.emission+.12*h.base*(1.-h.metal);
                if(dot(h.n,L1)>0. && !intersectScene(start,L1,true,blocker))
                    light+=vec3(3.6,3.28,2.95)*directLight(h.n,-ray,L1,h.base,f,h.metal,pow(h.rough,4.));
                lit+=weight*light;
                weight*=schlick(f,dot(-ray,h.n))*(1.-h.rough*h.rough);
                if(max(weight.r,max(weight.g,weight.b))<.015)break;
                ray=reflect(ray,h.n);
            }
            sky=mix(lit,sky,rough*rough);
        }
    }
    vec3 F=f0+(max(vec3(1.-rough),f0)-f0)*pow(1.-nv,5.);
    vec2 integrated=texture2D(uBRDF,vec2(nv,rough)).rg;
    vec3 ambient=(1.-F)*(1.-metal)*albedo*vec3(.11,.15,.22)+sky*(f0*integrated.x+integrated.y);
    vec3 col=ambient+uEmissive
        +shadow*vec3(3.6,3.28,2.95)*directLight(N,V,L1,albedo,f0,metal,a2)
        +vec3(.72,1.02,1.52)*directLight(N,V,L2,albedo,f0,metal,a2);
    gl_FragColor=vec4(linearToDisplay(col),1.);
}
)";
static const char* kMeshFS=meshSource.c_str();

// 2) Deep-Space Galactic Skybox Dome Shader
static const char* kSkyVS = R"(
#version 120
varying vec3 vDir;
void main() {
    vDir = gl_Vertex.xyz;
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}
)";

static const char* kSkyFS = R"(
#version 120
uniform vec3 uSunDir;
varying vec3 vDir;

float hash(vec3 p) {
    p = fract(p * 0.3183099 + vec3(0.1, 0.2, 0.3));
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float noise(vec3 x) {
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(
        mix(mix(hash(i+vec3(0,0,0)), hash(i+vec3(1,0,0)), f.x),
            mix(hash(i+vec3(0,1,0)), hash(i+vec3(1,1,0)), f.x), f.y),
        mix(mix(hash(i+vec3(0,0,1)), hash(i+vec3(1,0,1)), f.x),
            mix(hash(i+vec3(0,1,1)), hash(i+vec3(1,1,1)), f.x), f.y), f.z);
}
float fbm(vec3 p) {
    float v = 0.0, a = 0.5;
    for (int i = 0; i < 4; ++i) { v += a * noise(p); p *= 2.08; a *= 0.5; }
    return v;
}
void main() {
    vec3 d = normalize(vDir);
    vec3 col = vec3(0.008, 0.012, 0.022);
    float planeDist = abs(d.y * 0.86 + d.x * 0.36 - d.z * 0.35);
    float band = exp(-planeDist * planeDist * 10.0);
    float n1 = fbm(d * 3.8);
    float n2 = fbm(d * 8.5 + vec3(2.1, -1.3, 4.7));
    float dustRift = smoothstep(0.32, 0.72, n2);
    vec3 mw = mix(vec3(0.038, 0.058, 0.098), vec3(0.075, 0.056, 0.044), n1 * 0.65) * band * (0.45 + 0.85 * n1);
    mw *= (1.0 - 0.58 * dustRift * band);
    col += mw;
    float wisp = fbm(d * 2.4 + vec3(-3.0, 1.5, 2.2));
    col += vec3(0.020, 0.030, 0.048) * smoothstep(0.55, 0.92, wisp) * 0.50;
    float sDot = max(dot(d, normalize(uSunDir)), 0.0);
    // Broad interstellar haze only. Resolved stars have world positions.
    col += vec3(0.018, 0.016, 0.014) * pow(sDot, 12.0);
    gl_FragColor = vec4(col, 1.0);
}
)";

// 3) Soft Volumetric Glow Sprite Shader
static const char* kGlowVS = R"(
#version 120
varying vec2 vUv;
varying vec4 vColor;
void main() {
    vUv = gl_MultiTexCoord0.xy;
    vColor = gl_Color;
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}
)";

static const char* kGlowFS = R"(
#version 120
varying vec2 vUv;
varying vec4 vColor;
void main() {
    vec2 p = vUv * 2.0 - 1.0;
    float r2 = dot(p, p);
    if (r2 > 1.0) discard;
    float fall = exp(-r2 * 5.2) * (1.0 - r2);
    float power=vColor.a*fall;
    gl_FragColor = vec4(vColor.rgb, power/(1.0+1.15*power));
}
)";

// 4) Procedural Planetary Surface & Atmosphere Shader
static const char* kPlanetVS = R"(
#version 120
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vLocalDir;
void main() {
    vLocalDir = normalize(gl_Vertex.xyz);
    vNormal = normalize(gl_NormalMatrix * gl_Normal);
    vec4 mvPos = gl_ModelViewMatrix * gl_Vertex;
    vViewPos = -mvPos.xyz;
    gl_Position = gl_ProjectionMatrix * mvPos;
}
)";

static const char* kPlanetFS = R"(
#version 120
uniform vec3 uKeyDir;
uniform vec3 uDustNormal;
uniform float uPlanetType;
uniform float uVisible;
uniform float uSeed;
uniform float uTime;
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vLocalDir;

float hash(vec3 p) {
    p = fract(p * 0.3183099 + vec3(0.11, 0.23, 0.37));
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float noise(vec3 x) {
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(
        mix(mix(hash(i+vec3(0,0,0)), hash(i+vec3(1,0,0)), f.x),
            mix(hash(i+vec3(0,1,0)), hash(i+vec3(1,1,0)), f.x), f.y),
        mix(mix(hash(i+vec3(0,0,1)), hash(i+vec3(1,0,1)), f.x),
            mix(hash(i+vec3(0,1,1)), hash(i+vec3(1,1,1)), f.x), f.y), f.z);
}
float fbm(vec3 p) {
    float v = 0.0, a = 0.5;
    for (int i = 0; i < 5; ++i) { v += a * noise(p); p *= 2.06; a *= 0.5; }
    return v;
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(vViewPos);
    vec3 L = normalize(uKeyDir);
    vec3 p = normalize(vLocalDir);
    float ndl = max(dot(N, L), 0.0);
    if(dot(uDustNormal,uDustNormal)>.5 && abs(dot(L,uDustNormal))>1.e-5){
        float t=-dot(N,uDustNormal)/dot(L,uDustNormal);
        float f=(length(N+t*L)-1.32)/.93;
        if(t>0. && f>0. && f<1.){
            float bands=.54+.26*sin(f*22.)+.16*sin(f*46.+1.1)+.08*cos(f*70.);
            float gaps=(.14+.86*smoothstep(.012,.045,abs(f-.58)))*(.35+.65*smoothstep(.008,.028,abs(f-.84)));
            ndl*=1.-.78*clamp(bands*gaps*smoothstep(0.,.10,f)*(1.-smoothstep(.88,1.,f)),0.,1.);
        }
    }
    float fresnel = pow(1.0 - max(dot(N, V), 0.0), 3.0);

    vec3 albedo = vec3(0.45);
    float specAmt = 0.06;
    vec3 atmoColor = vec3(0.0);

    if (uPlanetType < 0.5) {
        // Terrestrial Rocky Planet (TERRAN-I)
        float h = fbm(p * 3.1 + vec3(uSeed, uSeed * 0.5, -uSeed * 0.3));
        float detail = fbm(p * 12.0 + vec3(-uSeed, 2.3, 1.1));
        float lat = abs(p.y);
        if (h < 0.49) {
            float depth = clamp((0.49 - h) * 4.2, 0.0, 1.0);
            albedo = mix(vec3(0.09, 0.28, 0.42), vec3(0.03, 0.09, 0.19), depth);
            specAmt = 0.65;
        } else {
            float elev = clamp((h - 0.49) * 3.2 + (detail - 0.5) * 0.25, 0.0, 1.0);
            albedo = mix(vec3(0.44, 0.42, 0.30), vec3(0.18, 0.30, 0.18), smoothstep(0.0, 0.18, elev));
            albedo = mix(albedo, vec3(0.38, 0.35, 0.32), smoothstep(0.36, 0.72, elev));
            albedo = mix(albedo, vec3(0.84, 0.87, 0.90), smoothstep(0.75, 0.94, elev));
        }
        albedo = mix(albedo, vec3(0.82, 0.86, 0.90), smoothstep(0.72, 0.88, lat + (h - 0.5) * 0.18));
        float cloudMask = smoothstep(0.54, 0.78, fbm(p * 4.6 + vec3(uTime * 0.008, 1.7, -uTime * 0.005)));
        albedo = mix(albedo, vec3(0.88, 0.90, 0.92), cloudMask * 0.68);
        specAmt = mix(specAmt, 0.04, cloudMask);
        atmoColor = vec3(0.28, 0.56, 0.96) * fresnel * (0.28 + 0.82 * ndl);
    } else if (uPlanetType < 1.5) {
        // Cratered Arid / Icy / Moon
        float h = fbm(p * 4.4 + vec3(uSeed, 0.7, -uSeed));
        float cr = smoothstep(0.34, 0.68, fbm(p * 11.5 + vec3(2.1, uSeed, 0.3)));
        if (uSeed > 30.0) {
            albedo = mix(vec3(0.32, 0.46, 0.60), vec3(0.76, 0.86, 0.94), h * 0.7 + cr * 0.3);
            float fissure = abs(fbm(p*8.0+vec3(cr, h, uSeed))-0.46);
            albedo *= 0.64+0.36*smoothstep(0.0,0.023+fwidth(fissure),fissure);
            specAmt = 0.25;
            atmoColor = vec3(0.35, 0.70, 0.98) * fresnel * ndl * 0.45;
        } else {
            vec3 baseA = (uSeed > 15.0) ? vec3(0.48, 0.32, 0.22) : vec3(0.38, 0.37, 0.36);
            vec3 baseB = (uSeed > 15.0) ? vec3(0.24, 0.18, 0.14) : vec3(0.22, 0.22, 0.23);
            albedo = mix(baseB, baseA, h * 0.7 + cr * 0.3);
            atmoColor = (uSeed > 15.0) ? vec3(0.65, 0.38, 0.22) * fresnel * ndl * 0.32 : vec3(0.0);
        }
    } else {
        // Banded Gas Giant (BOREAS-III / UMBRA-II)
        float turb = fbm(p * 4.8 + vec3(uSeed, uTime * 0.005, 1.2));
        float yWarp = p.y * 11.5 + (turb - 0.5) * 2.1;
        yWarp += 0.22*sin(8.0*yWarp+6.0*turb)+0.085*sin(17.0*yWarp);
        float b1 = 0.5 + 0.5 * sin(yWarp);
        float b2 = 0.5 + 0.5 * cos(yWarp * 1.9 + turb * 2.2);
        if (uSeed > 12.0) {
            albedo = mix(vec3(0.16, 0.26, 0.42), vec3(0.38, 0.56, 0.76), b1);
            albedo = mix(albedo, vec3(0.62, 0.76, 0.88), b2 * 0.42);
            atmoColor = vec3(0.35, 0.62, 0.95) * fresnel * (0.24 + 0.65 * ndl);
        } else {
            albedo = mix(vec3(0.46, 0.39, 0.32), vec3(0.70, 0.59, 0.44), b1);
            albedo = mix(albedo, vec3(0.30, 0.35, 0.42), b2 * 0.46);
            atmoColor = vec3(0.55, 0.62, 0.78) * fresnel * (0.20 + 0.65 * ndl);
        }
    }

    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 36.0) * specAmt * ndl;
    vec3 col = albedo * vec3(0.032, 0.042, 0.068) + albedo * vec3(1.18, 1.12, 1.02) * ndl + vec3(spec) + atmoColor;
    if(dot(N,V)<=0.0)discard;
    col=max(col*0.68,vec3(0.0));
    col=clamp((col*(2.51*col+0.03))/(col*(2.43*col+0.59)+0.14),0.0,1.0);
    gl_FragColor=vec4(mix(12.92*col,1.055*pow(col,vec3(1.0/2.4))-0.055,step(vec3(0.0031308),col)),uVisible);
}
)";

// 5) LIVING Animated Plasma Star Photosphere Shader (domain-warped multi-scale convection!)
static const char* kStarVS = R"(
#version 120
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vLocalDir;
void main() {
    vLocalDir = normalize(gl_Vertex.xyz);
    vNormal = normalize(gl_NormalMatrix * gl_Normal);
    vec4 mvPos = gl_ModelViewMatrix * gl_Vertex;
    vViewPos = -mvPos.xyz;
    gl_Position = gl_ProjectionMatrix * mvPos;
}
)";

static const char* kStarFS = R"(
#version 120
uniform vec3 uStarColor;
uniform float uTime;
uniform float uQuality;
uniform float uVisible;
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vLocalDir;

float hash(vec3 p) {
    p = fract(p * 0.3183099 + vec3(0.1, 0.2, 0.3));
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float noise(vec3 x) {
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(
        mix(mix(hash(i+vec3(0,0,0)), hash(i+vec3(1,0,0)), f.x),
            mix(hash(i+vec3(0,1,0)), hash(i+vec3(1,1,0)), f.x), f.y),
        mix(mix(hash(i+vec3(0,0,1)), hash(i+vec3(1,0,1)), f.x),
            mix(hash(i+vec3(0,1,1)), hash(i+vec3(1,1,1)), f.x), f.y), f.z);
}
float fbm(vec3 p) {
    float v = 0.0, a = 0.5;
    int oct = (uQuality < 0.5) ? 2 : ((uQuality < 1.5) ? 3 : 5);
    for (int i = 0; i < 5; ++i) {
        if (i >= oct) break;
        v += a * noise(p); p *= 2.12; a *= 0.5;
    }
    return v;
}
void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(vViewPos);
    vec3 p = normalize(vLocalDir);
    float ndv = max(dot(N, V), 0.0);

    // Two counter-flowing domain-warped boiling plasma layers across the ENTIRE sphere
    float t = uTime * 0.44;
    vec3 warpA = vec3(
        fbm(p * 3.1 + vec3(t * 0.55, -t * 0.36, t * 0.24)),
        fbm(p * 3.3 + vec3(-t * 0.42, t * 0.48, -t * 0.31)),
        fbm(p * 2.9 + vec3(t * 0.30, t * 0.38, -t * 0.49))
    );
    vec3 warpB = vec3(
        fbm(p * 2.7 - vec3(t * 0.32, t * 0.44, -t * 0.28)),
        fbm(p * 3.0 + vec3(t * 0.39, -t * 0.26, t * 0.41)),
        fbm(p * 2.8 - vec3(-t * 0.35, t * 0.33, t * 0.37))
    );
    float granLarge = fbm(p * 4.4 + warpA * 1.65 + vec3(0.0, t * 0.22, -t * 0.14));
    float granFine  = fbm(p * 9.8 - warpB * 1.95 - vec3(t * 0.36, 0.0, t * 0.26));
    float plasma = granLarge * 0.60 + granFine * 0.48;
    if(uQuality>0.5){
        float lane = noise(p*39.0 + warpA*3.1 - warpB*2.8 + vec3(t,-t,0.3*t));
        float resolved = 1.0-smoothstep(0.18,0.9,length(fwidth(p))*39.0);
        plasma += (lane-0.5)*resolved*0.22;
        if(uQuality>1.5) plasma += 0.08*resolved*(noise(p*90.0+warpB*4.0-t)-0.5);
    }
    plasma = clamp(plasma,0.0,1.0);

    // Evolving dark magnetic sunspots & bright active plages
    float spots = smoothstep(0.28, 0.48, fbm(p * 3.6 + warpA * 0.55 + vec3(t * 0.14, -t * 0.10, 1.7)));
    if(ndv<=0.0)discard;
    float heat=smoothstep(0.25,0.78,plasma);
    vec3 tint=uStarColor*uStarColor;
    vec3 col=mix(tint*0.16,mix(tint,vec3(1.0),0.24)*1.48,heat);
    col*=(0.56+0.44*sqrt(ndv))*(0.50+0.50*spots);
    // Match the ACES approximation and sRGB transfer in linearToDisplay.
    col=clamp((col*(2.51*col+0.03))/(col*(2.43*col+0.59)+0.14),0.0,1.0);
    gl_FragColor=vec4(mix(12.92*col,1.055*pow(col,vec3(1.0/2.4))-0.055,step(vec3(0.0031308),col)),uVisible);
}
)";

// 6) 3D Volumetric Animated Solar Corona Shell Shader
static const char* kCoronaVS = R"(
#version 120
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vLocalDir;
void main() {
    vLocalDir = normalize(gl_Vertex.xyz);
    vNormal = normalize(gl_NormalMatrix * gl_Normal);
    vec4 mvPos = gl_ModelViewMatrix * gl_Vertex;
    vViewPos = -mvPos.xyz;
    gl_Position = gl_ProjectionMatrix * mvPos;
}
)";

static const char* kCoronaFS = R"(
#version 120
uniform vec3 uStarColor;
uniform float uTime;
varying vec3 vNormal;
varying vec3 vViewPos;
varying vec3 vLocalDir;

float hash(vec3 p) {
    p = fract(p * 0.3183099 + vec3(0.1, 0.2, 0.3));
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float noise(vec3 x) {
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(
        mix(mix(hash(i+vec3(0,0,0)), hash(i+vec3(1,0,0)), f.x),
            mix(hash(i+vec3(0,1,0)), hash(i+vec3(1,1,0)), f.x), f.y),
        mix(mix(hash(i+vec3(0,0,1)), hash(i+vec3(1,0,1)), f.x),
            mix(hash(i+vec3(0,1,1)), hash(i+vec3(1,1,1)), f.x), f.y), f.z);
}
void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(vViewPos);
    float ndv = max(dot(N, V), 0.0);
    // Softly fade to ZERO at the outer shell rim (no hard glass-bubble edge!)
    float inner = pow(ndv, 1.35);
    float outerFade = smoothstep(0.0, 0.58, ndv);
    float stream = noise(vLocalDir * 7.2 + vec3(uTime * 0.28, -uTime * 0.22, uTime * 0.18));
    float prominence = smoothstep(0.38, 0.86, stream);
    float filaments = noise(vLocalDir*23.0+vec3(stream*3.0,uTime*0.35,0.0));
    float alpha = inner * outerFade * (1.0-smoothstep(0.51,0.70,ndv))
                * (0.18 + prominence*(0.30+0.56*filaments));
    vec3 col = uStarColor * (0.82+0.18*prominence);
    gl_FragColor = vec4(col, alpha/(1.0+2.6*alpha));
}
)";

// 7) Procedural Multi-Band Planetary Ring Shader (with Cassini divisions & planet shadow!)
static const char* kRingVS = R"(
#version 120
varying vec3 vLocalPos;
void main() {
    vLocalPos = gl_Vertex.xyz;
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}
)";

static const char* kRingFS = R"(
#version 120
uniform float uInnerR;
uniform float uOuterR;
uniform vec3 uSunLocalDir;
uniform float uVisible;
uniform float uPlanetR;
uniform vec3 uRingTint;
varying vec3 vLocalPos;

void main() {
    float r = length(vLocalPos.xz);
    float t = clamp((r - uInnerR) / max(0.01, uOuterR - uInnerR), 0.0, 1.0);
    if (t <= 0.01 || t >= 0.99) discard;

    // Smooth anti-aliased multi-band icy/dusty ringlets (no flat-angle moire grid!)
    float bands = 0.54 + 0.26 * sin(t * 22.0) + 0.16 * sin(t * 46.0 + 1.1) + 0.08 * cos(t * 70.0);
    float cassini = 1.0 - (1.-smoothstep(0.012, 0.045, abs(t - 0.58))) * 0.86;
    float encke   = 1.0 - (1.-smoothstep(0.008, 0.028, abs(t - 0.84))) * 0.65;
    float edgeFade = smoothstep(0.0, 0.10, t) * (1.-smoothstep(0.88, 1.0, t));
    float density = clamp(bands * cassini * encke * edgeFade, 0.0, 1.0);

    // Analytic planet shadow cast across the night-side ring segment
    vec3 L = normalize(uSunLocalDir);
    float proj = dot(vLocalPos, L);
    float shadow = 1.0;
    if (proj < 0.0) {
        vec3 perp = vLocalPos - L * proj;
        float dAxis = length(perp);
        shadow = smoothstep(uPlanetR * 0.92, uPlanetR * 1.08, dAxis);
    }

    vec3 col = mix(uRingTint * 0.62, uRingTint * 1.16, bands) * (0.14 + 0.86 * shadow);
    gl_FragColor = vec4(col, density * 0.78 * uVisible);
}
)";
