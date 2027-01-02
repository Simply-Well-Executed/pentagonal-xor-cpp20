/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R08_AUDIT.hpp"
namespace A=GLONASS::BIOFIZZ::FLEC_R08::AUDIT;
int main(){
 A::DIGEST h{};h.byte[0]=1;
 const A::REVIEW p{1,1,10,10,1,h,h,true,true};
 for(unsigned mask=0;mask<32;++mask){
  A::REVIEW r{1,1,10,20,2,h,h,true,true};
  if(mask&1u)r.reviewer=0;
  if(mask&2u)r.revision=2;
  if(mask&4u)r.receipt=1;
  if(mask&8u)r.artifact.byte[1]=1;
  if(mask&16u)r.agrees=false;
  A::WITNESS w{};
  if(!A::compare(p,r,w)||w.flags!=mask||w.candidate!=(mask==0))return 1;
 }
 A::CHARTER c{};if(!A::frozen(c))return 2;
 c.lot42_authorized=true;if(A::frozen(c))return 3;
 return A::fixture()&&A::RELEASE_HOLD&&!A::LOT42_AUTHORIZED?0:4;
}
