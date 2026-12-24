// SPDX-License-Identifier: 0BSD
#pragma once
#include "CRADLE_PUBLIC_RESEARCH_R10.hpp"
namespace SWE::sociology::CRADLE_DATUM_HAZARD_R11 {
namespace R=CRADLE_PUBLIC_RESEARCH_R10;
// HAZARD is project-specific evidence metadata, not a statistical hazard rate.
// No probabilities inferred; a flag cannot change a datum or qualify release.
enum class Coverage:unsigned { INVALID, BEFORE, INSIDE, AFTER };
struct Window final {unsigned first,last,target;};
struct Assessment final {
 Coverage coverage=Coverage::INVALID;
 unsigned gap_days=0;
 bool yellow=true; // fail closed
};
constexpr unsigned ordinal(unsigned d) noexcept {
 if(!R::date_valid(d))return 0;
 const unsigned y=d/10000,m=d/100%100,day=d%100;
 const unsigned previous=y-1;
 const unsigned cumulative[12]={0,31,59,90,120,151,181,212,243,273,304,334};
 const bool leap=y%4==0&&(y%100!=0||y%400==0);
 return 365*previous+previous/4-previous/100+previous/400+
 cumulative[m-1]+day+(leap&&m>2?1u:0u);
}
constexpr Assessment assess(Window w) noexcept {
 const unsigned f=ordinal(w.first),l=ordinal(w.last),t=ordinal(w.target);
 if(!f||!l||!t||f>l)return {};
 if(t<f)return {Coverage::BEFORE,f-t,true};
 if(t>l)return {Coverage::AFTER,t-l,true};
 return {Coverage::INSIDE,0,false};
}
// Source identity and revision are caller metadata, not authentication.
struct Datum final {unsigned long long source,revision,id;Window dates;};
constexpr bool valid(Datum d) noexcept {
 return d.source&&d.revision&&d.id&&assess(d.dates).coverage!=Coverage::INVALID;
}
enum Reason:unsigned { OUTSIDE_WINDOW=1u, MISSING=2u, DISPUTED=4u,
 NOT_COMPARABLE=8u, INDEPENDENT_REVIEW_MISSING=16u, INVALID_METADATA=32u };
struct Flag final {unsigned reasons;Assessment time;Datum subject;};
constexpr Flag annotate(Datum d,R::Value v,bool independent_review) noexcept {
 const auto time=assess(d.dates);unsigned reasons=0;
 if(!valid(d)||!R::valid(v))reasons|=INVALID_METADATA;
 if(time.coverage==Coverage::BEFORE||time.coverage==Coverage::AFTER)reasons|=OUTSIDE_WINDOW;
 if(v.status==R::Finding::UNKNOWN)reasons|=MISSING;
 if(v.status==R::Finding::DISPUTED)reasons|=DISPUTED;
 if(v.status==R::Finding::NOT_COMPARABLE)reasons|=NOT_COMPARABLE;
 if(!independent_review)reasons|=INDEPENDENT_REVIEW_MISSING;
 return {reasons,time,d};
}
constexpr bool yellow(Flag f) noexcept {return f.reasons!=0||f.time.yellow;}
// A dated source match is not evidence of independent named verification.
inline constexpr Window prior_window{19461211,R::dataset_end,R::target_date};
static_assert(assess(prior_window).coverage==Coverage::AFTER);
static_assert(assess(prior_window).gap_days==90&&assess(prior_window).yellow);
static_assert(assess({20000228,20000228,20000301}).gap_days==2);
static_assert(assess({21000228,21000228,21000301}).gap_days==1);
inline constexpr bool RELEASE_HOLD=true;
}
