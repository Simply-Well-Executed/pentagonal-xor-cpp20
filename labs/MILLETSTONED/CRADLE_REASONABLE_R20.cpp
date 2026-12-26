/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_ZCLINE_REASONABLE_R20.hpp"
namespace J=SWE::DONBASS::BUF33::REASONABLE_R20;
constexpr bool permutations() noexcept {
 unsigned accepted=0,examined=0;
 for(unsigned a=0;a<5;++a)for(unsigned b=0;b<5;++b)
 for(unsigned c=0;c<5;++c)for(unsigned d=0;d<5;++d)for(unsigned e=0;e<5;++e){
  const unsigned order[5]={a,b,c,d,e};
  unsigned seen=0;bool unique=true;
  for(auto i:order){const unsigned bit=1u<<i;if(seen&bit)unique=false;seen|=bit;}
  if(!unique)continue;
  ++examined;J::STATE s{};bool ok=true;
  for(auto i:order)if(!J::advance(s,J::PLAN[i])){ok=false;break;}
  J::JEWLA j{};
  if(ok&&J::finish(s,j)&&J::consistent(j))++accepted;
 }
 return examined==120&&accepted==1;
}
static_assert(permutations());
int main(){
 if(!J::fixture()||!permutations())return 1;
 J::JEWLA j{};if(!J::construct(j)||!J::consistent(j))return 2;
 J::Z::BRIDGE b{};if(!J::recover(j,b)||!J::Z::valid(b))return 3;
 auto bad=j.custody;bad.history[3].ordinal=1;
 if(J::valid(bad)||J::finish(bad,j)||!J::consistent(j))return 4;
 if(J::NUMERIC_UZUMAKI_DEFINED||J::NATIVE_QUALIFIED||!J::RELEASE_HOLD)return 5;
 return 0;
}
