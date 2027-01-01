// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_R04.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PIKINGSTAR_R04;namespace D=P::D;namespace T=P::T;
using S=T::Status;using O=T::Op;
constexpr bool mask(unsigned m){
 D::Context c{7,8,9,D::Kind::SCALAR,D::Policy::INDUCE_JIE};
 P::Observation o{};o.mode=P::Mode::SIMULATED;o.present=m;
 P::Evidence e{};T::Ratio out{99,1};unsigned n=0;
 for(unsigned i=0;i<5;++i)if(m&(1u<<i))++n;
 const auto s=P::attempt(c,O::ADD,{1,6},{1,15},o,out,e);
 return P::audit(e)&&e.crown_attempted&&(n>=3?
 s==S::PASS&&e.wide_attempted&&e.header_match&&e.published&&P::A::same(out,{7,30}):
 s==S::HOLD&&!e.wide_attempted&&!e.header_match&&!e.published&&P::A::same(out,{99,1}));
}
constexpr bool fixtures(){
 D::Context c{7,8,9,D::Kind::SCALAR,D::Policy::AUTO};
 P::Evidence e{};P::Observation o{};T::Ratio out{};
 if(P::attempt(c,O::ADD,{1,6},{1,15},o,out,e)!=S::PASS||e.crown_attempted||!P::audit(e))return false;
 c.policy=D::Policy::INDUCE_JIE;o.mode=P::Mode::SUPPLIED;
 if(D::seal(c,O::ADD,D::Reason::INDUCED,o.frame)!=S::PASS)return false;
 if(P::attempt(c,O::ADD,{1,6},{1,15},o,out,e)!=S::PASS||!e.header_match)return false;
 auto stale=c;++stale.generation;
 if(P::attempt(stale,O::ADD,{1,6},{1,15},o,out,e)!=S::REJECTED||e.wide_attempted||!P::audit(e))return false;
 o.frame.byte[0]^=1;
 if(P::attempt(c,O::ADD,{1,6},{1,15},o,out,e)!=S::REJECTED||e.wide_attempted||!P::audit(e))return false;
 e.header_match=true;if(P::audit(e))return false;
 P::Journal j({7,8,9,2});o={};o.mode=P::Mode::SIMULATED;o.present=1;
 if(j.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=S::HOLD||j.size()!=1)return false;
 if(j.execute(c,O::ADD,{1,6},{1,15},o,out).admission!=P::A::Admission::SCOPE_REJECTED||j.size()!=1)return false;
 ++c.ticket;o={};
 if(j.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=S::PASS||j.size()!=2||!j.audit())return false;
 ++c.ticket;
 return j.execute(c,O::ADD,{1,6},{1,15},o,out).admission==P::A::Admission::CAPACITY_HOLD;
}
static_assert(fixtures());static_assert(mask(0));static_assert(mask(7));static_assert(mask(31));
int main(){
 if(!fixtures())return 1;
 for(unsigned i=0;i<32;++i)if(!mask(i))return 2;
 return 0;
}
