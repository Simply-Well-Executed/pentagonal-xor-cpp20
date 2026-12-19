// SPDX-License-Identifier: 0BSD
#pragma once
#include "SCANNINGSTAR.hpp"
#include "BIOMIZZ_CALCU.hpp"
#include "ANNUM.hpp"
#include "CUP_OF_TEA.hpp"
namespace GLONASS::BIOMIZZ_ZED {
using U=unsigned long long;
namespace S=::GLONASS::SCANNINGSTAR;
namespace A=::GLONASS::CONCERTO::ANNUM;
enum class STATE:unsigned char { HOLD,PASS,FAIL };
struct WITNESS { bool value=true,present=false; U source=0; };
constexpr STATE state(WITNESS w) noexcept {
 return !w.present||!w.source?STATE::HOLD:w.value?STATE::PASS:STATE::FAIL;
}
// Distinct types prevent accidental lane substitution. Proposed LAB roles.
struct P1_LN {WITNESS w;};
struct P2_SURVIVAL {WITNESS w;};
struct P3_HAZARD {WITNESS w;};
struct P4_COPULA {WITNESS w;};
struct P5_ANNUM {WITNESS w;};
struct Q1_PROVENANCE {WITNESS w;};
struct Q2_QUALIFICATION {WITNESS w;};
struct STARS {
 P1_LN p1;P2_SURVIVAL p2;P3_HAZARD p3;P4_COPULA p4;P5_ANNUM p5;
 Q1_PROVENANCE q1;Q2_QUALIFICATION q2;
};
struct BOOLEANSTAR {STATE p=STATE::HOLD,q=STATE::HOLD;unsigned present=0,passed=0;};
constexpr STATE merge(STATE a,STATE b) noexcept {
 return a==STATE::FAIL||b==STATE::FAIL?STATE::FAIL:
 a==STATE::HOLD||b==STATE::HOLD?STATE::HOLD:STATE::PASS;
}
constexpr BOOLEANSTAR evaluate(const STARS& s) noexcept {
 WITNESS w[]={s.p1.w,s.p2.w,s.p3.w,s.p4.w,s.p5.w,s.q1.w,s.q2.w};
 S::BOOLEANSTAR p;BOOLEANSTAR r{};r.q=STATE::PASS;
 for(unsigned i=0;i<7;++i){
  auto v=state(w[i]);
  if(v!=STATE::HOLD){r.present|=1u<<i;if(v==STATE::PASS)r.passed|=1u<<i;}
  if(i<5){if(v!=STATE::HOLD)p.scan(i,v==STATE::PASS);}
  else r.q=merge(r.q,v);
 }
 auto z=p.loopback0();r.p=z==S::STATE::PASS?STATE::PASS:z==S::STATE::FAIL?STATE::FAIL:STATE::HOLD;
 return r;
}
// All 2^7 inclusion masks and 3^7 evidence assignments, in fixed lane order.
// A subset is descriptive; omitted required lanes never qualify a full result.
inline constexpr unsigned SUBSETS=128,ASSIGNMENTS=2187;
struct ASSORTMENT {unsigned mask,assignment;STATE lane[7];};
constexpr bool assortment(unsigned mask,unsigned code,ASSORTMENT& out) noexcept {
 if(mask>=SUBSETS||code>=ASSIGNMENTS)return false;
 ASSORTMENT r{mask,code,{}};
 for(unsigned i=0;i<7;++i){r.lane[i]=(mask&(1u<<i))?static_cast<STATE>(code%3):STATE::HOLD;code/=3;}
 out=r;return true;
}
// XX is an involution on the seven lane coordinates, not a new observation.
constexpr unsigned xx(unsigned mask) noexcept {
 unsigned r=0;for(unsigned i=0;i<7;++i)if(mask&(1u<<i))r|=1u<<(6-i);return r;
}
struct XXX {unsigned original,first,second,third;};
constexpr bool fold(unsigned mask,XXX& out) noexcept {
 if(mask>=SUBSETS)return false;
 unsigned a=xx(mask),b=xx(a),c=xx(b);out={mask,a,b,c};return true;
}
struct ZED {STARS source{};BOOLEANSTAR star{};XXX trace{};STATE evidence=STATE::HOLD;};
constexpr ZED project(const STARS& s) noexcept {
 ZED z{};z.source=s;z.star=evaluate(s);fold(z.star.present,z.trace);
 z.evidence=merge(z.star.p,z.star.q);return z;
}
// Evidence routing is not empirical calibration or a credit decision.
constexpr bool regression() noexcept {
 STARS s{};if(project(s).evidence!=STATE::HOLD)return false;
 WITNESS w{true,true,1};s={{w},{w},{w},{w},{w},{w},{w}};
 if(project(s).evidence!=STATE::PASS)return false;
 s.q2.w.value=false;if(project(s).evidence!=STATE::FAIL)return false;
 for(unsigned m=0;m<SUBSETS;++m){XXX f{};if(!fold(m,f)||f.second!=m||f.first!=f.third)return false;}
 ASSORTMENT a{};return assortment(127,2186,a)&&a.lane[0]==STATE::FAIL&&a.lane[6]==STATE::FAIL&&!assortment(128,0,a);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,CREDIT_DECISION_AUTHORIZED=false,RELEASE_HOLD=true;
}
