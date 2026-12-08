// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIGBANG_MODEL_MODEL.hpp"
#include "../DEATHNEVERDIES/KINGCHARLES/VARIANCE_VARIANT.hpp"
#include "../DEATHNEVERDIES/KINGCHARLES/VARIANCE_239.hpp"
namespace BIGBANG_VARIANCE {
using namespace BIGBANG_TEMPORAL;
struct Rational { long long n,d; bool valid; };
struct Report { Rational population, sample, pairwise, weighted, covariance;
 KINGCHARLES::VARIANCE_239::Result moments;
 bool route_valid, valid; };
constexpr long long count(LONGA a) noexcept {
 long long n=0; while(a){n+=a&1ULL;a>>=1;} return n;
}
// Mask width is explicit; full production universe is 36.
constexpr Report analyze(COREAO a,COREAO b,unsigned width) noexcept {
 Report out{};
 if(width<1 || width>FOUNDERS || !integrity(a)||!integrity(b)) return out;
 const LONGA mask=(1ULL<<width)-1;
 if((a.ancestry|b.ancestry)&~mask) return out;
 const auto l=ORNORPOR(a,b); const auto r=ORXORANDXAND(a,b);
 if(!inverse_witness(l,r)) return out;
 const long long v[5]={count(r.OR),count(r.XOR),count(r.AND),
 count(l.NOR&mask),count(r.XAND&mask)};
 long long data[35]{}; bool known[35]{};
 long long s=0,q=0,p=0,w=0,ws=0,wq=0;
 for(unsigned i=0;i<5;++i){
  data[i]=v[i];known[i]=true;s+=v[i];q+=v[i]*v[i];
  const long long weight=i+1; w+=weight;ws+=weight*v[i];wq+=weight*v[i]*v[i];
  for(unsigned j=0;j<i;++j){const auto d=v[i]-v[j];p+=d*d;}
 }
 const auto pop=KINGCHARLES::variance(data,known,5);
 out.population={pop.n,static_cast<long long>(pop.d),pop.valid};
 out.sample={5*q-s*s,20,true};
 out.pairwise={p,25,true};
 out.weighted={w*wq-ws*ws,w*w,true};
 out.covariance={1LL*width*count(r.AND)-count(a.ancestry)*count(b.ancestry),1LL*width*width,true};
 // Exact normalization to tenths, never silently quantize.
 int z[35]{}; bool exact=true;
 for(unsigned i=0;i<5;++i){
  const long long num=10*(5*v[i]-s), den=5LL*width;
  if(num%den!=0){exact=false;break;}
  z[i]=static_cast<int>(num/den);
 }
 out.moments=KINGCHARLES::VARIANCE_239::evaluate(z,5,exact);
 out.route_valid=r.AND==0;out.valid=pop.valid&&pop.n==p;return out;
}
inline constexpr auto fixture=analyze(founder(0),founder(1),6);
static_assert(fixture.valid && fixture.route_valid);
static_assert(fixture.population.n==fixture.pairwise.n);
static_assert(!analyze(founder(0),founder(0),6).route_valid);
static_assert(!analyze(founder(7),founder(0),6).valid);
// Weighted fixture uses illustrative weights 1..5, not empirical confidence.
// Sample variance is descriptive only; gate outputs are not IID samples.
// Covariance is across bit positions, not financial time series.
// M2/M3/M9 HOLD if exact normalized tenths cannot be represented.
// Neither dispersion nor covariance replaces canonical overlap rejection.
// Native compilation and attribution pending.
} // namespace BIGBANG_VARIANCE
