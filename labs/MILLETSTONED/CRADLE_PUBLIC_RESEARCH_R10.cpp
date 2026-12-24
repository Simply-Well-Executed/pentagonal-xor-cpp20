// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CRADLE_PUBLIC_RESEARCH_R10.hpp"
namespace R=SWE::sociology::CRADLE_PUBLIC_RESEARCH_R10;
int main(){
 using F=R::Finding;using P=R::Family;using S=R::Sex;using M=R::SourceMatch;
 // Synthetic research metadata: never a published measurement.
 R::Cohort c{P::OTHER,S::POOLED,18,39,32,1,1,
 {F::REPORTED,2700,100},{F::REPORTED,830,100},{F::REPORTED,6,1}};
 R::Query q{P::OTHER,S::POOLED,18,39,1};
 if(!R::eligible(c,q))return 1;
 auto a=c;a.family=P::NORDIC;if(R::eligible(a,q))return 2;
 a=c;a.sex=S::MALE;if(R::eligible(a,q))return 3;
 a=c;a.max_age=60;if(R::eligible(a,q))return 4;
 a=c;a.method=2;if(R::eligible(a,q))return 5;
 const F absent[]={F::UNKNOWN,F::DISPUTED,F::NOT_COMPARABLE};
 for(const auto st:absent){
  a=c;a.width={st,0,0};if(!R::valid(a)||R::eligible(a,q))return 6;
  a=c;a.height={st,1,1};if(R::valid(a))return 7;
 }
 a=c;a.width={F::REPORTED,1,0};if(R::valid(a))return 8;
 a=c;a.sample=0;if(R::valid(a))return 9;
 a=c;a.source=0;if(R::valid(a))return 10;
 a=c;a.min_age=40;if(R::valid(a))return 11;
 if(!R::date_valid(20000229)||R::date_valid(19000229)||
 R::date_valid(20260229)||R::date_valid(20260431)||R::date_valid(20260010))return 12;
 if(R::compare_aggregate(R::prior,19461211,R::dataset_end)!=M::OUTSIDE_COVERAGE)return 13;
 if(R::compare_aggregate(R::prior,R::target_date,R::target_date)!=M::AGGREGATE_ONLY)return 14;
 if(R::compare_aggregate({122,53,8,10},R::target_date,R::target_date)!=M::MISMATCH)return 15;
 if(R::compare_aggregate({123,52,8,9},R::target_date,R::target_date)!=M::INVALID)return 16;
 if(R::compare_aggregate({~0u,52,8,10},R::target_date,R::target_date)!=M::INVALID)return 17;
 if(R::compare_aggregate(R::prior,20261217,20261216)!=M::INVALID)return 18;
 if(R::INDEPENDENT_NAMED_REVIEW||R::CLINICAL_CALIBRATION||!R::RELEASE_HOLD)return 19;
 return 0;
}
