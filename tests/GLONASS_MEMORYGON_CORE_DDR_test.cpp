// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_MEMORYGON_CORE_DDR.hpp"
namespace M=GLONASS::MEMORYGON;
namespace J=GLONASS::J3W5LA;
// Independent coordinate oracle: source index -> destination index.
// Derived by scalar piecewise coordinate arithmetic, not array reversal.
constexpr unsigned DESTINATION[113]={
23,60,24,61,25,62,26,63,27,2,28,9,29,10,30,87,31,66,32,67,
70,68,0,69,112,15,45,22,44,12,43,13,42,108,41,107,49,106,110,105,
111,104,6,18,81,17,48,16,7,101,100,102,99,103,86,109,85,89,50,90,
51,91,52,88,33,98,34,97,35,8,36,5,37,96,38,95,39,94,40,93,
64,92,65,78,54,79,53,80,82,19,83,20,84,21,46,77,47,76,4,75,
3,74,11,73,55,72,56,71,57,1,58,14,59};
constexpr M::BYTES CORE_GOLDEN() noexcept {
 M::BYTES b{};b.data[0]=49;b.data[64]=1;b.data[68]=1;b.data[69]=49;
 b.data[80]=128;b.data[88]=128;b.data[89]=23;b.data[97]=1;b.data[105]=1;return b;
}
constexpr M::BYTES DATA_GOLDEN() noexcept {
 M::BYTES b{};b.data[0]=50;b.data[64]=1;b.data[69]=9;b.data[70]=244;
 b.data[71]=1;b.data[73]=7;b.data[87]=240;b.data[88]=63;
 b.data[89]=23;b.data[97]=2;b.data[105]=1;return b;
}
constexpr M::BYTES TORQUE_GOLDEN() noexcept {
 M::BYTES b{};b.data[5]=1;b.data[8]=56;b.data[23]=3;b.data[35]=1;
 b.data[36]=244;b.data[64]=128;b.data[76]=3;b.data[80]=240;
 b.data[82]=191;b.data[96]=7;return b;
}
int main(){
 J::RECORD core{};core.string.bytes[0]=49;core.string.length=1;core.charset.scalar=0x31;
 core.integer.value=-9223372036854775807LL-1;core.floating.binary64=0x8000000000000000ULL;
 core.custody={23,1,1};
 auto data=core;data.string.bytes[0]=50;data.boolean.value=false;data.charset.scalar=0x1F409;
 data.integer.value=7;data.floating.binary64=0x3FF0000000000000ULL;data.custody.revision=2;
 const auto c=J::ENCODE(core),d=J::ENCODE(data);
 if(c.status!=J::STATUS::PASS||d.status!=J::STATUS::PASS
 ||!M::SAME_BYTES(c.bytes,CORE_GOLDEN())||!M::SAME_BYTES(d.bytes,DATA_GOLDEN()))return 1;
 const auto map=M::THRICE_MAP();if(map.status!=J::STATUS::PASS)return 2;
 for(unsigned i=0;i<113;++i)if(map.map.source_at[DESTINATION[i]]!=i)return 3;
 const auto f=M::FORWARD(core,data);
 if(f.status!=J::STATUS::PASS||!M::SAME_BYTES(f.frame.r_prime,TORQUE_GOLDEN()))return 4;
 J::EVIDENCE all{{J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,
 J::WITNESS::VERIFIED,J::WITNESS::VERIFIED}};
 const auto r=M::RECOVER_UNVERIFIED(core,f.frame);
 if(r.status!=J::STATUS::PASS||!J::SAME(r.value,data)||M::VERIFY(core,data,f.frame,all)!=J::STATUS::PASS)return 5;
 auto missing=all;missing.lane[4]=J::WITNESS::MISSING;
 if(M::VERIFY(core,data,f.frame,missing)!=J::STATUS::HOLD)return 6;
 for(unsigned i=0;i<113;++i){
  auto bad=f.frame;bad.r_prime.data[i]^=1;
  if(M::VERIFY(core,data,bad,all)!=J::STATUS::REJECTED
  ||M::VERIFY(core,data,bad,missing)!=J::STATUS::REJECTED)return 7;
 }
 auto wrong=f.frame;wrong.transform_protocol^=1;
 if(M::VERIFY(core,data,wrong,all)!=J::STATUS::REJECTED)return 8;
 wrong=f.frame;wrong.target.revision=1;
 if(M::VERIFY(core,data,wrong,missing)!=J::STATUS::REJECTED)return 9;
 auto wrong_core=core;wrong_core.integer.value=0;
 if(M::VERIFY(wrong_core,data,f.frame,all)!=J::STATUS::REJECTED)return 10;
 if(M::FORWARD(data,core).status!=J::STATUS::REJECTED)return 11;
 auto broken=map.map;broken.source_at[0]=113;
 if(M::TELOMARE(broken))return 12;
 broken=map.map;broken.source_at[0]=broken.source_at[1];
 if(M::TELOMARE(broken))return 13;
 if(M::FOLD(broken,113,1,1)||M::FOLD(broken,0,113,4)||M::TORQUE_PRIME(broken,4))return 14;
 if(!M::SAME_BYTES(J::ENCODE(core).bytes,CORE_GOLDEN()))return 15;
 return 0;
}
