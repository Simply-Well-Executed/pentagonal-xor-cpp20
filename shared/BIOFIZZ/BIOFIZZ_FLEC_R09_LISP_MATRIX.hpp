/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R01.hpp"
// User-specified R09 LISP mixing transform. Not a DFT, MIDI renderer or calibrated vocal tract.
namespace GLONASS::BIOFIZZ::FLEC_R09::LISP_MATRIX {
namespace B=FLEC_R01;using B::L;using B::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,ACOUSTIC_QUALIFIED=false;
inline constexpr unsigned REVISION=1,N=4;
inline constexpr L MRe[N][N]={{1,0,1,0},{1,1,0,0},{1,1,1,1},{0,1,0,1}};
inline constexpr L MIm[N][N]={{0,1,1,0},{-1,-1,-1,-1},{0,-1,1,0},{1,0,-1,-1}};
struct COORD {L re[N]{},im[N]{};};
constexpr bool same(const COORD& a,const COORD& b) noexcept {
 for(unsigned i=0;i<N;++i)if(a.re[i]!=b.re[i]||a.im[i]!=b.im[i])return false;
 return true;
}
constexpr bool valid(const COORD& a) noexcept {
 for(unsigned i=0;i<N;++i)if(a.re[i]<-131072||a.re[i]>131072||a.im[i]<-131072||a.im[i]>131072)return false;
 return true;
}
constexpr bool mix(B::MODE mode,const B::FRAME& x,COORD& out) noexcept {
 if(!B::valid(x)||unsigned(mode)>1)return false;
 COORD t{};
 if(mode==B::MODE::GOLDEN){
  for(unsigned i=0;i<N;++i)for(unsigned j=0;j<N;++j){
   t.re[i]+=MRe[i][j]*x.x[j];t.im[i]+=MIm[i][j]*x.x[j];
  }
 }else{
  const L a=x.x[0],b=x.x[1],c=x.x[2],d=x.x[3],s=a+b+c+d;
  t={{a+c,a+b,s,b+d},{b+c,-s,c-b,a-c-d}};
 }
 out=t;return true;
}
// Different subsets of the retained eight real coordinates give exact left inverses.
// Always check every redundant coordinate, not only the inverse subset.
constexpr bool restore(B::MODE mode,const COORD& y,B::FRAME& out) noexcept {
 if(!valid(y)||unsigned(mode)>1)return false;
 B::FRAME x{};
 if(mode==B::MODE::GOLDEN){
  const L twice=y.re[0]+y.re[1]-y.im[0];
  if(twice%2)return false;
  x.x[0]=twice/2;x.x[1]=y.re[1]-x.x[0];x.x[2]=y.re[0]-x.x[0];x.x[3]=y.re[3]-x.x[1];
 }else{
  const L b=y.im[0]-y.im[2],c=y.im[0]+y.im[2];
  if(b%2||c%2)return false;
  x.x[1]=b/2;x.x[2]=c/2;
  const L sum=-y.im[1]-y.im[0],diff=y.im[3]+x.x[2];
  if((sum+diff)%2||(sum-diff)%2)return false;
  x.x[0]=(sum+diff)/2;x.x[3]=(sum-diff)/2;
 }
 if(!B::valid(x))return false;
 COORD g{},v{};if(!mix(B::MODE::GOLDEN,x,g)||!mix(B::MODE::VAMPIRE,x,v)||!same(g,y)||!same(v,y))return false;
 out=x;return true;
}
constexpr bool pipi(const B::FRAME& expected,const COORD& observed) noexcept {
 B::FRAME g{},v{};
 if(!B::valid(expected)||!restore(B::MODE::GOLDEN,observed,g)||!restore(B::MODE::VAMPIRE,observed,v))return false;
 for(unsigned i=0;i<N;++i)if(g.x[i]!=expected.x[i]||v.x[i]!=expected.x[i])return false;
 return true;
}
// Energy here is squared digital coordinates, not physical watts and not DFT Parseval.
inline constexpr L GRAM[N][N]={{5,3,2,1},{3,6,2,3},{2,2,6,3},{1,3,3,4}};
constexpr bool energy(const B::FRAME& x,const COORD& y,L& out) noexcept {
 if(!pipi(x,y))return false;
 L direct=0,quadratic=0;
 for(unsigned i=0;i<N;++i){
  direct+=y.re[i]*y.re[i]+y.im[i]*y.im[i];
  for(unsigned j=0;j<N;++j)quadratic+=x.x[i]*GRAM[i][j]*x.x[j];
 }
 if(direct!=quadratic)return false;
 out=direct;return true;
}
constexpr bool gram_check() noexcept {
 for(unsigned i=0;i<N;++i)for(unsigned j=0;j<N;++j){
  L sum=0;for(unsigned k=0;k<N;++k)sum+=MRe[k][i]*MRe[k][j]+MIm[k][i]*MIm[k][j];
  if(sum!=GRAM[i][j])return false;
 }
 return true;
}
constexpr bool fixture() noexcept {
 const B::FRAME x{{1,2,3,4}};const COORD expected{{4,3,10,6},{5,-10,1,-6}};
 COORD y{};L e=0;
 if(!mix(B::MODE::GOLDEN,x,y)||!same(y,expected)||!pipi(x,y)||!energy(x,y,e)||e!=323)return false;
 const B::FRAME ones{{1,1,1,1}};
 if(!mix(B::MODE::VAMPIRE,ones,y)||!energy(ones,y,e)||e!=49)return false;
 B::FRAME untouched=x;y.re[2]++;
 return !restore(B::MODE::GOLDEN,y,untouched)&&untouched.x[0]==1&&untouched.x[3]==4&&gram_check();
}
static_assert(gram_check()&&fixture());
static_assert(sizeof(COORD)<4096);
} // GLONASS::BIOFIZZ::FLEC_R09::LISP_MATRIX
