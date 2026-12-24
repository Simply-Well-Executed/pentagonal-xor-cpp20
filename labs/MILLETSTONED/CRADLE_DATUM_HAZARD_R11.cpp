// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CRADLE_DATUM_HAZARD_R11.hpp"
namespace H=SWE::sociology::CRADLE_DATUM_HAZARD_R11;
namespace R=H::R;
int main(){
 using C=H::Coverage;using F=R::Finding;
 const auto a=H::assess(H::prior_window);
 if(a.coverage!=C::AFTER||a.gap_days!=90||!a.yellow)return 1;
 const auto b=H::assess({20260917,20261216,20260916});
 if(b.coverage!=C::BEFORE||b.gap_days!=1||!b.yellow)return 2;
 const unsigned endpoints[]={20260917,20261216};
 for(unsigned d:endpoints){
  const auto c=H::assess({20260917,20261216,d});
  if(c.coverage!=C::INSIDE||c.gap_days||c.yellow)return 3;
 }
 if(H::assess({20261216,20260917,20261001}).coverage!=C::INVALID)return 4;
 if(!H::assess({20260229,20261216,20261001}).yellow)return 5;
 if(H::assess({20000228,20000228,20000301}).gap_days!=2||
 H::assess({21000228,21000228,21000301}).gap_days!=1)return 6;
 if(H::assess({20261231,20261231,20270101}).gap_days!=1)return 7;
 const H::Datum d{1,2,3,H::prior_window};
 const R::Value known{F::REPORTED,1,1};
 const auto q=H::annotate(d,known,false);
 if(q.reasons!=(H::OUTSIDE_WINDOW|H::INDEPENDENT_REVIEW_MISSING)||!H::yellow(q))return 8;
 if(H::annotate(d,known,true).reasons!=H::OUTSIDE_WINDOW)return 9;
 const H::Datum within{1,2,3,{20260917,20261216,20261216}};
 const F states[]={F::UNKNOWN,F::DISPUTED,F::NOT_COMPARABLE};
 const unsigned reasons[]={H::MISSING,H::DISPUTED,H::NOT_COMPARABLE};
 for(unsigned i=0;i<3;++i){
  auto z=H::annotate(within,{states[i],0,0},true);
  if(z.reasons!=reasons[i]||!H::yellow(z))return 10;
 }
 if(H::yellow(H::annotate(within,known,true)))return 11;
 if(!H::yellow(H::annotate(within,known,false)))return 12;
 auto bad=within;bad.revision=0;
 if(!(H::annotate(bad,known,true).reasons&H::INVALID_METADATA))return 13;
 if(!(H::annotate(within,{F::REPORTED,1,0},true).reasons&H::INVALID_METADATA))return 14;
 if(q.subject.source!=d.source||q.subject.revision!=d.revision||q.subject.id!=d.id||q.subject.dates.first!=d.dates.first||q.subject.dates.last!=d.dates.last||q.subject.dates.target!=d.dates.target)return 17;
 if(d.source!=1||d.revision!=2||d.id!=3||d.dates.target!=20261216||
 known.numerator!=1||known.denominator!=1)return 15;
 if(R::compare_aggregate(R::prior,19461211,R::dataset_end)!=R::SourceMatch::OUTSIDE_COVERAGE||
 R::INDEPENDENT_NAMED_REVIEW||!H::RELEASE_HOLD)return 16;
 return 0;
}
