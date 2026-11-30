/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL.hpp"
namespace K=SWE::EDUCATION::KUMATE;
constexpr bool test(){
 auto s=K::START(2);
 K::SUSPENSE self{1,K::MODE::NORMALCY};
 const K::SUSPENSE other{2,K::MODE::NORMALCY};
 const auto view=K::OTHER_VIEW(other);
 if(!K::LAUNCH(s,1)||!K::LAUNCH(s,2)||K::LAUNCH(s,3))return false;
 if(!K::ROLL(self,s,K::MODE::MIRROR)||K::COUNT(s,K::PHASE::IN_FLIGHT)!=2||
 !K::CAPACITY(s,5))return false;
 for(unsigned i=3;i<=5;++i)if(!K::LAUNCH(s,i))return false;
 if(K::LAUNCH(s,6)||K::CAPACITY(s,2)||K::ROLL(s,static_cast<K::MODE>(45)))return false;
 for(unsigned start=1;start<=15;start+=5){
  if(start>1)for(unsigned i=start;i<start+5;++i)if(!K::LAUNCH(s,i))return false;
  for(unsigned i=start;i<start+5;++i)if(!K::LAND(s,i,true))return false;
 }
 if(self.identity!=1||self.mode!=K::MODE::MIRROR||view.identity!=2||view.mode!=K::MODE::NORMALCY||other.mode!=K::MODE::NORMALCY||!K::PERFECT_JUGGLE(s)||K::LAND(s,1,true))return false;
 auto f=K::START(5);K::LAUNCH(f,1);K::LAND(f,1,false);
 return !K::PERFECT_JUGGLE(f)&&K::COUNT(f,K::PHASE::FAILED)==1;
}
static_assert(test());
int main(){return test()?0:1;}
