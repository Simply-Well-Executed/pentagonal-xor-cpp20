// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_DECASTAR.hpp"
#include "../BOOLEANSTAR.hpp"
namespace GLONASS::EVIDENCE_QUALIFICATION {
namespace D=UNICORN::DECASTAR;
namespace N=UNICORN::NOVETRAINBONED;
namespace F=D::F;
namespace B=::swe::geometry::booleanstar;
using U=D::U;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
// Reconcile current claims every time; never admit a cached REPORT alone.
constexpr bool eligible(F::ID id,U transaction,const D::CLAIM (&claims)[5]) noexcept {
 D::REPORT r{};return D::reconcile(id,transaction,claims,r)&&D::eligible(r);
}
constexpr bool regression() noexcept {
 F::ID id{1,2,9,1,2,3};D::CLAIM c[5]{};
 for(unsigned i=0;i<5;++i)c[i]={static_cast<D::GATE>(i),id,7,i+1,D::STATE::ACCEPTED};
 if(!eligible(id,7,c)||eligible(id,8,c))return false;
 auto stale=id;++stale.session;if(eligible(stale,7,c))return false;
 c[4].witness=1;if(eligible(id,7,c))return false;
 c[4].witness=5;
 B::STEP missing{B::OP::AND,true,false};
 return B::chain(true,&missing,1).result.status==B::STATUS::HOLD;
}
static_assert(regression());
inline bool exhaustive() noexcept {
 // Independent byte oracle using arithmetic decomposition, not fusion shifts.
 unsigned accepted=0;
 for(unsigned w=0;w<1048576;++w){
  unsigned char bytes[4]={static_cast<unsigned char>(w%256),
   static_cast<unsigned char>((w/256)%256),static_cast<unsigned char>(w/65536),0};
  N::YINYANG s{};N::WIRE encoded{};
  if(!N::deserialize(bytes,4,s)||s.YANG!=w%32||s.YIN!=(w/32)%32||
   s.observed!=w/1024||!N::serialize(s,encoded))return false;
  for(unsigned j=0;j<4;++j)if(encoded.bytes[j]!=bytes[j])return false;
  if(N::CORE(s)!=(w==1048575))return false;
  if(N::CORE(s))++accepted;
 }
 if(accepted!=1)return false;
 F::ID id{1,2,9,1,2,3};
 // Every ternary gate-state combination, with distinct present witness labels.
 for(unsigned k=0;k<243;++k){
  D::CLAIM c[5]{};unsigned v=k,p=0,q=0,rejected=0;
  for(unsigned i=0;i<5;++i){
   unsigned state=v%3;v/=3;
   c[i]={static_cast<D::GATE>(i),id,7,state?U(i+1):0,static_cast<D::STATE>(state)};
   if(state)q+=1u<<i;
   if(state==1)rejected+=1u<<i;
   if(state==2)p+=1u<<i;
  }
  D::REPORT r{};
  if(!D::reconcile(id,7,c,r)||r.stars.YANG!=p||r.stars.YIN!=q||
   r.stars.observed!=q*33||r.rejected!=rejected||eligible(id,7,c)!=(k==242))return false;
 }
 return true;
}
}
