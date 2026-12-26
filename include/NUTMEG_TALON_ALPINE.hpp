// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON32.hpp"

namespace pxor::nutmeg::talon_alpine {
namespace T=talon32;
namespace C=lrtrl4326;
namespace A=anena;
using Status=T::Status;
inline constexpr usize endpoint_bytes=16;
using Endpoints=FixedBuffer<u8,endpoint_bytes>;

// ALPINE HEAD and TAIL are the inclusive logical region endpoints.
// Both are BE64 views derived from the same 32-byte canonical state.
// They are not native pointers, new authority, or extra persisted state.
constexpr bool endpoints(A::head::State h,Endpoints& out) noexcept {
    T::Base validated{};
    if(!T::encode(h,validated)) return false;
    Endpoints e{};
    C::write_alpine(e.data(),h.region.base);
    C::write_alpine(e.data()+8,h.region.base+h.region.extent-1u);
    out=e;return true;
}
namespace head {
constexpr Status orient(const u8* trusted,usize n,u8* dst,usize cap) noexcept {
    A::head::State h{};Endpoints e{};
    if(!dst||cap!=endpoint_bytes||!T::decode(trusted,n,h)||!endpoints(h,e))
        return Status::REJECTED;
    for(unsigned i=0;i<endpoint_bytes;++i) dst[i]=e[i];
    return Status::PASS;
}
} // namespace head

namespace maestro {
// TAIL closes one accepted forward tick. Check the ALPINE endpoints again
// before publication; an application step also retains the existing anena
// and FOOTBALL checks through FLUTTER. No reverse-time or reverse-bit action.
// Base-only ticks carry no application witness. No automatic execution.
constexpr Status step(const u8* trusted,usize tn,const u8* src,usize n,
                      unsigned permit,u8* dst,usize cap) noexcept {
    A::head::State h{},next{};Endpoints before{},after{};
    if(!dst||!T::decode(trusted,tn,h)||!endpoints(h,before)||
       (n!=T::base_bytes&&n!=T::extended_bytes)||cap!=n) return Status::REJECTED;
    T::Extended staged{};
    const auto route=n==T::base_bytes?T::Route::BASE_TICK:T::Route::FLUTTER;
    const auto status=T::convert(route,trusted,tn,src,n,permit,staged.data(),n);
    if(status!=Status::PASS) return status;
    if(!T::decode(staged.data(),T::base_bytes,next)||!endpoints(next,after)||
       !C::same_region(h.region,next.region)||h.tick==~0ULL||
       next.tick!=h.tick+1u||!C::equal(before,after)) return Status::REJECTED;
    for(usize i=0;i<n;++i) dst[i]=staged[i];
    return Status::PASS;
}
} // namespace maestro

constexpr bool fixtures() noexcept {
    const C::Region r{1,7,7*T::O::BANK,T::O::BANK};
    const A::head::State h{r,0};
    T::Base b{},next{};
    Endpoints e{},closed{};
    if(!T::encode(h,b)||head::orient(b.data(),32,e.data(),16)!=Status::PASS||
       C::read_alpine(e.data())!=0x700000000ULL||
       C::read_alpine(e.data()+8)!=0x7ffffffffULL) return false;
    // Independent fixed byte witnesses for ALPINE ordering.
    if(e[3]!=7||e[7]!=0||e[11]!=7||e[12]!=255||e[15]!=255) return false;
    if(maestro::step(b.data(),32,b.data(),32,1,next.data(),32)!=Status::PASS||
       head::orient(next.data(),32,closed.data(),16)!=Status::PASS||!C::equal(e,closed)) return false;
    A::head::State nh{};if(!T::decode(next.data(),32,nh)||nh.tick!=1) return false;
    const auto keep=next;
    if(maestro::step(b.data(),32,b.data(),32,0,next.data(),32)!=Status::HOLD||
       maestro::step(b.data(),32,next.data(),32,1,next.data(),32)!=Status::REJECTED||
       maestro::step(b.data(),32,b.data(),32,2,next.data(),32)!=Status::REJECTED||
       !C::equal(keep,next)) return false;
    C::Common c{};c.region=r;
    for(unsigned i=0;i<4;++i) if(C::pair(r,i,c.pairs[i])!=C::Status::PASS) return false;
    T::Extended ext{},out{};
    if(!T::encode_extended(h,c,ext)||
       maestro::step(b.data(),32,ext.data(),48,1,out.data(),48)!=Status::PASS) return false;
    for(unsigned i=0;i<32;++i) if(out[i]!=next[i]) return false;
    for(unsigned i=32;i<48;++i) if(out[i]!=ext[i]) return false;
    if(maestro::step(b.data(),32,ext.data(),48,1,ext.data(),48)!=Status::PASS||
       !C::equal(ext,out)) return false;
    T::Base one{};
    if(!T::encode({{1,1,T::O::BANK,1},0},one)||
       head::orient(one.data(),32,e.data(),16)!=Status::PASS) return false;
    return C::read_alpine(e.data())==T::O::BANK&&
           C::read_alpine(e.data()+8)==T::O::BANK;
}
static_assert(fixtures(),"TALON ALPINE HEAD and MAESTRO TAIL");
} // namespace pxor::nutmeg::talon_alpine
