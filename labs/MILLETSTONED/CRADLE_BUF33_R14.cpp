/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_SLIPSLIDINGFLAWLESSLONGA_R14.hpp"
namespace B=SWE::DONBASS::BUF33;
namespace W=B::WIDE_R14;
namespace R=W::R;
namespace S=W::S;
constexpr bool small(const W::SLIPSLIDINGFLAWLESSLONGA& a,W::U n,W::U d,bool neg=false) noexcept {
 W::NAT x{},y{};
 return R::import(n,x)&&R::import(d,y)&&W::consistent(a)&&
 a.exact.negative==neg&&R::cmp(a.exact.numerator,x)==0&&R::cmp(a.exact.denominator,y)==0;
}
constexpr bool guards(const W::Buf33& b) noexcept {
 if(!W::consistent(b.Pwhole)||!W::consistent(b.quadratic))return false;
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)
  if(!W::consistent(b.cell[i][j]))return false;
 return true;
}
int main(){
 W::Buf33 b{};
 if(!W::construct({{5,3,4},{4,2,3}},b)||!guards(b)||
    !small(b.Pwhole,9587,16)||!small(b.quadratic,155,4))return 1;
 if(!small(b.cell[0][B::COORDINATE],9,2)||
    !small(b.cell[1][B::JEWLAS4],625,16)||
    !small(b.cell[2][B::COUSIN],14,159))return 2;
 constexpr W::I hi=9223372036854775807LL,lo=-hi-1;
 if(!W::construct({{lo,lo,lo},{lo,lo,lo}},b)||!guards(b))return 3;
 W::NAT p{},q{},d{},n{},twice{};
 p.limb[8]=3;q.limb[4]=3;d=q;d.limb[0]=4;
 n.limb[2]=1;twice.limb[2]=2;
 if(R::cmp(b.Pwhole.exact.numerator,p)||R::cmp(b.quadratic.exact.numerator,q)||
    b.Pwhole.numerator.bits!=384)return 4;
 for(unsigned i=0;i<3;++i){
  const auto& axis=b.cell[i][B::COORDINATE].exact;
  const auto& inv=b.cell[i][B::COUSIN].exact;
  if(!axis.negative||!inv.negative||R::cmp(axis.numerator,n)||
     R::cmp(inv.numerator,twice)||R::cmp(inv.denominator,d))return 5;
 }
 if(!W::construct({{hi,hi,hi},{hi,hi,hi}},b)||!guards(b))return 6;
 const W::NAT expected{{0x30u,0u,0xffffffa0u,0xffffffffu,0x47u,0u,
  0xffffffe8u,0xffffffffu,2u,0u,0u,0u}};
 if(R::cmp(b.Pwhole.exact.numerator,expected)||b.Pwhole.exact.negative||
    b.cell[0][B::COORDINATE].exact.negative)return 7;
 if(!W::construct({{hi,lo,lo},{lo,hi,0}},b)||!guards(b)||
    !small(b.cell[0][B::COORDINATE],1,2,true)||
    !small(b.cell[1][B::COORDINATE],1,2,true))return 8;
 if(!W::construct({{1000000,1000000,1000000},{1000000,1000000,1000000}},b)||!guards(b))return 9;
 const W::NAT old_bound{{0x30000000u,0x36c66c8eu,0x0027b465u}};
 if(R::cmp(b.Pwhole.exact.numerator,old_bound)||b.Pwhole.numerator.bits!=128)return 10;
 if(!W::construct({{0,0,0},{0,0,0}},b)||!small(b.Pwhole,0,16)||
    !small(b.cell[2][B::COUSIN],0,4)||b.Pwhole.numerator.bits!=32)return 11;
 auto changed=b.Pwhole;changed.numerator.limb[0]^=1u;
 if(W::consistent(changed))return 12;
 changed=b.Pwhole;changed.exact.denominator={};
 if(W::seal(changed.exact,b.Pwhole)||!small(b.Pwhole,0,16))return 13;
 // All physical register widths are fixed software capacities, not heap allocations.
 W::NAT maximum{};for(unsigned i=0;i<W::LIMBS;++i)maximum.limb[i]=~S::u32{0};
 W::NAT one=R::one<W::LIMBS>(),output=one;
 if(R::add(maximum,one,output)||R::cmp(output,one))return 14;
 if(W::NATIVE_QUALIFIED||W::FASTPI_DEFINED||!W::RELEASE_HOLD)return 15;
 if(!W::construct({{-5,3,4},{-4,2,3}},b))return 16;
 changed=b.cell[0][B::COORDINATE];changed.exact.negative=false;
 if(W::consistent(changed))return 17;
 return 0;
}
