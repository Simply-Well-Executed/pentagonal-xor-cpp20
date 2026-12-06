// SPDX-License-Identifier: 0BSD
#pragma once
namespace RESPONSIBLE_CONSUMER {
enum class Cycle { past, current, future };
enum class Duty { free_consent, freedom_to_leave, fair_compensation,
    occupational_safety, environmental_safety, remediation, traceability };
enum class Evidence { unknown, alleged, documented, independently_verified };
enum class Status { unresolved, planned, fulfilled };
enum class Decision { review, hold, eligible };
struct Obligation {
    unsigned long long id;
    unsigned long long accountable_party;
    Cycle origin;
    Duty duty;
    Evidence evidence;
    Status status;
    unsigned long long source_record;
};
constexpr bool discharged(const Obligation& o) noexcept {
    return o.id != 0 && o.accountable_party != 0 && o.source_record != 0 &&
        o.evidence == Evidence::independently_verified &&
        o.status == Status::fulfilled;
}
// Carry original provenance and responsibility into every subsequent cycle.
// A cycle transition does not modify the source obligation.
struct Carry { Obligation obligation; Cycle review_cycle; };
constexpr Carry carry(const Obligation& o, Cycle next) noexcept {
    return {o,next};
}
template<unsigned N> constexpr Decision evaluate(
    const Obligation (&records)[N], bool coverage_verified) noexcept {
    bool review = !coverage_verified;
    for (const auto& o : records) {
        if (discharged(o)) continue;
        if (o.evidence == Evidence::documented ||
            o.evidence == Evidence::independently_verified) return Decision::hold;
        review = true;
    }
    return review ? Decision::review : Decision::eligible;
}
// Eligibility is a model result, not legal certification.
// Human rights are not transferable debts imposed on workers.
// Source context: IEEE Spectrum, November 2026, pp. 32-34,
// rare-earth processing, radioactive residues and community concerns.
// Article allegations do not establish forced labor.
// Supplementary reading (not independently retrieved in this revision):
// https://en.wikipedia.org/wiki/Indentured_servitude
// https://en.wikipedia.org/wiki/Forced_labour
// https://en.wikipedia.org/wiki/Ethical_consumerism
// https://en.wikipedia.org/wiki/Life-cycle_assessment
namespace validation {
inline constexpr Obligation pending{1,2,Cycle::past,Duty::remediation,
    Evidence::documented,Status::unresolved,3};
inline constexpr Obligation complete{1,2,Cycle::past,Duty::remediation,
    Evidence::independently_verified,Status::fulfilled,3};
inline constexpr Obligation unknown{2,2,Cycle::current,Duty::free_consent,
    Evidence::unknown,Status::unresolved,0};
inline constexpr Obligation a[]{pending};
inline constexpr Obligation b[]{complete};
inline constexpr Obligation c[]{unknown};
static_assert(carry(pending,Cycle::future).obligation.id == pending.id);
static_assert(carry(pending,Cycle::future).obligation.origin == Cycle::past);
static_assert(!discharged(carry(pending,Cycle::future).obligation));
static_assert(evaluate(a,true) == Decision::hold);
static_assert(evaluate(b,false) == Decision::review);
static_assert(evaluate(b,true) == Decision::eligible);
static_assert(evaluate(c,true) == Decision::review);
}
}
