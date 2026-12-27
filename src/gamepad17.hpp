// SDL3 standard layout. Keep button edges separate from sampled flight axes.
struct Gamepad17 {
    SDL_Gamepad* dev=nullptr;
    SDL_JoystickID testId=0;
    bool enabled=false,armed=false,modifier=false;
    bool startHeld=false,helpUsed=false,backUsed=false;
    bool leftHeld=false,rightHeld=false;
    void resetButtons(){leftHeld=rightHeld=armed=modifier=startHeld=helpUsed=backUsed=false;}
    enum Page { Flight, Menu, Orders, Chart, Hangar, Photo, Radio, Trade };
    bool nintendo() const {
        return dev&&SDL_GetGamepadButtonLabel(dev,SDL_GAMEPAD_BUTTON_SOUTH)==SDL_GAMEPAD_BUTTON_LABEL_B;
    }
    bool rockCandy=false;
    void close(){
        rockCandy=false;
        if(dev)SDL_CloseGamepad(dev);
        dev=nullptr;resetButtons();
    }
    void refresh(){
        if(!enabled)return;
        if(dev&&SDL_GamepadConnected(dev))return;
        close();
        int n=0;
        auto list=SDL_GetGamepads(&n);
        for(int i=0;i<n&&!dev;++i)if(!testId||testId==list[i])dev=SDL_OpenGamepad(list[i]);
        SDL_free(list);
        if(dev){
            const char* name=SDL_GetGamepadName(dev);
            rockCandy=testId||(SDL_GetGamepadVendor(dev)==0x0e6f&&SDL_GetGamepadProduct(dev)==0x0187)
                ||(name&&std::string(name).find("Rock Candy")!=std::string::npos);
            std::cout<<"GAMEPAD "<<(name?name:"unknown")<<" captureAlias="<<rockCandy<<"\n";
        }
    }
    bool init(bool testing){
        if(testing)SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
        enabled=SDL_InitSubSystem(SDL_INIT_GAMEPAD);
        if(!enabled)return false;
        if(testing){
            SDL_VirtualJoystickDesc d{};
            SDL_INIT_INTERFACE(&d);
            d.type=SDL_JOYSTICK_TYPE_GAMEPAD;d.naxes=6;d.nbuttons=16;
            d.name="Genesis Virtual Pad";
            testId=SDL_AttachVirtualJoystick(&d);
            if(!testId)return false;
        }
        refresh();
        return dev!=nullptr;
    }
    static SDL_Keycode key(Page page,int b,bool shift){
        // South, East, West, North, Back, Guide, Start, L3, R3, LB, RB, Up, Down, Left, Right
        static constexpr SDL_Keycode keys[][15]={
            {SDLK_1,SDLK_U,SDLK_L,SDLK_Z,0,0,SDLK_P,0,0,0,0,SDLK_3,SDLK_H,SDLK_Y,SDLK_M},
            {SDLK_RETURN,0,SDLK_2,0,0,0,SDLK_RETURN,0,0,0,0,SDLK_UP,SDLK_DOWN,SDLK_LEFT,SDLK_RIGHT},
            {SDLK_RETURN,SDLK_ESCAPE,SDLK_Y,SDLK_R,0,0,SDLK_ESCAPE,0,0,0,0,SDLK_UP,SDLK_DOWN,SDLK_UP,SDLK_DOWN},
            {SDLK_RETURN,SDLK_ESCAPE,SDLK_T,SDLK_N,SDLK_BACKSPACE,0,SDLK_ESCAPE,SDLK_HOME,0,SDLK_TAB,SDLK_TAB,SDLK_PLUS,SDLK_MINUS,SDLK_LEFT,SDLK_RIGHT},
            {SDLK_RETURN,SDLK_ESCAPE,SDLK_E,SDLK_X,0,0,SDLK_TAB,0,0,SDLK_A,SDLK_D,SDLK_UP,SDLK_DOWN,SDLK_LEFT,SDLK_RIGHT},
            {SDLK_F8,SDLK_ESCAPE,0,0,0,0,SDLK_ESCAPE,0,0,0,0,0,0,0,0},
            {SDLK_RETURN,SDLK_ESCAPE,0,0,0,0,SDLK_ESCAPE,0,0,0,0,SDLK_UP,SDLK_DOWN,SDLK_LEFT,SDLK_RIGHT},
            {SDLK_RETURN,SDLK_ESCAPE,SDLK_S,SDLK_T,0,0,SDLK_ESCAPE,0,0,SDLK_Q,SDLK_E,SDLK_UP,SDLK_DOWN,SDLK_LEFT,SDLK_RIGHT},
            {SDLK_B,SDLK_ESCAPE,SDLK_2,SDLK_F8,0,0,SDLK_F10,0,SDLK_6,SDLK_7,SDLK_4,SDLK_F5,SDLK_F7,SDLK_V,SDLK_N}
        };
        return b>=0&&b<15?keys[page==Flight&&shift?8:int(page)][b]:0;
    }
    void event(SDL_Event& e,Page page,bool session=false){
        if(e.type==SDL_EVENT_GAMEPAD_ADDED||e.type==SDL_EVENT_GAMEPAD_REMOVED){refresh();return;}
        if(e.type==SDL_EVENT_WINDOW_FOCUS_LOST){if(!testId)resetButtons();return;}
        if(!dev||(e.type!=SDL_EVENT_GAMEPAD_BUTTON_DOWN&&e.type!=SDL_EVENT_GAMEPAD_BUTTON_UP)
           ||e.gbutton.which!=SDL_GetGamepadID(dev))return;
        int b=e.gbutton.button;
        // The small Capture/Home pair sits next to the system buttons on this pad.
        if(rockCandy&&(page==Flight||page==Menu||modifier||startHeld)){
            if(b==SDL_GAMEPAD_BUTTON_MISC1)b=SDL_GAMEPAD_BUTTON_BACK;
            else if(b==SDL_GAMEPAD_BUTTON_GUIDE)b=SDL_GAMEPAD_BUTTON_START;
        }
        if(!testId&&!SDL_GetKeyboardFocus()){resetButtons();return;}
        const bool down=e.gbutton.down;
        if(b==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)leftHeld=down;
        if(b==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)rightHeld=down;
        bool testChord=page==Flight&&!modifier&&!startHeld&&b==SDL_GAMEPAD_BUTTON_DPAD_UP&&leftHeld&&rightHeld;
        SDL_Keycode k=0;
        if(b==SDL_GAMEPAD_BUTTON_BACK||b==SDL_GAMEPAD_BUTTON_START){
            // In flight, commit pause on release so Start can be pressed first.
            const bool start=b==SDL_GAMEPAD_BUTTON_START;
            bool& held=start?startHeld:modifier;
            if(held==down)return;
            held=down;
            if(!start&&down)backUsed=false;
            if(page!=Flight&&page!=Menu){
                startHeld=helpUsed=false;
                backUsed=true;
                if(down)k=key(page,b,false);
            }else if(startHeld&&modifier&&!helpUsed){
                helpUsed=backUsed=true;
                k=SDLK_F10;
            }else if(!down&&!helpUsed){
                if(start)k=key(page,b,false);
                else if(!backUsed)k=SDLK_F10;
            }
            if(!startHeld&&!modifier)helpUsed=false;
        }else if(down){
            if(modifier)backUsed=true;
            k=(modifier&&b==SDL_GAMEPAD_BUTTON_LEFT_STICK&&(page==Flight||page==Menu))?
                SDLK_PERIOD:key(page,b,modifier);
        }else return;
        if(page==Menu&&session&&b==SDL_GAMEPAD_BUTTON_EAST){k=SDLK_F13;}
        if(!k)return;
        e={};e.type=SDL_EVENT_KEY_DOWN;e.key.key=k;e.key.down=true;
        if(testChord)e.key.mod=SDL_Keymod(SDL_KMOD_LCTRL|SDL_KMOD_LSHIFT);
        if(page==Chart&&b==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)e.key.mod=SDL_KMOD_SHIFT;
    }
    double axis(SDL_GamepadAxis a){
        double v=SDL_GetGamepadAxis(dev,a)/32768.;
        return std::copysign(std::max(0.,(std::abs(v)-.16)/.84),v);
    }
    bool sample(Vec3& t,double& pitch,double& yaw,double& roll,bool& boost){
        if(!dev||(!testId&&!SDL_GetKeyboardFocus())){armed=false;return false;}
        double lx=axis(SDL_GAMEPAD_AXIS_LEFTX),ly=axis(SDL_GAMEPAD_AXIS_LEFTY);
        double rx=axis(SDL_GAMEPAD_AXIS_RIGHTX),ry=axis(SDL_GAMEPAD_AXIS_RIGHTY);
        bool fire=axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)>.15;
        bool fast=axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER)>.15;
        int r=int(SDL_GetGamepadButton(dev,SDL_GAMEPAD_BUTTON_LEFT_SHOULDER))-int(SDL_GetGamepadButton(dev,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER));
        int v=int(SDL_GetGamepadButton(dev,SDL_GAMEPAD_BUTTON_RIGHT_STICK))-int(SDL_GetGamepadButton(dev,SDL_GAMEPAD_BUTTON_LEFT_STICK));
        if(!armed)armed=!fire&&!fast&&!r&&!v&&!lx&&!ly&&!rx&&!ry;
        if(!armed||modifier)return false;
        auto add=[](double& n,double a){n=std::clamp(n+a,-1.,1.);};
        add(t.x,lx);add(t.z,-ly);add(t.y,v);add(pitch,-ry);add(yaw,-rx);add(roll,r);
        boost|=fast;return fire;
    }
    bool test(){
        if(!dev||!testId)return false;
        auto j=SDL_GetGamepadJoystick(dev);
        Vec3 t{};double p=0,y=0,r=0;bool fast=false;
        auto read=[&](){SDL_UpdateJoysticks();return sample(t,p,y,r,fast);};
        SDL_SetJoystickVirtualAxis(j,4,-32768);SDL_SetJoystickVirtualAxis(j,5,-32768);
        SDL_SetJoystickVirtualAxis(j,0,2100);
        if(read()||!armed||t.x!=0)return false;
        SDL_SetJoystickVirtualAxis(j,1,-24000);SDL_SetJoystickVirtualAxis(j,2,19000);
        SDL_SetJoystickVirtualAxis(j,4,32767);SDL_SetJoystickVirtualAxis(j,5,32767);
        SDL_SetJoystickVirtualButton(j,9,true);
        if(!read()||!fast||t.z<.5||y>-.4||r!=1)return false;
        SDL_SetJoystickVirtualButton(j,9,false);
        SDL_SetJoystickVirtualButton(j,2,true);
        SDL_UpdateJoysticks();SDL_Event ev;bool hit=false;
        while(SDL_PollEvent(&ev)){
            if(ev.type!=SDL_EVENT_GAMEPAD_BUTTON_DOWN||ev.gbutton.button!=2)continue;
            event(ev,Flight);hit|=ev.type==SDL_EVENT_KEY_DOWN&&ev.key.key==SDLK_L;
        }
        SDL_SetJoystickVirtualButton(j,2,false);SDL_UpdateJoysticks();
        SDL_Keymod lastMod=SDL_KMOD_NONE;
        auto press=[&](int button,bool down,SDL_Keycode expected,Page page=Flight){
            // SDL defers the Guide release for short presses.
            if(button==SDL_GAMEPAD_BUTTON_GUIDE&&!down)SDL_Delay(300);
            if(!SDL_SetJoystickVirtualButton(j,button,down))return false;
            SDL_UpdateJoysticks();
            int edges=0;SDL_Keycode result=0;
            while(SDL_PollEvent(&ev)){
                if((ev.type!=SDL_EVENT_GAMEPAD_BUTTON_DOWN&&ev.type!=SDL_EVENT_GAMEPAD_BUTTON_UP)
                   ||ev.gbutton.which!=testId||ev.gbutton.button!=button)continue;
                ++edges;event(ev,page);
                if(ev.type==SDL_EVENT_KEY_DOWN){result=ev.key.key;lastMod=ev.key.mod;}
            }
            return edges==1&&result==expected;
        };
        for(int first:{9,10}){
            int second=19-first;
            if(!press(first,true,0)||!press(11,true,SDLK_3)||lastMod||!press(11,false,0)||
               !press(second,true,0)||!press(11,true,SDLK_3)||!(lastMod&SDL_KMOD_CTRL)||!(lastMod&SDL_KMOD_SHIFT)||
               !press(11,false,0)||!press(second,false,0)||!press(first,false,0)||
               !press(11,true,SDLK_3)||lastMod||!press(11,false,0))return false;
        }
        std::cout<<"PAD_TESTPILOT PASS both shoulder orders, single shoulder and plain Up\n";
        for(auto pair:{std::pair{12,SDLK_DOWN},std::pair{13,SDLK_LEFT},std::pair{14,SDLK_RIGHT},std::pair{2,SDLK_E}}){
            if(!press(pair.first,true,pair.second,Hangar)||!press(pair.first,false,0,Hangar))return false;
        }
        std::cout<<"PAD_HANGAR PASS row, both slot directions, install\n";
        const int plus=SDL_GAMEPAD_BUTTON_START,minus=SDL_GAMEPAD_BUTTON_BACK;
        for(int first:{plus,minus})for(int release:{plus,minus}){
            if(!press(first,true,0)||!press(first==plus?minus:plus,true,SDLK_F10)||
               !press(release,false,0)||!press(release==plus?minus:plus,false,0))return false;
        }
        for(auto page:{Flight,Menu}){
            if(!press(minus,true,0,page)||!press(minus,false,SDLK_F10,page)||
               !press(plus,true,0,page)||!press(minus,true,SDLK_F10,page)||
               !press(plus,false,0,page)||!press(minus,false,0,page))return false;
        }
        const int capture=SDL_GAMEPAD_BUTTON_MISC1,home=SDL_GAMEPAD_BUTTON_GUIDE;
        if(!press(capture,true,0)||!press(capture,false,SDLK_F10)||
           !press(home,true,0)||!press(capture,true,SDLK_F10)||!press(home,false,0)||!press(capture,false,0)||
           !press(capture,true,0)||!press(home,true,SDLK_F10)||!press(capture,false,0)||!press(home,false,0)||
           !press(capture,true,0)||!press(0,true,SDLK_B)||!press(0,false,0)||!press(capture,false,0))return false;
        if(!press(plus,true,0)||!press(plus,false,SDLK_P)||
           !press(minus,true,0)||!press(0,true,SDLK_B)||!press(0,false,0)||!press(minus,false,0)||
           !press(plus,true,SDLK_TAB,Hangar)||!press(plus,false,0,Hangar))return false;
        std::cout<<"PAD_HELP PASS Capture/Home, Capture + scan, single Back in menu and flight, both press and release orders, pause, scan, hangar\n";
        SDL_DetachVirtualJoystick(testId);refresh();
        return hit&&!dev&&key(Flight,10,true)==SDLK_4&&key(Trade,2,false)==SDLK_S&&key(Hangar,2,false)==SDLK_E&&key(Chart,3,false)==SDLK_N&&
            key(Radio,13,false)==SDLK_LEFT&&key(Radio,14,false)==SDLK_RIGHT&&key(Orders,0,false)==SDLK_RETURN&&key(Flight,0,true)==SDLK_B&&key(Photo,0,false)==SDLK_F8;
    }
};
static Gamepad17 pad17;
