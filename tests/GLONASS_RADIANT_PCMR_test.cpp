// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_PCMR.hpp"
namespace P=GLONASS::RADIANT::PCMR;
namespace W=P::W;
bool cuts() noexcept {
 for(unsigned a=0;a<4;++a)for(unsigned b=0;b<4;++b){
  W::STORE disk;W::CUSTODY c{1,2,9};W::STATE base{1,0,0,{}},live=base;
  W::F::H::PAGE target{};target.word[0]=7;target.word[511]=99;
  W::ID first{1,2,9,1,2,1,11};W::REPORT r{};
  auto s=W::append(disk,c,base,live,first,target,static_cast<W::CUT>(a));
  if(s!=(a?W::RESULT::RECOVERY_REQUIRED:W::RESULT::ACKNOWLEDGED)||
     !P::inspect(disk,c,base,r)||r.invalid_tail||r.prefix!=(a==1?0u:1u))return false;
  if(a==1){
   if(r.state.revision!=1||!W::F::H::equal(r.state.page,base.page))return false;
   if(W::append(disk,c,base,live,first,target,W::CUT::NONE)!=W::RESULT::ACKNOWLEDGED)return false;
  }else live=r.state;
  W::ID undo{1,2,9,2,3,2,12};
  if(P::compensate(disk,c,base,live,undo,base.page,base.page,W::CUT::NONE)!=W::RESULT::REJECTED)return false;
  s=P::compensate(disk,c,base,live,undo,target,base.page,static_cast<W::CUT>(b));
  if(s!=(b?W::RESULT::RECOVERY_REQUIRED:W::RESULT::ACKNOWLEDGED)||
     !P::inspect(disk,c,base,r)||r.invalid_tail||r.prefix!=(b==1?1u:2u))return false;
  if(r.state.revision!=(b==1?2u:3u)||r.state.sequence!=(b==1?1u:2u)||
     r.state.transaction!=(b==1?11u:12u)||
     !W::F::H::equal(r.state.page,b==1?target:base.page))return false;
  live=r.state;
  if(b!=1&&P::compensate(disk,c,base,live,undo,base.page,base.page,W::CUT::NONE)!=W::RESULT::REJECTED)return false;
  if(!disk.tear(0,W::HEADER)||!P::inspect(disk,c,base,r)||!r.invalid_tail||r.prefix||
     !W::F::H::equal(r.state.page,base.page))return false;
 }
 return true;
}
int main(){if(!cuts())return 1;if(!W::regression())return 2;
 if(!GLONASS::PUBLICATION_QUALIFICATION::regression())return 3;return 0;}
