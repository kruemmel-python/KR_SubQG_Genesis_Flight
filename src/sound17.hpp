#pragma once
#include <chrono>
#include "music17.hpp"
// SDL locks its stream during the callback. The simulation only updates short
// voice descriptors under the same lock. All PCM is resident before playback.
struct FlightAudio {
    Music17 music;
    bool quiet=false;
    enum Id {Core,Drive,Bay,Zap,Glass,Warp,Dock,Click,Accept,Deny,Scan,Ping,Latch,Shutter,Pulse,
             Ion,Launch,Detonate,Hull,Reward,Mount,Jump,Alert,Lock,Research,Panel,Count};
    static constexpr int hz=32000;
    static constexpr const char* names[]={"core","drive","bay","zap","glass","warp","dock","click","accept","deny","scan","ping","latch","shutter","pulse","ion","launch","detonate","hull","reward","mount","jump","alert","lock","research","panel"};
    static_assert(sizeof(names)/sizeof(names[0])==Count);
    struct Voice {int id=-1;double pos=0;float speed=1,gain=0,pan=0;};
    std::array<std::vector<float>,Count> bank;
    std::array<Voice,28> voices{};
    Uint64 next[Count]{},frames=0;
    float target[3]{},pitch[3]{1,1,1},master=.65f,output=0;
    int level=70;bool mute=false,active=false,focused=true;
    fs::path config;
    SDL_AudioStream* stream=nullptr;
    struct Guard{
        SDL_AudioStream* s;
        explicit Guard(SDL_AudioStream* v):s(v){if(s)SDL_LockAudioStream(s);}
        ~Guard(){if(s)SDL_UnlockAudioStream(s);}
    };
    std::vector<Sint16> tape;
    size_t written=0;
    fs::path take;
    void record(const fs::path& root){
        take=root/"photos"/("mix-"+std::to_string(std::chrono::system_clock::now().time_since_epoch().count())+".s16le");
        tape.resize(hz*2*45);
    }
    void stop(){
        if(stream)SDL_DestroyAudioStream(stream);
        stream=nullptr;active=false;
        if(written){
            std::error_code ec;fs::create_directories(take.parent_path(),ec);
            std::ofstream(take,std::ios::binary).write((const char*)tape.data(),written*sizeof(Sint16));
            written=0;
        }
    }
    bool load(const fs::path& root){
        int count=0;
        for(int i=0;i<Count;i++){
            auto path=root/"assets"/"exported"/"fx"/(std::string(names[i])+".wav");
            std::ifstream in(path,std::ios::binary|std::ios::ate);
            auto length=in.tellg();
            if(length<44||length>1024*1024)continue;
            std::vector<char> bytes(static_cast<size_t>(length));
            in.seekg(0);if(!in.read(bytes.data(),length))continue;
            SDL_AudioSpec format{};Uint8* pcm=nullptr;Uint32 size=0;
            if(!SDL_LoadWAV_IO(SDL_IOFromConstMem(bytes.data(),bytes.size()),true,&format,&pcm,&size))continue;
            if(format.channels==1&&format.freq==hz&&format.format==SDL_AUDIO_S16LE&&size>64){
                auto* samples=reinterpret_cast<Sint16*>(pcm);
                auto& b=bank[i];b.resize(size/2);
                for(size_t n=0;n<b.size();n++)b[n]=samples[n]/32768.f;
                ++count;
            }
            SDL_free(pcm);
        }
        for(int i=0;i<3;i++)if(!bank[i].empty())voices[i].id=i;
        std::cout<<"FX loaded "<<count<<"/"<<Count<<" mono 32 kHz\n";
        return count==Count;
    }
    void render(float* dst,int n){
        std::fill_n(dst,2*n,0.f);
        for(int i=0;i<int(voices.size());++i){
            auto& v=voices[i];if(v.id<0)continue;
            const auto& b=bank[v.id];
            float l=std::sqrt(1.f-v.pan),r=std::sqrt(1.f+v.pan);
            for(int j=0;j<n;++j){
                if(i<3){
                    v.gain+=(target[i]-v.gain)*.00046f;
                    v.speed+=(pitch[i]-v.speed)*.0004f;
                }
                size_t k=size_t(v.pos);
                float y=b[k],z=k+1<b.size()?b[k+1]:i<3?b.front():0;
                float a=(y+(z-y)*float(v.pos-k))*v.gain;
                dst[j*2]+=l*a;dst[j*2+1]+=r*a;
                v.pos+=v.speed;
                if(v.pos>=b.size()){
                    if(i>=3){v.id=-1;break;}
                    v.pos-=b.size();
                }
            }
        }
        for(int j=0;j<n*2;j++)dst[j]*=master;
        music.mix(dst,n);
        for(int j=0;j<n;j++){
            output+=((focused&&!quiet?1.f:0.f)-output)*.003f;
            for(int ch=0;ch<2;ch++){
                float& x=dst[2*j+ch];x*=output;
                x=x/std::sqrt(1.f+x*x);
                if(written<tape.size())tape[written++]=Sint16(x*32767.f);
            }
        }
        frames+=n;
    }
    static void SDLCALL fill(void* ptr,SDL_AudioStream* s,int bytes,int){
        float temp[1024];
        while(bytes>0){
            int n=std::min(512,(bytes+7)/8);
            static_cast<FlightAudio*>(ptr)->render(temp,n);
            if(!SDL_PutAudioStreamData(s,temp,n*8))return;
            bytes-=n*8;
        }
    }
    bool start(const fs::path& root){
        load(root);
        music.load(root);
        config=root/"saves"/"sound17.cfg";
        int value;bool silent;
        if(std::ifstream(config)>>value>>silent){level=std::clamp(value,0,100);mute=silent;}
        quiet=mute;master=level*.01f;
        SDL_AudioSpec spec{SDL_AUDIO_F32,2,hz};
        if(SDL_InitSubSystem(SDL_INIT_AUDIO))stream=SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&spec,fill,this);
        if(!stream||!SDL_ResumeAudioStreamDevice(stream)){
            std::cerr<<"FX disabled: "<<SDL_GetError()<<"\n";stop();return false;
        }
        active=true;
        std::cout<<"FX stereo device "<<SDL_GetCurrentAudioDriver()<<"\n";
        return true;
    }
    std::string volume(int step){
        if(!active)return "Kein Audiogerät";
        if(!step)mute=!mute;
        else {mute=false;level=std::clamp(level+step,0,100);}
        {Guard guard(stream);quiet=mute;master=level*.01f;}
        std::error_code ec;fs::create_directories(config.parent_path(),ec);
        std::ofstream(config)<<level<<" "<<mute;
        return mute?"Ton aus":"Effekte "+std::to_string(level)+" %";
    }
    void play(Id id,float gain=.4f,float speed=1.f,float pan=0.f,int gap=60){
        if(!active||bank[id].empty())return;
        Guard guard(stream);
        if(frames<next[id]||!focused||quiet||master==0)return;
        next[id]=frames+hz*gap/1000;
        Voice* free=nullptr;
        for(size_t i=3;i<voices.size();i++){
            auto& v=voices[i];
            if(v.id<0){free=&v;break;}
            if(!free||v.gain<free->gain)free=&v;
        }
        if(free&&(free->id<0||free->gain<gain))*free={id,0,speed,gain,std::clamp(pan,-.88f,.88f)};
    }
    void scene(bool focus,bool menu,bool docked,bool pause,float power,bool boost,int hull,int group=0){
        if(!active)return;
        Guard guard(stream);
        focused=focus;
        if(music.context!=group)music.select(group);
        target[0]=menu?.055f:docked?.02f:pause?.035f:.105f;
        target[1]=menu||docked||pause?0.f:std::min(1.f,power)*(boost?.34f:.205f);
        target[2]=docked?.16f:menu?.055f:0.f;
        float ratio=hull==1?1.18f:hull==2?.85f:hull==3?.7f:1.f;
        pitch[0]=ratio*(1+.09f*power);
        pitch[1]=ratio*(.72f+.47f*power+(boost?.38f:0));
    }
    bool test(const fs::path& root){
        if(!load(root))return false;
        active=true;float buf[1024];double left=0,right=0;
        for(int i=3;i<Count;i++){
            play(Id(i),.5f,1,-.7f);
            double energy=0;
            for(size_t k=0;k<bank[i].size();k+=512){
                render(buf,512);
                for(int j=0;j<1024;j+=2){
                    if(!std::isfinite(buf[j])||std::abs(buf[j])>1)return false;
                    energy+=buf[j]*buf[j];right+=buf[j+1]*buf[j+1];
                }
            }
            if(energy<.001)return false;
            left+=energy;
        }
        if(left<right*4)return false;
        scene(true,false,false,false,1,true,1);
        for(int i=0;i<400;i++){play(Detonate,.8f,1,0,0);render(buf,512);
            for(float x:buf)if(!std::isfinite(x)||std::abs(x)>1)return false;}
        scene(false,true,false,false,0,false,0);
        for(int i=0;i<20;i++)render(buf,512);
        for(float x:buf)if(std::abs(x)>.001)return false;
        std::cout<<"FX_TEST PASS all cues, stereo, looping, voice cap, limiter, focus fade\n";
        return true;
    }
};
static FlightAudio fx;
