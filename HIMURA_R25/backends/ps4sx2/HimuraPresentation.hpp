// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>

namespace HimuraPresentation {
inline constexpr unsigned minimum_resolution=2,maximum_resolution=4;
inline unsigned normalize_resolution(unsigned value) {
    return std::clamp(value,minimum_resolution,maximum_resolution);
}
inline unsigned adjust_resolution(unsigned current,int delta,unsigned device_limit) {
    const unsigned limit=std::min(device_limit,maximum_resolution);
    if(limit<minimum_resolution)return 0;
    return unsigned(std::clamp(int(normalize_resolution(current))+delta,int(minimum_resolution),int(limit)));
}
struct Rect { float x=0,y=0,w=0,h=0; };
inline bool finite(Rect r) {
    return std::isfinite(r.x)&&std::isfinite(r.y)&&std::isfinite(r.w)&&std::isfinite(r.h);
}
inline Rect sidebar(float width,float height,Rect guest) {
    if(!std::isfinite(width)||!std::isfinite(height)||width<=0||height<=0||
       !finite(guest)||guest.w<=0||guest.h<=0||guest.x<0||guest.y<0||
       guest.x+guest.w>width+1||guest.y+guest.h>height+1)return {};
    const float scale=std::min(width/1920.f,height/1080.f);
    const float margin=14*scale,min_width=150*scale;
    const float left=guest.x,right=width-guest.x-guest.w;
    const bool use_right=right>=left;
    const float room=use_right?right:left;
    if(room<min_width+2*margin)return {};
    const float w=std::min(218*scale,room-2*margin),h=690*scale;
    const float x=use_right?guest.x+guest.w+(room-w)/2:(room-w)/2;
    return {x,(height-h)/2,w,h};
}
enum class Profile : unsigned { Compatibility=0, Fat=1, FatSlim=Fat, Pro=2, Custom=3, Slim=4,
    SpeedFat=5, SpeedSlim=6, SpeedPro=7 };
inline bool is_strong(unsigned p) {return p>=5&&p<=7;}
// Auto-quality may temporarily use native resolution on Fat/Slim when GPU-limited.
// All manual resolutions and the Pro profile retain the existing 2x minimum.
inline constexpr unsigned adaptive_minimum_resolution(unsigned profile) {
    return profile==1||profile==4||profile==5||profile==6 ? 1u : minimum_resolution;
}
inline bool is_preset(unsigned p) {return p<=7&&p!=3;}
inline bool is_gamer(unsigned p) {return p==1||p==2||p==4||is_strong(p);}
struct Tuning {int ee_cycle_rate;unsigned resolution;unsigned cycle_skip;unsigned queue;};
inline Tuning tuning(Profile p) {
    const auto id=static_cast<unsigned>(p);
    return {0,is_gamer(id)&&!is_strong(id)?3u:minimum_resolution,0,2};
}
inline const char* profile_name(unsigned p) {
    constexpr const char* names[]={"Compatibilidade","Gamer / Fat","Gamer / Pro","Personalizado","Gamer / Slim",
        "Forte / Fat","Forte / Slim","Forte / Pro"};
    return names[p<=7?p:3];
}
inline unsigned next_profile(unsigned p,int direction=1) {
    constexpr unsigned order[]={0,1,4,2,5,6,7};
    for(unsigned i=0;i<7;++i)if(order[i]==p)return order[(i+(direction<0?6:1))%7];
    return direction<0?7:0;
}
inline float turbo_scalar(unsigned mode) {return mode==1?1.25f:mode==2?1.5f:mode==3?2.f:1.f;}
inline const char* turbo_name(unsigned mode) {
    constexpr const char* names[]={"Desligado","125%","150%","200%"};
    return names[std::min(mode,3u)];
}
inline bool inside(Rect outer,Rect inner) {
    return inner.x>=outer.x&&inner.y>=outer.y&&inner.x+inner.w<=outer.x+outer.w+.01f&&inner.y+inner.h<=outer.y+outer.h+.01f;
}
}
