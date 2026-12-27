// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_ANENA.hpp"
#include "GLONASS_MEMORYGON_TETRIS.hpp"
#include "GLONASS_MEMORYGON_SPARSE.hpp"

namespace pxor::nutmeg::talon {
namespace A=anena;
namespace C=lrtrl4326;
namespace O=GLONASS::MEMORYGON_ORIGIN;
namespace F=GLONASS::MEMORYGON_FOUNDATION;
namespace B=GLONASS::MEMORYGON_BIND;
namespace S=GLONASS::MEMORYGON_SEAL_CUSTODY;
namespace T=GLONASS::MEMORYGON_TETRIS;
namespace M=GLONASS::MEMORYGON::SPARSE;
namespace J=GLONASS::J3W5LA;
using Status=J::STATUS;
inline constexpr usize bytes=64;
inline constexpr u64 protocol=0x54414C4F4E000001ULL;
using Frame=FixedBuffer<u8,bytes>;
enum class Route:unsigned { FUSE=0, EXPAND=1, FLUTTER=2 };

// One bank-backed logical identity, two derived coordinates. The bank
// geometry is the existing MEMORYGON geometry; no native pointer aliasing.
constexpr bool coordinate(C::Region r,C::Pair p,O::TUCKEDINJEWEL& out) noexcept {
    if(!C::span(r,p,1) || r.base%O::BANK || r.base>=O::CAP) return false;
    O::TUCKEDINJEWEL q{}; u64 back{};
    if(!O::GLITZYTING(p.alpine,8,q) || q.bank!=r.base/O::BANK ||
       !O::ZIPPER(q,8,back) || back!=p.alpine ||
       q.page*O::PAGE+q.byte!=p.supine) return false;
    out=q; return true;
}
constexpr bool valid(const C::Common& c) noexcept {
    if(!C::admitted(c,c.region)) return false;
    for(unsigned i=0;i<C::corners;++i) {
        O::TUCKEDINJEWEL q{};
        if(!coordinate(c.region,c.pairs[i],q)) return false;
    }
    return true;
}
// Optional reference-custody admission against the existing serialized
// directory. Caller authenticates token and serializes check/use.
template<unsigned N> constexpr bool live(const B::DIRECTORY<N>& d,
     const C::Common& c,S::PARENT parent) noexcept {
    if(!valid(c) || !d.direct(parent.binding) ||
       c.region.identity!=parent.binding.arena ||
       c.region.generation!=parent.binding.generation ||
       c.region.base/O::BANK!=parent.binding.bank) return false;
    for(unsigned i=0;i<C::corners;++i) {
        S::COORD q{},back{}; S::LEAF leaf{};
        if(!S::split(parent.banks,8*c.pairs[i].alpine,q) ||
           !S::issue(parent,q,leaf) || !S::resolve_live(d,leaf,parent,back) ||
           !S::same(q,back)) return false;
    }
    return true;
}
constexpr bool same_head(A::head::State a,A::head::State b) noexcept {
    return C::same_region(a.region,b.region)&&a.tick==b.tick;
}
constexpr bool decode(const u8* p,usize n,A::head::State& h,C::Common& c) noexcept {
    if(!p || n!=bytes) return false;
    A::head::State x{}; C::Common y{};
    if(!A::head::decode(p,A::head_bytes,x)) return false;
    y.region=x.region;
    for(unsigned i=0;i<4;++i)
        if(C::pair(y.region,wsxs::load_lr32(p+48+4*i),y.pairs[i])!=C::Status::PASS)
            return false;
    if(!valid(y)) return false;
    h=x;c=y;return true;
}
constexpr Frame encode(A::head::State h,const C::Common& c) noexcept {
    Frame f{}; const auto b=A::head::encode(h);
    for(unsigned i=0;i<48;++i) f[i]=b[i];
    for(unsigned i=0;i<4;++i) wsxs::store_lr32(f.data()+48+4*i,c.pairs[i].supine);
    return f;
}
// Canonical 64 B = existing HEAD 48 B plus four LE32 offsets.
// FUSE and EXPAND are pure representations; FLUTTER delegates to MAESTRO.
// No writes until all checks complete, including aliased input/output.
constexpr Status convert(Route route,const u8* trusted,usize hn,const u8* src,
        usize n,unsigned permit,u8* dst,usize cap) noexcept {
    A::head::State expected{},h{}; C::Common c{};
    if(!dst || !A::head::decode(trusted,hn,expected)) return Status::REJECTED;
    if(route==Route::FUSE) {
        if(permit || cap!=bytes || !A::kernel::capture(src,n,c) ||
           !A::kernel::inspect(expected,c) || !valid(c)) return Status::REJECTED;
        const auto f=encode(expected,c);
        for(unsigned i=0;i<bytes;++i) dst[i]=f[i];
        return Status::PASS;
    }
    if((route!=Route::EXPAND && route!=Route::FLUTTER) ||
       !decode(src,n,h,c) || !same_head(h,expected)) return Status::REJECTED;
    C::PairedFrame paired{}; C::to_paired(c,paired);
    if(route==Route::EXPAND) {
        if(permit || cap!=A::step_bytes || !A::kernel::inspect(h,c)) return Status::REJECTED;
        const auto b=A::head::encode(h);
        for(unsigned i=0;i<48;++i) dst[i]=b[i];
        for(unsigned i=0;i<80;++i) dst[48+i]=paired[i];
        return Status::PASS;
    }
    if(cap!=bytes) return Status::REJECTED;
    A::StepFrame step{};
    const auto result=A::maestro::step(trusted,hn,paired.data(),80,permit,step.data(),128);
    if(result!=Status::PASS) return result;
    A::head::State next{};
    if(!A::head::decode(step.data(),48,next)) return Status::REJECTED;
    const auto f=encode(next,c);
    for(unsigned i=0;i<bytes;++i) dst[i]=f[i];
    return Status::PASS;
}

// MEMORYGON checkpoint of the compact descriptor, NOT payload backup.
// Stream identity must be externally assigned, unique and trusted.
constexpr bool record(const u8* p,usize n,u64 stream,J::RECORD& out) noexcept {
    A::head::State h{}; C::Common c{};
    if(!stream || !decode(p,n,h,c)) return false;
    J::RECORD r{}; r.string.length=64;
    for(unsigned i=0;i<64;++i) r.string.bytes[i]=p[i];
    r.custody={stream,h.tick,protocol}; out=r;return true;
}
constexpr Status checkpoint(const u8* p,usize n,u64 stream,u8* dst,usize cap) noexcept {
    J::RECORD r{};
    if(!dst || cap!=M::CAPACITY || !record(p,n,stream,r)) return Status::REJECTED;
    const auto w=M::ENCODE_I(r);
    if(w.status!=Status::PASS || w.wire.length!=cap) return Status::REJECTED;
    for(unsigned i=0;i<M::CAPACITY;++i) dst[i]=w.wire.bytes[i];
    return Status::PASS;
}
constexpr Status verify(const u8* observed,usize n,const u8* expected,usize en,
                        u64 stream,const J::EVIDENCE& e) noexcept {
    J::RECORD r{}; M::WIRE w{};
    if(!observed || n!=M::CAPACITY || !record(expected,en,stream,r))
        return Status::REJECTED;
    w.length=M::CAPACITY;
    for(unsigned i=0;i<M::CAPACITY;++i) w.bytes[i]=observed[i];
    return M::VERIFY(w,r,e);
}

// N+1 readiness MODEL: two independently admitted routes and separate
// failure domains required. Never schedules, elects or transfers authority.
enum class Resilience:unsigned { HOLD=0, DEGRADED=1, N_PLUS_ONE_CANDIDATE=2, REJECTED=3 };
constexpr Resilience readiness(bool lr32,bool lrtrl4326,bool independent,
                       bool checkpoint_verified,bool exclusive_writer,
                       const F::SNAPSHOT& budget) noexcept {
    if(budget.committed>F::CAP || budget.reserved>F::CAP-budget.committed ||
       budget.free!=F::CAP-budget.committed-budget.reserved) return Resilience::REJECTED;
    if(!checkpoint_verified || !exclusive_writer || (!lr32&&!lrtrl4326))
        return Resilience::HOLD;
    return lr32&&lrtrl4326&&independent?Resilience::N_PLUS_ONE_CANDIDATE:Resilience::DEGRADED;
}
constexpr bool fixtures() noexcept {
    B::DIRECTORY<3> d; B::TOKEN binding{};
    if(!d.initialize(7,1,8)||!d.bind(3,2,1,{{4096}},binding)||!d.audit()) return false;
    const C::Region r{7,binding.generation,3*O::BANK,O::BANK};
    C::Common c{};c.region=r;
    constexpr unsigned offsets[4]={0,4095,4096,0xffffffffu};
    for(unsigned i=0;i<4;++i) if(C::pair(r,offsets[i],c.pairs[i])!=C::Status::PASS) return false;
    const S::PARENT parent{S::VERSION,8,binding};
    if(!live(d,c,parent)) return false;
    auto h=A::head::encode({r,0}); C::PairedFrame p{};C::to_paired(c,p);
    Frame f{},next{}; A::StepFrame expanded{};
    if(convert(Route::FUSE,h.data(),48,p.data(),80,0,f.data(),64)!=Status::PASS ||
       convert(Route::EXPAND,h.data(),48,f.data(),64,0,expanded.data(),128)!=Status::PASS) return false;
    for(unsigned i=0;i<80;++i) if(expanded[48+i]!=p[i]) return false;
    if(convert(Route::FLUTTER,h.data(),48,f.data(),64,0,next.data(),64)!=Status::HOLD ||
       convert(Route::FLUTTER,h.data(),48,f.data(),64,1,next.data(),64)!=Status::PASS) return false;
    A::head::State nh{};C::Common nc{};
    if(!decode(next.data(),64,nh,nc)||nh.tick!=1||!live(d,nc,parent)) return false;
    const auto keep=next;
    if(convert(Route::EXPAND,h.data(),48,next.data(),64,0,expanded.data(),128)!=Status::REJECTED ||
       convert(Route::FLUTTER,h.data(),48,f.data(),63,1,next.data(),64)!=Status::REJECTED ||
       !C::equal(keep,next)) return false;
    unsigned stagger{},back{};
    if(!T::ycombo({T::VERSION,3,9,255,T::OP::STAGGER},stagger) ||
       !T::ycombo({T::VERSION,3,9,stagger,T::OP::UNSTAGGER},back)||back!=255) return false;
    if(readiness(true,true,true,true,true,d.snapshot())!=Resilience::N_PLUS_ONE_CANDIDATE ||
       readiness(true,false,true,true,true,d.snapshot())!=Resilience::DEGRADED ||
       readiness(true,true,false,true,true,d.snapshot())!=Resilience::DEGRADED ||
       readiness(true,true,true,false,true,d.snapshot())!=Resilience::HOLD) return false;
    return d.drain(binding)&&!live(d,c,parent)&&d.unbind(binding,true,true)&&d.audit();
}
static_assert(fixtures(),"TALON common identity, MEMORYGON custody and bounded readiness");
constexpr bool checkpoint_fixtures() noexcept {
    const C::Region r{1,1,0,4096};C::Common c{};c.region=r;
    for(unsigned i=0;i<4;++i) if(C::pair(r,i,c.pairs[i])!=C::Status::PASS) return false;
    const auto f=encode({r,0},c),next=encode({r,1},c);
    FixedBuffer<u8,M::CAPACITY> w{};
    J::EVIDENCE e{{J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED}};
    if(checkpoint(f.data(),64,42,w.data(),M::CAPACITY)!=Status::PASS ||
       verify(w.data(),M::CAPACITY,f.data(),64,42,e)!=Status::PASS ||
       verify(w.data(),M::CAPACITY,next.data(),64,42,e)!=Status::REJECTED) return false;
    e.lane[4]=J::WITNESS::MISSING;
    if(verify(w.data(),M::CAPACITY,f.data(),64,42,e)!=Status::HOLD) return false;
    w[M::CAPACITY-1]^=1u;
    return verify(w.data(),M::CAPACITY,f.data(),64,42,e)==Status::REJECTED;
}
static_assert(checkpoint_fixtures(),"TALON MEMORYGON exact descriptor checkpoint");
} // namespace pxor::nutmeg::talon
