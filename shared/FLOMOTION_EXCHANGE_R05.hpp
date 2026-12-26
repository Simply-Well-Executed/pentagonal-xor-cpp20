/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_PRECISION_R03.hpp"
namespace GLONASS::FLOMOTION_EXCHANGE_R05 {
namespace P=FLOMOTION_PRECISION_R03;
using I=P::I;using U=P::U;using Status=P::Status;
inline constexpr unsigned max_n=5,max_terms=120;
inline constexpr I bound=16;
struct Input {U source{},protocol{},sample{};unsigned n{};I cell[max_n][max_n]{};};
struct Term {unsigned route[max_n]{};unsigned inversions{};I product{};};
struct Report {
 Input input{};unsigned count{},even_count{},odd_count{};
 I even_sum{},odd_sum{},permanent{},determinant{};
 U absolute_term_sum{};
 P::Decimal permanent_magnitude{},determinant_magnitude{},gross_magnitude{};
 Term term[max_terms]{};
};
constexpr bool valid(const Input& a) noexcept {
 if(!a.source||!a.protocol||!a.sample||!a.n||a.n>max_n)return false;
 for(unsigned i=0;i<max_n;++i)for(unsigned j=0;j<max_n;++j){
  if(a.cell[i][j]<-bound||a.cell[i][j]>bound)return false;
  if((i>=a.n||j>=a.n)&&a.cell[i][j])return false;
 }
 return true;
}
constexpr unsigned count_bits(unsigned x) noexcept {
 unsigned n=0;for(;x;x>>=1)n+=x&1U;return n;
}
constexpr U absolute(I x) noexcept {return static_cast<U>(x<0?-x:x);}
constexpr unsigned factorial(unsigned n) noexcept {
 unsigned f=1;for(unsigned i=2;i<=n;++i)f*=i;return f;
}
// Each product <=16^5; all partial sums <=120*16^5.
// Two independent routes: explicit lexicographic permutations, then
// subset recurrence with incremental inversion parity. No floating point.
constexpr bool next(unsigned (&a)[max_n],unsigned n) noexcept {
 unsigned i=n-1;
 while(i&&a[i-1]>=a[i])--i;
 if(!i)return false;
 unsigned j=n-1;while(a[j]<=a[i-1])--j;
 unsigned v=a[i-1];a[i-1]=a[j];a[j]=v;
 for(j=n-1;i<j;++i,--j){v=a[i];a[i]=a[j];a[j]=v;}
 return true;
}
struct Pair {I permanent{},determinant{};};
constexpr bool subset(const Input& a,Pair& out) noexcept {
 if(!valid(a))return false;
 I p[32]{},d[32]{};p[0]=d[0]=1;
 const unsigned end=(1U<<a.n)-1;
 for(unsigned m=0;m<end;++m){
  const unsigned row=count_bits(m);
  for(unsigned j=0;j<a.n;++j)if(!(m&(1U<<j))){
   const unsigned k=m|(1U<<j);
   const I v=a.cell[row][j];
   p[k]+=p[m]*v;
   d[k]+=(count_bits(m>>(j+1))&1U)?-d[m]*v:d[m]*v;
  }
 }
 out={p[end],d[end]};return true;
}
constexpr Status evaluate(const Input& a,Report& out) noexcept {
 if(!valid(a))return Status::REJECTED;
 Report z{};z.input=a;
 unsigned route[max_n]{};
 for(unsigned i=0;i<a.n;++i)route[i]=i;
 do{
  if(z.count>=max_terms)return Status::REJECTED;
  Term t{};t.product=1;
  for(unsigned i=0;i<a.n;++i){
   t.route[i]=route[i];t.product*=a.cell[i][route[i]];
   for(unsigned j=0;j<i;++j)if(route[j]>route[i])++t.inversions;
  }
  if(t.inversions&1U){++z.odd_count;z.odd_sum+=t.product;}
  else{++z.even_count;z.even_sum+=t.product;}
  z.absolute_term_sum+=absolute(t.product);
  z.term[z.count++]=t;
 }while(next(route,a.n));
 z.permanent=z.even_sum+z.odd_sum;
 z.determinant=z.even_sum-z.odd_sum;
 Pair check{};
 if(z.count!=factorial(a.n)||!subset(a,check)||check.permanent!=z.permanent||
 check.determinant!=z.determinant||z.even_count+z.odd_count!=z.count||
 (a.n>1&&z.even_count!=z.odd_count))return Status::HOLD;
 if(P::decimal({absolute(z.permanent),1},9,z.permanent_magnitude)!=Status::PASS||
 P::decimal({absolute(z.determinant),1},9,z.determinant_magnitude)!=Status::PASS||
 P::decimal({z.absolute_term_sum,1},9,z.gross_magnitude)!=Status::PASS)return Status::HOLD;
 out=z;return Status::PASS;
}
constexpr bool exchange(const Input& a,unsigned i,unsigned j,Input& out) noexcept {
 if(!valid(a)||i>=a.n||j>=a.n||i==j)return false;
 Input b=a;
 for(unsigned k=0;k<a.n;++k){const I v=b.cell[k][i];b.cell[k][i]=b.cell[k][j];b.cell[k][j]=v;}
 out=b;return true;
}
// Synthetic coordinate exchange only. Source IDs remain input provenance;
// swapped columns are a derived view, not a new physical observation.
constexpr bool verify_exchanges(const Input& a,const Pair& expected) noexcept {
 Pair original{};
 if(!subset(a,original)||original.permanent!=expected.permanent||
 original.determinant!=expected.determinant)return false;
 for(unsigned i=0;i<a.n;++i)for(unsigned j=i+1;j<a.n;++j){
  Input b{};Pair z{};
  if(!exchange(a,i,j,b)||!subset(b,z)||z.permanent!=expected.permanent||
   z.determinant!=-expected.determinant)return false;
 }
 return true;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
