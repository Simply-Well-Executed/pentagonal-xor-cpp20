/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_DUPLOT_MEOSIS_ZCLINE_R24.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace Z=SWE::ARRI_DUPLOT_MEOSIS_ZCLINE_R24;
namespace B=Z::B;namespace D=Z::D;using S=Z::Result;
constexpr bool fixture() noexcept {
 Z::Point a{},b{};
 if(!Z::zcline(3,0,3,a)||!Z::zcline(3,7,3,b)||
 !Z::duplot(a,a)||!Z::same(a,b)||Z::contained({1024,0})||
 Z::zcline(4,0,3,a))return false;
 Z::Mark m{2,1,{10,20}},n{2,1,{-10,20}},o{};
 if(!Z::meosis(m,n,o)||o.id!=2)return false;
 n.id=3;if(Z::meosis(m,n,o)||o.id!=2)return false;
 B::Map map{};if(!B::initialize(7,1,1,-1,map))return false;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 Z::Report r{};
 if(Z::project(map,s,0,r)!=S::PASS||r.count!=1||
 r.projection.stub[1].identities!=3||r.mark[0].parent!=B::none)return false;
 if(Z::project(map,s,1,r)!=S::PASS||r.count!=3||
 r.mark[1].parent!=1||r.mark[2].parent!=1)return false;
 s.count=3;
 for(unsigned i=0;i<3;++i)s.sample[i]={i+1,7,1,2,3,21,i+1,4,true,-60000,-100000};
 return Z::project(map,s,1,r)==S::PASS&&r.count==1&&
 r.projection.stub[1].outside==3&&!r.projection.ranked;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 3;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 unsigned checked=0,edges=0;
 for(unsigned cap=0;cap<=5;++cap){
  Z::Report r{};if(Z::project(m,s,cap,r)!=S::PASS||r.count!=(1u<<(cap+1))-1)return 4;
  for(unsigned i=0;i<r.count;++i){
   const auto& a=r.mark[i];Z::Point mirror{};
   if(!Z::contained(a.point)||!Z::zcline(m.record[a.id].depth,
    (1u<<m.record[a.id].depth)-1-m.record[a.id].address,cap,mirror)||
    mirror.x!=-a.point.x||mirror.y!=a.point.y)return 5;
   ++checked;
   if(a.id==1)continue;
   const auto& p=r.mark[a.parent-1];
   if(p.id!=a.parent)return 6;
   for(Z::I t=0;t<=16;++t){
    const Z::I x=p.point.x*(16-t)+a.point.x*t,y=p.point.y*(16-t)+a.point.y*t;
    constexpr Z::I bound=(Z::radius-Z::extent)*16;
    if(x*x+y*y>bound*bound)return 7;
    ++edges;
   }
  }
 }
 return checked==120&&edges==1938?0:8;
}
