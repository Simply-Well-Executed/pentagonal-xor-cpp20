// SPDX-License-Identifier: 0BSD
#include "../shared/DIMEPIECE_CHAIN.hpp"
namespace D=GLONASS::DIMEPIECE;
namespace C=D::CHAIN;
int main(){
 D::RECORD r[3]{};
 const D::H::Byte payload[]={42};
 for(unsigned j=0;j<3;++j){
  auto& x=r[j];
  x.stamp={{1,2,3,4},5,6,{7,j},true};
  x.ledger=8;x.sequence=j+1;x.actor=9;x.custodian=10;
  x.tool=11;x.tool_revision=1;x.extent=1;
  x.clock_resolution_fs=1;x.clock_uncertainty_fs=2;
  x.clock_calibration=12;x.source_record=13;
  if(j)x.previous=r[j-1].seal;
  if(!D::seal(x,payload,1))return 1;
 }
 const auto tip=r[2].seal;C::REPORT out{};
 if(C::inspect(r,3,8,3,&tip,out)!=D::STATUS::INTEGRITY_READY||out.count!=3)return 2;
 if(C::inspect(r,2,8,3,&tip,out)!=D::STATUS::HOLD||out.count!=3)return 3;
 if(C::inspect(r,3,8,3,nullptr,out)!=D::STATUS::HOLD)return 4;
 auto saved=r[1];r[1].actor=99;
 if(!D::seal(r[1],payload,1))return 5;
 if(C::inspect(r,3,8,3,&tip,out)!=D::STATUS::CONTRADICTED)return 6;
 r[1]=saved;
 if(C::inspect(r+1,2,8,2,&tip,out)!=D::STATUS::CONTRADICTED)return 7;
 if(C::inspect(r,3,9,3,&tip,out)!=D::STATUS::CONTRADICTED)return 8;
 auto wrong=tip;wrong.bytes[0]^=1;
 if(C::inspect(r,3,8,3,&wrong,out)!=D::STATUS::CONTRADICTED)return 9;
 return C::RELEASE_HOLD?0:10;
}
