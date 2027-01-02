/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_AXYZY_G_R01.hpp"
#include "../../../shared/BIOFIZZ/BIOFIZZ_JOINT_R01.hpp"
namespace J=GLONASS::BIOFIZZ::JOINT_R01;
namespace B=GLONASS::BIOFIZZ::AXYZY_G_R01;
namespace {
struct POLY { B::L a,b,c; };
constexpr POLY coefficients[8]={{0,8,21},{0,8,0},{16,-24,9},{4,0,-3},
 {4,24,36},{2,0,6},{8,0,21},{64,0,0}};
constexpr bool invalid() noexcept {
 const B::A_SEED a{B::CASE::HG,-64,1,2,3,4};
 B::RECORD r{},s{};
 if(!B::evaluate(B::MODE::VAMPIRE,a,r))return false;
 s=r;
 for(unsigned i=0;i<7;++i){
  auto bad=a;
  switch(i){
  case 0:bad.kind=static_cast<B::CASE>(8);break;
  case 1:bad.q16=-257;break;
  case 2:bad.q16=257;break;
  case 3:bad.source=0;break;
  case 4:bad.route=0;break;
  case 5:bad.revision=0;break;
  case 6:bad.protocol=0;break;
  }
  for(unsigned m=0;m<2;++m)
   if(B::evaluate(static_cast<B::MODE>(m),bad,r)||!B::same(r,s))return false;
 }
 if(B::evaluate(static_cast<B::MODE>(2),a,r)||!B::same(r,s))return false;
 for(unsigned i=0;i<14;++i){
  auto bad=r;
  switch(i){
  case 0:++bad.A.source;break;
  case 1:++bad.A.route;break;
  case 2:++bad.A.revision;break;
  case 3:++bad.A.protocol;break;
  case 4:++bad.X;break;
  case 5:++bad.Y1;break;
  case 6:++bad.Z;break;
  case 7:++bad.Y2;break;
  case 8:bad.G.branch=B::BRANCH::POSITIVE;break;
  case 9:++bad.G.head;break;
  case 10:++bad.G.tail;break;
  case 11:++bad.G.level;break;
  case 12:++bad.G.residual;break;
  case 13:++bad.G.recovered_q16;break;
  }
  if(B::verify(a,bad))return false;
 }
 s=r;++s.G.first;if(B::verify(a,s))return false;
 s=r;++s.G.second;if(B::verify(a,s))return false;
 auto other=a;other.q16=-32; // same HG output, distinct original
 if(!B::evaluate(B::MODE::GOLDEN,other,s)||s.Y1!=r.Y1||B::verify(a,s))return false;
 return true;
}
static_assert(invalid());
}
int main(){
 unsigned cases=0,ties=0,residuals=0;
 for(unsigned c=0;c<8;++c)for(B::L q=-256;q<=256;++q){
  const B::A_SEED a{static_cast<B::CASE>(c),q,1,2,3,4};
  B::RECORD g{},v{};
  if(!B::evaluate(B::MODE::GOLDEN,a,g)||!B::evaluate(B::MODE::VAMPIRE,a,v)||
   !B::same(g,v)||!B::verify(a,g))return 1;
  const auto p=coefficients[c];
  if(g.Y1!=p.a*q*q+16*p.b*q+256*p.c||
   g.G.first!=32*p.a*q+256*p.b||g.G.second!=512*p.a)return 2;
  if(g.Y1!=g.Y2||g.Y2!=16*g.G.level+g.G.residual||
   g.G.recovered_q16!=q||g.G.residual<-8||g.G.residual>8)return 3;
  if(g.G.tail==8){if(g.G.level%2==0)return 4;++ties;}
  if(g.G.residual)++residuals;
  ++cases;
 }
 unsigned joints=0;
 for(B::L height=-256;height<=256;++height)for(B::L slope=1;slope<=16;++slope){
  J::TRIANGLE t{};
  if(!J::triangle(height,2*slope*slope,t)||
   !J::same(t,{height,2*slope,2*slope*slope,slope,-height,slope}))return 6;
  ++joints;
 }
 if(joints!=8208||!J::fixture())return 7;
 return cases==4104&&ties==384&&residuals==1152&&invalid()&&B::RELEASE_HOLD?0:5;
}
