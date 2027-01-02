// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_GOLDILOCKS_VEC9A.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;
constexpr bool coordinates(){
 G::Vec9a v{};unsigned n=99;
 if(!G::coordinate(G::LEVEL::HOUSE,128,v)||v.room||v.floor!=1||v.wing)return false;
 if(!G::coordinate(G::LEVEL::MANSION,2097151,v)||v.room!=127||v.floor!=127||v.wing!=127)return false;
 if(!G::ordinal(G::LEVEL::MANSION,v,n)||n!=2097151)return false;
 return !G::coordinate(G::LEVEL::MANSION,2097152,v)&&!G::ordinal(G::LEVEL::FLAT,v,n)&&
 G::cost_factor(G::LEVEL::FLAT)==1&&G::cost_factor(G::LEVEL::HOUSE)==3&&G::cost_factor(G::LEVEL::MANSION)==9;
}
constexpr bool fifo(){
 G::FIFO<8> q;G::BLOB<8> in{},out{};
 in.address.source=1;in.address.revision=1;in.address.length=1;in.address.kind=1;in.address.seal=1;
 for(unsigned i=0;i<128;++i){in.bytes[0]=static_cast<unsigned char>(i);if(q.append(in)!=G::STATUS::ACCEPTED)return false;}
 if(q.append(in)!=G::STATUS::FULL||q.pending()!=128||!q.conserved())return false;
 if(q.retire(2,1,1,1,true,out)!=G::STATUS::CONTRADICTED||q.retire(1,1,1,1,false,out)!=G::STATUS::HOLD)return false;
 for(unsigned i=0;i<128;++i){
  if(q.peek(out)!=G::STATUS::ACCEPTED||out.address.serial!=i+1||out.address.room!=i||out.bytes[0]!=i)return false;
  if(q.retire(i+1,1,1,1,true,out)!=G::STATUS::ACCEPTED||!q.conserved())return false;
 }
 if(q.pending()||q.retired()!=128||q.peek(out)!=G::STATUS::EMPTY)return false;
 if(q.append(in)!=G::STATUS::ACCEPTED||q.peek(out)!=G::STATUS::ACCEPTED||out.address.serial!=129||out.address.room)return false;
 return q.retire(1,1,1,1,true,out)==G::STATUS::CONTRADICTED&&q.conserved();
}
static_assert(coordinates());static_assert(fifo());
int main(){return coordinates()&&fifo()?0:1;}
