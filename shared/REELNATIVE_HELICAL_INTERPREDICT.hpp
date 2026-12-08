// SPDX-License-Identifier: 0BSD
#pragma once
#include "REELNATIVE_MULTIPLEX.hpp"
namespace HELICAL_TDM {
using U=unsigned long long;
inline constexpr U MAX=~0ULL;
struct SLOT {U channel,local;bool valid;};
struct INDEX {U value;bool valid;};
constexpr SLOT YIN(U index,U channels) noexcept {
 return channels?SLOT{index%channels,index/channels,true}:SLOT{};
}
constexpr INDEX YAN(SLOT s,U channels) noexcept {
 if(!s.valid||!channels||s.channel>=channels||s.local>(MAX-s.channel)/channels)return {};
 return {s.local*channels+s.channel,true};
}
struct RATIO {U primary,period;};
constexpr bool VALID(RATIO r) noexcept {return r.period&&r.primary<=r.period;}
constexpr bool PRIMARY(U index,RATIO r) noexcept {return VALID(r)&&index%r.period<r.primary;}
// Synthetic phase allocation, not VHS mechanics or an H.264 slice parser.
constexpr bool fixtures() noexcept {
 U primary=0;
 for(U i=0;i<128;++i){
  auto r=YAN(YIN(i,16),16);
  if(!r.valid||r.value!=i)return false;
  if(PRIMARY(i,{5,8}))++primary;
 }
 return primary==80&&!YAN({0,MAX,true},16).valid&&!YIN(0,0).valid;
}
static_assert(fixtures());
}
namespace REELNATIVE_INTERPREDICT {
using U=unsigned long long;
enum class TYPE {I,P,B};
struct PICTURE {U id;TYPE type;U reference_a,reference_b;};
// Reference IDs must be present earlier in decoding order. Presentation
// order may differ. This is a deliberately restricted synthetic dependency
// model, not the complete H.264 reference-picture rules.
template<unsigned N> constexpr bool VALID(const PICTURE (&p)[N]) noexcept {
 for(unsigned i=0;i<N;++i){
  if(!p[i].id)return false;
  bool a=false,b=false;
  for(unsigned j=0;j<i;++j){
   if(p[j].id==p[i].id)return false;
   a=a||p[j].id==p[i].reference_a;
   b=b||p[j].id==p[i].reference_b;
  }
  switch(p[i].type){
   case TYPE::I:if(p[i].reference_a||p[i].reference_b)return false;break;
   case TYPE::P:if(!a||p[i].reference_b)return false;break;
   case TYPE::B:if(!a||!b||p[i].reference_a==p[i].reference_b)return false;break;
   default:return false;
  }
 }
 return true;
}
struct SAMPLE {unsigned value;bool valid;};
constexpr SAMPLE RECONSTRUCT(unsigned reference,int residual) noexcept {
 if(reference>255||residual < -255||residual>255)return {};
 int v=int(reference)+residual;
 return v>=0&&v<=255?SAMPLE{unsigned(v),true}:SAMPLE{};
}
struct RESIDUAL {int value;bool valid;};
constexpr RESIDUAL DIFFERENCE(unsigned source,unsigned reference) noexcept {
 if(source>255||reference>255)return {};
 return {int(source)-int(reference),true};
}
constexpr bool fixtures() noexcept {
 constexpr PICTURE good[]={{1,TYPE::I,0,0},{3,TYPE::P,1,0},{2,TYPE::B,1,3}};
 constexpr PICTURE bad[]={{1,TYPE::I,0,0},{2,TYPE::B,1,3}};
 if(!VALID(good)||VALID(bad))return false;
 for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b){
  auto d=DIFFERENCE(a,b);auto r=RECONSTRUCT(b,d.value);
  if(!d.valid||!r.valid||r.value!=a)return false;
 }
 return !RECONSTRUCT(255,1).valid;
}
static_assert(fixtures());
}
