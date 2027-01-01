// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_CENTRAL_AXIOM.hpp"
#include "GLONASS_JETENGINE.hpp"
namespace GLONASS::VECTORSTAR {
namespace J=JETENGINE;
namespace C=CENTRAL_AXIOM;
using J::U;using J::VECTOR464;
struct PsI { U numerator=233337ULL,denominator=100000ULL; };
inline constexpr PsI BiPi{};
struct CHANNEL { VECTOR464 value{}; U source{},revision{}; };
struct STATE { CHANNEL channel[5]{}; U identity{},revision{}; };
constexpr bool VALID(const STATE& s) noexcept {
 if(!s.identity||!s.revision)return false;
 for(unsigned i=0;i<5;++i)
 if(!s.channel[i].source||!s.channel[i].revision||!AVIATOR::VALID(s.channel[i].value))return false;
 return true;
}
constexpr bool SLIPSLIDELONGA(const STATE& s,unsigned index,VECTOR464 delta,STATE& out) noexcept {
 if(!VALID(s)||index>=5||s.revision==~U{0}||s.channel[index].revision==~U{0})return false;
 STATE n=s;
 if(!AVIATOR::ADD(s.channel[index].value,delta,n.channel[index].value))return false;
 ++n.revision;++n.channel[index].revision;out=n;return true;
}
constexpr bool SAME(const STATE& a,const STATE& b) noexcept {
 if(a.identity!=b.identity||a.revision!=b.revision)return false;
 for(unsigned i=0;i<5;++i){
 if(a.channel[i].source!=b.channel[i].source||a.channel[i].revision!=b.channel[i].revision)return false;
 for(unsigned j=0;j<4;++j)if(a.channel[i].value.axis[j]!=b.channel[i].value.axis[j])return false;
 }
 return true;
}
// Caller supplies externally authenticated content binding. This is not a hash or storage backend.
constexpr C::REPORT COREAO(const STATE& candidate,const STATE& recovered,C::SUBJECT s,C::HALO h,C::PERMANENCE p) noexcept {
 auto r=C::QUALIFY(s,h,p);
 if(!VALID(candidate)||!SAME(candidate,recovered)||s.domain!=C::DOMAIN::JETENGINE||
 s.identity!=candidate.identity||s.revision!=candidate.revision)r.state=C::RESULT::REJECTED;
 return r;
}
constexpr bool FIXTURES() noexcept {
 STATE s{};s.identity=1;s.revision=1;
 for(unsigned i=0;i<5;++i){s.channel[i].source=i+1;s.channel[i].revision=1;}
 STATE n{};
 if(!SLIPSLIDELONGA(s,2,{{1,-2,3,0}},n)||n.revision!=2||n.channel[2].revision!=2||
 s.channel[2].value.axis[0]!=0||n.channel[2].value.axis[1]!=-2)return false;
 if(SLIPSLIDELONGA(s,5,{},n)||n.revision!=2)return false;
 C::SUBJECT k{C::DOMAIN::JETENGINE,1,2,1,1};
 C::HALO h{k,1,1,false,false,false};C::PERMANENCE p{k,2,2,1,2,false,false};
 if(COREAO(n,n,k,h,p).state!=C::RESULT::QUALIFIED)return false;
 STATE bad=n;bad.channel[2].value.axis[0]=2;
 return COREAO(n,bad,k,h,p).state==C::RESULT::REJECTED;
}
static_assert(BiPi.numerator==233337ULL&&BiPi.denominator==100000ULL);
static_assert(FIXTURES());
}
