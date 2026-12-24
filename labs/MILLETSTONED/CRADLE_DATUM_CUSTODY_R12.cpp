// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CRADLE_DATUM_CUSTODY_R12.hpp"
namespace C=SWE::sociology::CRADLE_DATUM_CUSTODY_R12;
namespace H=C::H;
namespace R=C::R;
int main(){
 const H::Datum d{1,2,3,H::prior_window}; // synthetic identifiers
 const R::Value v{R::Finding::REPORTED,123,193};
 const auto ref=C::retain(d,v,false);
 if(!C::consistent(ref)||!C::matches(ref,ref)||!H::yellow(ref.annotation)||
 ref.annotation.time.gap_days!=90)return 1;
 if(ref.annotation.reasons!=(H::OUTSIDE_WINDOW|H::INDEPENDENT_REVIEW_MISSING))return 2;
 auto x=ref;x.observation.numerator=124;
 if(!C::consistent(x)||C::matches(x,ref))return 3;
 x=ref;x.datum.id=4;
 if(C::consistent(x)||C::matches(x,ref))return 4;
 x=C::retain({1,3,3,H::prior_window},v,false);
 if(!C::consistent(x)||C::matches(x,ref))return 5;
 x=C::retain(d,v,true);
 if(!C::consistent(x)||C::matches(x,ref)||!H::yellow(x.annotation))return 6;
 x=ref;x.annotation.time.gap_days=89;
 if(C::consistent(x))return 7;
 x=ref;x.annotation.reasons=0;
 if(C::consistent(x))return 8;
 const H::Datum bad{0,0,0,{20260229,20261216,20261216}};
 const R::Value raw{R::Finding::UNKNOWN,19,0};
 const auto invalid=C::retain(bad,raw,false);
 if(!C::consistent(invalid)||!C::same_value(invalid.observation,raw)||
 !C::same_datum(invalid.datum,bad)||!H::yellow(invalid.annotation))return 9;
 if(invalid.annotation.reasons!=(H::INVALID_METADATA|H::MISSING|H::INDEPENDENT_REVIEW_MISSING))return 10;
 const H::Datum within{1,2,4,{20260917,20261216,20261216}};
 const auto clean=C::retain(within,v,true);
 if(!C::consistent(clean)||H::yellow(clean.annotation)||C::AUTHENTICATED||!C::RELEASE_HOLD)return 11;
 const auto unreduced=C::retain(within,{R::Finding::REPORTED,2,4},true);
 const auto reduced=C::retain(within,{R::Finding::REPORTED,1,2},true);
 if(C::matches(unreduced,reduced))return 12;
 const R::Finding states[]={R::Finding::UNKNOWN,R::Finding::DISPUTED,R::Finding::NOT_COMPARABLE};
 const unsigned reasons[]={H::MISSING,H::DISPUTED,H::NOT_COMPARABLE};
 for(unsigned i=0;i<3;++i){
  const auto held=C::retain(within,{states[i],0,0},false);
  if(!C::consistent(held)||held.annotation.reasons!=(reasons[i]|H::INDEPENDENT_REVIEW_MISSING))return 13;
 }
 if(!C::same_value(ref.observation,v)||!C::same_datum(ref.datum,d))return 14;
 return 0;
}
