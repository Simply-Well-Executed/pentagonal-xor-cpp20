// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_BLOCKCHAIN_ENVELOPE.hpp"
namespace B=GLONASS::SILVERLINE::BLOCKCHAIN;
namespace E=B::ENVELOPE;
int main(){
 B::WIRE::CONTENT base{};
 base.hierarchy.source={451,24,1,99,3};
 base.hierarchy.route={900,124,24};
 base.hierarchy.bytes={{140},{1852},{200},{2052}};
 base.magazine.bytes[0]=1;base.custody.bytes[0]=2;
 E::CONTENT x{};
 if(!B::WIRE::encode(base,x.composite))return 1;
 x.compartments.bytes[0]=3;
 x.ledger=8;x.count=3;x.pages=4;x.reserved=16384;x.payload=140;
 E::FRAME f{},again{};if(!E::encode(x,f))return 2;
 B::C::H::Digest seal{},composite{};
 for(unsigned j=0;j<32;++j){
  seal.bytes[j]=f.bytes[E::BODY+j];
  composite.bytes[j]=x.composite.bytes[B::WIRE::BODY+j];
 }
 B::COMPARTMENTS::REPORT p{4,140,16384,x.compartments};
 B::D::CHAIN::REPORT c{8,3,base.custody};
 E::CONTENT out{};
 if(E::verify(f,&seal,&composite,&p,nullptr,out)!=B::C::STATUS::HOLD||out.pages)return 3;
 if(E::verify(f,&seal,&composite,&p,&c,out)!=B::C::STATUS::READY||
 !E::encode(out,again))return 4;
 for(B::U j=0;j<E::SIZE;++j)if(f.bytes[j]!=again.bytes[j])return 5;
 for(B::U j=0;j<E::SIZE;++j){
  auto bad=f;bad.bytes[j]^=1;
  if(E::decode(bad,out)||out.pages!=4)return 6;
 }
 c.tip.bytes[0]^=1;
 if(E::verify(f,&seal,&composite,&p,&c,out)!=B::C::STATUS::CONTRADICTED)return 7;
 c.tip=base.custody;p.reserved=4096;
 if(E::verify(f,&seal,&composite,&p,&c,out)!=B::C::STATUS::CONTRADICTED)return 8;
 x.reserved=4096;if(E::encode(x,f))return 9;
 return E::RELEASE_HOLD?0:10;
}
