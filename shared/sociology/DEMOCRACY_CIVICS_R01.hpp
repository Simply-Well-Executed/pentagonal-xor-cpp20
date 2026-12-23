// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMOCRACY.hpp"

// CIVICS R01: bounded educational model; no election certification,
// legal advice, human ranking, individual inference or real-world authority.
namespace SWE::sociology::civics_r01 {
enum class Evidence : unsigned { unknown, supported, contradicted };
struct Observation final { Evidence state{}; unsigned source{}; unsigned scope{}; };
constexpr bool supported(Observation x, unsigned scope) noexcept {
    return scope != 0u && x.scope == scope && x.source != 0u &&
           x.state == Evidence::supported;
}
struct DemocraticWitness final {
    Observation participation{}, accountability{}, rights{};
};
constexpr bool reviewable(DemocraticWitness w, unsigned scope) noexcept {
    return democracy::QUALIFY({supported(w.participation,scope),
                               supported(w.accountability,scope),
                               supported(w.rights,scope)});
}

// Six mutually exclusive counts; present does not imply assent.
// Unclassified persons must not be silently treated as absent.
inline constexpr unsigned MAX_PEOPLE = 1000000000u;
struct Ballots final {
    unsigned eligible{}, yes{}, no{}, abstain{}, pass{}, absent{}, unknown{};
};
constexpr unsigned long long present(Ballots b) noexcept {
    return 0ULL + b.yes + b.no + b.abstain + b.pass;
}
constexpr bool valid(Ballots b) noexcept {
    return b.eligible != 0u && b.eligible <= MAX_PEOPLE &&
           present(b) + b.absent + b.unknown == b.eligible;
}
enum class Denominator : unsigned { unspecified, eligible, present, yes_no };
enum class Boundary : unsigned { unspecified, inclusive, strict };
struct Rule final {
    unsigned quorum_n{}, quorum_d{};
    unsigned approval_n{}, approval_d{};
    Denominator denominator{};
    Boundary boundary{};
};
constexpr bool valid(Rule r) noexcept {
    return r.quorum_d != 0u && r.quorum_n <= r.quorum_d &&
           r.approval_d != 0u && r.approval_n <= r.approval_d &&
           (r.denominator == Denominator::eligible ||
            r.denominator == Denominator::present ||
            r.denominator == Denominator::yes_no) &&
           (r.boundary == Boundary::inclusive || r.boundary == Boundary::strict);
}
enum class Outcome : unsigned { invalid, unresolved, no_quorum, rejected, adopted };
constexpr Outcome decide(Ballots b, Rule r) noexcept {
    if (!valid(b) || !valid(r)) return Outcome::invalid;
    if (b.unknown != 0u) return Outcome::unresolved;
    // Products are exact: count <= 1e9, unsigned <= 2^32-1 on MSVC.
    if (present(b) * r.quorum_d < 1ULL*b.eligible*r.quorum_n)
        return Outcome::no_quorum;
    const auto d = r.denominator == Denominator::eligible ? 1ULL*b.eligible :
                   r.denominator == Denominator::present ? present(b) :
                   0ULL+b.yes+b.no;
    if (d == 0u) return Outcome::unresolved;
    const auto lhs = 1ULL*b.yes*r.approval_d;
    const auto rhs = d*r.approval_n;
    const bool meets = r.boundary == Boundary::strict ? lhs > rhs : lhs >= rhs;
    return b.yes != 0u && meets ? Outcome::adopted : Outcome::rejected;
}

// Direction, relation and scope are independent. No graph transitivity
// is assumed: a report or financial transfer cannot establish command.
enum class Relation : unsigned {
    unspecified, command, delegation, reporting, financial, data_exchange,
    consultation, legal_exclusion
};
struct Edge final {
    unsigned from{}, to{}, scope{};
    Relation relation{};
    Observation witness{};
};
constexpr bool establishes(Edge e, Relation requested, unsigned scope) noexcept {
    return e.from != 0u && e.to != 0u && e.from != e.to &&
           requested >= Relation::command && requested <= Relation::legal_exclusion &&
           e.relation == requested && e.scope == scope && supported(e.witness,scope);
}
enum class Stage : unsigned { unspecified, proposed, enacted, implemented, retired };
struct LegislativeRecord final {
    unsigned vehicle{}, version{}, scope{};
    Stage stage{};
    Observation witness{};
};
constexpr bool enacted_text(LegislativeRecord x, unsigned scope) noexcept {
    return x.vehicle != 0u && x.version != 0u && x.scope == scope &&
           x.stage == Stage::enacted && supported(x.witness,scope);
}

// Analytical categories may overlap. Neither a category nor custody
// grants a power to punish. No operational punishment methods modeled.
enum class Punishment : unsigned {
    corporal=1u, physical=2u, psychological=4u, administrative=8u, temporal=16u
};
constexpr bool valid_categories(unsigned mask) noexcept { return mask != 0u && (mask & ~31u) == 0u; }
constexpr bool contains(unsigned mask, Punishment kind) noexcept {
    const auto bit=static_cast<unsigned>(kind);
    return valid_categories(mask) && (bit==1u||bit==2u||bit==4u||bit==8u||bit==16u) &&
           (mask & bit)!=0u;
}

// No compiled receipt: these assertions are source-level fixtures only.
static_assert(sizeof(unsigned)==4u);
static_assert(!reviewable({},1u));
static_assert(!supported({Evidence::supported,0u,1u},1u));
static_assert(!establishes({1u,2u,1u,Relation::reporting,{Evidence::supported,1u,1u}},Relation::command,1u));
static_assert(!enacted_text({1u,1u,1u,Stage::proposed,{Evidence::supported,1u,1u}},1u));
}
