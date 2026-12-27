/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_BLOCK_PUZZLE_ASSIST_R16.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace A=SWE::ARRI_BLOCK_PUZZLE_ASSIST_R16;
namespace P=A::P;
using S=P::Result;
constexpr bool fixture() noexcept {
 P::Board b{};A::Receipt r{};
 if(!P::initialize({3,3,3,3},(1u<<9)|(1u<<14)|(1u<<20),b))return false;
 if(P::flag(b,{0,0,0})!=S::PASS||
 A::invoke(b,A::Action::ONE_SAFE_BLOCK,r)!=S::PASS||
 r.newly_opened!=1||r.removed_flags!=1||b.opened!=1||b.flags)return false;
 if(A::invoke(b,A::Action::PLAY_FOR_ME,r)!=S::PASS||
 r.newly_opened!=23||r.added_flags!=3||r.phase!=P::Phase::WON||
 b.flags!=b.mines||b.opened&b.mines||r.before.opened!=1)return false;
 if(A::invoke(b,A::Action::PLAY_FOR_ME,r)!=S::HOLD||r.newly_opened!=23)return false;
 if(!P::initialize({1,3,1,1},4,b)||P::reveal(b,{2,0,0})!=S::PASS||
 A::invoke(b,A::Action::PLAY_FOR_ME,r)!=S::HOLD||P::phase(b)!=P::Phase::LOST)return false;
 return A::invoke(b,static_cast<A::Action>(99),r)==S::REJECTED;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 // All nonempty, not-all-mine layouts on a nine-cell recreational board.
 for(unsigned mines=1;mines<511;++mines){
  P::Board b{};A::Receipt r{};
  if(!P::initialize({3,3,3,1},mines,b))return 2;
  const unsigned safe=511u&~mines;
  for(unsigned i=0;i<9;++i){
   if(P::phase(b)==P::Phase::WON)break;
   if(A::invoke(b,A::Action::ONE_SAFE_BLOCK,r)!=S::PASS||r.newly_opened!=1||
    (b.opened&mines))return 3;
  }
  if(b.opened!=safe||P::phase(b)!=P::Phase::WON)return 4;
  if(!P::initialize({3,3,3,1},mines,b)||
   A::invoke(b,A::Action::PLAY_FOR_ME,r)!=S::PASS||
   b.opened!=safe||b.flags!=mines||r.phase!=P::Phase::WON)return 5;
 }
 return 0;
}
