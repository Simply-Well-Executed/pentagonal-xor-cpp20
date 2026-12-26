/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_JUNGIAN_CROWN_R23.hpp"
namespace C=SWE::DONBASS::BUF33::CROWN_R23;
namespace V=C::V;
constexpr V::NESTED grid(V::STATUS state) noexcept {
 V::NESTED n{};n.context={1,2,3,true,-18};
 for(unsigned i=0;i<5;++i)for(unsigned j=0;j<5;++j)
  n.view[i].lane[j]={V::VIEWS[i],V::ROUTES[j],n.context,state,
    state==V::STATUS::UNKNOWN?0ULL:1ULL+i*5+j};
 return n;
}
constexpr bool fixture() noexcept {
 C::ROOF roof{11,22,33,44,0};
 V::J::JEWLA j{};if(!V::J::construct(j))return false;
 auto n=grid(V::STATUS::UNKNOWN);
 C::CROWN c{};C::REPORT r{};
 if(C::mount(roof,n,j,7,false,c)||c.mounted||
    C::mount(roof,n,j,0,true,c))return false;
 if(!C::mount(roof,n,j,7,true,c)||!C::inspect(c,r)||
    !r.presented||r.witnesses.outer.known||r.witnesses.all_25_pass)return false;
 if(!C::rotate_display(c,-90)||c.roof.axis!=270||
    !V::same(c.vistas.context,n.context)||c.roof.civilization!=11||
    c.roof.laws!=22||c.roof.republic!=33||c.roof.selfless!=44)return false;
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<5;++k){
  const auto& a=c.vistas.view[i].lane[k];const auto& b=n.view[i].lane[k];
  if(a.view!=b.view||a.route!=b.route||a.state!=b.state||
     a.evidence!=b.evidence||!V::same(a.context,b.context))return false;
 }
 if(!C::dismount(c)||!C::inspect(c,r)||r.presented||
    C::rotate_display(c,90)||C::remount(c,false)||
    !C::remount(c,true)||!C::inspect(c,r)||!r.presented)return false;
 auto bad=n;bad.view[0].lane[0].context.frame=9;
 if(C::mount(roof,bad,j,8,true,c)||c.avatar_label!=7||c.roof.axis!=270)return false;
 n=grid(V::STATUS::PASS);
 if(!C::mount(roof,n,j,7,true,c)||!C::inspect(c,r)||
    !r.witnesses.all_25_pass||!r.witnesses.outer.value)return false;
 n.view[0].lane[0].state=V::STATUS::FAIL;
 n.view[0].lane[1].state=V::STATUS::FAIL;
 if(!C::mount(roof,n,j,7,true,c)||!C::inspect(c,r)||
    !r.witnesses.outer.value||r.witnesses.all_25_pass)return false;
 V::J::JEWLA empty{};
 if(C::mount(roof,n,empty,7,true,c)||!C::inspect(c,r))return false;
 return !C::NATIVE_QUALIFIED&&C::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
