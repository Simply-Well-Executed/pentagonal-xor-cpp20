/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_COREAO_R25.hpp"
namespace C=SWE::DONBASS::BUF33::COREAO_R25;
namespace V=C::V;
namespace R=C::R;
constexpr C::COREAO baseline() noexcept {
 C::COREAO c{};c.context={1,2,3,true,-18};
 V::J::construct(c.reasonable);unsigned index=0;
 for(auto view:V::VIEWS)for(auto role:V::ROUTES){
  ++index;c.witness[index-1]={view,role,c.context,V::STATUS::PASS,index};
 }
 return c;
}
constexpr void loss(C::COREAO& c,unsigned i,V::STATUS state) noexcept {
 c.witness[i].state=state;if(state==V::STATUS::UNKNOWN)c.witness[i].evidence=0;
}
constexpr bool classification() noexcept {
 auto c=baseline();C::BUDGET b{};C::REPORT r{};
 if(!C::evaluate(c,b,r)||r.state!=C::STATE::COMPLETE||!r.all_25_pass)return false;
 loss(c,0,V::STATUS::FAIL);loss(c,5,V::STATUS::FAIL);
 if(!C::evaluate(c,b,r)||r.state!=C::STATE::DEGRADED||r.affected_vistas!=2||
 !r.parity||r.all_25_pass)return false;
 loss(c,10,V::STATUS::UNKNOWN);
 if(!C::evaluate(c,b,r)||r.state!=C::STATE::LOCALITY_FAIL||
 r.failed_vistas!=2||r.affected_vistas!=3||r.parity_known)return false;
 c=baseline();loss(c,0,V::STATUS::FAIL);loss(c,1,V::STATUS::FAIL);loss(c,2,V::STATUS::FAIL);
 if(!C::evaluate(c,b,r)||r.state!=C::STATE::HOLD||r.affected_vistas!=1)return false;
 c.witness[0].evidence=0;
 if(C::evaluate(c,b,r)||r.state!=C::STATE::HOLD)return false;
 return true;
}
static_assert(classification());
int main(){
 if(!classification())return 1;
 C::BUDGET b{};C::REPORT r{};
 unsigned singles=0,pairs=0;
 const V::STATUS states[2]={V::STATUS::UNKNOWN,V::STATUS::FAIL};
 for(unsigned i=0;i<25;++i)for(auto s:states){
  auto c=baseline();loss(c,i,s);
  if(!C::evaluate(c,b,r)||r.state!=C::STATE::DEGRADED||
   r.affected_vistas!=1||r.passed!=24||r.all_25_pass)return 2;
  ++singles;
 }
 for(unsigned i=0;i<25;++i)for(unsigned j=i+1;j<25;++j)
 for(unsigned mask=0;mask<4;++mask){
  auto c=baseline();
  loss(c,i,(mask&1)?V::STATUS::FAIL:V::STATUS::UNKNOWN);
  loss(c,j,(mask&2)?V::STATUS::FAIL:V::STATUS::UNKNOWN);
  if(!C::evaluate(c,b,r)||r.state!=C::STATE::DEGRADED||r.passed!=23||
     r.affected_vistas!=(i/5==j/5?1u:2u)||r.all_25_pass)return 3;
  ++pairs;
 }
 if(singles!=50||pairs!=1200)return 4;
 auto c=baseline();loss(c,0,V::STATUS::FAIL);loss(c,5,V::STATUS::FAIL);loss(c,10,V::STATUS::FAIL);
 if(!C::evaluate(c,b,r)||r.state!=C::STATE::LOCALITY_FAIL||r.failed_vistas!=3)return 5;
 R::NAT<2> a{},d{},zero{};R::import(7,a);R::import(3,d);
 C::RESULT<2> result{};
 for(unsigned i=0;i<C::DIVISION_LIMIT;++i)
  if(C::execute(b,C::OP::DIVIDE,a,d,result)!=C::STEP::EXACT||
   result.value.limb[0]!=2||result.remainder.limb[0]!=1)return 6;
 for(unsigned i=0;i<C::ADDITION_LIMIT;++i)
  if(C::execute(b,C::OP::ADD,a,d,result)!=C::STEP::EXACT||
   result.value.limb[0]!=10||!R::zero(result.remainder))return 7;
 if(b.stopped()||b.divisions()!=512||b.additions()!=4096)return 8;
 if(C::execute(b,C::OP::DIVIDE,a,d,result)!=C::STEP::O_LIMIT||
    !b.stopped()||result.value.limb[0]!=10||
    C::execute(b,C::OP::ADD,a,d,result)!=C::STEP::O_LIMIT)return 9;
 c=baseline();if(!C::evaluate(c,b,r)||r.state!=C::STATE::O_LIMIT)return 10;
 C::BUDGET adds{};for(unsigned i=0;i<4096;++i)if(adds.admit(C::OP::ADD)!=C::STEP::EXACT)return 11;
 if(adds.admit(C::OP::ADD)!=C::STEP::O_LIMIT||adds.admit(C::OP::DIVIDE)!=C::STEP::O_LIMIT)return 12;
 C::BUDGET bad{};
 if(C::execute(bad,C::OP::DIVIDE,a,zero,result)!=C::STEP::INVALID||
 bad.divisions()!=1||result.value.limb[0]!=10)return 13;
 R::NAT<1> max{{0xffffffffu}},one{{1u}};C::RESULT<1> saved{one,one};
 if(C::execute(bad,C::OP::ADD,max,one,saved)!=C::STEP::CAPACITY||
 bad.additions()!=1||saved.value.limb[0]!=1||saved.remainder.limb[0]!=1)return 14;
 if(C::RECOVERY_PROVEN||C::NATIVE_QUALIFIED||!C::RELEASE_HOLD)return 15;
 return 0;
}
