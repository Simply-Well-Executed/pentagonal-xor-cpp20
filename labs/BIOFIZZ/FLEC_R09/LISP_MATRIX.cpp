/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_LISP_MATRIX.hpp"
namespace M=GLONASS::BIOFIZZ::FLEC_R09::LISP_MATRIX;
namespace B=M::B;
constexpr bool check(B::FRAME x) noexcept {
 M::COORD g{},v{};B::L e=0;
 if(!M::mix(B::MODE::GOLDEN,x,g)||!M::mix(B::MODE::VAMPIRE,x,v)||!M::same(g,v)||
 !M::pipi(x,g)||!M::energy(x,g,e))return false;
 return e>=0;
}
constexpr bool independent_columns() noexcept {
 // Hand-transcribed column witnesses, not derived from the implementation arrays.
 constexpr M::COORD expected[4]={
 {{1,1,1,0},{0,-1,0,1}},{{0,1,1,1},{1,-1,-1,0}},
 {{1,0,1,0},{1,-1,1,-1}},{{0,0,1,1},{0,-1,0,-1}}};
 for(unsigned j=0;j<4;++j){
  B::FRAME x{};x.x[j]=1;M::COORD y{};
  if(!M::mix(B::MODE::GOLDEN,x,y)||!M::same(y,expected[j])||!check(x))return false;
 }
 return true;
}
static_assert(independent_columns()&&M::fixture());
int main(){
 unsigned frames=0,edges=0,mutations=0;
 for(B::L a=-2;a<=2;++a)for(B::L b=-2;b<=2;++b)for(B::L c=-2;c<=2;++c)for(B::L d=-2;d<=2;++d){
  if(!check({{a,b,c,d}}))return 1;++frames;
 }
 for(unsigned mask=0;mask<16;++mask){
  B::FRAME x{};for(unsigned j=0;j<4;++j)x.x[j]=(mask&(1u<<j))?32767:-32768;
  if(!check(x))return 2;++edges;
 }
 const B::FRAME x{{1,2,3,4}};M::COORD y{};
 if(!M::mix(B::MODE::GOLDEN,x,y))return 3;
 for(unsigned k=0;k<8;++k){
  auto altered=y;if(k<4)++altered.re[k];else ++altered.im[k-4];
  if(M::pipi(x,altered))return 4;++mutations;
 }
 B::FRAME old=x;auto bad=y;bad.im[0]=131073;
 if(M::restore(B::MODE::VAMPIRE,bad,old)||old.x[0]!=1||old.x[3]!=4)return 5;
 return frames==625&&edges==16&&mutations==8&&independent_columns()&&M::fixture()&&M::RELEASE_HOLD?0:6;
}
