// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATLS_CRDLES.hpp"
namespace GLONASS::SLNTEDOG {
inline constexpr unsigned THRICEWISE=3;
inline constexpr unsigned char L[3][4]{{0x49,0xC5,0x82,0x49},{0x49,0xC5,0x82,0x49},{0x49,0xC5,0x82,0x49}};
// JOIN must be side-effect-free and STRAND must have value semantics.
template<class STRAND,class JOIN> constexpr bool recursive_thricewise(STRAND& s,const JOIN& j)noexcept{
 STRAND c=s;for(unsigned d=0;d<THRICEWISE;++d)if(!j.forward(c,d))return false;s=c;return true;}
template<class STRAND,class JOIN> constexpr bool reverse_thricewise(STRAND& s,const JOIN& j)noexcept{
 STRAND c=s;for(unsigned d=THRICEWISE;d!=0;--d)if(!j.reverse(c,d-1))return false;s=c;return true;}
static_assert(sizeof(L)==12);
}
