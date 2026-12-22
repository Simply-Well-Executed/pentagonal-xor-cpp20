// SPDX-License-Identifier: 0BSD
#include "GAS_AUX_CUSTODY_R30.hpp"
#include "GAS_PERSISTENCE_R30.hpp"
namespace A=milletstoned::lot41::aux_custody;
namespace G=milletstoned::lot41;
namespace R=milletstoned::lot32::custody;
namespace P=milletstoned::lot41::custody;
namespace M=milletstoned::lot18;
int main(){
 A::Record a{},b{};A::Wire w{},v{};a.identity=1;a.source.bytes[0]=1;
 a.kind=A::Kind::sigmoid;a.fields[0]={1,4};a.fields[1]={5,32};
 for(unsigned i=2;i<5;++i)a.fields[i]={0,1};
 if(!A::encode(a,w)||!A::decode(w,b)||!A::encode(b,v)||!A::same(w,v))return 1;
 for(unsigned i=0;i<A::SIZE;++i){
  b.identity=99;
  if(A::recover(w,w.bytes,i,b)!=R::Recovery::partial||b.identity!=99)return 2;
  auto bad=w;bad.bytes[i]^=1;
  if(A::decode(bad,b)||b.identity!=99)return 3;
 }
 if(A::recover(w,w.bytes,A::SIZE,b)!=R::Recovery::verified)return 4;
 auto bad=a;bad.fields[1]={1,2};if(A::encode(bad,v))return 5;
 bad=a;bad.fields[0]={5,4};if(A::encode(bad,v))return 6;
 bad=a;bad.fields[2]={1,1};if(A::encode(bad,v))return 7;
 a.kind=A::Kind::inflation;a.identity=2;
 a.fields[0]={1,1};a.fields[1]={2,1};a.fields[2]={10,1};a.fields[3]={5,1};a.fields[4]={15,1};
 if(!A::encode(a,v)||!A::decode(v,b)||b.kind!=A::Kind::inflation||A::same(w,v))return 8;
 bad=a;bad.fields[4]={16,1};if(A::encode(bad,v))return 9;
 bad=a;bad.fields[1]={1,2};if(A::encode(bad,v))return 10;
 return 0;
}
