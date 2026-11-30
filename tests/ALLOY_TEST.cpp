/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ALLOY.hpp"
#include "../shared/longa_vectoring.hpp"
namespace A=SWE::TOOLing::ALLOY;
namespace T=A::ANYCAST;
constexpr bool control(){
 T::TLB t{};
 if(!T::INSTALL(t,2,{1,16,32,true}))return false;
 auto a=T::TRANSLATE(t,0x10123,1);
 if(a.route!=T::ROUTE::MISS||a.result!=0x20123||!T::PING(t,a))return false;
 auto b=T::TRANSLATE(t,0x10456,1);
 return b.route==T::ROUTE::HIT&&b.result==0x20456&&T::PING(t,b)&&t.hits==1&&t.misses==1;
}
constexpr bool roller(){
 namespace H=A::HELLBOW;
 for(unsigned p=0;p<4;++p){
  H::CAESERS_ROLLER a{p},b{p};
  if(!H::ROLL(a,H::TURN::ROT)||!H::ROLL(a,H::TURN::ROT)||
     !H::ROLL(b,H::TURN::UTURN)||a.phase!=b.phase||b.memory!=H::TURN::UTURN)return false;
  if(!H::ROLL(b,H::TURN::UTURN)||b.phase!=p)return false;
  if(!H::ROLL(b,H::TURN::NEGATIVE_ROT)||!H::ROLL(b,H::TURN::ROT)||b.phase!=p)return false;
  if(H::ROLL(b,static_cast<H::TURN>(3))||b.phase!=p)return false;
 }
 const int v[4]={-1,2,3,4};
 H::QUAD_VIEW<int> q{v};
 return q.ROLL(H::TURN::UTURN)&&q.AT(0)==&v[2]&&q.AT(4)==nullptr;
}
static_assert(roller());
bool numerals(){
 namespace H=A::HELLBOW;
 namespace V=SWE::VECTORING;
 const swe::toolong n{"-999999999999999999999999999999"};
 H::ROLLED<swe::toolong> a{n};
 const swe::toolong_ratio ratio{swe::toolong{1},swe::toolong{3}};
 H::ROLLED<swe::toolong_ratio> b{ratio};
 V::VECTOR vec{};vec.lane[0]=ratio;
 H::ROLLED<V::VECTOR> c{vec};
 V::LONGAS::WORD_VECTOR words{};
 H::ROLLED<V::LONGAS::WORD_VECTOR> d{words};
 const auto sliding=V::LONGAS::PACK(words);
 H::ROLLED<V::LONGAS::SLIDING_VECTOR> e{sliding};
 V::LONGAS::SLIP_VECTOR slip{};
 H::ROLLED<V::LONGAS::SLIP_VECTOR> f{slip};
 const auto pair=V::LONGAS::ORIENT(words,words);
 H::ROLLED<V::LONGAS::TOOLONGA_VECTOR> g{pair};
 const auto thai=V::LONGAS::PAIR(words,words);
 H::ROLLED<V::LONGAS::THAILONGA_VECTOR> h{thai};
 return a.ROLL(H::TURN::ROT)&&b.ROLL(H::TURN::UTURN)&&c.ROLL(H::TURN::ROT)&&
 d.ROLL(H::TURN::UTURN)&&e.ROLL(H::TURN::ROT)&&f.ROLL(H::TURN::UTURN)&&
 g.ROLL(H::TURN::ROT)&&h.ROLL(H::TURN::UTURN)&&
 &a.source==&n&&a.source.str()=="-999999999999999999999999999999"&&
 b.source==ratio&&c.source.lane[0]==ratio&&&d.source==&words&&
 V::LONGAS::VERIFY(words,e.source)&&&f.source==&slip&&
 V::LONGAS::VERIFY(words,words,g.source)&&&h.source==&thai;
}
constexpr bool hell(){
 namespace H=A::HELLBOW;
 H::WITNESS ledger[256]{};
 for(unsigned lap=0;lap<255;++lap){
  T::TLB t{};
  if(!T::INSTALL(t,2,{1,16,32,true}))return false;
  const auto ticket=t.ticket;
  switch(H::CLASSIFY(lap+1).fault_class){
   case 0: if(T::INSTALL(t,64,{1,16,32,true}))return false;break;
   case 1: if(T::INSTALL(t,3,{64,16,32,true}))return false;break;
   case 2: if(T::INSTALL(t,3,{1,16,32,true}))return false;break;
   case 3: if(T::INSTALL(t,3,{1,17,~0ULL,true}))return false;break;
   case 4: if(T::INSTALL(t,3,{1,17,32,false}))return false;break;
  }
  if(t.ticket!=ticket||t.backing[2].pfn!=32)return false;
  if(!control())return false;
  ledger[lap]={H::CLASSIFY(lap+1),H::STATUS::PASS};
 }
 ledger[255]={H::CLASSIFY(256),(control()&&roller())?H::STATUS::PASS:H::STATUS::FAIL};
 if(!H::VERIFY(ledger))return false;
 ledger[0].verdict=H::STATUS::HOLD;
 return !H::VERIFY(ledger);
}
constexpr bool geometry(){
 for(A::u64 l=1;l<=256;++l)if(!A::VERIFY(A::OPTIMAL(l)))return false;
 return A::OPTIMAL(64).square_side==29&&A::ALONZ({65,6400,100,64})==64&&
 A::ALONZ({1,6400,100,64})==0&&!A::DECODE({0,64},1).valid;
}
constexpr bool translation(){
 T::TLB t{};
 auto z=T::TRANSLATE(t,0,0);
 if(z.status!=T::STATUS::UNMAPPED||!T::PING(t,z))return false;
 if(!T::INSTALL(t,0,{0,0,0,true}))return false;
 z=T::TRANSLATE(t,0,0);
 if(z.status!=T::STATUS::RESOLVED||z.result!=0||!T::PING(t,z))return false;
 if(!T::INSTALL(t,1,{1,0,1,true}))return false;
 auto a=T::TRANSLATE(t,0,1);
 if(a.result!=4096||!T::PING(t,a))return false;
 if(!T::INSTALL(t,1,{1,0,2,true}))return false;
 a=T::TRANSLATE(t,0,1);
 return a.route==T::ROUTE::MISS&&a.result==8192&&T::PING(t,a);
}
static_assert(control());
static_assert(geometry());
static_assert(translation());
int main(){return control()&&geometry()&&translation()&&hell()&&numerals()?0:1;}
