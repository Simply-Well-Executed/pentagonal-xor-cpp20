/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_REASONABLE_VISTA_R22.hpp"
namespace V=SWE::DONBASS::BUF33::VISTA_R22;
constexpr bool ternary() noexcept {
 unsigned resolved=0,odd=0,complete=0;
 for(unsigned code=0;code<243;++code){
  unsigned x=code,p=0,u=0;V::STATUS s[5]{};
  for(auto& a:s){a=static_cast<V::STATUS>(x%3);x/=3;
   if(a==V::STATUS::PASS)++p;
   if(a==V::STATUS::UNKNOWN)++u;
  }
  V::PARITY r{};
  if(!V::summarize(s,r)||r.known!=(u==0)||
     r.value!=(u==0&&p%2==1)||r.complete!=(p==5))return false;
  if(r.known)++resolved;
  if(r.value)++odd;
  if(r.complete)++complete;
 }
 return resolved==32&&odd==16&&complete==1;
}
static_assert(ternary());
constexpr V::NESTED sample() noexcept {
 V::NESTED n{};n.context={1,2,3,true,-18};
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<5;++k)
  n.view[i].lane[k]={V::VIEWS[i],V::ROUTES[k],n.context,V::STATUS::PASS,100+i*5+k};
 return n;
}
constexpr bool verify() noexcept {
 V::J::JEWLA j{};if(!V::J::construct(j))return false;
 auto n=sample();V::REPORT r{};
 if(!V::evaluate(n,j,r)||!r.outer.known||!r.outer.value||
    !r.all_25_pass||!r.reasonable_formed)return false;
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<5;++k){
  auto v=n;v.view[i].lane[k].state=V::STATUS::UNKNOWN;
  v.view[i].lane[k].evidence=0;
  if(!V::evaluate(v,j,r)||r.inner[i].known||r.outer.known||r.all_25_pass)return false;
  v=n;v.view[i].lane[k].state=V::STATUS::FAIL;
  if(!V::evaluate(v,j,r)||!r.outer.known||r.outer.value||r.all_25_pass)return false;
 }
 auto v=n;v.view[0].lane[0].state=V::STATUS::FAIL;
 v.view[0].lane[1].state=V::STATUS::FAIL;
 if(!V::evaluate(v,j,r)||!r.outer.value||!r.outer.complete||r.all_25_pass)return false;
 v=n;v.view[1].lane[0].view=V::VIEW::VISTA23;
 if(V::evaluate(v,j,r)||r.all_25_pass||!r.outer.value)return false;
 v=n;v.view[1].lane[0].context.frame=4;
 if(V::evaluate(v,j,r))return false;
 v=n;v.view[1].lane[0].evidence=0;
 if(V::evaluate(v,j,r))return false;
 v=n;v.view[1].lane[0].route=V::ROUTE::CALCU;
 if(V::evaluate(v,j,r))return false;
 V::J::JEWLA unformed{};
 if(!V::evaluate(n,unformed,r)||r.all_25_pass||r.reasonable_formed)return false;
 return true;
}
static_assert(verify());
int main(){
 if(!ternary()||!verify())return 1;
 if(V::VISTA_TRANSFORMS_DEFINED||V::NATIVE_QUALIFIED||!V::RELEASE_HOLD)return 2;
 return 0;
}
