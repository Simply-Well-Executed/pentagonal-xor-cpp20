/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_ESSENCE.hpp"
namespace T=GLONASS::COOKING11::T;
namespace J=T::J; namespace K=T::K;
constexpr bool FIXTURES() noexcept {
 constexpr K::BINDING b{23,1,7,9};
 J::RECORD r{};r.custody={23,1,7};r.integer.value=83;r.charset.scalar=0x1F409;
 const T::ESSENCE e(r);T::STATE s{};
 constexpr T::G::CLOCK origin{2,80,true};
 if(!T::ZIPPER(s,e,b,origin)||!T::SUPERPINE(s,e,b)||s.seam!=56)return false;
 const auto raw=J::ENCODE(r);
 for(unsigned i=0;i<113;++i)if(s.opened.data[i]!=(i%2?raw.bytes.data[i]:0))return false;
 if(s.clock.tick!=3||s.clock.tock!=36)return false;
 T::FUDGEMEAL::WRAPPER w{};if(!T::FUDGEMEAL::WRAP(w,s,e,b))return false;
 J::EVIDENCE all{};for(auto& x:all.lane)x=J::WITNESS::VERIFIED;
 T::STATE out{};
 if(T::FUDGEMEAL::REVEAL(out,w,e,b,origin,all)!=K::STATUS::PASS)return false;
 if(!T::VERIFY(out,r,b)||!T::REZIPPER(out,e,b)||out.seam!=55||
 !T::UNZIPPER(out,e,b)||out.seam!=56)return false;
 auto missing=all;missing.lane[0]=J::WITNESS::MISSING;
 if(T::FUDGEMEAL::REVEAL(out,w,e,b,origin,missing)!=K::STATUS::HOLD)return false;
 for(unsigned i=0;i<T::FUDGEMEAL::SIZE;++i){
  auto bad=w;bad.bytes[i]^=1;
  if(T::FUDGEMEAL::REVEAL(out,bad,e,b,origin,all)!=K::STATUS::REJECTED)return false;
 }
 return T::VERIFY(out,r,b)&&J::SAME(e.COREAO(),r);
}
// Runtime exhaustive inventory to avoid constexpr compiler step budget assumptions.
bool ORBITS() noexcept {
 constexpr K::BINDING b{23,1,7,9};J::RECORD r{};r.custody={23,1,7};
 const T::ESSENCE e(r);unsigned counts[3]{};
 for(unsigned n=0;n<19683;++n){
  T::ORBIT orbit[9]{};unsigned q=n;bool missing=false,bad=false;
  for(unsigned i=0;i<9;++i){unsigned d=q%3;q/=3;
   orbit[i]={b,i,i+1,static_cast<J::WITNESS>(d)};missing|=d==0;bad|=d==2;}
  const auto actual=T::RECONCILE(e,b,orbit);
  const auto expected=bad?J::STATUS::REJECTED:missing?J::STATUS::HOLD:J::STATUS::PASS;
  if(actual!=expected)return false;
  ++counts[static_cast<unsigned>(actual)];
 }
 return counts[0]==1&&counts[1]==511&&counts[2]==19171;
}
int main(){return FIXTURES()&&ORBITS()?0:1;}
