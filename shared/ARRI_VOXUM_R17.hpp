/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_BLOCK_PUZZLE_ASSIST_R16.hpp"
// Local recreational puzzle coordinates only. No external game,
// aiming, vehicle, physical navigation or control interface.
namespace SWE::ARRI_VOXUM_R17 {
namespace H=ARRI_BLOCK_PUZZLE_ASSIST_R16;
namespace P=H::P;
using U=P::U;using I=P::A::I;using Result=P::Result;
using Coordinate=P::Coordinate;using Shape=P::Shape;
struct Offset {I x{},y{},z{};};
struct Frame {Shape shape{};Coordinate voxum{};};
constexpr bool frame_valid(const Frame& f) noexcept {
 unsigned n{},mask{};U index{};
 return P::extent(f.shape,n,mask)&&P::A::index(f.shape,f.voxum,index);
}
constexpr bool map_frame(Shape s,Frame& out) noexcept {
 Frame z{s,{0,0,0}};
 if(!frame_valid(z))return false;
 out=z;return true;
}
constexpr bool relative(const Frame& f,Coordinate cell,Offset& out) noexcept {
 U index{};
 if(!frame_valid(f)||!P::A::index(f.shape,cell,index))return false;
 out={static_cast<I>(cell.x)-static_cast<I>(f.voxum.x),
      static_cast<I>(cell.y)-static_cast<I>(f.voxum.y),
      static_cast<I>(cell.z)-static_cast<I>(f.voxum.z)};
 return true;
}
constexpr bool absolute(const Frame& f,Offset d,Coordinate& out) noexcept {
 if(!frame_valid(f))return false;
 constexpr I bound=static_cast<I>(P::capacity)-1;
 if(d.x< -bound||d.x>bound||d.y< -bound||d.y>bound||d.z< -bound||d.z>bound)return false;
 const I x=static_cast<I>(f.voxum.x)+d.x,y=static_cast<I>(f.voxum.y)+d.y,z=static_cast<I>(f.voxum.z)+d.z;
 if(x<0||y<0||z<0)return false;
 Coordinate c{static_cast<U>(x),static_cast<U>(y),static_cast<U>(z)};U index{};
 if(!P::A::index(f.shape,c,index))return false;
 out=c;return true;
}
// Screen row 0 is top; positive Y is up, positive X right;
// layer 0 contains the immutable map origin at bottom left.
// Existing R12 flat storage order is unchanged.
struct Screen {U row{},column{},layer{};};
constexpr bool display(Shape s,Coordinate c,Screen& out) noexcept {
 Frame f{};U i{};
 if(!map_frame(s,f)||!P::A::index(s,c,i))return false;
 out={s.y-1-c.y,c.x,c.z};return true;
}
constexpr bool from_screen(Shape s,Screen screen,Coordinate& out) noexcept {
 Frame f{};
 if(!map_frame(s,f)||screen.row>=s.y||screen.column>=s.x||screen.layer>=s.z)return false;
 out={screen.column,s.y-1-screen.row,screen.layer};return true;
}
struct Location {Frame map{},local{};Coordinate cell{};Offset from_map{},from_local{};Screen screen{};U flat{};};
constexpr bool locate(Shape s,Coordinate local,Coordinate cell,Location& out) noexcept {
 Location z{};z.local={s,local};z.cell=cell;
 if(!map_frame(s,z.map)||!relative(z.map,cell,z.from_map)||
 !relative(z.local,cell,z.from_local)||!display(s,cell,z.screen)||
 !P::A::index(s,cell,z.flat))return false;
 out=z;return true;
}
struct Receipt {H::Receipt game{};Location selected{};};
inline constexpr const char* play_with_me_label="Play with me";
inline constexpr const char* origin_label="VOXUM: map origin (0,0,0)";
// Explicit answer-key assistance: reuse R16 exactly. A newly revealed
// game cell becomes the local inspection origin, not the map origin.
constexpr Result play_with_me(P::Board& board,Receipt& out) noexcept {
 P::Board candidate=board;Receipt z{};
 const auto r=H::invoke(candidate,H::Action::ONE_SAFE_BLOCK,z.game);
 if(r!=Result::PASS)return r;
 const unsigned delta=candidate.opened&~board.opened;
 if(P::count(delta)!=1)return Result::HOLD;
 unsigned i=0;
 while(i<P::capacity&&!(delta&(1u<<i)))++i;
 Coordinate c{};
 if(!P::A::coordinate(candidate.shape,i,c)||!locate(candidate.shape,c,c,z.selected))
  return Result::HOLD;
 board=candidate;out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
