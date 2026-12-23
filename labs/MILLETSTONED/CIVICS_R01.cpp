// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/DEMOCRACY_CIVICS_R01.hpp"
namespace C=SWE::sociology::civics_r01;
using C::Ballots;using C::Rule;using C::Denominator;using C::Boundary;using C::Outcome;
constexpr Rule majority{1,2,1,2,Denominator::yes_no,Boundary::strict};
constexpr Rule present_majority{1,2,1,2,Denominator::present,Boundary::strict};
constexpr Rule inclusive{1,2,1,2,Denominator::present,Boundary::inclusive};
// Same votes, different expressly selected denominators.
static_assert(C::decide({10,4,3,2,0,1,0},majority)==Outcome::adopted);
static_assert(C::decide({10,4,3,2,0,1,0},present_majority)==Outcome::rejected);
static_assert(C::decide({10,4,4,0,0,2,0},present_majority)==Outcome::rejected);
static_assert(C::decide({10,4,4,0,0,2,0},inclusive)==Outcome::adopted);
static_assert(C::decide({10,2,0,1,1,6,0},majority)==Outcome::no_quorum);
static_assert(C::decide({10,4,3,1,1,0,1},majority)==Outcome::unresolved);
static_assert(C::decide({10,0,0,4,2,4,0},majority)==Outcome::unresolved);
static_assert(C::decide({10,4,3,1,1,2,0},majority)==Outcome::invalid);
static_assert(C::decide({10,4,3,1,1,1,0},{})==Outcome::invalid);
static_assert(C::decide({1000000000u,500000001u,499999999u,0,0,0,0},
    {4294967295u,4294967295u,2147483647u,4294967294u,Denominator::eligible,Boundary::strict})==Outcome::adopted);
static_assert(!C::valid(Ballots{1u,4294967295u,2u,0,0,0,0}));
constexpr C::Observation positive{C::Evidence::supported,11,4};
constexpr C::Observation negative{C::Evidence::contradicted,12,4};
static_assert(C::reviewable({positive,positive,positive},4));
static_assert(!C::reviewable({positive,positive,negative},4));
static_assert(!C::reviewable({positive,positive,positive},5));
constexpr C::Edge report{1,2,4,C::Relation::reporting,positive};
static_assert(C::establishes(report,C::Relation::reporting,4));
static_assert(!C::establishes(report,C::Relation::command,4));
static_assert(!C::establishes(report,C::Relation::legal_exclusion,4));
static_assert(!C::establishes(report,C::Relation::reporting,5));
static_assert(!C::establishes({1,2,4,C::Relation::reporting,negative},C::Relation::reporting,4));
static_assert(C::enacted_text({1,2,4,C::Stage::enacted,positive},4));
static_assert(!C::enacted_text({1,1,4,C::Stage::proposed,positive},4));
static_assert(!C::enacted_text({1,2,4,C::Stage::implemented,positive},4));
static_assert(C::contains(3u,C::Punishment::corporal)&&C::contains(3u,C::Punishment::physical));
static_assert(!C::contains(2u,C::Punishment::corporal)&&!C::valid_categories(32u));
int main() {
    volatile unsigned yes=4u;
    const Ballots b{10u,yes,3u,1u,1u,1u,0u};
    if(C::decide(b,majority)!=Outcome::adopted) return 1;
    if(C::decide(b,present_majority)!=Outcome::rejected) return 2;
    if(C::establishes(report,C::Relation::financial,4u)) return 3;
    return 0;
}

// UN General Assembly is the preferred recorded-vote profile; retain R01 fixtures.
#include "../../shared/sociology/DEMOCRACY_UN_GA_R01.hpp"

// Current project policy: all questions use the two-thirds threshold.
#include "../../shared/sociology/DEMOCRACY_UN_GA_R02.hpp"

// R03 adds proposition semantics and nested clique qualification.
#include "../../shared/sociology/DEMOCRACY_UN_GA_R03.hpp"

// R04 preserved in repository history; projection fixture inactive by user direction.
// R05 requires independently sourced institutional entitlements.
#include "../../shared/sociology/DEMOCRACY_MEMBERSHIP_R05.hpp"
