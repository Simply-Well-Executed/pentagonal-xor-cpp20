/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_CROWN_FOLD_R24.hpp"
namespace F=SWE::DONBASS::BUF33::CROWN_FOLD_R24;
namespace C=F::C;
namespace V=F::V;
namespace R=F::R;
using Q=F::Q<4>;
constexpr Q q(R::U n,R::U d=1,bool negative=false) noexcept {
 Q v{};R::import(n,v.numerator);R::import(d,v.denominator);v.negative=negative;return v;
}
constexpr bool fixture() noexcept {
 C::ROOF roof{11,22,33,44,0};
 V::J::JEWLA j{};if(!V::J::construct(j))return false;
 V::NESTED n{};n.context={1,2,3,true,-18};
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<5;++k)
  n.view[i].lane[k]={V::VIEWS[i],V::ROUTES[k],n.context,V::STATUS::UNKNOWN,0};
 C::CROWN c{};F::REPORT r{};
 if(!C::mount(roof,n,j,7,true,c)||!F::inspect(c,r)||
 r.original.witnesses.outer.known||r.original.witnesses.all_25_pass)return false;
 for(unsigned i=0;i<5;++i){
  const auto& v=r.folds[i];
  if(v.view!=V::VIEWS[i]||!V::same(v.frame,n.context)||
     !F::same(v.xy,F::CALCI)||!F::same(v.zy,F::CALCU)||
     !F::same(v.xz,F::CROCODILE_ALIGATOR))return false;
 }
 if(!C::rotate_display(c,90)||!F::inspect(c,r)||!V::same(r.folds[0].frame,n.context))return false;
 auto invalid=c;invalid.vistas.view[0].lane[3].route=V::ROUTE::CALCU;
 if(F::inspect(invalid,r)||!F::same(r.folds[0].xy,F::CALCI))return false;
 if(!C::dismount(c)||!F::inspect(c,r)||r.original.presented)return false;
 F::KEY a{n.context,V::VIEWS[0],1},b{n.context,V::VIEWS[0],2};
 F::XY<4> xy[2]={{a,q(2),q(2,4)},{b,q(3,1,true),q(1)}};
 F::ZY<4> zy[2]={{b,q(8),q(1)},{a,q(5),q(1,2)}};
 F::GRID<4,2> g{};
 if(F::join_grid(xy,zy,g)!=F::STATUS::EXACT||
 g.right_index[0]!=1||g.right_index[1]!=0||
 !F::raw_equal(g.point[0].xz.x,q(2))||!F::raw_equal(g.point[0].xz.z,q(5))||
 !F::raw_equal(g.point[1].xz.x,q(3,1,true)))return false;
 F::XY<4> backx[2]{};F::ZY<4> backz[2]{};
 if(!F::recover_grid(g,backx,backz)||!F::raw_equal(backx[0].y,q(2,4))||
 !F::raw_equal(backz[1].y,q(1,2))||!F::same(backz[0].key,b))return false;
 zy[1].y=q(3,4);
 if(F::join_grid(xy,zy,g)!=F::STATUS::MISMATCH||!F::recover_grid(g,backx,backz))return false;
 zy[1].y=q(1,2);zy[1].key=b;
 if(F::join_grid(xy,zy,g)!=F::STATUS::MISMATCH)return false;
 zy[1].key=a;zy[1].key.frame.frame=99;
 if(F::join_grid(xy,zy,g)!=F::STATUS::MISMATCH)return false;
 zy[1].key=a;zy[1].z=R::infinity<4>(false);
 if(F::join_grid(xy,zy,g)!=F::STATUS::INVALID)return false;
 auto bad=g;bad.point[0].xz.z=q(6);
 if(F::recover_grid(bad,backx,backz)||!F::raw_equal(backz[1].z,q(5)))return false;
 bad=g;bad.right_index[0]=0;
 if(F::recover_grid(bad,backx,backz))return false;
 return !F::GEOMETRIC_FOLD_OPERATOR_DEFINED&&!F::NATIVE_QUALIFIED&&F::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
