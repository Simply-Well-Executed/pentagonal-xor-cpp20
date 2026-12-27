// SPDX-License-Identifier: 0BSD
#ifndef SWE_NUTMEG_ANENA_HPP
#define SWE_NUTMEG_ANENA_HPP
#include "NUTMEG_LRTRL4326.hpp"
#include "GLONASS_J3W5LA.hpp"

namespace pxor::nutmeg::anena {
namespace core=lrtrl4326;
namespace gate=GLONASS::J3W5LA;
using Status=gate::STATUS;
using Witness=gate::WITNESS;
inline constexpr usize head_bytes=48, step_bytes=head_bytes+core::paired_bytes;
using HeadFrame=FixedBuffer<u8,head_bytes>;
using StepFrame=FixedBuffer<u8,step_bytes>;

// HEAD: caller-held trusted logical descriptor and bounded flight cursor.
// It is not a physical register, durable checkpoint or authority token.
namespace head {
struct State { core::Region region; u64 tick; };
constexpr bool decode(const u8* p,usize n,State& out) noexcept {
    if(!p || n!=head_bytes) return false;
    const State s{core::read_region(p),core::read_alpine(p+32)};
    if(!core::valid(s.region) || p[40]!=1u ||
       p[41]!=(s.tick&3u) || p[42]!=(s.tick&1u)) return false;
    for(unsigned i=43;i<48;++i) if(p[i]) return false;
    out=s; return true;
}
constexpr HeadFrame encode(State s) noexcept {
    HeadFrame b{};
    core::write_region(b.data(),s.region);
    core::write_alpine(b.data()+32,s.tick);
    b[40]=1u; b[41]=static_cast<u8>(s.tick&3u);
    b[42]=static_cast<u8>(s.tick&1u);
    return b;
}
} // namespace head

// KERNEL: pure common-core checks, independent of the selected target ABI.
namespace kernel {
constexpr bool capture(const u8* p,usize n,core::Common& out) noexcept {
    return p && n==core::paired_bytes && core::from_paired(p,out);
}
constexpr bool bound(const head::State& h,const core::Common& c) noexcept {
    return core::same_region(h.region,c.region);
}
constexpr bool inspect(const head::State& h,const core::Common& c) noexcept {
    return core::admitted(c,h.region) && core::football(c);
}
} // namespace kernel

// anena: symbolic, deterministic five-ligand advisory instrument.
// No independent agent, vote, network, scheduler or access authority.
constexpr Witness fact(bool v) noexcept {
    return v?Witness::VERIFIED:Witness::CONTRADICTED;
}
constexpr Status advise(bool header,bool captured,bool binding,bool loopback,
                        unsigned permit,u64 tick) noexcept {
    const Witness budget=permit>1u?Witness::CONTRADICTED:
        (permit==1u && tick!=~0ULL?Witness::VERIFIED:Witness::MISSING);
    const gate::EVIDENCE e{{fact(header),fact(captured),fact(binding),
                            fact(loopback),budget}};
    return gate::PENTAGONAL_XAND(e);
}

// MAESTRO: exactly one caller-authorized tick. Caller must supply a trusted
// head, accessible buffers, exclusive output ownership and external admission.
// The operation is not atomic against concurrent readers or crash durable.
namespace maestro {
constexpr Status step(const u8* trusted,usize hn,const u8* frame,usize fn,
                      unsigned permit,u8* dst,usize capacity) noexcept {
    if(!dst || capacity!=step_bytes) return Status::REJECTED;
    head::State h{}; core::Common c{};
    const bool hv=head::decode(trusted,hn,h);
    const bool cv=kernel::capture(frame,fn,c);
    const bool bv=hv && cv && kernel::bound(h,c);
    const bool lv=bv && kernel::inspect(h,c);
    const auto decision=advise(hv,cv,bv,lv,permit,h.tick);
    if(decision!=Status::PASS) return decision;
    // Stage everything before the first output write, including aliased inputs.
    const auto next=head::encode({h.region,h.tick+1u});
    core::PairedFrame paired{}; core::to_paired(c,paired);
    for(usize i=0;i<head_bytes;++i) dst[i]=next[i];
    for(usize i=0;i<core::paired_bytes;++i) dst[head_bytes+i]=paired[i];
    return Status::PASS;
}
} // namespace maestro

constexpr bool fixtures() noexcept {
    const core::Region r{1,7,0x100000000ULL,16};
    core::Common c{}; c.region=r;
    for(unsigned i=0;i<4;++i)
        if(core::pair(r,i,c.pairs[i])!=core::Status::PASS) return false;
    core::PairedFrame f{}; core::to_paired(c,f);
    auto h=head::encode({r,0});
    StepFrame out{}; out[0]=0xA5;
    const auto before=out;
    if(maestro::step(h.data(),48,f.data(),80,0,out.data(),128)!=Status::HOLD ||
       maestro::step(h.data(),48,f.data(),80,2,out.data(),128)!=Status::REJECTED ||
       !core::equal(before,out)) return false;
    for(unsigned i=0;i<4;++i) {
        if(maestro::step(h.data(),48,f.data(),80,1,out.data(),128)!=Status::PASS) return false;
        head::State next{};
        if(!head::decode(out.data(),48,next) || next.tick!=i+1u ||
           !core::same_region(next.region,r)) return false;
        for(unsigned j=0;j<80;++j) if(out[48+j]!=f[j]) return false;
        h=head::encode(next);
    }
    if(h[41]!=0 || h[42]!=0) return false;
    const auto keep=out;
    auto stale=head::encode({{1,8,r.base,r.extent},4});
    auto max=head::encode({r,~0ULL});
    auto malformed=h; malformed[41]^=1u;
    auto bad=f; bad[79]^=1u;
    if(maestro::step(stale.data(),48,f.data(),80,1,out.data(),128)!=Status::REJECTED ||
       maestro::step(malformed.data(),48,f.data(),80,0,out.data(),128)!=Status::REJECTED ||
       maestro::step(h.data(),48,bad.data(),80,1,out.data(),128)!=Status::REJECTED ||
       maestro::step(max.data(),48,f.data(),80,1,out.data(),128)!=Status::HOLD ||
       maestro::step(h.data(),47,f.data(),80,1,out.data(),128)!=Status::REJECTED ||
       maestro::step(h.data(),48,f.data(),80,1,out.data(),127)!=Status::REJECTED ||
       !core::equal(keep,out)) return false;
    // In-place next-step record: the staged head and frame may overlap output.
    if(maestro::step(out.data(),48,out.data()+48,80,1,out.data(),128)!=Status::PASS) return false;
    head::State next{};
    return head::decode(out.data(),48,next) && next.tick==5u;
}
static_assert(fixtures(),"anena HEAD KERNEL MAESTRO bounded custody");
} // namespace pxor::nutmeg::anena
#endif
