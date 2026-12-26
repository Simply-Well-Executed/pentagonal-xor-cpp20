// SPDX-License-Identifier: 0BSD
#pragma once
// Public civics and anatomical literature metadata only.
// No physiological, propulsion, targeting, flight, or physical simulation.
namespace SWE::sociology::CRADLE_PUBLIC_RESEARCH_R10 {
enum class Finding:unsigned { UNKNOWN, REPORTED, DISPUTED, NOT_COMPARABLE };
enum class Family:unsigned { ASIAN_STUDY,SOUTH_INDIAN,LATINO,BALTIC,NORDIC,OTHER };
enum class Sex:unsigned { UNKNOWN,POOLED,MALE,FEMALE };
enum class Measure:unsigned { WIDTH,HEIGHT,INCLINATION };
struct Value final {
 Finding status=Finding::UNKNOWN;
 unsigned numerator=0,denominator=0;
};
constexpr bool valid(Value v) noexcept {
 switch(v.status){
 case Finding::REPORTED:return v.numerator>0&&v.denominator>0;
 case Finding::UNKNOWN:case Finding::DISPUTED:case Finding::NOT_COMPARABLE:
  return v.numerator==0&&v.denominator==0;
 default:return false;
 }
}
// Values are published cohort observations in mm or degrees, never defaults.
struct Cohort final {
 Family family=Family::OTHER; Sex sex=Sex::UNKNOWN;
 unsigned min_age=0,max_age=0,sample=0,source=0,method=0;
 Value width{},height{},inclination{};
};
constexpr bool valid(const Cohort& c) noexcept {
 return unsigned(c.family)<=unsigned(Family::OTHER)&&unsigned(c.sex)<=unsigned(Sex::FEMALE)&&
 c.source>0&&c.method>0&&c.min_age<=c.max_age&&c.max_age<=130&&
 c.sample>0&&valid(c.width)&&valid(c.height)&&valid(c.inclination);
}
// Eligibility to compare a published cohort against requested research criteria,
// not approval to infer or calibrate an individual.
struct Query final {
 Family family=Family::OTHER; Sex sex=Sex::UNKNOWN;
 unsigned min_age=0,max_age=0,method=0;
};
constexpr bool eligible(const Cohort& c,Query q) noexcept {
 return valid(c)&&q.sex!=Sex::UNKNOWN&&q.method>0&&q.min_age<=q.max_age&&q.max_age<=130&&
 c.family==q.family&&c.sex==q.sex&&c.min_age==q.min_age&&c.max_age==q.max_age&&c.method==q.method&&
 c.width.status==Finding::REPORTED&&c.height.status==Finding::REPORTED&&
 c.inclination.status==Finding::REPORTED;
}
// Dates are Gregorian YYYYMMDD, not acquisition timestamps.
constexpr bool date_valid(unsigned d) noexcept {
 const unsigned y=d/10000,m=d/100%100,day=d%100;
 if(y<1945||y>9999||m<1||m>12||day<1)return false;
 const unsigned days[12]={31,28,31,30,31,30,31,31,30,31,30,31};
 const bool leap=y%4==0&&(y%100!=0||y%400==0);
 return day<=days[m-1]+(m==2&&leap?1u:0u);
}
struct Votes final {unsigned yes,no,abstain,nonvoting;};
constexpr bool valid(Votes v) noexcept {
 return v.yes<=193&&v.no<=193&&v.abstain<=193&&v.nonvoting<=193&&
 v.yes+v.no+v.abstain+v.nonvoting==193;
}
inline constexpr Votes prior{123,52,8,10};
inline constexpr unsigned target_date=20261216, dataset_end=20260917;
constexpr bool covers(unsigned first,unsigned last,unsigned target) noexcept {
 return date_valid(first)&&date_valid(last)&&date_valid(target)&&first<=target&&target<=last;
}
constexpr bool same(Votes a,Votes b) noexcept {
 return valid(a)&&valid(b)&&a.yes==b.yes&&a.no==b.no&&a.abstain==b.abstain&&a.nonvoting==b.nonvoting;
}
// Source matching cannot grant reviewer or release acceptance.
enum class SourceMatch:unsigned { INVALID, OUTSIDE_COVERAGE, AGGREGATE_ONLY, MISMATCH };
constexpr SourceMatch compare_aggregate(Votes v,unsigned first,unsigned last) noexcept {
 if(!valid(v)||!date_valid(first)||!date_valid(last)||first>last)return SourceMatch::INVALID;
 if(!covers(first,last,target_date))return SourceMatch::OUTSIDE_COVERAGE;
 return same(v,prior)?SourceMatch::AGGREGATE_ONLY:SourceMatch::MISMATCH;
}
static_assert(valid(prior)&&!covers(19461211,dataset_end,target_date));
static_assert(compare_aggregate(prior,target_date,target_date)==SourceMatch::AGGREGATE_ONLY);
inline constexpr bool INDEPENDENT_NAMED_REVIEW=false,CLINICAL_CALIBRATION=false,RELEASE_HOLD=true;
}
