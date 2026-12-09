// SPDX-License-Identifier: GPL-3.0-or-later
// Included beside the stability observer. One GS owner; uses real GPU timing.
#include "ps4/vm/HimuraGamer.hpp"
#include "ps4/vm/HimuraTrialGS.inc"
static void HimuraObserveGamer(bool skipping) {
    HimuraObservePerformanceTrial(skipping);
    static HimuraGamer::Governor governor;
    const float configured=GSConfig.UpscaleMultiplier;
    const unsigned scale=std::isfinite(configured)?unsigned(std::clamp(configured,1.f,4.f)):1;
    HimuraHUD::render_scale.store(scale,std::memory_order_relaxed);
    const unsigned mode=HimuraHUD::mode.load(std::memory_order_acquire);
    const unsigned epoch=HimuraHUD::measurement_epoch.load(std::memory_order_acquire);
    const auto& history=PerformanceMetrics::GetFrameTimeHistory();
    const auto pos=PerformanceMetrics::GetFrameTimeHistoryPos();
    const double speed=PerformanceMetrics::GetSpeed();
    const double nominal_hz=speed>0?PerformanceMetrics::GetFPS()*100.0/speed:0;
    HimuraGamer::Sample sample;
    sample.ms=history[(pos+history.size()-1)%history.size()];sample.speed=speed;
    sample.gpu_ms=PerformanceMetrics::GetGPUAverageTime();sample.nominal_hz=nominal_hz;
    HimuraHUD::gpu_microseconds.store(std::isfinite(sample.gpu_ms)&&sample.gpu_ms>0?unsigned(std::min(sample.gpu_ms,1000.0)*1000):0,std::memory_order_relaxed);
    sample.profile=mode&7u;sample.turbo=((mode>>3)&3u)!=0;sample.scale=scale;sample.epoch=epoch;
    // Last-resort only for GPU-limited Fat/Slim with adaptive mode enabled.
    sample.minimum_scale=HimuraPresentation::adaptive_minimum_resolution(sample.profile);
    sample.running=VMManager::GetState()==VMState::Running&&!skipping&&GSIsHardwareRenderer();
    sample.adaptive=HimuraHUD::adaptive_quality.load(std::memory_order_acquire)!=0;
    const auto decision=governor.observe(sample);
    if(decision.reason!=HimuraGamer::Reason::Observing)
        HimuraHUD::gamer_reason.store(unsigned(decision.reason),std::memory_order_relaxed);
    if(decision.scale) {
        const std::uint64_t ticket=(std::uint64_t(epoch)<<8)|decision.scale;
        HimuraHUD::resolution_request.store(ticket,std::memory_order_release);
        ProbeLog("HIMURA_GAMER_DECISION profile=%u from=%u to=%u reason=%u speed_snapshot=%.3f gpu_ms_snapshot=%.3f nominal_hz=%.3f epoch=%u\n",
            sample.profile,scale,decision.scale,unsigned(decision.reason),speed,sample.gpu_ms,nominal_hz,epoch);
    }
}
