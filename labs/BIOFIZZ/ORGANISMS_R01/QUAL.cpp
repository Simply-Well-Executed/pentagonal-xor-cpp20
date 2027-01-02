/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_ORGANISMS_R01.hpp"
namespace O=GLONASS::BIOFIZZ::ORGANISMS_R01;
namespace W=O::W;
namespace B=O::T::B;
constexpr O::A_SEED seed{1,2,3,4,5};
bool groups(){
 constexpr O::U32 v[4]={0,5,5,9};
 for(unsigned m=0;m<256;++m){
  O::SOURCE s{};s.A=seed;s.count=4;
  for(unsigned i=0;i<4;++i)s.cell[i]={{1,i+1,1},(m>>(2*i))&3u,W::from(v[i])};
  O::ORGANISMS o{};O::SOURCE restored{};
  if(!O::consolidate(s,o)||!O::reconstruct(seed,o,restored)||
     !O::same(s,restored)||!O::pipi(s,o))return false;
  auto bad=o;bad.member[0].omitted=!bad.member[0].omitted;
  if(O::reconstruct(seed,bad,restored)||!O::same(s,restored))return false;
  bad=o;bad.group[s.cell[0].group].total.limb[0]^=1u;
  if(O::pipi(s,bad))return false;
  auto stale=seed;++stale.generation;
  if(O::reconstruct(stale,o,restored)||!O::same(s,restored))return false;
 }
 O::SOURCE s{};s.A=seed;s.count=9;
 constexpr O::U32 values[3][3]={{45000,38000,40000},{30000,25000,35000},{20000,15000,18000}};
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)
  s.cell[3*i+j]={{j+1,i+2,2},i,W::from(values[i][j])};
 O::ORGANISMS o{};if(!O::consolidate(s,o)||!O::pipi(s,o)||
  !W::same(o.group[0].total,W::from(123000))||
  !W::same(o.group[1].total,W::from(90000))||
  !W::same(o.group[2].total,W::from(53000)))return false;
 auto bad=s;bad.cell[1].id=bad.cell[0].id;
 if(O::consolidate(bad,o)||!O::pipi(s,o))return false;
 return true;
}
bool references(){
 for(unsigned mode=0;mode<4;++mode){
  O::REFERENCE r{};
  if(!O::translate({{1,2,2},bool(mode&1u),bool(mode&2u)},3,4,r)||
    r.cell.row!=((mode&1u)?2u:5u)||r.cell.col!=((mode&2u)?2u:6u))return false;
 }
 O::REFERENCE r{{1,1,1},false,false};
 if(O::translate(r,-1,0,r)||r.cell.row!=1)return false;
 O::U128 x=W::from(9);const O::U128 max{{~0u,~0u,~0u,~0u}};
 if(O::add(max,W::from(1),x)||!W::same(x,W::from(9))||
    O::sub(W::from(0),W::from(1),x)||!W::same(x,W::from(9))||
    O::caret(O::DIALECT::WORKSHEET_POWER,2,128,x)||!W::same(x,W::from(9)))return false;
 return true;
}
int main(){
 unsigned cells=0,cuts=0;
 O::U128 expected_total=W::from(136),walk_count=W::from(1);
 for(unsigned n=0;n<=64;++n){
  O::FRAME g{},v{};
  if(!O::evaluate(B::MODE::GOLDEN,seed,n,g)||!O::evaluate(B::MODE::VAMPIRE,seed,n,v)||
   !O::same(g.cells,v.cells)||!O::same(g.walks,v.walks)||g.phase!=O::phase(n))return 1;
  O::U128 t{};if(!O::total(g.cells,t)||!W::same(t,expected_total))return 2;
  for(unsigned i=0;i<4;++i){
   O::U128 w{};
   for(unsigned j=0;j<4;++j){
    if(!O::add(w,g.walks.value[i][j],w))return 3;
    O::U128 projected{};
    for(unsigned k=0;k<4;++k){
     O::U128 term{};
     if(!W::multiply_small(g.walks.value[k][j],4*i+k+1,term)||
        !O::add(projected,term,projected))return 4;
    }
    if(!W::same(projected,g.cells.value[i][j]))return 5;
    ++cells;
   }
   if(!W::same(w,walk_count))return 6;
   if(n){
    O::CUT c{};O::U128 r[4]{};
    if(!O::cut(g.cells.value[i],c)||!O::restore(c,r))return 7;
    for(unsigned j=0;j<4;++j)if(!W::same(r[j],g.cells.value[i][j]))return 8;
    ++cuts;
   }
  }
  if(n==64){
   if(!W::same(g.cells.value[0][0],{{2147483648u,2147483647u,2,0}})||
      !W::same(g.cells.value[0][1],{{2147483648u,2147483648u,2,0}})||
      !W::same(g.cells.value[3][3],{{2147483648u,2147483648u,14,0}})||
      !W::same(walk_count,{{0,0,1,0}}))return 9;
   O::FRAME invalid=g;
   if(O::evaluate(B::MODE::GOLDEN,seed,65,invalid)||!O::same(g.cells,invalid.cells))return 10;
  }else if(!O::add(expected_total,expected_total,expected_total)||
           !O::add(walk_count,walk_count,walk_count))return 11;
 }
 constexpr unsigned d[4][4]={{0,2,3,1},{2,0,1,3},{1,3,0,2},{3,1,2,0}};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){
  unsigned cost=99;if(!O::distance(i,j,cost)||cost!=d[i][j])return 12;
 }
 return cells==1040&&cuts==256&&groups()&&references()&&O::fixture()&&O::RELEASE_HOLD?0:13;
}
