/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "VECTORLONGA_ARRI_R12.hpp"
// Standalone recreational block puzzle, no physical or control interface.
namespace SWE::ARRI_BLOCK_PUZZLE_R15 {
namespace A=VECTORLONGA_ARRI_R12;
using U=A::U;
using Shape=A::Shape;
using Coordinate=A::Coordinate;
inline constexpr unsigned capacity=27;
static_assert(sizeof(unsigned)>=4);
enum class Result:unsigned {PASS,REJECTED,HOLD};
enum class Phase:unsigned {PLAYING,WON,LOST};
enum class Tile:unsigned {COVERED,FLAGGED,BLANK,NUMBER,MINE};
struct Board {Shape shape{};unsigned mines{},opened{},flags{};};
struct View {Tile tile{};unsigned clue{};};
constexpr bool extent(Shape s,unsigned& n,unsigned& mask) noexcept {
 U k{};if(!A::size(s,k)||k>capacity)return false;
 n=static_cast<unsigned>(k);mask=(1u<<n)-1u;return true;
}
constexpr bool valid(const Board& b) noexcept {
 unsigned n{},mask{};
 if(!extent(b.shape,n,mask)||!b.mines||b.mines==mask||
 ((b.mines|b.opened|b.flags)&~mask)||(b.opened&b.flags))return false;
 const unsigned hit=b.opened&b.mines;
 return !hit||!(hit&(hit-1u));
}
constexpr Phase phase(const Board& b) noexcept {
 unsigned n{},mask{};if(!valid(b)||!extent(b.shape,n,mask))return Phase::LOST;
 if(b.opened&b.mines)return Phase::LOST;
 return b.opened==(mask&~b.mines)?Phase::WON:Phase::PLAYING;
}
constexpr bool initialize(Shape s,unsigned mines,Board& out) noexcept {
 Board z{s,mines,0,0};if(!valid(z))return false;
 out=z;return true;
}
constexpr U gap(U a,U b) noexcept {return a>b?a-b:b-a;}
constexpr bool adjacency(Shape s,unsigned a,unsigned b) noexcept {
 Coordinate x{},y{};
 return a!=b&&A::coordinate(s,a,x)&&A::coordinate(s,b,y)&&
 gap(x.x,y.x)<=1&&gap(x.y,y.y)<=1&&gap(x.z,y.z)<=1;
}
constexpr unsigned neighbor_mask(Shape s,unsigned i) noexcept {
 unsigned n{},mask{};
 if(!extent(s,n,mask)||i>=n)return 0;
 unsigned result=0;
 for(unsigned j=0;j<n;++j)if(adjacency(s,i,j))result|=1u<<j;
 return result;
}
constexpr unsigned count(unsigned n) noexcept {
 unsigned k=0;while(n){k+=n&1u;n>>=1;}return k;
}
constexpr bool at(const Board& b,Coordinate c,unsigned& index) noexcept {
 U i{};if(!valid(b)||!A::index(b.shape,c,i))return false;
 index=static_cast<unsigned>(i);return true;
}
// Player view never exposes hidden truth through clues.
constexpr bool view(const Board& b,Coordinate c,View& out) noexcept {
 unsigned i{};if(!at(b,c,i))return false;
 const unsigned bit=1u<<i;
 View z{};
 if(b.flags&bit)z.tile=Tile::FLAGGED;
 else if(!(b.opened&bit))z.tile=Tile::COVERED;
 else if(b.mines&bit)z.tile=Tile::MINE;
 else{z.clue=count(neighbor_mask(b.shape,i)&b.mines);z.tile=z.clue?Tile::NUMBER:Tile::BLANK;}
 out=z;return true;
}
constexpr Result flag(Board& b,Coordinate c) noexcept {
 unsigned i{};if(!at(b,c,i))return Result::REJECTED;
 if(phase(b)!=Phase::PLAYING)return Result::HOLD;
 const unsigned bit=1u<<i;
 if(b.opened&bit)return Result::REJECTED;
 b.flags^=bit;return Result::PASS;
}
// Fixed-board game rule. A zero clue expands through adjacent unflagged
// tiles; flags are player annotations, not assertions of truth.
constexpr Result reveal(Board& b,Coordinate c) noexcept {
 unsigned i{};if(!at(b,c,i))return Result::REJECTED;
 if(phase(b)!=Phase::PLAYING)return Result::HOLD;
 const unsigned bit=1u<<i;
 if((b.flags|b.opened)&bit)return Result::REJECTED;
 Board z=b;z.opened|=bit;
 if(!(z.mines&bit)){
  unsigned n{},mask{};if(!extent(z.shape,n,mask))return Result::HOLD;
  unsigned processed=0;
  for(unsigned step=0;step<n;++step){
   const unsigned pending=z.opened&~processed;
   if(!pending)break;
   unsigned k=0;while(k<n&&!(pending&(1u<<k)))++k;
   if(k==n)return Result::HOLD;
   processed|=1u<<k;
   const unsigned neighbors=neighbor_mask(z.shape,k);
   if(!(neighbors&z.mines))z.opened|=neighbors&~z.flags;
  }
  if(z.opened&z.mines)return Result::HOLD;
 }
 if(!valid(z))return Result::HOLD;
 b=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
