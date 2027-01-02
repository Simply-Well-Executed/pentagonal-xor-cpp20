// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_VEC9A_TYPED.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace T=G::TYPED;
// Synthetic mapping authority checks every field, not just string length.
bool verify(const T::RECORD& r,const T::BINDING& b,void*) noexcept {
 return r.room==5&&r.floor==6&&r.wing.size==1&&r.wing.bytes[0]=='W'&&b.wing==7&&
 r.serial==8&&r.source.id==9&&r.revision.size==1&&r.revision.bytes[0]=='R'&&b.revision==10&&
 r.length==11&&r.kind.id==12&&r.seal.id==13;
}
int main(){
 T::RECORD r{};r.room=5;r.floor=6;r.wing.size=1;r.wing.bytes[0]='W';r.serial=8;r.source.id=9;
 r.revision.size=1;r.revision.bytes[0]='R';r.length=11;r.kind.id=12;r.seal.id=13;
 T::BINDING b{7,10};T::WIRE w{};G::Vec9a v{};
 if(!T::encode(G::LEVEL::MANSION,r,b,verify,nullptr,w)||!T::project(G::LEVEL::MANSION,r,b,verify,nullptr,v))return 1;
 // Independent explicit little-endian byte oracle.
 const unsigned char expected[]={0x31,0x30,0x30,0x54,0x39,0x43,0x45,0x56,3,5,6,7,8,9,10,11,12,13};
 for(unsigned i=0;i<8;++i)if(w.bytes[i]!=expected[i])return 2;
 for(unsigned i=0;i<10;++i){if(w.bytes[8+8*i]!=expected[8+i])return 3;for(unsigned j=1;j<8;++j)if(w.bytes[8+8*i+j])return 4;}
 unsigned index=0;if(!G::ordinal(G::LEVEL::MANSION,v,index)||index!=115461)return 5;
 T::RECORD out{};T::BINDING mapping{};
 if(!T::decode(w,G::LEVEL::MANSION,verify,nullptr,out,mapping)||!verify(out,mapping,nullptr))return 6;
 T::WIRE back{};if(!T::encode(G::LEVEL::MANSION,out,mapping,verify,nullptr,back))return 7;
 for(unsigned i=0;i<T::SIZE;++i)if(back.bytes[i]!=w.bytes[i])return 8;
 for(unsigned i=0;i<T::SIZE;++i){auto bad=w;bad.bytes[i]^=1;
  if(T::decode(bad,G::LEVEL::MANSION,verify,nullptr,out,mapping)||!verify(out,mapping,nullptr))return 9;}
 if(T::decode(w,G::LEVEL::HOUSE,verify,nullptr,out,mapping)||T::decode(w,G::LEVEL::MANSION,nullptr,nullptr,out,mapping))return 10;
 r.floor=6.5f;if(T::encode(G::LEVEL::MANSION,r,b,verify,nullptr,w))return 11;
 r.floor=6;r.revision.size=65;if(T::encode(G::LEVEL::MANSION,r,b,verify,nullptr,w))return 12;
 return 0;
}
