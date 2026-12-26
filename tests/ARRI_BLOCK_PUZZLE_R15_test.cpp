/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_BLOCK_PUZZLE_R15.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=SWE::ARRI_BLOCK_PUZZLE_R15;
using S=P::Result;
constexpr bool game() noexcept {
 P::Board b{};P::View v{};
 if(P::initialize({2,3,3,1},256,b)||!P::initialize({3,3,3,1},256,b)||
 !P::view(b,{2,2,0},v)||v.tile!=P::Tile::COVERED||v.clue)return false;
 if(P::flag(b,{2,2,0})!=S::PASS||!P::view(b,{2,2,0},v)||v.tile!=P::Tile::FLAGGED||
 P::reveal(b,{2,2,0})!=S::REJECTED||b.opened)return false;
 if(P::reveal(b,{0,0,0})!=S::PASS||P::phase(b)!=P::Phase::WON||b.opened!=255||
 !P::view(b,{1,1,0},v)||v.tile!=P::Tile::NUMBER||v.clue!=1||
 !P::view(b,{0,0,0},v)||v.tile!=P::Tile::BLANK||v.clue||
 P::reveal(b,{2,2,0})!=S::HOLD)return false;
 if(!P::initialize({3,3,3,3},1u<<26,b)||P::reveal(b,{2,2,2})!=S::PASS||
 P::phase(b)!=P::Phase::LOST||!P::view(b,{2,2,2},v)||v.tile!=P::Tile::MINE||
 P::flag(b,{0,0,0})!=S::HOLD)return false;
 if(!P::initialize({1,3,1,1},4,b)||P::flag(b,{0,0,0})!=S::PASS||
 P::reveal(b,{1,0,0})!=S::PASS||P::phase(b)!=P::Phase::PLAYING||
 P::flag(b,{0,0,0})!=S::PASS||P::reveal(b,{0,0,0})!=S::PASS||
 P::phase(b)!=P::Phase::WON)return false;
 return !P::initialize({3,4,4,4},1,b)&&P::phase(b)==P::Phase::WON;
}
static_assert(game());
int main(){
 if(!game())return 1;
 unsigned checks=0;
 for(P::U depth=1;depth<=3;depth+=2){
  P::Shape s{3,3,3,depth};
  unsigned n{},mask{};if(!P::extent(s,n,mask))return 2;
  for(unsigned i=0;i<n;++i){
   P::Coordinate c{};if(!P::A::coordinate(s,i,c))return 3;
   unsigned expected=0;
   for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy)for(int dz=-1;dz<=1;++dz){
    if(!dx&&!dy&&!dz)continue;
    const int x=static_cast<int>(c.x)+dx,y=static_cast<int>(c.y)+dy,z=static_cast<int>(c.z)+dz;
    if(x<0||x>=3||y<0||y>=3||z<0||z>=static_cast<int>(depth))continue;
    const unsigned j=(static_cast<unsigned>(x)*3u+static_cast<unsigned>(y))*static_cast<unsigned>(depth)+static_cast<unsigned>(z);
    expected|=1u<<j;
   }
   const unsigned got=P::neighbor_mask(s,i);
   for(unsigned j=0;j<n;++j){if((got&(1u<<j))!=(expected&(1u<<j)))return 4;++checks;}
  }
 }
 return checks==810?0:5;
}
