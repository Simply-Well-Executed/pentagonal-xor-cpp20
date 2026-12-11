// SPDX-License-Identifier: 0BSD
#pragma once
#include "MINTREE.hpp"
namespace GLONASS::CATLS_CRDLES {
using MINTREE::U64;using MINTREE::FOLD;
inline constexpr unsigned char L[4]{0x49,0xC5,0x82,0x49};
inline constexpr U64 LEVELS[4]{8,9,16,17};
struct PYRAMID final{
 constexpr FOLD cradle(unsigned i)const noexcept{return FOLD{i<4?LEVELS[i]:0};}
 constexpr U64 elements()const noexcept{return 50;}
 constexpr U64 pairs()const noexcept{return 24;}
 constexpr U64 centers()const noexcept{return 2;}
 constexpr bool loopback0()const noexcept{
 U64 n=0,p=0,c=0;
 for(unsigned j=0;j<4;++j){auto f=cradle(j);p+=f.pairs();c+=f.remainder();for(U64 i=0;i<f.length();++i){if(f.loopback0(i)!=MINTREE::STATE::PASS)return false;++n;}}
 return n==elements()&&p==pairs()&&c==centers()&&2*p+c==n;}
};
inline constexpr PYRAMID CATLS{};
static_assert(CATLS.loopback0());
}
