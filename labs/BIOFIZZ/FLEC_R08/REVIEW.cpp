/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R07_ORACLE.hpp"
namespace O=GLONASS::BIOFIZZ::FLEC_R07::ORACLE;
namespace B=GLONASS::BIOFIZZ::FLEC_R01;namespace T=GLONASS::BIOFIZZ::FLEC_R03;
namespace F=GLONASS::BIOFIZZ::FLEC_R04;
constexpr bool spectral(B::FRAME x) noexcept {
 // Separately written linear matrix oracle for 4-point DFT.
 constexpr B::L re[4][4]={{1,1,1,1},{1,0,-1,0},{1,-1,1,-1},{1,0,-1,0}};
 constexpr B::L im[4][4]={{0,0,0,0},{0,-1,0,1},{0,0,0,0},{0,1,0,-1}};
 B::SPECTRUM g{},v{};B::FRAME recovered{};B::L time=0,freq=0;
 if(!B::spectrum(B::MODE::GOLDEN,x,g)||!B::spectrum(B::MODE::VAMPIRE,x,v)||!B::same(g,v)||!B::inverse(g,recovered))return false;
 for(unsigned k=0;k<4;++k){
  B::L a=0,b=0;for(unsigned j=0;j<4;++j){a+=x.x[j]*re[k][j];b+=x.x[j]*im[k][j];}
  if(g.bin[k].re!=a||g.bin[k].im!=b||recovered.x[k]!=x.x[k])return false;
  time+=x.x[k]*x.x[k];freq+=a*a+b*b;
 }
 return freq==4*time;
}
constexpr bool rounding(B::U n,B::U d) noexcept {
 if(n>63||!d||d>16)return false;
 B::U best=0,dist=n;
 for(B::U k=1;k<=64;++k){
  const B::U x=k*d,delta=x>n?x-n:n-x;
  if(delta<dist||(delta==dist&&(k&1u))){best=k;dist=delta;}
 }
 T::TIME t{};
 return T::quantize(n,d,11,t)&&t.sample==best+11&&t.remainder==n%d;
}
static_assert(spectral({{-32768,32767,0,1}})&&rounding(3,2)&&rounding(1,2));
int main(){
 unsigned frames=0,rounds=0;
 for(B::L a=-2;a<=2;++a)for(B::L b=-2;b<=2;++b)for(B::L c=-2;c<=2;++c)for(B::L d=-2;d<=2;++d){
  if(!spectral({{a,b,c,d}}))return 1;
  ++frames;
 }
 for(B::U n=0;n<64;++n)for(B::U d=1;d<=16;++d){if(!rounding(n,d))return 2;++rounds;}
 // Historical built-in fixture is referenced, not represented as an independent oracle.
 return frames==625&&rounds==1024&&O::physical_oracles()&&F::fixture()&&O::RELEASE_HOLD?0:3;
}
