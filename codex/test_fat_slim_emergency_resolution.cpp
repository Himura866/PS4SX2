#include "../HIMURA_R25/backends/ps4sx2/HimuraGamer.hpp"
#include <cassert>
#include <cstdio>
using namespace HimuraGamer;
static Decision step(Governor& g, Sample s, unsigned n) {
    Decision r{};
    for (unsigned i=0;i<n;i++) {r=g.observe(s);if(r.scale)return r;}
    return r;
}
static Sample pressure(unsigned profile,unsigned floor,unsigned scale=2) {
    Sample s{};s.ms=1000.0/60.0;s.speed=60;s.gpu_ms=39;
    s.nominal_hz=60;s.profile=profile;s.minimum_scale=floor;
    s.scale=scale;s.target=3;s.running=true;s.adaptive=true;
    return s;
}
int main() {
    assert(HimuraPresentation::adaptive_minimum_resolution(1)==1);
    assert(HimuraPresentation::adaptive_minimum_resolution(4)==1);
    assert(HimuraPresentation::adaptive_minimum_resolution(2)==2);
    for(unsigned profile:{1u,4u}) {
        Governor g;auto s=pressure(profile,1);
        assert(step(g,s,1200).scale==1);
        g.reset();s.speed=60;s.gpu_ms=5;
        assert(step(g,s,1500).scale==0);
        g.reset();s=pressure(profile,1,1);s.speed=100;s.gpu_ms=2;
        assert(step(g,s,3100).scale==2);
    }
    for(unsigned profile:{2u,0u,3u,7u}) {
        Governor g;auto s=pressure(profile,2);
        assert(step(g,s,1500).scale==0);
    }
    for(unsigned profile:{1u,4u}) {
        Governor g;auto s=pressure(profile,1);
        s.speed=100;
        assert(step(g,s,1500).scale==0);
        g.reset();s=pressure(profile,1);s.gpu_ms=2;
        assert(step(g,s,1500).scale==0);
        g.reset();s=pressure(profile,1);s.adaptive=false;
        assert(step(g,s,1500).scale==0);
    }
    puts("PASS: 1x emergency fallback only for GPU-limited Fat/Slim adaptive mode; Pro and existing 2x stable protected");
}
