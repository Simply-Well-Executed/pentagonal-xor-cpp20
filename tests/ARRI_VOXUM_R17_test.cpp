/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_VOXUM_R17.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace V=SWE::ARRI_VOXUM_R17;
namespace P=V::P;
using S=V::Result;
constexpr bool same(V::Coordinate a,V::Coordinate b) noexcept {
 return a.x==b.x&&a.y==b.y&&a.z==b.z;
}
constexpr bool fixture() noexcept {
 V::Location l{};V::Coordinate c{};
 if(!V::locate({3,3,3,3},{1,1,1},{0,0,0},l)||l.flat||
 l.screen.row!=2||l.screen.column||l.screen.layer||
 l.from_local.x!=-1||l.from_local.y!=-1||l.from_local.z!=-1||
 !V::absolute(l.local,l.from_local,c)||!same(c,{0,0,0}))return false;
 if(V::absolute(l.map,{-1,0,0},c)||!same(c,{0,0,0}))return false;
 if(!V::from_screen(l.map.shape,{0,2,2},c)||!same(c,{2,2,2}))return false;
 if(V::from_screen(l.map.shape,{3,0,0},c)||!same(c,{2,2,2}))return false;
 P::Board b{};V::Receipt r{};
 if(!P::initialize({3,3,3,3},1u,b)||V::play_with_me(b,r)!=S::PASS||
 r.game.newly_opened!=1||r.selected.flat!=1||!same(r.selected.cell,{0,0,1})||
 !same(r.selected.local.voxum,{0,0,1})||!same(r.selected.map.voxum,{0,0,0})||
 r.selected.from_local.x||r.selected.from_local.y||r.selected.from_local.z)return false;
 if(V::play_with_me(b,r)!=S::PASS||r.selected.flat!=2||b.opened!=6u)return false;
 V::H::Receipt end{};
 if(V::H::invoke(b,V::H::Action::PLAY_FOR_ME,end)!=S::PASS||
 V::play_with_me(b,r)!=S::HOLD||r.selected.flat!=2)return false;
 return true;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 const V::Shape shapes[]={{3,3,3,3},{3,3,3,1},{1,3,1,1},{3,2,3,4}};
 unsigned pairs=0,screens=0;
 for(auto s:shapes){
  unsigned n{},mask{};if(!P::extent(s,n,mask))return 2;
  for(unsigned a=0;a<n;++a){
   V::Coordinate origin{};if(!P::A::coordinate(s,a,origin))return 3;
   for(unsigned b=0;b<n;++b){
    V::Coordinate c{},back{};V::Location l{};
    if(!P::A::coordinate(s,b,c)||!V::locate(s,origin,c,l)||
     !V::absolute(l.local,l.from_local,back)||!same(c,back)||l.flat!=b)return 4;
    ++pairs;
   }
   V::Screen screen{};V::Coordinate back{};
   if(!V::display(s,origin,screen)||screen.row!=s.y-1-origin.y||
    screen.column!=origin.x||screen.layer!=origin.z||
    !V::from_screen(s,screen,back)||!same(origin,back))return 5;
   ++screens;
  }
 }
 return pairs==1395&&screens==63?0:6;
}
