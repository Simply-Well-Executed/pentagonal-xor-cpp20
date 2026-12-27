/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ_ARRI_XX_R28.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R28;namespace H=X::H;namespace A=H::A;namespace B=H::B;namespace D=H::D;using S=H::Result;
constexpr bool area() noexcept {
 A::Report r{};
 if(A::qalci({3,1,3},r)!=A::Status::PASS||r.domain[2].twice_area!=6||r.root!=3||r.code!=3)return false;
 if(A::qalci({3,1,2},r)!=A::Status::HOLD||r.root!=3)return false;
 if(A::qalci({-1,1,3},r)!=A::Status::REJECTED)return false;
 return A::qalci({0,0,0},r)==A::Status::HOLD;
}
static_assert(area());
int main(){
 if(!area())return 1;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 2;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 X::Preview r{};
 if(X::preview(m,s,{1,4},{3,1,3},r)!=S::HOLD||r.working.covered)return 3;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 4;
 for(unsigned mode=0;mode<3;++mode){
  s.count=0;
  if(mode)for(unsigned i=1;i<64;++i)s.sample[s.count++]={i,7,1,2,3,mode==1?10u:21u,i,4,true,-100000,-60000};
  if(X::preview(m,s,{59,100},{3,1,3},r)!=S::PASS||r.native_accepted||r.publish_authorized||
   r.working.covered!=64||r.working.limbs!=252||r.working.edges!=63||r.working.denominator!=400)return 5;
  for(unsigned i=0;i<63;++i){
   const auto& z=r.working.hedgehog[i];const auto p=r.working.peacock.history.prior.expanded.mark[i].point;
   if(z.source.local!=i+1||z.normalized.x!=100*p.x||z.normalized.y!=100*p.y)return 6;
  }
 }
 if(X::preview(m,s,{1,4},{3,1,2},r)!=S::HOLD||r.working.covered!=64)return 7;
 return 0;
}
