// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_03_REVISION_02.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_03::REVISION_03 {
namespace R=REVISION_02;
struct CROSS { I numerator; bool valid; };
// Independent cross-group pairwise contribution. Inputs must be admissible
// for ordered fusion; the bounded total count proves signed arithmetic fits.
constexpr CROSS CROSS_TERM(const LONGA& a,const LONGA& b) noexcept {
 if(!FUSION_BOND(a,b).valid)return {};
 I sum=0;
 for(unsigned i=0;i<a.count;++i)for(unsigned j=0;j<b.count;++j){
  I d=a.records[i].value-b.records[j].value;sum+=d*d;
 }
 return {sum,true};
}
constexpr I WITHIN(const LONGA& a) noexcept {
 I sum=0;
 for(unsigned i=0;i<a.count;++i)for(unsigned j=i+1;j<a.count;++j){
  I d=a.records[i].value-a.records[j].value;sum+=d*d;
 }
 return sum;
}
struct REPORT { R::SUMMARY summary; I left,right,cross; bool bond; };
constexpr REPORT RECONCILE(const LONGA& a,const LONGA& b) noexcept {
 auto c=FUSION_BOND(a,b);if(!c.valid)return {};
 auto s=R::MEASURE(c);if(!s.valid)return {};
 auto x=CROSS_TERM(a,b);if(!x.valid)return {};
 I l=WITHIN(a),r=WITHIN(b);
 return {s,l,r,x.numerator,l+r+x.numerator==s.ticks.numerator};
}
constexpr bool fixtures() noexcept {
 LONGA a{1,1,10,4,{},true},b{1,1,10,5,{},true};
 for(unsigned i=0;i<4;++i)a.records[i]={1,i+1ULL,1,static_cast<I>(i+1)};
 for(unsigned i=0;i<5;++i)b.records[i]={1,i+5ULL,1,static_cast<I>(i+5)};
 auto r=RECONCILE(a,b);
 if(!r.bond||r.left!=20||r.right!=50||r.cross!=470||r.summary.scale!=10)return false;
 auto rev=RECONCILE(b,a);
 if(!rev.bond||rev.cross!=r.cross||rev.left!=r.right)return false;
 return !RECONCILE(a,a).bond;
}
static_assert(fixtures());
}
// WITHIN is an internal-use arithmetic helper; call only with VALID input.
// Reconciliation does not authenticate evidence or deduplicate people.
