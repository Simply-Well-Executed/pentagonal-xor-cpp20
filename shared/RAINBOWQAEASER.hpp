// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBOWPHAESTAR.hpp"
namespace GLONASS::RAINBOWQAEASER {
namespace P=::GLONASS::RAINBOWPHAESTAR;
struct ROUTE {
 P::PHAESTAR source{};
 qaeaser::fold forward{},reverse{};
 qaeaser::state projected{};
 bool valid=false;
};
constexpr bool equal(const qaeaser::state& a,const qaeaser::state& b) noexcept {
 if(a.bits!=b.bits)return false;
 for(unsigned i=0;i<5;++i)if(a.phase.numerator[i]!=b.phase.numerator[i])return false;
 return true;
}
constexpr bool equal_fold(const qaeaser::fold& a,const qaeaser::fold& b) noexcept {
 if(a.dimension!=b.dimension)return false;
 for(unsigned i=0;i<5;++i)if(a.source[i]!=b.source[i]||a.negative[i]!=b.negative[i]||a.offset[i]!=b.offset[i])return false;
 return true;
}
constexpr ROUTE make(const P::PHAESTAR& p,const qaeaser::fold* steps,unsigned count) noexcept {
 if(!P::verify(p)||count>9)return {};
 qaeaser::fold f{},r{};qaeaser::state projected{};
 if(!qaeaser::QUANTUM_QAEASER(p.dimension,steps,count,f)||
 !qaeaser::inverse(f,r)||!qaeaser::apply(f,p.phase,projected))return {};
 return {p,f,r,projected,true};
}
constexpr bool verify(const ROUTE& r) noexcept {
 if(!r.valid||!P::verify(r.source)||r.forward.dimension!=r.source.dimension)return false;
 qaeaser::fold inverse{};qaeaser::state forward{},back{};
 return qaeaser::inverse(r.forward,inverse)&&equal_fold(inverse,r.reverse)&&
 qaeaser::apply(r.forward,r.source.phase,forward)&&equal(forward,r.projected)&&
 qaeaser::apply(r.reverse,r.projected,back)&&equal(back,r.source.phase);
}
constexpr bool recover(const ROUTE& r,P::PHAESTAR& out) noexcept {
 if(!verify(r))return false;
 out=r.source;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
