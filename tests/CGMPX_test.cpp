// SPDX-License-Identifier: 0BSD
#include "../shared/CGMPX.hpp"
namespace C=GLONASS::CGMPX;
constexpr bool fixtures() {
 using S=C::B::STATUS;
 C::GOAL g{1,1,1,{2,1,{1,10},{2,10}},{3,1,1}};
 C::B::SOURCE s{{1,10},4,1};
 C::Z::WITNESS w{};
 w.original={8};w.encoded={8};w.restored={8};
 w.source_record=4;w.encoded_record=5;w.recovery_record=6;w.complete=true;
 C::INTEGRITY i{1,1,1,4,1,5,6,7,8,9,10,true};
 if(C::assess(&g,&s,&w,&i)!=S::HOLD)return false;
 if(C::assess(&g,&s,nullptr,&i)!=S::HOLD)return false;
 if(C::reconcile(g,s,w,i)!=S::READY)return false;
 i.source_revision=2;
 if(C::assess(&g,&s,&w,&i)!=S::CONTRADICTED)return false;
 i.source_revision=1;i.integrity_receipt=0;
 if(C::reconcile(g,s,w,i)!=S::HOLD)return false;
 w.restored_digest.bytes[0]=1;
 if(C::assess(&g,&s,&w,&i)!=S::CONTRADICTED)return false;
 g.native.maximum={0,1};
 return C::assess(&g,&s,&w,&i)==S::CONTRADICTED&&C::RELEASE_HOLD;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
