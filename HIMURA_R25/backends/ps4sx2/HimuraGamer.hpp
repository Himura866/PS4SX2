// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "HimuraPresentation.hpp"
#include <sstream>
#include <string>
namespace HimuraGamer {
struct Options {unsigned profile=0,turbo=0;bool adaptive=false;};
inline bool parse_options(const std::string& data,Options& out) {
    out={};if(data.size()>160)return false;
    std::istringstream in(data);std::string magic,extra;unsigned p=0,t=0,a=0;
    if(!(in>>magic>>p>>t)||t>3)return false;
    if(magic=="HIMURA_OPTIONS_V1") {
        if(p>3||(in>>extra))return false;
        out={p==0?0u:3u,t,false};return true;
    }
    const unsigned maximum=magic=="HIMURA_OPTIONS_V3"?7:4;
    if((magic!="HIMURA_OPTIONS_V2"&&magic!="HIMURA_OPTIONS_V3")||!(in>>a)||p>maximum||a>1||(in>>extra))return false;
    out={p,t,a!=0};return true;
}
inline std::string serialize_options(Options o) {
    if(o.profile>7||o.turbo>3)return {};
    return std::string(o.profile>4?"HIMURA_OPTIONS_V3 ":"HIMURA_OPTIONS_V2 ")+std::to_string(o.profile)+" "+std::to_string(o.turbo)+" "+std::to_string(unsigned(o.adaptive))+"\n";
}
enum class Reason:unsigned {Observing, GPU, CPUOrSync, NoGPUTiming, Recovering, Fixed};
struct Sample {
    double ms=0,speed=0,gpu_ms=0,nominal_hz=0;
    unsigned profile=0,scale=HimuraPresentation::minimum_resolution,target=3,epoch=0;
    // Fat/Slim: permit an emergency 1x fallback only with adaptive mode enabled.
    // Legacy tests/callers default to 2x; Pro and fixed modes always stay at 2x+.
    unsigned minimum_scale=HimuraPresentation::minimum_resolution;
    bool running=false,adaptive=false,turbo=false;
};
struct Decision {unsigned scale=0;Reason reason=Reason::Observing;};
// One GS owner; fixed-size state; no allocation, syscalls or I/O per frame.
// It never changes guest clocks, frame skipping, speed target, or game patches.
class Governor {
    unsigned epoch_=0,scale_=0;bool initialized_=false;
    double elapsed_=0,last_change_=0,window_=0,speed_=0,gpu_=0,hz_=0,valid_ms_=0;
    unsigned slow_windows_=0,headroom_windows_=0;
    void clear_window(){window_=speed_=gpu_=hz_=valid_ms_=0;}
public:
    void reset(){*this=Governor{};}
    Decision observe(const Sample& s) {
        if(!s.running||!s.adaptive||s.turbo||s.target<HimuraPresentation::minimum_resolution||
           s.minimum_scale<1||s.minimum_scale>HimuraPresentation::minimum_resolution||
           s.target>HimuraPresentation::maximum_resolution||s.scale<s.minimum_scale||s.scale>s.target) {
            reset();return {0,Reason::Fixed};
        }
        if(!initialized_||epoch_!=s.epoch||scale_!=s.scale) {
            reset();initialized_=true;epoch_=s.epoch;scale_=s.scale;
        }
        if(!std::isfinite(s.ms)||s.ms<=0||s.ms>250) {
            clear_window();slow_windows_=headroom_windows_=0;return {};
        }
        elapsed_+=s.ms;window_+=s.ms;
        if(std::isfinite(s.speed)&&s.speed>0&&s.speed<=110&&
           std::isfinite(s.gpu_ms)&&s.gpu_ms>0&&s.gpu_ms<1000&&
           std::isfinite(s.nominal_hz)&&s.nominal_hz>=40&&s.nominal_hz<=65) {
            valid_ms_+=s.ms;speed_+=s.speed*s.ms;gpu_+=s.gpu_ms*s.ms;hz_+=s.nominal_hz*s.ms;
        }
        if(window_+.001<5000)return {};
        if(valid_ms_<window_*.8){clear_window();slow_windows_=headroom_windows_=0;return {0,Reason::NoGPUTiming};}
        const double speed=speed_/valid_ms_,gpu=gpu_/valid_ms_,budget=1000/(hz_/valid_ms_);
        clear_window();
        if(elapsed_+.001<10000)return {};
        const double down_ratio=s.profile==2?.95:.90;
        if(speed<96&&gpu>=budget*down_ratio) {
            headroom_windows_=0;
            if(++slow_windows_>=2&&s.scale>s.minimum_scale&&elapsed_-last_change_+.001>=10000) {
                slow_windows_=0;last_change_=elapsed_;return {s.scale-1,Reason::GPU};
            }
            return {0,Reason::GPU};
        }
        slow_windows_=0;
        if(speed<96){headroom_windows_=0;return {0,Reason::CPUOrSync};}
        const double next=double(s.scale+1)/s.scale;
        const double margin=s.profile==2?.75:.65;
        if(s.scale<s.target&&speed>=99&&gpu*next*next<budget*margin) {
            if(++headroom_windows_>=6&&elapsed_-last_change_+.001>=30000) {
                headroom_windows_=0;last_change_=elapsed_;return {s.scale+1,Reason::Recovering};
            }
        }else headroom_windows_=0;
        return {};
    }
};
} // namespace HimuraGamer
