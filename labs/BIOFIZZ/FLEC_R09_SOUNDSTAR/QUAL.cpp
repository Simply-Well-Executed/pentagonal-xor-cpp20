/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_SOUNDSTAR.hpp"
namespace S=GLONASS::BIOFIZZ::FLEC_R09::SOUNDSTAR;
using S::L;using S::U;
int main(){
 const S::PROFILE p{};
 unsigned gates=0,wrong=0,pcm=0,quant=0;
 for(unsigned mask=0;mask<=S::ALL;++mask){
  const auto expected=mask==S::ALL?S::S::STATE::PASS:S::S::STATE::HOLD;
  if(S::booleanstar(p,mask)!=expected)return 1;
  ++gates;
 }
 for(unsigned face=0;face<5;++face){
  auto bad=p;if(face<4)++bad.hz[face];else ++bad.resistance_ohm;
  if(S::booleanstar(bad,S::ALL)!=S::S::STATE::FAIL||
     S::booleanstar(bad,S::ALL^(1u<<face))!=S::S::STATE::HOLD)return 2;
  ++wrong;
 }
 unsigned previous=0;
 for(L a=0;a<=32768;++a){
  for(unsigned sign=0;sign<2;++sign){
   if((!a&&sign)||(a==32768&&!sign))continue;
   const L x=sign?-a:a;S::COMP c{};S::PCM16 bytes{};L base=0;
   if(!S::compress(p,S::ALL,x,c)||!S::expand_base(p,S::ALL,c,base)||
      !S::pipi(p,S::ALL,x,c,bytes)||S::read_pcm(bytes)!=x)return 3;
   // Independent interval membership and monotone code checks.
   const L b=base<0?-base:base,step=a<256?1:a<4096?16:128;
   if(b>a||a-b>=step||c.code<previous||
      (sign&&a!=0&&base>=0)||(!sign&&base<0))return 4;
   previous=c.code;++pcm;
  }
 }
 for(L input=-S::FULL;input<=S::FULL;input+=1000){
  L x=0;if(!S::quantize(input,x))return 5;
  const L n=input*(input<0?32768:32767),residual=n-x*S::FULL;
  const L magnitude=residual<0?-residual:residual;
  if(magnitude>S::FULL/2||(magnitude==S::FULL/2&&x%2==0))return 6;
  ++quant;
 }
 S::COMP c{};S::PCM16 w{};S::TIMING timing{};L x=123;
 if(S::compress(p,15,1,c)||S::quantize(S::FULL+1,x)||x!=123||
    !S::compress(p,S::ALL,1000,c)||S::pipi(p,S::ALL,1001,c,w)||
    !S::organize(5,0,timing)||timing.order!=S::ORDER::ORGANIZED||
    S::organize(~U(0),1,timing)||timing.scheduled!=5)return 7;
 return gates==32&&wrong==5&&pcm==65536&&quant==2001&&S::fixture()&&S::RELEASE_HOLD?0:8;
}
