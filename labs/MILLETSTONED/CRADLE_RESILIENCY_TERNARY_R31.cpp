/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_MAXIMUM_RESILIENCY_R30.hpp"
// Supplemental educational qualification candidate. Frozen R30 is unchanged.
namespace M=SWE::DONBASS::BUF33::MAXIMUM_RESILIENCY_R30;
namespace C=M::C;
namespace V=M::V;
struct EXPECT {
 unsigned failed[5]{},unknown[5]{};
 unsigned fail_count{},unknown_count{},affected{},fail_groups{};
 unsigned affected_mask{},failed_mask{};
};
constexpr unsigned GROUP_CODES=243; // 3^5
constexpr C::COREAO baseline() noexcept {
 C::COREAO c{};c.context={1,2,3,true,-18};
 V::J::construct(c.reasonable);
 unsigned i=0;
 for(auto v:V::VIEWS)for(auto route:V::ROUTES){
  ++i;c.witness[i-1]={v,route,c.context,V::STATUS::PASS,i};
 }
 return c;
}
// Explicit local ternary alphabet: 0 PASS, 1 FAIL, 2 UNKNOWN.
// Keep the original synthetic evidence token even for UNKNOWN.
constexpr void encode(C::COREAO& c,EXPECT& e,unsigned v,unsigned code) noexcept {
 for(unsigned k=0;k<5;++k){
  const unsigned digit=code%3;code/=3;
  if(digit==1){
   c.witness[v*5+k].state=V::STATUS::FAIL;
   e.failed[v]|=1u<<k;++e.fail_count;
  }else if(digit==2){
   c.witness[v*5+k].state=V::STATUS::UNKNOWN;
   e.unknown[v]|=1u<<k;++e.unknown_count;
  }
 }
 if(e.failed[v]){++e.fail_groups;e.failed_mask|=1u<<v;}
 if(e.failed[v]|e.unknown[v]){++e.affected;e.affected_mask|=1u<<v;}
}
constexpr bool check(const C::COREAO& c,const EXPECT& e,const C::BUDGET& b) noexcept {
 M::REPORT r{};
 if(!M::evaluate(c,b,r))return false;
 const auto expected=b.stopped()?M::STATE::O_LIMIT:
  e.affected>2?M::STATE::LOCALITY_FAIL:
  e.affected?M::STATE::LOCALITY_ELIGIBLE:M::STATE::COMPLETE;
 const unsigned passed=25-e.fail_count-e.unknown_count;
 const auto historical=b.stopped()?C::STATE::O_LIMIT:
  e.affected>2?C::STATE::LOCALITY_FAIL:
  passed==25?C::STATE::COMPLETE:
  passed>=23?C::STATE::DEGRADED:C::STATE::HOLD;
 if(r.state!=expected||r.complete_vistas!=5-e.affected||
    r.historical.state!=historical||r.historical.passed!=passed||
    r.historical.failed!=e.fail_count||r.historical.unknown!=e.unknown_count||
    r.historical.affected_vistas!=e.affected||
    r.historical.failed_vistas!=e.fail_groups||
    r.historical.affected_mask!=e.affected_mask||
    r.historical.failed_mask!=e.failed_mask||
    r.historical.all_25_pass!=(passed==25)||
    r.historical.parity_known!=(e.unknown_count==0)||
    r.historical.parity!=(e.unknown_count==0&&(passed%2)!=0)||
    r.historical.additions!=b.additions()||
    r.historical.divisions!=b.divisions())return false;
 for(unsigned v=0;v<5;++v){
  if(r.fail_mask[v]!=e.failed[v]||r.unknown_mask[v]!=e.unknown[v])return false;
  for(unsigned k=0;k<5;++k){
   const auto& w=c.witness[v*5+k];
   const auto expected_state=(e.failed[v]&(1u<<k))?V::STATUS::FAIL:
     (e.unknown[v]&(1u<<k))?V::STATUS::UNKNOWN:V::STATUS::PASS;
   if(w.view!=V::VIEWS[v]||w.route!=V::ROUTES[k]||
      !V::same(w.context,c.context)||w.state!=expected_state||
      w.evidence!=v*5+k+1)return false;
  }
 }
 return V::J::consistent(c.reasonable);
}
static_assert(1u+5u*242u+10u*242u*242u==586851u);
int main(){
 const auto base=baseline();C::BUDGET b{};
 if(!check(base,EXPECT{},b))return 1;
 unsigned singles=0,pairs=0;
 for(unsigned i=0;i<5;++i)for(unsigned a=1;a<GROUP_CODES;++a){
  auto c=base;EXPECT e{};encode(c,e,i,a);
  if(!check(c,e,b))return 2;
  ++singles;
 }
 for(unsigned i=0;i<5;++i)for(unsigned j=i+1;j<5;++j)
 for(unsigned a=1;a<GROUP_CODES;++a)for(unsigned d=1;d<GROUP_CODES;++d){
  auto c=base;EXPECT e{};encode(c,e,i,a);encode(c,e,j,d);
  if(!check(c,e,b))return 3;
  ++pairs;
 }
 if(singles!=1210||pairs!=585640)return 4;
 // Representative group masks over the entire five-group domain.
 for(unsigned mask=0;mask<32;++mask){
  auto c=base;EXPECT e{};
  for(unsigned i=0;i<5;++i)if(mask&(1u<<i))encode(c,e,i,242);
  if(!check(c,e,b))return 5;
 }
 // Rejection must leave a previously successful report intact.
 M::REPORT saved{};
 if(!M::evaluate(base,b,saved))return 6;
 for(unsigned kind=0;kind<5;++kind){
  auto c=base;
  if(kind==0)c.witness[0].view=V::VIEWS[1];
  if(kind==1)c.witness[0].route=V::ROUTES[1];
  if(kind==2)++c.witness[0].context.revision;
  if(kind==3)c.witness[0].evidence=0;
  if(kind==4)c.witness[0].state=static_cast<V::STATUS>(3);
  if(M::evaluate(c,b,saved)||saved.state!=M::STATE::COMPLETE||
     saved.historical.passed!=25||saved.complete_vistas!=5)return 7;
  for(unsigned i=0;i<5;++i)
   if(saved.fail_mask[i]||saved.unknown_mask[i])return 8;
 }
 auto c=base;EXPECT e{};encode(c,e,0,242);encode(c,e,4,121);
 for(unsigned i=0;i<C::ADDITION_LIMIT;++i)
  if(b.admit(C::OP::ADD)!=C::STEP::EXACT)return 9;
 if(!check(c,e,b)||b.admit(C::OP::ADD)!=C::STEP::O_LIMIT||!check(c,e,b))return 10;
 if(M::RECOVERY_PROVEN||M::EQUAL_PRECISION_PROVEN||M::NATIVE_QUALIFIED||!M::RELEASE_HOLD)return 11;
 return 0;
}
