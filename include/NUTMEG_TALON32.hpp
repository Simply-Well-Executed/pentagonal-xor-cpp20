// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON.hpp"

namespace pxor::nutmeg::talon32 {
namespace T=talon;
namespace A=anena;
namespace C=lrtrl4326;
namespace O=GLONASS::MEMORYGON_ORIGIN;
namespace J=GLONASS::J3W5LA;
namespace M=GLONASS::MEMORYGON::SPARSE;
using Status=J::STATUS;
inline constexpr usize base_bytes=32, application_offsets=16, extended_bytes=48;
inline constexpr u64 version=2, protocol=0x54414C4F4E000002ULL;
using Base=FixedBuffer<u8,base_bytes>;
using Extended=FixedBuffer<u8,extended_bytes>;
static_assert(sizeof(Base)==32 && sizeof(Extended)==48);
enum class Route:unsigned { PROJECT_BASE=0, FUSE=1, EXPAND=2, FLUTTER=3, BASE_TICK=4 };

// 4 BE64 fields: identity, generation, tick, packed geometry.
// Geometry bits 0..31 = extent-1, 32..34 = bank, 35..55 reserved zero,
// 56..63 = version. Bank base is derived, never truncated.
constexpr bool encode(A::head::State h,Base& out) noexcept {
    const auto r=h.region;
    if(!C::valid(r)||r.base%O::BANK||r.base>=O::CAP) return false;
    Base f{};
    C::write_alpine(f.data(),r.identity);
    C::write_alpine(f.data()+8,r.generation);
    C::write_alpine(f.data()+16,h.tick);
    C::write_alpine(f.data()+24,(version<<56)|((r.base/O::BANK)<<32)|(r.extent-1));
    out=f;return true;
}
constexpr bool decode(const u8* p,usize n,A::head::State& out) noexcept {
    if(!p||n!=base_bytes) return false;
    const u64 g=C::read_alpine(p+24);
    if((g>>56)!=version || (g&0x00FFFFF800000000ULL)) return false;
    const A::head::State h{{C::read_alpine(p),C::read_alpine(p+8),
        ((g>>32)&7u)*O::BANK,(g&0xffffffffULL)+1u},C::read_alpine(p+16)};
    if(!C::valid(h.region)) return false;
    out=h;return true;
}
constexpr bool decode_extended(const u8* p,usize n,A::head::State& h,C::Common& c) noexcept {
    if(!p||n!=extended_bytes) return false;
    A::head::State x{};C::Common y{};
    if(!::pxor::nutmeg::talon32::decode(p,base_bytes,x)) return false;
    y.region=x.region;
    for(unsigned i=0;i<4;++i)
        if(C::pair(y.region,wsxs::load_lr32(p+base_bytes+4*i),y.pairs[i])!=C::Status::PASS)
            return false;
    if(!T::valid(y)) return false;
    h=x;c=y;return true;
}
constexpr bool encode_extended(A::head::State h,const C::Common& c,Extended& out) noexcept {
    Base b{};
    if(!encode(h,b)||!C::same_region(h.region,c.region)||!T::valid(c)) return false;
    Extended f{};
    for(unsigned i=0;i<base_bytes;++i) f[i]=b[i];
    for(unsigned i=0;i<4;++i) wsxs::store_lr32(f.data()+base_bytes+4*i,c.pairs[i].supine);
    out=f;return true;
}
// All routes require a caller-held trusted 32-byte base, not an authority
// created by decoding a frame. All writes follow validation and staging.
// Caller guarantees accessible spans and serialized exclusive output.
constexpr Status convert(Route route,const u8* trusted,usize tn,const u8* src,
                         usize n,unsigned permit,u8* dst,usize cap) noexcept {
    A::head::State expected{},h{}; C::Common c{};
    if(!dst||!::pxor::nutmeg::talon32::decode(trusted,tn,expected)) return Status::REJECTED;
    if(route==Route::BASE_TICK) {
        if(cap!=base_bytes||!::pxor::nutmeg::talon32::decode(src,n,h)||!T::same_head(h,expected)||permit>1)
            return Status::REJECTED;
        if(!permit||h.tick==~0ULL) return Status::HOLD;
        // Base-only cursor advancement: no application/FOOTBALL witness claimed.
        Base b{};if(!encode({h.region,h.tick+1},b)) return Status::REJECTED;
        for(unsigned i=0;i<base_bytes;++i) dst[i]=b[i];
        return Status::PASS;
    }
    if(route==Route::PROJECT_BASE||route==Route::FUSE) {
        if(permit||cap!=(route==Route::PROJECT_BASE?base_bytes:extended_bytes)||
           !T::decode(src,n,h,c)||!T::same_head(h,expected)) return Status::REJECTED;
        Extended f{};if(!encode_extended(h,c,f)) return Status::REJECTED;
        for(usize i=0;i<cap;++i) dst[i]=f[i];
        return Status::PASS;
    }
    if((route!=Route::EXPAND&&route!=Route::FLUTTER)||!decode_extended(src,n,h,c)||
       !T::same_head(h,expected)) return Status::REJECTED;
    const auto legacy=T::encode(h,c);
    if(route==Route::EXPAND) {
        if(permit||cap!=T::bytes) return Status::REJECTED;
        for(unsigned i=0;i<T::bytes;++i) dst[i]=legacy[i];
        return Status::PASS;
    }
    if(cap!=extended_bytes) return Status::REJECTED;
    const auto head=A::head::encode(h);T::Frame next{};
    const auto status=T::convert(T::Route::FLUTTER,head.data(),A::head_bytes,
         legacy.data(),T::bytes,permit,next.data(),T::bytes);
    if(status!=Status::PASS) return status;
    A::head::State nh{};C::Common nc{};Extended f{};
    if(!T::decode(next.data(),T::bytes,nh,nc)||!encode_extended(nh,nc,f)) return Status::REJECTED;
    for(unsigned i=0;i<extended_bytes;++i) dst[i]=f[i];
    return Status::PASS;
}
// New protocol identity: 32-byte base checkpoint, not the application state.
// J3W5LA fixed envelope and MEMORYGON I-frame remain unchanged.
constexpr bool record(const u8* p,usize n,u64 stream,J::RECORD& out) noexcept {
    A::head::State h{};
    if(!stream||!::pxor::nutmeg::talon32::decode(p,n,h)) return false;
    J::RECORD r{};r.string.length=32;
    for(unsigned i=0;i<32;++i) r.string.bytes[i]=p[i];
    r.custody={stream,h.tick,protocol};out=r;return true;
}
constexpr Status checkpoint(const u8* p,usize n,u64 stream,u8* dst,usize cap) noexcept {
    J::RECORD r{};
    if(!dst||cap!=M::CAPACITY||!record(p,n,stream,r)) return Status::REJECTED;
    const auto w=M::ENCODE_I(r);
    if(w.status!=Status::PASS||w.wire.length!=cap) return Status::REJECTED;
    for(unsigned i=0;i<M::CAPACITY;++i) dst[i]=w.wire.bytes[i];
    return Status::PASS;
}
constexpr Status verify(const u8* observed,usize n,const u8* expected,usize en,
                        u64 stream,const J::EVIDENCE& e) noexcept {
    J::RECORD r{};M::WIRE w{};
    if(!observed||n!=M::CAPACITY||!record(expected,en,stream,r)) return Status::REJECTED;
    w.length=M::CAPACITY;
    for(unsigned i=0;i<M::CAPACITY;++i) w.bytes[i]=observed[i];
    return M::VERIFY(w,r,e);
}
constexpr bool geometry_fixtures() noexcept {
    constexpr u64 extents[]={1,4096,O::BANK};
    for(unsigned bank=0;bank<8;++bank) for(u64 extent:extents) {
        const A::head::State h{{1,~0ULL,bank*O::BANK,extent},~0ULL};
        Base f{};A::head::State back{};
        if(!encode(h,f)||!::pxor::nutmeg::talon32::decode(f.data(),32,back)||!T::same_head(h,back)) return false;
    }
    Base keep{};keep[0]=99;
    return !encode({{1,1,1,1},0},keep)&&keep[0]==99;
}
constexpr bool fixtures() noexcept {
    const C::Region r{~0ULL,~0ULL,7*O::BANK,O::BANK};
    A::head::State h{r,0};C::Common c{};c.region=r;
    constexpr unsigned offsets[4]={0,4095,4096,0xffffffffu};
    for(unsigned i=0;i<4;++i) if(C::pair(r,offsets[i],c.pairs[i])!=C::Status::PASS) return false;
    Base b{},next{};if(!encode(h,b)) return false;
    if(b[24]!=2||b[27]!=7||b[28]!=255||b[31]!=255) return false;
    const auto old=T::encode(h,c);Extended ext{},step{};T::Frame back{};
    if(convert(Route::FUSE,b.data(),32,old.data(),64,0,ext.data(),48)!=Status::PASS||
       convert(Route::EXPAND,b.data(),32,ext.data(),48,0,back.data(),64)!=Status::PASS||
       !C::equal(old,back)) return false;
    if(convert(Route::FLUTTER,b.data(),32,ext.data(),48,1,step.data(),48)!=Status::PASS||
       convert(Route::BASE_TICK,b.data(),32,b.data(),32,1,next.data(),32)!=Status::PASS) return false;
    for(unsigned i=0;i<32;++i) if(step[i]!=next[i]) return false;
    for(unsigned i=32;i<48;++i) if(step[i]!=ext[i]) return false;
    const auto keep=next;auto bad=b;bad[26]=1;
    if(convert(Route::BASE_TICK,b.data(),32,bad.data(),32,1,next.data(),32)!=Status::REJECTED||
       convert(Route::BASE_TICK,b.data(),32,b.data(),32,0,next.data(),32)!=Status::HOLD||
       convert(Route::BASE_TICK,b.data(),32,b.data(),32,2,next.data(),32)!=Status::REJECTED||
       !C::equal(keep,next)) return false;
    Base max{};if(!encode({r,~0ULL},max)||
       convert(Route::BASE_TICK,max.data(),32,max.data(),32,1,next.data(),32)!=Status::HOLD||
       !C::equal(keep,next)) return false;
    auto alias=old;
    if(convert(Route::FUSE,b.data(),32,alias.data(),64,0,alias.data(),48)!=Status::PASS) return false;
    for(unsigned i=0;i<48;++i) if(alias[i]!=ext[i]) return false;
    return true;
}
static_assert(geometry_fixtures());
static_assert(fixtures());
constexpr bool checkpoint_fixtures() noexcept {
    Base b{};if(!encode({{1,1,0,1},0},b)) return false;
    FixedBuffer<u8,M::CAPACITY> w{};
    J::EVIDENCE e{{J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED}};
    if(checkpoint(b.data(),32,42,w.data(),M::CAPACITY)!=Status::PASS||
       verify(w.data(),M::CAPACITY,b.data(),32,42,e)!=Status::PASS) return false;
    e.lane[0]=J::WITNESS::MISSING;
    if(verify(w.data(),M::CAPACITY,b.data(),32,42,e)!=Status::HOLD) return false;
    w[M::CAPACITY-1]^=1u;
    return verify(w.data(),M::CAPACITY,b.data(),32,42,e)==Status::REJECTED;
}
static_assert(checkpoint_fixtures());
} // namespace pxor::nutmeg::talon32
