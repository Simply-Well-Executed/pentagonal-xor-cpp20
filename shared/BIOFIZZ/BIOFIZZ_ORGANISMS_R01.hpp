/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TINASTAR_R01.hpp"
#include "../CISTIRN_COREAO_ENVELOPE_R03.hpp"
// ORGANISMS: local, non-biological grouping and reversible consolidation.
// Reuse only the existing positional integer representation, not its protocol.
// Fixed capacity, no workbook I/O, macros, network, allocation or execution claims.
namespace GLONASS::BIOFIZZ::ORGANISMS_R01 {
namespace T=TINASTAR_R01;
namespace W=SWE::CISTIRN::COREAO_ENVELOPE_R03;
using W::U128;using W::U32;using W::U64;using W::from;
using T::P::A_SEED;
inline constexpr unsigned CAP=16,MAX_ROW=1048576,MAX_COL=16384;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
constexpr bool add(U128 a,U128 b,U128& out) noexcept {
 U128 t{};U64 carry=0;
 for(unsigned i=0;i<4;++i){
  const U64 n=U64(a.limb[i])+b.limb[i]+carry;
  t.limb[i]=U32(n);carry=n>>32;
 }
 if(carry)return false;
 out=t;return true;
}
constexpr bool sub(U128 a,U128 b,U128& out) noexcept {
 U128 t{};U64 borrow=0;
 for(unsigned i=0;i<4;++i){
  const U64 x=a.limb[i],y=U64(b.limb[i])+borrow;
  t.limb[i]=U32(x+(U64(1)<<32)-y);borrow=x<y?1u:0u;
 }
 if(borrow)return false;
 out=t;return true;
}
constexpr bool same(U128 a,U128 b) noexcept {return W::same(a,b);}
struct ADDRESS {U64 sheet{};unsigned row{},col{};};
constexpr bool valid(ADDRESS a) noexcept {
 return a.sheet&&a.row>=1&&a.row<=MAX_ROW&&a.col>=1&&a.col<=MAX_COL;
}
constexpr bool same(ADDRESS a,ADDRESS b) noexcept {
 return a.sheet==b.sheet&&a.row==b.row&&a.col==b.col;
}
struct REFERENCE {ADDRESS cell{};bool fixed_row{},fixed_col{};};
constexpr bool translate(REFERENCE a,int dr,int dc,REFERENCE& out) noexcept {
 if(!valid(a.cell))return false;
 const long long r=static_cast<long long>(a.cell.row)+(a.fixed_row?0:dr);
 const long long c=static_cast<long long>(a.cell.col)+(a.fixed_col?0:dc);
 if(r<1||r>MAX_ROW||c<1||c>MAX_COL)return false;
 a.cell.row=unsigned(r);a.cell.col=unsigned(c);out=a;return true;
}
// A caret is not an operation without a dialect. Explicit unsigned operands.
// Worksheet power is a bounded integer subset, not an Excel formula parser.
enum class DIALECT:unsigned {WORKSHEET_POWER,CPP20_XOR};
constexpr bool caret(DIALECT d,U32 a,U32 b,U128& out) noexcept {
 if(d==DIALECT::CPP20_XOR){out=from(a^b);return true;}
 if(d!=DIALECT::WORKSHEET_POWER||b>127||(!a&&!b))return false;
 U128 v=from(1);
 for(U32 i=0;i<b;++i)if(!W::multiply_small(v,a,v))return false;
 out=v;return true;
}
struct CELL {ADDRESS id{};unsigned group{};U128 value{};};
struct SOURCE {A_SEED A{};unsigned count{};CELL cell[CAP]{};};
struct MEMBER {ADDRESS id{};unsigned group{};bool omitted{};U128 residual{};};
struct GROUP {unsigned count{};U128 total{};};
struct ORGANISMS {A_SEED A{};unsigned count{};GROUP group[CAP]{};MEMBER member[CAP]{};};
constexpr bool valid(A_SEED a) noexcept {
 return a.source&&a.session&&a.generation&&a.route&&a.protocol;
}
constexpr bool valid(const SOURCE& a) noexcept {
 if(!valid(a.A)||!a.count||a.count>CAP)return false;
 for(unsigned i=0;i<a.count;++i){
  if(!valid(a.cell[i].id)||a.cell[i].group>=CAP)return false;
  for(unsigned j=0;j<i;++j)if(same(a.cell[i].id,a.cell[j].id))return false;
 }
 return true;
}
constexpr bool same(const SOURCE& a,const SOURCE& b) noexcept {
 if(!T::P::same(a.A,b.A)||a.count!=b.count||a.count>CAP)return false;
 for(unsigned i=0;i<a.count;++i)
  if(!same(a.cell[i].id,b.cell[i].id)||a.cell[i].group!=b.cell[i].group||
     !W::same(a.cell[i].value,b.cell[i].value))return false;
 return true;
}
constexpr bool same(const ORGANISMS& a,const ORGANISMS& b) noexcept {
 if(!T::P::same(a.A,b.A)||a.count!=b.count||a.count>CAP)return false;
 for(unsigned i=0;i<CAP;++i){
  if(a.group[i].count!=b.group[i].count||!W::same(a.group[i].total,b.group[i].total))return false;
  const auto x=a.member[i],y=b.member[i];
  if(!same(x.id,y.id)||x.group!=y.group||x.omitted!=y.omitted||
     !W::same(x.residual,y.residual))return false;
 }
 return true;
}
// TINYSTAR summary: group total/count. TINASTAR complement: ordered member
// coordinates, group membership, all values except final member per group.
// No compression ratio claim; exact average is represented by total/count.
constexpr bool consolidate(const SOURCE& a,ORGANISMS& out) noexcept {
 if(!valid(a))return false;
 ORGANISMS t{};t.A=a.A;t.count=a.count;
 for(unsigned i=0;i<a.count;++i){
  const auto x=a.cell[i];auto& g=t.group[x.group];
  if(!add(g.total,x.value,g.total))return false;
  ++g.count;bool last=true;
  for(unsigned j=i+1;j<a.count;++j)if(a.cell[j].group==x.group)last=false;
  t.member[i]={x.id,x.group,last,last?U128{}:x.value};
 }
 out=t;return true;
}
// Reconstruct without original values. Validate canonical omission and
// re-consolidation. Separately expected source is needed for PiPi verification.
constexpr bool reconstruct(A_SEED expected,const ORGANISMS& a,SOURCE& out) noexcept {
 if(!valid(expected)||!T::P::same(expected,a.A)||!a.count||a.count>CAP)return false;
 SOURCE t{};t.A=a.A;t.count=a.count;
 GROUP kept[CAP]{};
 for(unsigned i=0;i<a.count;++i){
  const auto x=a.member[i];
  if(!valid(x.id)||x.group>=CAP)return false;
  bool last=true;
  for(unsigned j=i+1;j<a.count;++j)if(a.member[j].group==x.group)last=false;
  if(x.omitted!=last)return false;
  auto& g=kept[x.group];++g.count;
  U128 v=x.residual;
  if(last){
   if(!W::same(x.residual,U128{})||!sub(a.group[x.group].total,g.total,v))return false;
  }else if(!add(g.total,v,g.total))return false;
  t.cell[i]={x.id,x.group,v};
 }
 ORGANISMS check{};
 if(!consolidate(t,check)||!same(a,check))return false;
 out=t;return true;
}
constexpr bool pipi(const SOURCE& expected,const ORGANISMS& observed) noexcept {
 ORGANISMS forward{};SOURCE reverse{};
 return consolidate(expected,forward)&&same(forward,observed)&&
  reconstruct(expected.A,observed,reverse)&&same(expected,reverse);
}
enum class PHASE:unsigned {SOURCE,SHADING,COLORING};
struct GRID {U128 value[4][4]{};};
struct FRAME {A_SEED A{};unsigned n{};PHASE phase{};GRID cells{};GRID walks{};};
constexpr PHASE phase(unsigned n) noexcept {
 return n==0?PHASE::SOURCE:n<=5?PHASE::SHADING:PHASE::COLORING;
}
constexpr bool same(const GRID& a,const GRID& b) noexcept {
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)
  if(!W::same(a.value[i][j],b.value[i][j]))return false;
 return true;
}
constexpr bool step(T::B::MODE m,const GRID& a,GRID& out) noexcept {
 if(unsigned(m)>1)return false;
 GRID t{};
 constexpr bool mask[4][4]={{true,false,false,true},{false,true,true,false},
  {true,false,true,false},{false,true,false,true}};
 for(unsigned i=0;i<4;++i){
  const auto& x=a.value[i];auto& y=t.value[i];
  if(m==T::B::MODE::VAMPIRE){
   if(!add(x[0],x[2],y[0])||!add(x[1],x[3],y[1])||
      !add(x[1],x[2],y[2])||!add(x[0],x[3],y[3]))return false;
  }else for(unsigned j=0;j<4;++j)for(unsigned k=0;k<4;++k)
   if(mask[k][j]&&!add(y[j],x[k],y[j]))return false;
 }
 out=t;return true;
}
// All sixteen source values and all sixteen walk counts retained separately.
constexpr bool evaluate(T::B::MODE m,A_SEED a,unsigned n,FRAME& out) noexcept {
 if(!valid(a)||n>64||unsigned(m)>1)return false;
 FRAME t{};t.A=a;t.n=n;t.phase=phase(n);
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){
  t.cells.value[i][j]=from(4*i+j+1);
  t.walks.value[i][j]=from(i==j?1u:0u);
 }
 for(unsigned k=0;k<n;++k)
  if(!step(m,t.cells,t.cells)||!step(m,t.walks,t.walks))return false;
 out=t;return true;
}
constexpr bool total(const GRID& a,U128& out) noexcept {
 U128 t{};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)
  if(!add(t,a.value[i][j],t))return false;
 out=t;return true;
}
// Exact row cookie-cutter: common mean for N>=1 in the fixed source profile.
// Signed residual via explicit magnitude; reject negative zero.
struct RESIDUAL {bool negative{};U128 magnitude{};};
struct CUT {U128 common{};RESIDUAL remainder[4]{};};
constexpr bool cut(const U128 (&row)[4],CUT& out) noexcept {
 U128 t{};
 for(const auto x:row)if(!add(t,x,t))return false;
 if(t.limb[0]&3u)return false;
 CUT c{};
 for(unsigned i=0;i<4;++i)
  c.common.limb[i]=(t.limb[i]>>2)|(i<3?t.limb[i+1]<<30:0u);
 for(unsigned i=0;i<4;++i){
  if(!sub(row[i],c.common,c.remainder[i].magnitude)){
   if(!sub(c.common,row[i],c.remainder[i].magnitude))return false;
   c.remainder[i].negative=true;
  }
 }
 out=c;return true;
}
constexpr bool restore(const CUT& c,U128 (&out)[4]) noexcept {
 U128 v[4]{};
 for(unsigned i=0;i<4;++i){
  const auto x=c.remainder[i];
  if(x.negative&&W::same(x.magnitude,U128{}))return false;
  if(!(x.negative?sub(c.common,x.magnitude,v[i]):add(c.common,x.magnitude,v[i])))return false;
 }
 CUT check{};
 if(!cut(v,check)||!W::same(check.common,c.common))return false;
 for(unsigned i=0;i<4;++i)out[i]=v[i];
 return true;
}
// Display-only shortest-hop class for the known four-node cycle; not the
// historical five-node guarded DOVIA implementation or a forwarding proof.
constexpr bool distance(unsigned from_node,unsigned to_node,unsigned& out) noexcept {
 if(from_node>=4||to_node>=4)return false;
 constexpr unsigned next[4]={3,2,0,1};
 unsigned v=from_node;
 for(unsigned d=0;d<4;++d){if(v==to_node){out=d;return true;}v=next[v];}
 return false;
}
constexpr bool fixture() noexcept {
 constexpr A_SEED a{1,2,3,4,5};
 SOURCE s{};s.A=a;s.count=3;
 s.cell[0]={{1,1,1},0,from(45)};
 s.cell[1]={{2,1,1},0,from(38)};
 s.cell[2]={{3,1,1},0,from(40)};
 ORGANISMS o{};SOURCE r{};
 if(!consolidate(s,o)||!W::same(o.group[0].total,from(123))||
    !reconstruct(a,o,r)||!same(s,r)||!pipi(s,o))return false;
 auto bad=o;bad.group[0].total=from(82);
 if(reconstruct(a,bad,r)||!same(s,r))return false;
 FRAME g{},v{};
 if(!evaluate(T::B::MODE::GOLDEN,a,6,g)||!evaluate(T::B::MODE::VAMPIRE,a,6,v)||
    !same(g.cells,v.cells)||!W::same(g.cells.value[0][0],from(164)))return false;
 CUT c{};U128 row[4]{};
 if(!cut(g.cells.value[0],c)||!restore(c,row)||!W::same(c.common,from(160)))return false;
 for(unsigned i=0;i<4;++i)if(!W::same(row[i],g.cells.value[0][i]))return false;
 U128 p{},x{};
 if(!caret(DIALECT::WORKSHEET_POWER,5,3,p)||!caret(DIALECT::CPP20_XOR,5,3,x)||
    !W::same(p,from(125))||!W::same(x,from(6)))return false;
 REFERENCE ref{};
 if(!translate({{1,1,1},true,false},1,2,ref)||ref.cell.row!=1||ref.cell.col!=3)return false;
 unsigned d=99;
 return distance(0,2,d)&&d==3;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::ORGANISMS_R01
