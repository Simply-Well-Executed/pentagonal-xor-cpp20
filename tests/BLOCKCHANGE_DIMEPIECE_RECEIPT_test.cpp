// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_DIMEPIECE_RECEIPT.hpp"
namespace P=GLONASS::BLOCKCHANGE::PAGEFILE;
namespace S=P::PERSISTENCE;
namespace C=S::CUSTODY;
namespace D=C::D;
int main(){
 S::OBSERVATION o{};
 o.receipt={{1,2,{3,4},2},1,1,2,P::SCAN::RECONCILE};
 o.ledger={{2,1,0,1,0},8192,1,false};
 C::BINDING binding{{7,8,2,9},1,2,11,12};
 D::T::WITNESS w[7]{};
 for(auto& x:w)x={true,true};
 D::RECORD first{};
 first.ledger=21;first.sequence=1;first.actor=22;first.custodian=23;
 first.tool=24;first.tool_revision=1;first.clock_resolution_fs=1;
 first.clock_uncertainty_fs=2;first.clock_calibration=25;
 if(C::prepare(o,binding,first,w,D::T::FOLD::XX)!=D::STATUS::INTEGRITY_READY)return 1;
 const auto seal=first.seal;
 if(C::inspect(o,binding,first,nullptr,&seal,w,D::T::FOLD::XX)!=D::STATUS::INTEGRITY_READY)return 2;
 if(C::inspect(o,binding,first,nullptr,nullptr,w,D::T::FOLD::XX)!=D::STATUS::HOLD)return 3;
 auto next=first;next.sequence=2;next.previous=seal;
 o.receipt.request.revision=3;binding.revision=3;binding.key.revision=3;
 o.receipt.request.clock.femtoseconds=5;
 if(C::prepare(o,binding,next,w,D::T::FOLD::XY)!=D::STATUS::INTEGRITY_READY)return 4;
 const auto next_seal=next.seal;
 if(C::inspect(o,binding,next,&first,&next_seal,w,D::T::FOLD::XY)!=D::STATUS::INTEGRITY_READY)return 5;
 if(C::inspect(o,binding,next,nullptr,&next_seal,w,D::T::FOLD::XY)!=D::STATUS::HOLD)return 6;
 auto wrong=first;wrong.ledger=99;
 if(C::inspect(o,binding,next,&wrong,&next_seal,w,D::T::FOLD::XY)!=D::STATUS::CONTRADICTED)return 7;
 o.receipt.request.clock.femtoseconds=6;
 if(C::inspect(o,binding,next,&first,&next_seal,w,D::T::FOLD::XY)!=D::STATUS::CONTRADICTED)return 8;
 return D::TRUSTED_TIMESTAMP||S::NATIVE_ACKNOWLEDGED?9:0;
}
