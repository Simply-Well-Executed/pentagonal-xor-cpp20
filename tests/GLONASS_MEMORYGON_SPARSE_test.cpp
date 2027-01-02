// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_MEMORYGON_SPARSE.hpp"
namespace M=GLONASS::MEMORYGON;
namespace S=M::SPARSE;
namespace J=GLONASS::J3W5LA;
int main(){
 J::RECORD a{};a.string.bytes[0]=49;a.string.length=1;a.charset.scalar=0x31;
 a.integer.value=-9223372036854775807LL-1;a.floating.binary64=0x8000000000000000ULL;
 a.custody={23,1,1};
 auto b=a;b.string.bytes[0]=50;b.boolean.value=false;b.charset.scalar=0x1F409;
 b.integer.value=7;b.floating.binary64=0x3FF0000000000000ULL;b.custody.revision=2;
 auto c=b;c.custody.revision=3;
 J::EVIDENCE all{{J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED}};
 auto missing=all;missing.lane[0]=J::WITNESS::MISSING;
 auto bad_e=missing;bad_e.lane[1]=J::WITNESS::CONTRADICTED;
 const auto i=S::ENCODE_I(a),p=S::ENCODE_P(a,b),q=S::ENCODE_B(a,c,b);
 if(i.status!=J::STATUS::PASS||p.status!=J::STATUS::PASS||q.status!=J::STATUS::PASS)return 1;
 if(i.wire.length!=195||p.wire.length!=107||i.wire.bytes[81]!=0||p.wire.bytes[81]!=1)return 2;
 // Independent R09 golden residual positions, mask and ascending values.
 constexpr unsigned offsets[10]={5,8,23,35,36,64,76,80,82,96};
 constexpr unsigned values[10]={1,56,3,1,244,128,3,240,191,7};
 J::U8 mask[15]{};
 for(unsigned j=0;j<10;++j){mask[offsets[j]/8]|=static_cast<J::U8>(1u<<(offsets[j]%8));if(p.wire.bytes[97+j]!=values[j])return 3;}
 for(unsigned j=0;j<15;++j)if(p.wire.bytes[82+j]!=mask[j])return 4;
 if(S::VERIFY(i.wire,a,all)!=J::STATUS::PASS||S::VERIFY(p.wire,b,all,&a)!=J::STATUS::PASS
 ||S::VERIFY(q.wire,b,all,&a,&c)!=J::STATUS::PASS)return 5;
 if(S::VERIFY(q.wire,b,all,&a)!=J::STATUS::HOLD||S::VERIFY(q.wire,b,bad_e,&a)!=J::STATUS::REJECTED
 ||S::VERIFY(q.wire,b,missing,&c)!=J::STATUS::REJECTED)return 6;
 if(S::VERIFY(p.wire,b,missing,&a)!=J::STATUS::HOLD)return 7;
 for(unsigned j=0;j<p.wire.length;++j){
  auto bad=p.wire;bad.bytes[j]^=1;
  if(S::VERIFY(bad,b,all,&a)!=J::STATUS::REJECTED)return 8;
 }
 for(unsigned j=0;j<p.wire.length;++j){auto bad=p.wire;bad.length=j;for(unsigned k=j;k<S::CAPACITY;++k)bad.bytes[k]=0;
 if(S::UNPACK(bad).status!=J::STATUS::REJECTED)return 9;}
 auto bad=p.wire;bad.bytes[96]|=0x80;if(S::UNPACK(bad).status!=J::STATUS::REJECTED)return 10;
 bad=p.wire;bad.bytes[97]=0;if(S::UNPACK(bad).status!=J::STATUS::REJECTED)return 11;
 bad=p.wire;bad.bytes[bad.length]=1;if(S::UNPACK(bad).status!=J::STATUS::REJECTED)return 12;
 M::BYTES residual{};for(unsigned j=0;j<97;++j)residual.data[j]=1;
 if(S::CHOOSE(S::KIND::MPEGp,residual)!=S::MODE::BITMAP)return 13;
 residual.data[97]=1;if(S::CHOOSE(S::KIND::MPEGp,residual)!=S::MODE::RAW)return 14;
 const auto raw=S::PACK({S::KIND::MPEGp,a.custody,{},b.custody,residual});
 if(raw.status!=J::STATUS::PASS||raw.wire.length!=195||S::UNPACK(raw.wire).status!=J::STATUS::PASS)return 15;
 if(S::ENCODE_B(c,a,b).status!=J::STATUS::REJECTED||S::ENCODE_P(b,a).status!=J::STATUS::REJECTED)return 16;
 // Independent B predictor: even source positions from a, odd from c.
 const auto aa=J::ENCODE(a),bb=J::ENCODE(b),cc=J::ENCODE(c);
 constexpr unsigned dest[113]={23,60,24,61,25,62,26,63,27,2,28,9,29,10,30,87,31,66,32,67,70,68,0,69,112,15,45,22,44,12,43,13,42,108,41,107,49,106,110,105,111,104,6,18,81,17,48,16,7,101,100,102,99,103,86,109,85,89,50,90,51,91,52,88,33,98,34,97,35,8,36,5,37,96,38,95,39,94,40,93,64,92,65,78,54,79,53,80,82,19,83,20,84,21,46,77,47,76,4,75,3,74,11,73,55,72,56,71,57,1,58,14,59};
 M::BYTES oracle{};for(unsigned j=0;j<113;++j)oracle.data[dest[j]]=static_cast<J::U8>((j%2?cc.bytes.data[j]:aa.bytes.data[j])^bb.bytes.data[j]);
 const auto parsed=S::UNPACK(q.wire);
 if(parsed.status!=J::STATUS::PASS||!M::SAME_BYTES(parsed.frame.residual,oracle))return 17;
 return 0;
}
