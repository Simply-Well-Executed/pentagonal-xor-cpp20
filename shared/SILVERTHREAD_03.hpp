// SPDX-License-Identifier: 0BSD
#pragma once
#include "JEWLIESTLONSTAR.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_03 {
using U=unsigned long long;
struct JEWEL { U source,datum,revision; I value; };
struct LONGA {
 U protocol,unit,scale;
 unsigned count;
 JEWEL records[100];
 bool valid;
};
constexpr bool VALID(const LONGA& a) noexcept {
 if(!a.valid||!a.protocol||!a.unit||!a.scale||a.count>100)return false;
 for(unsigned i=0;i<a.count;++i){
  const auto& x=a.records[i];
  if(!x.source||!x.datum||!x.revision||x.value<-1000000LL||x.value>1000000LL)return false;
  for(unsigned j=0;j<i;++j)if(x.datum==a.records[j].datum)return false;
 }
 return true;
}
constexpr LONGA FUSION_BOND(const LONGA& a,const LONGA& b) noexcept {
 if(!VALID(a)||!VALID(b)||a.protocol!=b.protocol||a.unit!=b.unit||
    a.scale!=b.scale||b.count>100-a.count)return {};
 LONGA c=a;
 for(unsigned i=0;i<b.count;++i)c.records[c.count++]=b.records[i];
 if(!VALID(c))return {};
 return c;
}
struct STATISTICS { I n,S,Q,numerator,pop_den,sample_den; bool valid,datum_gate; };
constexpr STATISTICS MEASURE(const LONGA& a) noexcept {
 STATISTICS r{};
 if(!VALID(a)||a.count<2)return r;
 r.n=a.count;
 for(unsigned i=0;i<a.count;++i){I x=a.records[i].value;r.S+=x;r.Q+=x*x;}
 r.numerator=r.n*r.Q-r.S*r.S;
 r.pop_den=r.n*r.n;r.sample_den=r.n*(r.n-1);
 r.valid=r.numerator>=0;r.datum_gate=r.valid&&a.count>=9;
 return r;
}
// Stored values are integer ticks; scale is ticks per measurement unit.
// Variance in physical units = numerator / (denominator * scale^2).
// Preserve the scale symbolically; do not multiply unbounded scale values.
constexpr bool fixtures() noexcept {
 LONGA a{1,1,1,4,{},true},b{1,1,1,5,{},true};
 for(unsigned i=0;i<4;++i)a.records[i]={1,i+1ULL,1,static_cast<I>(i+1)};
 for(unsigned i=0;i<5;++i)b.records[i]={1,i+5ULL,1,static_cast<I>(i+5)};
 auto c=FUSION_BOND(a,b);auto r=MEASURE(c);
 if(!r.datum_gate||r.numerator!=540||r.pop_den!=81)return false;
 if(FUSION_BOND(a,a).valid)return false;
 b.scale=2;if(FUSION_BOND(a,b).valid)return false;
 b.scale=1;b.records[0].datum=1;
 return !FUSION_BOND(a,b).valid;
}
static_assert(fixtures());
}
// Datum identifiers must be canonical across sources; no person deduplication
// inferred. Retains all observations; bounded reference, not arbitrary precision.
