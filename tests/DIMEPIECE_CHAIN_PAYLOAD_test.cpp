// SPDX-License-Identifier: 0BSD
#include "../shared/DIMEPIECE_CHAIN_PAYLOAD.hpp"
namespace D=GLONASS::DIMEPIECE;
namespace P=D::CHAIN::PAYLOAD;
int main(){
 D::RECORD r[3]{};
 D::H::Byte bytes[3]={11,22,33};
 P::VIEW v[3]{};
 for(unsigned j=0;j<3;++j){
  auto& x=r[j];x.stamp={{1,2,3,4},5,6,{7,j},true};
  x.ledger=8;x.sequence=j+1;x.actor=9;x.custodian=10;
  x.tool=11;x.tool_revision=1;x.extent=1;
  x.clock_resolution_fs=1;x.clock_uncertainty_fs=2;
  x.clock_calibration=12;x.source_record=13;
  if(j)x.previous=r[j-1].seal;
  if(!D::seal(x,bytes+j,1))return 1;
  v[j]={bytes+j,1,true};
 }
 const auto tip=r[2].seal;P::REPORT out{};
 if(P::inspect(r,v,3,8,3,&tip,out)!=D::STATUS::INTEGRITY_READY||
 out.verified!=3||out.bytes!=3)return 2;
 v[0].available=false;
 if(P::inspect(r,v,3,8,3,&tip,out)!=D::STATUS::HOLD||out.verified!=3)return 3;
 bytes[2]^=1;
 if(P::inspect(r,v,3,8,3,&tip,out)!=D::STATUS::CONTRADICTED)return 4;
 bytes[2]^=1;v[0].available=true;
 if(P::inspect(r,v,3,8,3,nullptr,out)!=D::STATUS::HOLD)return 5;
 v[1].extent=0;
 if(P::inspect(r,v,3,8,3,&tip,out)!=D::STATUS::CONTRADICTED)return 6;
 return P::RELEASE_HOLD?0:7;
}
