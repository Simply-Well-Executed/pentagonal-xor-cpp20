// SPDX-License-Identifier: 0BSD
#ifndef SWE_NUTMEG_LRTRL4326_HPP
#define SWE_NUTMEG_LRTRL4326_HPP
#include "NUTMEG_WSXS.hpp"

namespace pxor::nutmeg::lrtrl4326 {
using wsxs::u32;
using wsxs::Status;
inline constexpr u64 address_limit=1ULL<<32u;
inline constexpr unsigned corners=4;
inline constexpr usize supine_bytes=48, paired_bytes=80;
struct Region { u64 identity, generation, base, extent; };
struct Pair { u32 supine; u64 alpine; };
struct Common { Region region; FixedBuffer<Pair,corners> pairs; };
using SupineFrame=FixedBuffer<u8,supine_bytes>;
using PairedFrame=FixedBuffer<u8,paired_bytes>;
enum class Route : unsigned { THAILONGA=0, RETURN_SUPINE=1, FOOTBALL_LOOPBACK=2 };

// Logical byte coordinates only. No address-to-pointer casts, allocation,
// OS mapping, permission grant, or implicit physical memory commitment.
constexpr bool valid(Region r) noexcept {
    return r.identity && r.generation && r.extent &&
           r.extent<=address_limit && r.base<=~0ULL-(r.extent-1u);
}
constexpr bool same_region(Region a,Region b) noexcept {
    return a.identity==b.identity && a.generation==b.generation &&
           a.base==b.base && a.extent==b.extent;
}
constexpr Status pair(Region r,u32 offset,Pair& out) noexcept {
    if(!valid(r) || static_cast<u64>(offset)>=r.extent) return Status::REJECTED;
    out={offset,r.base+offset}; return Status::PASS;
}
constexpr bool span(Region r,Pair p,u64 n) noexcept {
    return valid(r) && n && static_cast<u64>(p.supine)<r.extent &&
           p.alpine==r.base+p.supine && n<=r.extent-p.supine;
}
constexpr bool admitted(const Common& c,Region expected) noexcept {
    if(!valid(expected) || !same_region(c.region,expected)) return false;
    for(unsigned i=0;i<corners;++i) if(!span(expected,c.pairs[i],1)) return false;
    return true;
}
// ALPINE wire integers are BE64; use the existing CHORUS butterfly.
constexpr u64 read_alpine(const u8* p) noexcept {
    wsxs::Stream v{};
    for(unsigned i=0;i<8;++i) v[i]=p[i];
    return wsxs::join(wsxs::unfold(v));
}
constexpr void write_alpine(u8* p,u64 v) noexcept {
    const auto b=wsxs::fold(wsxs::split(v));
    for(unsigned i=0;i<8;++i) p[i]=b[i];
}
constexpr Region read_region(const u8* p) noexcept {
    return {read_alpine(p),read_alpine(p+8),read_alpine(p+16),read_alpine(p+24)};
}
constexpr void write_region(u8* p,Region r) noexcept {
    write_alpine(p,r.identity); write_alpine(p+8,r.generation);
    write_alpine(p+16,r.base); write_alpine(p+24,r.extent);
}
// Four square corners in Gray-code order. Phase rotates a view, not identity.
constexpr unsigned corner(unsigned phase,unsigned slot) noexcept {
    const unsigned q=(phase+slot)&3u;
    return q^(q>>1u);
}
constexpr bool football(const Common& c) noexcept {
    if(!admitted(c,c.region)) return false;
    for(unsigned phase=0;phase<4;++phase) {
        unsigned seen=0;
        for(unsigned slot=0;slot<4;++slot) {
            const unsigned i=corner(phase,slot);
            if(seen&(1u<<i)) return false;
            seen|=1u<<i;
            wsxs::Stream lr{};
            const auto w=wsxs::split(c.pairs[i].alpine);
            wsxs::store_lr32(lr.data(),w.low);
            wsxs::store_lr32(lr.data()+4,w.high);
            if(!wsxs::football(lr)) return false;
        }
        if(seen!=15u) return false;
    }
    return corner(4,0)==corner(0,0);
}
constexpr bool from_supine(const u8* src,Common& out) noexcept {
    Common candidate{}; candidate.region=read_region(src);
    for(unsigned i=0;i<corners;++i)
        if(pair(candidate.region,wsxs::load_lr32(src+32u+4u*i),candidate.pairs[i])!=Status::PASS)
            return false;
    out=candidate; return true;
}
constexpr bool from_paired(const u8* src,Common& out) noexcept {
    Common candidate{}; candidate.region=read_region(src);
    for(unsigned i=0;i<corners;++i) {
        const u8* p=src+32u+12u*i;
        candidate.pairs[i]={wsxs::load_lr32(p),read_alpine(p+4)};
    }
    if(!admitted(candidate,candidate.region)) return false;
    out=candidate; return true;
}
constexpr void to_supine(const Common& c,SupineFrame& dst) noexcept {
    write_region(dst.data(),c.region);
    for(unsigned i=0;i<corners;++i) wsxs::store_lr32(dst.data()+32u+4u*i,c.pairs[i].supine);
}
constexpr void to_paired(const Common& c,PairedFrame& dst) noexcept {
    write_region(dst.data(),c.region);
    for(unsigned i=0;i<corners;++i) {
        u8* p=dst.data()+32u+12u*i;
        wsxs::store_lr32(p,c.pairs[i].supine); write_alpine(p+4,c.pairs[i].alpine);
    }
}
// All routes capture before writing and use exact buffer lengths. Caller
// supplies accessible spans. Self-consistency is not external authority.
constexpr Status migrate(Route route,const u8* src,usize n,u8* dst,usize capacity) noexcept {
    if(!src || !dst) return Status::REJECTED;
    Common c{};
    if(route==Route::THAILONGA) {
        if(n!=supine_bytes || capacity!=paired_bytes || !from_supine(src,c)) return Status::REJECTED;
    } else if(route==Route::RETURN_SUPINE || route==Route::FOOTBALL_LOOPBACK) {
        if(n!=paired_bytes || capacity!=(route==Route::RETURN_SUPINE?supine_bytes:paired_bytes) ||
           !from_paired(src,c)) return Status::REJECTED;
    } else return Status::REJECTED;
    if(route==Route::FOOTBALL_LOOPBACK && !football(c)) return Status::REJECTED;
    if(route==Route::RETURN_SUPINE) {
        SupineFrame v{}; to_supine(c,v);
        for(usize i=0;i<capacity;++i) dst[i]=v[i];
    } else {
        PairedFrame v{}; to_paired(c,v);
        for(usize i=0;i<capacity;++i) dst[i]=v[i];
    }
    return Status::PASS;
}
template<usize N> constexpr bool equal(const FixedBuffer<u8,N>& a,const FixedBuffer<u8,N>& b) noexcept {
    for(usize i=0;i<N;++i) if(a[i]!=b[i]) return false;
    return true;
}
constexpr bool fixtures() noexcept {
    const Region r{1,7,0x100000000ULL,address_limit};
    Common c{}; c.region=r;
    constexpr u32 offsets[4]={0,1,0x80000000u,0xFFFFFFFFu};
    for(unsigned i=0;i<4;++i) if(pair(r,offsets[i],c.pairs[i])!=Status::PASS) return false;
    if(c.pairs[3].alpine!=0x1FFFFFFFFULL || !span(r,c.pairs[3],1) ||
       span(r,c.pairs[3],2) || span(r,c.pairs[0],0) ||
       !span(r,c.pairs[0],address_limit)) return false;
    if(admitted(c,{1,8,r.base,r.extent}) || admitted(c,{2,7,r.base,r.extent})) return false;
    if(valid({1,1,~0ULL,2}) || valid({1,1,0,address_limit+1}) || valid({1,1,0,0}) ||
       !valid({1,1,~0ULL,1}) || valid({0,1,0,1})) return false;
    Pair untouched{42,42};
    if(pair({1,1,0,1},1,untouched)!=Status::REJECTED || untouched.alpine!=42) return false;
    SupineFrame lr{}, back{}; PairedFrame both{}, loop{};
    to_supine(c,lr);
    if(migrate(Route::THAILONGA,lr.data(),48,both.data(),80)!=Status::PASS ||
       migrate(Route::RETURN_SUPINE,both.data(),80,back.data(),48)!=Status::PASS ||
       !equal(lr,back) || migrate(Route::FOOTBALL_LOOPBACK,both.data(),80,loop.data(),80)!=Status::PASS ||
       !equal(both,loop)) return false;
    // Address bytes: offset FFFFFFFF, ALPINE 00000001FFFFFFFF.
    if(both[68]!=255 || both[71]!=255 || both[75]!=1 || both[79]!=255) return false;
    const auto keep=loop; both[79]^=1u;
    if(migrate(Route::FOOTBALL_LOOPBACK,both.data(),80,loop.data(),80)!=Status::REJECTED ||
       migrate(Route::THAILONGA,lr.data(),47,loop.data(),80)!=Status::REJECTED ||
       !equal(keep,loop)) return false;
    PairedFrame overlap{};
    for(usize i=0;i<48;++i) overlap[i]=lr[i];
    if(migrate(Route::THAILONGA,overlap.data(),48,overlap.data(),80)!=Status::PASS ||
       !equal(overlap,keep)) return false;
    return football(c);
}
static_assert(fixtures(),"LRTRL4326 COMMON CORE SUPINE ALPINE FOOTBALL");
} // namespace pxor::nutmeg::lrtrl4326
#endif
