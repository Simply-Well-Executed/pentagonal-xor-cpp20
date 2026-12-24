/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_MAXIMUM_RESILIENCY_R30.hpp"
namespace M=SWE::DONBASS::BUF33::MAXIMUM_RESILIENCY_R30;
namespace C=M::C;
namespace V=M::V;
constexpr C::COREAO baseline() noexcept {
 C::COREAO c{};c.context={1,2,3,true,-18};
 V::J::construct(c.reasonable);
 unsigned i=0;
 for(auto v:V::VIEWS)for(auto k:V::ROUTES){
  ++i;c.witness[i-1]={v,k,c.context,V::STATUS::PASS,i};
 }
 return c;
}
constexpr void mark(C::COREAO& c,unsigned v,unsigned mask,V::STATUS s) noexcept {
 for(unsigned k=0;k<5;++k)if(mask&(1u<<k)){
  c.witness[v*5+k].state=s;
  if(s==V::STATUS::UNKNOWN)c.witness[v*5+k].evidence=0;
 }
}
constexpr bool check(const C::COREAO& c,const C::BUDGET& b,
 unsigned groups,M::STATE expected) noexcept {
 M::REPORT r{};
 if(!M::evaluate(c,b,r)||r.state!=expected||
 r.historical.affected_vistas!=groups||r.complete_vistas!=5-groups)return false;
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<5;++k){
  auto s=c.witness[i*5+k].state;
  if(bool(r.fail_mask[i]&(1u<<k))!=(s==V::STATUS::FAIL)||
     bool(r.unknown_mask[i]&(1u<<k))!=(s==V::STATUS::UNKNOWN))return false;
 }
 return true;
}
constexpr bool boundaries() noexcept {
 C::BUDGET b{};auto c=baseline();
 if(!check(c,b,0,M::STATE::COMPLETE))return false;
 mark(c,0,31,V::STATUS::FAIL);mark(c,4,31,V::STATUS::UNKNOWN);
 if(!check(c,b,2,M::STATE::LOCALITY_ELIGIBLE))return false;
 M::REPORT r{};
 if(!M::evaluate(c,b,r)||r.historical.state!=C::STATE::HOLD||
 r.historical.failed!=5||r.historical.unknown!=5)return false;
 mark(c,1,1,V::STATUS::UNKNOWN);
 if(!check(c,b,3,M::STATE::LOCALITY_FAIL))return false;
 c.witness[0].evidence=0;
 if(M::evaluate(c,b,r)||r.state!=M::STATE::LOCALITY_ELIGIBLE)return false;
 return !M::RECOVERY_PROVEN&&!M::EQUAL_PRECISION_PROVEN&&
        !M::NATIVE_QUALIFIED&&M::RELEASE_HOLD;
}
static_assert(boundaries());
int main(){
 if(!boundaries())return 1;
 C::BUDGET b{};
 unsigned patterns=0;
 const V::STATUS kinds[2]={V::STATUS::FAIL,V::STATUS::UNKNOWN};
 for(auto s:kinds){
  for(unsigned i=0;i<5;++i)for(unsigned a=1;a<32;++a){
   auto c=baseline();mark(c,i,a,s);
   if(!check(c,b,1,M::STATE::LOCALITY_ELIGIBLE))return 2;
   ++patterns;
  }
 }
 for(unsigned i=0;i<5;++i)for(unsigned j=i+1;j<5;++j)
 for(unsigned a=1;a<32;++a)for(unsigned d=1;d<32;++d)
 for(auto s:kinds)for(auto t:kinds){
  auto c=baseline();mark(c,i,a,s);mark(c,j,d,t);
  if(!check(c,b,2,M::STATE::LOCALITY_ELIGIBLE))return 3;
  ++patterns;
 }
 if(patterns!=38750)return 4;
 auto c=baseline();
 for(unsigned i=0;i<5;++i)for(unsigned j=i+1;j<5;++j)
 for(unsigned k=j+1;k<5;++k){
  c=baseline();mark(c,i,1,V::STATUS::FAIL);
  mark(c,j,2,V::STATUS::UNKNOWN);mark(c,k,4,V::STATUS::FAIL);
  if(!check(c,b,3,M::STATE::LOCALITY_FAIL))return 5;
 }
 c=baseline();mark(c,2,1,V::STATUS::FAIL);mark(c,2,2,V::STATUS::UNKNOWN);
 if(!check(c,b,1,M::STATE::LOCALITY_ELIGIBLE))return 6;
 for(unsigned i=0;i<C::DIVISION_LIMIT;++i)
  if(b.admit(C::OP::DIVIDE)!=C::STEP::EXACT)return 7;
 if(b.admit(C::OP::DIVIDE)!=C::STEP::O_LIMIT||
    !check(c,b,1,M::STATE::O_LIMIT))return 8;
 return 0;
}
