// SPDX-License-Identifier: 0BSD
#pragma once
#include "../GLONASS/GLONASS_COOKING11_KITCHEN.hpp"
#include "../GLONASS/GLONASS_COOKING11_LONGAS.hpp"
#include "../GLONASS/GLONASS_COOKING11_MEMORY.hpp"
#include "../GLONASS/GLONASS_COOKING11_LASAGNA.hpp"
#include "BIOFIZZ_CROWN_R02.hpp"
// BIOFIZZ OSI R03: computational kitchen and logical Layer 1 boundary.
// No apparatus, wet laboratory, physical signal or network access.
namespace GLONASS::BIOFIZZ::KITCHEN_PHY {
namespace K=::GLONASS::COOKING11::KITCHEN;
namespace R=::GLONASS::COOKING11::LONGAS;
namespace M=::GLONASS::COOKING11::MEMORY;
namespace L=::GLONASS::COOKING11::LASAGNA;
namespace S=::GLONASS::BIOFIZZ::CROWN_R02;
using U=K::U;
using B=S::B;
using Z=S::Z;
using Status=K::STATUS;
inline constexpr Z frame_bytes=S::wire, symbols=frame_bytes*8;
static_assert(frame_bytes==60&&symbols==480);
// Use the original recipes and separate ledgers; do not reinterpret
// founder identifiers as atomic numbers or a recipe PASS as PHY evidence.
constexpr K::REPORT inspect_recipe(const K::RECIPE& r) noexcept {
    return K::COOK(r);
}
constexpr R::RESULT measure(R::RATIO amount,R::RATIO fraction) noexcept {
    return R::TRANSFER(amount,fraction);
}
constexpr K::STATUS inspect_route(const L::ROUTE& r) noexcept {
    return L::VERIFY(r);
}
// Read a single logical binary symbol on demand; MSB-first within an
// octet is an explicit new simulation convention, not actual line coding.
constexpr Status symbol(const B* frame,Z n,Z index,B& out) noexcept {
    if(!frame||n!=frame_bytes||index>=symbols)return Status::REJECTED;
    out=static_cast<B>((frame[index/8]>>(7-index%8))&1u);
    return Status::PASS;
}
// Strict logical receive boundary. Missing symbol span -> HOLD; malformed
// symbols or wrong length -> REJECTED. No write before all input is valid.
// Caller supplies readable spans and serialized access; overlap is safe.
// Does not perform CROWN parity, authenticate a frame or establish timing.
constexpr Status receive(const B* input,Z n,B* dst,Z cap) noexcept {
    if(!dst||cap!=frame_bytes||n>symbols)return Status::REJECTED;
    if(!input&&n)return Status::REJECTED;
    for(Z i=0;i<n;++i)if(input[i]>1)return Status::REJECTED;
    if(n!=symbols)return Status::HOLD;
    B staged[frame_bytes]{};
    for(Z i=0;i<symbols;++i)
        staged[i/8]|=static_cast<B>(input[i]<<(7-i%8));
    for(Z i=0;i<frame_bytes;++i)dst[i]=staged[i];
    return Status::PASS;
}
constexpr bool fixture() noexcept {
    S::BASE b{};
    for(Z i=0;i<S::payload;++i)b.byte[i]=static_cast<B>(19+37*i);
    const auto f=S::encode(b);
    B input[symbols]{},out[frame_bytes]{};
    for(Z i=0;i<symbols;++i)
        if(symbol(f.byte,frame_bytes,i,input[i])!=Status::PASS)return false;
    if(receive(input,symbols-1,out,frame_bytes)!=Status::HOLD)return false;
    for(Z i=0;i<frame_bytes;++i)if(out[i])return false;
    input[479]=2;
    if(receive(input,symbols,out,frame_bytes)!=Status::REJECTED)return false;
    for(Z i=0;i<frame_bytes;++i)if(out[i])return false;
    if(symbol(f.byte,frame_bytes,479,input[479])!=Status::PASS||
       receive(input,symbols,out,frame_bytes)!=Status::PASS)return false;
    for(Z i=0;i<frame_bytes;++i)if(out[i]!=f.byte[i])return false;
    if(receive(input,symbols,input,frame_bytes)!=Status::PASS)return false;
    for(Z i=0;i<frame_bytes;++i)if(input[i]!=f.byte[i])return false;
    B guard=69;
    return symbol(f.byte,frame_bytes,symbols,guard)==Status::REJECTED&&guard==69&&
        measure({23,3},{3,7}).value.n==23&&measure({23,3},{3,7}).value.d==7&&
        inspect_recipe(K::RECIPE{}).status==Status::REJECTED&&
        inspect_route(L::ROUTE{})==Status::REJECTED;
}
static_assert(fixture());
inline constexpr bool RELEASE_HOLD=true;
}
