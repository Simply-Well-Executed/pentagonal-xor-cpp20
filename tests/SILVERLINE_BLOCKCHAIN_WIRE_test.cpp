// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_BLOCKCHAIN_WIRE.hpp"
namespace B=GLONASS::SILVERLINE::BLOCKCHAIN;
namespace W=B::WIRE;
int main(){
 W::CONTENT x{};
 x.hierarchy.source={451,24,1,99,3};
 x.hierarchy.route={900,124,24};
 x.hierarchy.bytes={{140},{1852},{200},{2052}};
 x.magazine.bytes[0]=1;x.custody.bytes[0]=2;
 W::FRAME f{},again{};
 if(!W::encode(x,f))return 1;
 B::C::H::Stream h;
 const B::U words[]={W::SCHEMA,451,24,1,99,3,900,124,24,140,1852,200,2052};
 for(auto v:words)if(!B::D::word(h,v))return 2;
 B::C::H::Digest expected{};
 if(!h.update(x.magazine.bytes,32)||!h.update(x.custody.bytes,32)||!h.finish(expected))return 3;
 W::CONTENT out{};
 if(W::verify(f,nullptr,out)!=B::C::STATUS::HOLD||out.hierarchy.source.pr)return 4;
 if(W::verify(f,&expected,out)!=B::C::STATUS::READY||!W::encode(out,again))return 5;
 for(B::U j=0;j<W::SIZE;++j)if(f.bytes[j]!=again.bytes[j])return 6;
 for(B::U j=0;j<W::SIZE;++j){
  auto bad=f;bad.bytes[j]^=1;
  if(W::decode(bad,out)||out.hierarchy.source.object!=99)return 7;
 }
 auto wrong=expected;wrong.bytes[0]^=1;
 if(W::verify(f,&wrong,out)!=B::C::STATUS::CONTRADICTED)return 8;
 x.hierarchy.route.partition=23;
 if(W::encode(x,f))return 9;
 return W::RELEASE_HOLD?0:10;
}
