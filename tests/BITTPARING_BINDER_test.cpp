// SPDX-License-Identifier: 0BSD
#include "../shared/BITTPARING_BINDER.hpp"
namespace B=GLONASS::BITTPARING::BINDER;
constexpr bool fixtures(){
 B::FRAME f{};B::VALUE v{{7,2},32,0xffffffffULL,0x12345678ULL};
 B::VALUE out{{99,99},0,0,0};B::H::Digest seal{};
 if(!B::encode(v,f)||f.size!=41||!B::digest(f.bytes,f.size,seal))return false;
 if(B::decode(f.bytes,f.size,v.key,nullptr,out)!=B::STATUS::HOLD||out.key.record!=99)return false;
 if(B::decode(f.bytes,f.size,{7,3},&seal,out)!=B::STATUS::CONTRADICTED||out.key.record!=99)return false;
 if(B::decode(f.bytes,f.size,v.key,&seal,out)!=B::STATUS::READY||
 out.a!=v.a||out.b!=v.b||out.width!=v.width)return false;
 for(B::U j=0;j<f.size;++j){
  f.bytes[j]^=1;
  if(B::decode(f.bytes,f.size,v.key,&seal,out)!=B::STATUS::CONTRADICTED)return false;
  f.bytes[j]^=1;
 }
 for(B::U j=0;j<f.size;++j)
  if(B::decode(f.bytes,j,v.key,&seal,out)!=B::STATUS::CONTRADICTED)return false;
 B::ACCOUNT a{};
 return B::account(32,a)&&a.original.value==48&&a.archive.value==41&&
 a.restored.value==48&&!B::account(33,a)&&a.archive.value==41&&B::RELEASE_HOLD;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
