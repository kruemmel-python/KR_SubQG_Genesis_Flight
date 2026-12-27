#pragma once
// Owned by FlightAudio. Callback data is changed under its stream lock.
struct Music17 {
    static constexpr int rate=32000;
    static constexpr const char* file[6]={"Orbital_Engagement","Orbital_Engagement_1","Radar_Lock_Engaged","Radar_Lock_Engaged_1","Vector_Strike","Vector_Strike_1"};
    static constexpr const char* label[6]={"Orbital Engagement  1","Orbital Engagement  2","Radar Lock Engaged  1","Radar Lock Engaged  2","Vector Strike  1","Vector Strike  2"};
    struct Track {std::vector<Sint16> samples;size_t pos=0;float fade=0;};
    Track tracks[6];
    int pair[3]{0,2,4};
    int manual=-1,context=0,current=-1,level=35;
    float gain=0;
    fs::path config;
    int choose()const{
        int i=manual>=0?manual:pair[context];
        if(!tracks[i].samples.empty())return i;
        if(manual<0&&!tracks[i^1].samples.empty())return i^1;
        return -1;
    }
    void select(int group){
        context=group;
        current=choose();
    }
    bool load(const fs::path& root){
        config=root/"saves"/"music17.cfg";
        int m,v;
        if(std::ifstream(config)>>m>>v&&m>=-1&&m<6&&v>=0&&v<=100){level=v;manual=m;}
        int count=0;
        for(int i=0;i<6;i++){
            auto path=root/"assets"/"exported"/"music"/(std::string(file[i])+".wav");
            std::ifstream in(path,std::ios::binary|std::ios::ate);
            auto n=in.tellg();
            if(n<44||n>32*1024*1024)continue;
            std::vector<char> data(static_cast<size_t>(n));in.seekg(0);
            if(!in.read(data.data(),n))continue;
            SDL_AudioSpec format{};Uint8* pcm=nullptr;Uint32 size=0;
            if(!SDL_LoadWAV_IO(SDL_IOFromConstMem(data.data(),data.size()),true,&format,&pcm,&size))continue;
            if(format.format==SDL_AUDIO_S16LE&&format.channels==2&&format.freq==rate&&size>rate*8&&size%4==0){
                auto* src=reinterpret_cast<Sint16*>(pcm);
                tracks[i].samples.assign(src,src+size/2);
                count++;
            }
            SDL_free(pcm);
        }
        if(manual>=0&&tracks[manual].samples.empty())manual=-1;
        select(0);
        std::cout<<"MUSIC loaded "<<count<<"/6 stereo 32 kHz\n";
        return count==6;
    }
    void save()const{
        std::error_code ec;fs::create_directories(config.parent_path(),ec);
        std::ofstream(config)<<manual<<" "<<level;
    }
    void mix(float* out,int n){
        if(current<0)return;
        constexpr float step=1.f/rate;
        for(int f=0;f<n;f++){
            auto& now=tracks[current];
            if(manual<0&&now.samples.size()-now.pos<=rate*2&&!tracks[current^1].samples.empty()){
                pair[context]=current^1;
                current=pair[context];
            }
            gain+=(level*.01f-gain)*.0015f;
            for(int i=0;i<6;i++){
                auto& t=tracks[i];
                if(i!=current&&t.fade<=0)continue;
                t.fade=std::clamp(t.fade+(i==current?step:-step),0.f,1.f);
                float g=t.fade*gain/32768.f;
                out[2*f]+=t.samples[t.pos++]*g;
                out[2*f+1]+=t.samples[t.pos++]*g;
                if(t.pos>=t.samples.size()){
                    t.pos=0;
                    if(i!=current)t.fade=0;
                }
            }
        }
    }
    bool test(const fs::path& root){
        if(!load(root))return false;
        manual=-1;level=35;
        float b[1024];
        auto run=[&](){
            double e=0;
            for(int j=0;j<135;j++){
                std::fill_n(b,1024,0.f);mix(b,512);
                for(float s:b){if(!std::isfinite(s))return false;e+=s*s;}
            }
            return e>1.;
        };
        for(int c=0;c<3;c++){
            select(c);
            if(current!=2*c||!run())return false;
            for(int i=0;i<2;i++){
                auto& t=tracks[current];t.pos=t.samples.size()-2*rate;
                if(!run()||current!=2*c+1-i||t.fade!=0)return false;
            }
        }
        for(int i=0;i<6;i++){
            manual=i;select((i+1)%3);if(!run()||current!=i)return false;
            tracks[i].pos=tracks[i].samples.size()-4;
            if(!run()||current!=i)return false;
        }
        manual=-1;select(1);if(current!=pair[1])return false;
        std::cout<<"MUSIC_TEST PASS all pairs, transitions, manual repeat, auto resume\n";
        return true;
    }
};
