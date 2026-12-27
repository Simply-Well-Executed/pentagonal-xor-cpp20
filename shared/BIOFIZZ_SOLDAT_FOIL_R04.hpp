/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_R03.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_FOIL_R04 {
namespace P=SOLDAT_R03;namespace S=SOLDAT_R01;
inline constexpr unsigned variables=3,pairs=9,signs=8,permutations=6,states=48;
// Ordered formal words; retain XY and YX separately even if the
// scalar commutative evaluation would combine them.
struct Word {unsigned left{},right{};};
struct Foil {
 Word word[pairs]{};
 unsigned residual[4][pairs]{};
 unsigned quotient[variables]{};
};
constexpr Foil expand() noexcept {
 Foil w{};
 for(unsigned i=0;i<variables;++i)for(unsigned j=0;j<variables;++j){
  const unsigned k=i*variables+j;w.word[k]={i,j};w.residual[0][k]=1;
 }
 // Right-factor S=X+Y+Z: subtract X*S, then Y*S, then Z*S.
 // This is a specific formal factorization witness, not a general
 // multivariate polynomial division algorithm.
 for(unsigned i=0;i<variables;++i){
  w.quotient[i]=1;
  for(unsigned k=0;k<pairs;++k)w.residual[i+1][k]=w.residual[i][k];
  for(unsigned j=0;j<variables;++j)--w.residual[i+1][i*variables+j];
 }
 return w;
}
constexpr bool audit(const Foil& w) noexcept {
 const auto q=expand();
 for(unsigned k=0;k<pairs;++k){
  if(w.word[k].left!=q.word[k].left||w.word[k].right!=q.word[k].right)return false;
  for(unsigned i=0;i<4;++i)if(w.residual[i][k]!=q.residual[i][k])return false;
 }
 for(unsigned i=0;i<variables;++i)if(w.quotient[i]!=1)return false;
 return true;
}
// Binary sign-cell cardinality. A 1D whole is a separate normalization
// convention; standard binary signs have 2 states in dimension one.
constexpr unsigned binary_cells(unsigned d) noexcept {return d<=16?1u<<d:0;}
struct State {unsigned axis[3]{};int sign[3]{};P::Division division{};};
inline constexpr unsigned order[6][3]={{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0},{0,1,2}};
// Enumeration order is a proposed LAB convention. It is not a physical
// motion sequence and has no claimed minimal rotational period.
constexpr bool unrank(unsigned rank,State& out) noexcept {
 if(rank>=states)return false;
 unsigned digits[2]{},t=rank;
 while(t>=10){++digits[0];t-=10;}digits[1]=t;
 State s{};
 if(!P::divide(digits,2,signs,s.division)||s.division.quotient>=permutations)return false;
 unsigned mask=s.division.remainder;
 for(unsigned i=0;i<3;++i){
  s.axis[i]=order[s.division.quotient][i];
  s.sign[i]=(mask&1u)?1:-1;mask>>=1;
 }
 out=s;return true;
}
constexpr bool same(const State& a,const State& b) noexcept {
 for(unsigned i=0;i<3;++i)if(a.axis[i]!=b.axis[i]||a.sign[i]!=b.sign[i])return false;
 return true;
}
constexpr int determinant(const State& s) noexcept {
 int d=1;
 for(unsigned i=0;i<3;++i){
  d*=s.sign[i];
  for(unsigned j=i+1;j<3;++j)if(s.axis[i]>s.axis[j])d=-d;
 }
 return d;
}
constexpr bool positive(const State& s) noexcept {return s.sign[0]==1&&s.sign[1]==1&&s.sign[2]==1;}
struct Witness {Foil foil{};State state[states]{};unsigned completed{},proper{},improper{},positive_count{};};
constexpr bool build(Witness& out) noexcept {
 Witness w{};w.foil=expand();
 for(unsigned i=0;i<states;++i){
  auto& s=w.state[i];if(!unrank(i,s))return false;
  for(unsigned j=0;j<i;++j)if(same(s,w.state[j]))return false;
  if(determinant(s)==1)++w.proper;else ++w.improper;
  if(positive(s))++w.positive_count;
  ++w.completed;
 }
 out=w;return true;
}
constexpr bool audit(const Witness& w) noexcept {
 if(!audit(w.foil)||w.completed!=states)return false;
 Witness q{};if(!build(q)||w.proper!=q.proper||w.improper!=q.improper||w.positive_count!=q.positive_count)return false;
 for(unsigned i=0;i<states;++i)if(!same(w.state[i],q.state[i])||
 !P::same_division(w.state[i].division,q.state[i].division))return false;
 const auto& last=w.state[states-1];
 return w.proper==24&&w.improper==24&&w.positive_count==6&&positive(last)&&
 last.axis[0]==0&&last.axis[1]==1&&last.axis[2]==2;
}
// Research witness only. No mutation of R03's bridge or release criteria.
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
