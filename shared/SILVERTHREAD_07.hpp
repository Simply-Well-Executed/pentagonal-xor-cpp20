// SPDX-License-Identifier: 0BSD
#pragma once
#include "JEWLIESTLONSTAR.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_07 {
struct FRACTION { I num,den; };
struct ROW { I datum_id, value, source_id; };
// Quartile convention: linear interpolation at (N-1)*p, p=1/4,2/4,3/4.
// All quartiles represented in quarters; fences in eighths.
// SD is symbolic sqrt(variance); no floating-point approximation.
template<unsigned N> struct DIAGRAM {
 ROW original[N], sorted[N];
 REPORT arithmetic;
 FRACTION mean,pop_variance,sample_variance,q1,median,q3,lower_fence,upper_fence;
 I minimum,maximum,lower_whisker,upper_whisker;
 bool outlier[N],valid,datum_gate;
 // Population denominator and R-prime are deliberately not inferred.
};
template<unsigned N> constexpr DIAGRAM<N> BUILD(const ROW (&rows)[N]) noexcept {
 DIAGRAM<N> d{};
 if constexpr(N<2||N>100)return d;
 I values[N]{};
 for(unsigned i=0;i<N;++i){
  if(rows[i].datum_id<=0||rows[i].source_id<=0)return d;
  for(unsigned j=0;j<i;++j)if(rows[j].datum_id==rows[i].datum_id)return d;
  d.original[i]=d.sorted[i]=rows[i];values[i]=rows[i].value;
 }
 d.arithmetic=DORSEL(values);
 if(!d.arithmetic.valid)return d;
 for(unsigned i=1;i<N;++i){
  ROW v=d.sorted[i];unsigned j=i;
  while(j&&d.sorted[j-1].value>v.value){d.sorted[j]=d.sorted[j-1];--j;}
  d.sorted[j]=v;
 }
 I q[3]{};
 for(unsigned k=1;k<=3;++k){
  unsigned t=(N-1)*k,j=t/4,r=t%4;
  q[k-1]=(4-r)*d.sorted[j].value;
  if(r)q[k-1]+=r*d.sorted[j+1].value;
 }
 d.q1={q[0],4};d.median={q[1],4};d.q3={q[2],4};
 d.lower_fence={2*q[0]-3*(q[2]-q[0]),8};
 d.upper_fence={2*q[2]+3*(q[2]-q[0]),8};
 d.minimum=d.sorted[0].value;d.maximum=d.sorted[N-1].value;
 bool found=false;
 for(unsigned i=0;i<N;++i){
  I v=d.sorted[i].value;
  d.outlier[i]=8*v<d.lower_fence.num||8*v>d.upper_fence.num;
  if(!d.outlier[i]){if(!found)d.lower_whisker=v;d.upper_whisker=v;found=true;}
 }
 d.mean={d.arithmetic.S,N};
 d.pop_variance={d.arithmetic.C,d.arithmetic.pop_den};
 d.sample_variance={d.arithmetic.C,d.arithmetic.sample_den};
 d.valid=found;d.datum_gate=found&&N>=9;return d;
}
constexpr bool fixtures() noexcept {
 constexpr ROW a[]={{1,9,1},{2,0,1},{3,0,1},{4,0,1},{5,0,1},{6,0,1},{7,0,1},{8,0,1},{9,0,1}};
 auto d=BUILD(a);
 if(!d.valid||!d.datum_gate||d.pop_variance.num!=648||d.pop_variance.den!=81||
 d.q1.num||d.median.num||d.q3.num||d.upper_whisker||!d.outlier[8]||d.original[0].value!=9)return false;
 constexpr ROW b[]={{1,-2,1},{2,3,1}};
 auto e=BUILD(b);
 if(!e.valid||e.datum_gate||e.q1.num!=-3||e.median.num!=2||e.q3.num!=7)return false;
 constexpr ROW c[]={{1,0,1},{1,0,1}};
 return !BUILD(c).valid;
}
static_assert(fixtures());
}
