/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_KITCHEN.hpp"
namespace K=GLONASS::COOKING11::KITCHEN;
constexpr K::RECIPE FIXTURE() noexcept {
 K::RECIPE r{};r.binding={1,1,1,1};r.route_index=0;
 r.input[0]={1,23,{100,70,7,true}};r.input[1]={2,90,{200,100,10,true}};
 r.material_unit=1;r.energy_unit=2;r.retained=83;r.recovered=30;
 r.energy={0,100,60,40};r.allocation.count=16;r.allocation.verified=true;
 for(unsigned i=0;i<16;++i)r.allocation.gdp[i]=i+1;
 r.economic_gate={true,true,true,true,true,true,true};
 r.economics={2275,180,10,2,-170667,100};
 for(unsigned i=0;i<11;++i)r.coordinate[i]={r.binding,static_cast<K::AXIS>(i),i+1,i+101,K::WITNESS::VERIFIED};
 return r;
}
constexpr bool TEST() noexcept {
 auto r=FIXTURE();const auto p=K::COOK(r);
 if(p.status!=K::STATUS::PASS||p.ancestry.ancestry!=3||p.available[0]!=23||p.available[1]!=90
 ||p.economics.numerator!=23883300LL||p.economics.denominator!=100)return false;
 K::U sum=0;for(auto n:p.allocation.numerator)sum+=n;
 if(sum!=p.allocation.denominator)return false;
 for(unsigned i=0;i<11;++i){
  auto x=r;x.coordinate[i].state=K::WITNESS::MISSING;
  if(K::COOK(x).status!=K::STATUS::HOLD)return false;
  x.coordinate[(i+1)%11].state=K::WITNESS::CONTRADICTED;
  if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
  x=r;x.coordinate[i].binding.run=2;
  if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 }
 auto x=r;x.input[0].supply.verified=false;
 if(K::COOK(x).status!=K::STATUS::HOLD)return false;
 x=r;x.input[0].supply.reserves=8;if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 x=r;x.retained=84;if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 x=r;x.energy.end=61;if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 x=r;x.input[1].material_id=1;if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 x=r;x.coordinate[1].witness=x.coordinate[0].witness;if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 x=r;x.route_index=160;if(K::COOK(x).status!=K::STATUS::REJECTED)return false;
 x=r;x.economic_gate.yield=false;if(K::COOK(x).status!=K::STATUS::HOLD)return false;
 return true;
}
static_assert(TEST());
int main(){return TEST()?0:1;}
