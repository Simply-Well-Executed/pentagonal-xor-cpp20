// SPDX-License-Identifier: 0BSD
#pragma once
namespace KINGCHARLES::VARIANCE_239 {
// Input: verified, exactly centered dimensionless deviations in tenths.
// Quantization is external; never silently round. Orders 2,3,9 only
// in this experimental protocol, not a restriction on general statistics.
struct Result { long long m2,m3,m9,composite,denominator; bool valid; };
constexpr Result evaluate(const int (&z)[35], unsigned n, bool verified) noexcept {
 if(!verified || n<1 || n>35) return {};
 long long sum=0,s2=0,s3=0,s9=0;
 for(unsigned i=0;i<n;++i) {
  if(z[i]<-10 || z[i]>10) return {};
  const long long a=z[i];
  const long long p2=a*a;
  const long long p3=p2*a;
  const long long p9=p3*p3*p3;
  sum+=a; s2+=p2; s3+=p3; s9+=p9;
 }
 if(sum!=0) return {};
 // Pairwise squared differences independently witness second moment.
 long long cross=0;
 for(unsigned i=0;i<n;++i)
  for(unsigned j=i+1;j<n;++j) {
   const long long d=1LL*z[i]-z[j];
   cross+=d*d;
  }
 if(cross!=n*s2) return {};
 const long long m2=s2*10000000LL;
 const long long m3=s3*1000000LL;
 const long long m9=s9;
 return {m2,m3,m9,m9-m2+m3,1LL*n*1000000000LL,true};
}
struct Projection { long long numerator,denominator; bool valid; };
// Quadratic display coordinate x in tenths, bounded [-1,1].
// Q = M9 x^2 - M2 x + M3; Q(1) = composite.
constexpr Projection pyramid(Result r,int x) noexcept {
 if(!r.valid || x< -10 || x>10 || r.denominator<1 ||
    r.denominator>35000000000LL ||
    r.m2<0 || r.m2>r.denominator ||
    r.m3< -r.denominator || r.m3>r.denominator ||
    r.m9< -r.denominator || r.m9>r.denominator) return {};
 return {r.m9*x*x-r.m2*x*10+r.m3*100,r.denominator*100,true};
}
inline constexpr int fixture[35]={-10,5,5};
inline constexpr auto test=evaluate(fixture,3,true);
static_assert(test.valid && test.composite==-3246093750LL);
static_assert(pyramid(test,10).numerator==test.composite*100);
static_assert(!evaluate(fixture,2,true).valid);
// Synthetic descriptor, not an estimator improvement or portfolio risk.
// Native MSVC compilation pending.
}
