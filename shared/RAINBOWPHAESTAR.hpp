// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBOWSTAR.hpp"
namespace GLONASS::RAINBOWPHAESTAR {
namespace S=::GLONASS::RAINBOWSTAR;
namespace J=S::J;
// Prefix base-five address, reversible only together with retained suffix.
// Phase is an independent exact 1/32-turn lattice, not color radian 3.14.
struct PHAESTAR {
 S::STAR source{};
 unsigned dimension{},prefix{},suffix{},suffix_scale{};
 qaeaser::state phase{};
 bool valid=false;
};
constexpr unsigned power5(unsigned n) noexcept {
 if(n>5)return 0;
 unsigned v=1;for(unsigned i=0;i<n;++i)v*=5;return v;
}
constexpr PHAESTAR make(const S::STAR& s,unsigned dimension) noexcept {
 if(!S::verify(s)||dimension<1||dimension>5)return {};
 const unsigned scale=power5(5-dimension);
 const unsigned digits[5]={s.digits.a,s.digits.b,s.digits.c,s.digits.d,s.digits.e};
 qaeaser::state phase{};
 // All active Boolean axes initially true; inactive axes remain zero.
 phase.bits=(1u<<dimension)-1;
 for(unsigned i=0;i<dimension;++i)phase.phase.numerator[i]=digits[i];
 return {s,dimension,s.q/scale,s.q%scale,scale,phase,true};
}
constexpr bool verify(const PHAESTAR& p) noexcept {
 if(!p.valid)return false;
 const auto ref=make(p.source,p.dimension);
 if(!ref.valid||p.prefix!=ref.prefix||p.suffix!=ref.suffix||
 p.suffix_scale!=ref.suffix_scale||p.phase.bits!=ref.phase.bits)return false;
 for(unsigned i=0;i<5;++i)if(p.phase.phase.numerator[i]!=ref.phase.phase.numerator[i])return false;
 return true;
}
constexpr bool recover(const PHAESTAR& p,unsigned& q) noexcept {
 if(!verify(p))return false;
 q=p.prefix*p.suffix_scale+p.suffix;return true;
}
constexpr PHAESTAR phaestar1D(const S::STAR& s) noexcept{return make(s,1);}
constexpr PHAESTAR phaestar2D(const S::STAR& s) noexcept{return make(s,2);}
constexpr PHAESTAR phaestar3D(const S::STAR& s) noexcept{return make(s,3);}
constexpr PHAESTAR phaestar4D(const S::STAR& s) noexcept{return make(s,4);}
constexpr PHAESTAR phaestar5D(const S::STAR& s) noexcept{return make(s,5);}
inline constexpr bool RELEASE_HOLD=true;
}
