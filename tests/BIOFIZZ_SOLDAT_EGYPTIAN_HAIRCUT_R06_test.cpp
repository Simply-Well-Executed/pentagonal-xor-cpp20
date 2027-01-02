/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_EGYPTIAN_HAIRCUT_R06.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace H=GLONASS::BIOFIZZ::SOLDAT_EGYPTIAN_HAIRCUT_R06;
namespace X=H::X;
constexpr bool fixture(){
 const X::Frame f{{1,2,3,4,5,6,7,8,9}};
 H::Receipt r{};if(!H::press(f,r)||!H::audit(r))return false;
 if(r.slot[9]!=5||r.slot[10]!=0||r.slot[11]!=8||r.slot[12]!=-1)return false;
 X::Frame back{};if(!H::unpress(r,back)||!X::same(f,back))return false;
 for(unsigned k=0;k<13;++k){
  auto bad=r;++bad.slot[k];if(H::audit(bad)||H::unpress(bad,back)||!X::same(f,back))return false;
 }
 auto bad=r;bad.mask^=1u;if(H::audit(bad))return false;
 bad=r;++bad.first.anchor;if(H::audit(bad))return false;
 bad=r;++bad.second.moving;if(H::audit(bad))return false;
 auto invalid=f;invalid.lane[0]=0;
 const auto old=r;if(H::press(invalid,r)||!H::same(old,r))return false;
 X::Trace trace{};if(!X::build(trace)||!X::audit(trace))return false;
 for(unsigned k=0;k<=X::quarter_turns;++k){
  if(!H::press(trace.frame[k],r)||!H::audit(r)||!H::unpress(r,back)||!X::same(back,trace.frame[k]))return false;
 }
 return true;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 // All ordered distinct signed D/J pairs, with remaining identities filled.
 for(int d=-9;d<=9;++d)for(int j=-9;j<=9;++j){
  if(d==0||j==0||d==j||d==-j)continue;
  X::Frame f{};f.lane[H::D_slot]=d;f.lane[H::J_slot]=j;
  unsigned k=0;
  for(int x=1;x<=9;++x){
   if(x==d||x==-d||x==j||x==-j)continue;
   while(k==H::D_slot||k==H::J_slot)++k;
   f.lane[k++]=x;
  }
  H::Receipt r{};X::Frame back{};
  if(!H::press(f,r)||!H::audit(r)||!H::unpress(r,back)||!X::same(f,back))return 2;
 }
 return 0;
}
