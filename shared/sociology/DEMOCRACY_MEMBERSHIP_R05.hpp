// SPDX-License-Identifier: 0BSD
#pragma once
// CIVICS R05: dated, institution-specific membership and entitlements.
// No fixed cohort dimension or cross-institution rights inheritance.
namespace SWE::sociology::membership_r05 {
enum class Body : unsigned { unknown, league_assembly, un_ga, un_sc,
                             who_assembly, unesco_conference, who_other_committee };
enum class Status : unsigned { unknown, original, admitted, observer, associate };
enum class Right : unsigned { unknown, granted, restricted };
enum class Obligation : unsigned { unknown, applies, does_not_apply };
struct Date final { unsigned year, month, day; };
constexpr bool valid(Date d) noexcept {
    if(!d.year || d.year>9999u || !d.month || d.month>12u || !d.day) return false;
    unsigned days=31u;
    if(d.month==4u||d.month==6u||d.month==9u||d.month==11u) days=30u;
    if(d.month==2u) days=28u+((d.year%4u==0u && (d.year%100u!=0u||d.year%400u==0u))?1u:0u);
    return d.day<=days;
}
constexpr unsigned key(Date d) noexcept { return 10000u*d.year+100u*d.month+d.day; }
// Explicit effective interval [start,end); end={0,0,0} is open-ended,
// not proof of permanence. Separate sources for status, vote and obligation.
struct Record final {
    unsigned member;
    Body body;
    Status status;
    Right vote;
    Obligation obligation;
    Date start,end;
    unsigned status_source,vote_source,obligation_source;
};
constexpr bool valid(Record r) noexcept {
    const bool open=!r.end.year&&!r.end.month&&!r.end.day;
    return r.member && r.body>Body::unknown && r.body<=Body::who_other_committee &&
      r.status<=Status::associate && r.vote<=Right::restricted &&
      r.obligation<=Obligation::does_not_apply && valid(r.start) &&
      (open||(valid(r.end)&&key(r.start)<key(r.end))) &&
      (r.status==Status::unknown||r.status_source) &&
      (r.vote==Right::unknown||r.vote_source) &&
      (r.obligation==Obligation::unknown||r.obligation_source);
}
constexpr bool active(Record r, unsigned member, Body body, Date date) noexcept {
    return valid(r)&&valid(date)&&r.member==member&&r.body==body&&
      key(r.start)<=key(date)&&(!r.end.year||key(date)<key(r.end));
}
enum class Finding : unsigned { unknown, granted, restricted, conflict, invalid };
template<unsigned N> constexpr Finding entitlement(const Record (&records)[N],
 unsigned member, Body body, Date date) noexcept {
    if(!member||body==Body::unknown||body>Body::who_other_committee||!valid(date)) return Finding::invalid;
    bool yes=false,no=false;
    for(unsigned i=0;i<N;++i){
        if(!valid(records[i])) return Finding::invalid;
        if(!active(records[i],member,body,date)) continue;
        yes=yes||records[i].vote==Right::granted;
        no=no||records[i].vote==Right::restricted;
    }
    if(yes&&no) return Finding::conflict;
    return yes?Finding::granted:no?Finding::restricted:Finding::unknown;
}
// Synthetic witnesses only: IDs do not identify real countries or authorities.
// Membership vintage, observer status, and duties alone never derive vote rights.
constexpr Record fixture[]={
 {1,Body::un_ga,Status::admitted,Right::granted,Obligation::applies,{2011,7,14},{},1,2,3},
 {1,Body::un_sc,Status::unknown,Right::unknown,Obligation::unknown,{2011,7,14},{},0,0,0},
 {2,Body::who_assembly,Status::associate,Right::restricted,Obligation::unknown,{2020,1,1},{},4,5,0},
 {2,Body::who_other_committee,Status::associate,Right::granted,Obligation::unknown,{2020,1,1},{},4,6,0},
 {3,Body::un_ga,Status::observer,Right::unknown,Obligation::applies,{1994,12,19},{},7,0,8},
 {4,Body::un_ga,Status::admitted,Right::granted,Obligation::unknown,{2002,1,1},{2020,1,1},9,10,0},
 {4,Body::un_ga,Status::admitted,Right::restricted,Obligation::unknown,{2019,1,1},{2021,1,1},9,11,0}
};
static_assert(entitlement(fixture,1,Body::un_ga,{2011,7,14})==Finding::granted);
static_assert(entitlement(fixture,1,Body::un_ga,{2011,7,13})==Finding::unknown);
static_assert(entitlement(fixture,1,Body::un_sc,{2026,12,16})==Finding::unknown);
static_assert(entitlement(fixture,2,Body::who_assembly,{2026,12,16})==Finding::restricted);
static_assert(entitlement(fixture,2,Body::who_other_committee,{2026,12,16})==Finding::granted);
static_assert(entitlement(fixture,3,Body::un_ga,{2026,12,16})==Finding::unknown);
static_assert(entitlement(fixture,4,Body::un_ga,{2019,1,1})==Finding::conflict);
static_assert(entitlement(fixture,4,Body::un_ga,{2020,1,1})==Finding::restricted);
static_assert(entitlement(fixture,4,Body::un_ga,{2021,1,1})==Finding::unknown);
static_assert(!valid(Date{2026,2,29})&&valid(Date{2024,2,29}));
// Projection is deliberately unavailable in R05 pending a sourced roster.
inline constexpr bool PROJECTION_AUTHORIZED=false;
}
