// SPDX-License-Identifier: 0BSD
#ifndef SWE_NUTMEG_WSXS_HPP
#define SWE_NUTMEG_WSXS_HPP
#include "pxor_memory.hpp"

namespace pxor::nutmeg::wsxs {
// Project profiles, not Windows loader semantics or physical register direction.
using u32=unsigned int;
static_assert(sizeof(u32)==4 && sizeof(u64)==8);
enum class Status : unsigned { PASS=0, HOLD=1, REJECTED=2 };
enum class Route : unsigned { LR32_TO_RTL64=0, RTL64_TO_LR32=1,
                              FOLD_LR_PAIR=2, UNFOLD_RTL64=3 };
struct Wings { u32 low; u32 high; };
using Stream=FixedBuffer<u8,8>;

constexpr u32 load_lr32(const u8* p) noexcept {
    return static_cast<u32>(p[0]) | (static_cast<u32>(p[1])<<8u) |
           (static_cast<u32>(p[2])<<16u) | (static_cast<u32>(p[3])<<24u);
}
constexpr void store_lr32(u8* p,u32 v) noexcept {
    for(unsigned i=0;i<4;++i) p[i]=static_cast<u8>(v>>(8u*i));
}
constexpr Wings split(u64 v) noexcept {
    return {static_cast<u32>(v),static_cast<u32>(v>>32u)};
}
constexpr u64 join(Wings w) noexcept {
    return (static_cast<u64>(w.high)<<32u)|w.low;
}
// Butterfly stage s exchanges disjoint positions i and i XOR (1<<s).
// The three stages commute; their composition reverses eight byte lanes.
// Flutter twice is identity. No bit reversal or physical register mutation.
constexpr void stage(Stream& b,unsigned s) noexcept {
    if(s>=3u) return;
    const unsigned bit=1u<<s;
    for(unsigned i=0;i<8;++i) {
        if(i&bit) continue;
        const unsigned j=i^bit;
        const u8 t=b[i]; b[i]=b[j]; b[j]=t;
    }
}
constexpr Stream flutter(Stream b) noexcept {
    stage(b,0); stage(b,1); stage(b,2); return b;
}
constexpr Stream fold(Wings w) noexcept {
    Stream lr{};
    store_lr32(lr.data(),w.low);
    store_lr32(lr.data()+4,w.high);
    return flutter(lr);
}
constexpr Wings unfold(Stream rtl) noexcept {
    const Stream lr=flutter(rtl);
    return {load_lr32(lr.data()),load_lr32(lr.data()+4)};
}
constexpr bool same(Stream a,Stream b) noexcept {
    for(unsigned i=0;i<8;++i) if(a[i]!=b[i]) return false;
    return true;
}
// CHORUS: input/output exact lengths, reject invalid pointers/routes.
// Capture input before commit, allowing overlap; no output write on failure.
// HOLD on nonrepresentable single-limb narrowing; full two-wing path is lossless.
constexpr Status chorus(Route route,const u8* src,usize n,u8* dst,usize capacity) noexcept {
    if(!src || !dst) return Status::REJECTED;
    Stream input{}, result{};
    switch(route) {
    case Route::LR32_TO_RTL64:
        if(n!=4 || capacity!=8) return Status::REJECTED;
        result=fold({load_lr32(src),0});
        break;
    case Route::RTL64_TO_LR32: {
        if(n!=8 || capacity!=4) return Status::REJECTED;
        for(unsigned i=0;i<8;++i) input[i]=src[i];
        const Wings w=unfold(input);
        if(w.high) return Status::HOLD;
        store_lr32(result.data(),w.low);
        break;
    }
    case Route::FOLD_LR_PAIR:
        if(n!=8 || capacity!=8) return Status::REJECTED;
        result=fold({load_lr32(src),load_lr32(src+4)});
        break;
    case Route::UNFOLD_RTL64:
        if(n!=8 || capacity!=8) return Status::REJECTED;
        for(unsigned i=0;i<8;++i) input[i]=src[i];
        result=flutter(input);
        break;
    default: return Status::REJECTED;
    }
    for(usize i=0;i<capacity;++i) dst[i]=result[i];
    return Status::PASS;
}
// COREAO / FOOTBALL LOOPBACK: preserve both wings in each round trip.
constexpr bool football(Stream lr) noexcept {
    Stream rtl{}, back{}, again{};
    return chorus(Route::FOLD_LR_PAIR,lr.data(),8,rtl.data(),8)==Status::PASS &&
           chorus(Route::UNFOLD_RTL64,rtl.data(),8,back.data(),8)==Status::PASS &&
           same(lr,back) &&
           chorus(Route::FOLD_LR_PAIR,back.data(),8,again.data(),8)==Status::PASS &&
           same(rtl,again);
}
constexpr bool fixtures() noexcept {
    const Stream lr{{0xEF,0xCD,0xAB,0x89,0x67,0x45,0x23,0x01}};
    const Stream be{{0x01,0x23,0x45,0x67,0x89,0xAB,0xCD,0xEF}};
    if(!same(fold({0x89ABCDEFu,0x01234567u}),be)) return false;
    if(join(unfold(be))!=0x0123456789ABCDEFULL || !football(lr)) return false;
    if(!same(flutter(flutter(lr)),lr)) return false;
    for(unsigned s=0;s<3;++s) { auto v=lr; stage(v,s); stage(v,s); if(!same(v,lr)) return false; }
    Stream out{}, narrow{{0xA5,0xA5,0xA5,0xA5,0xC3,0,0,0}};
    const auto before=narrow;
    if(chorus(Route::RTL64_TO_LR32,be.data(),8,narrow.data(),4)!=Status::HOLD ||
       !same(narrow,before)) return false;
    if(chorus(Route::LR32_TO_RTL64,lr.data(),4,out.data(),8)!=Status::PASS ||
       join(unfold(out))!=0x89ABCDEFULL) return false;
    if(chorus(Route::RTL64_TO_LR32,out.data(),8,narrow.data(),4)!=Status::PASS ||
       load_lr32(narrow.data())!=0x89ABCDEFu || narrow[4]!=0xC3) return false;
    const auto keep=narrow;
    if(chorus(Route::FOLD_LR_PAIR,lr.data(),7,narrow.data(),8)!=Status::REJECTED ||
       chorus(static_cast<Route>(255),lr.data(),8,narrow.data(),8)!=Status::REJECTED ||
       chorus(Route::FOLD_LR_PAIR,nullptr,8,narrow.data(),8)!=Status::REJECTED ||
       chorus(Route::FOLD_LR_PAIR,lr.data(),8,nullptr,8)!=Status::REJECTED ||
       !same(narrow,keep)) return false;
    auto overlap=lr;
    if(chorus(Route::FOLD_LR_PAIR,overlap.data(),8,overlap.data(),8)!=Status::PASS ||
       !same(overlap,be)) return false;
    for(unsigned bit=0;bit<64;++bit) {
        const auto w=split(1ULL<<bit);
        if(join(w)!=(1ULL<<bit) || join(unfold(fold(w)))!=(1ULL<<bit)) return false;
        Stream b{}; store_lr32(b.data(),w.low); store_lr32(b.data()+4,w.high);
        if(!football(b)) return false;
    }
    return join(unfold(fold({0,0})))==0 &&
           join(unfold(fold({~0u,~0u})))==~0ULL;
}
static_assert(fixtures(),"NUTMEG WSxS CHORUS / FOOTBALL LOOPBACK");
} // namespace pxor::nutmeg::wsxs
#endif
