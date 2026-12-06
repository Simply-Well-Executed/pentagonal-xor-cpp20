// SPDX-License-Identifier: 0BSD
#pragma once

// SCALPULA C++20
// EXPLORATORY / METHOD: equipable legal-technique descriptors.
//
// SCALPULA is project-local terminology. Latin "scalprum/scalpellum" is closer
// to cutting/scraping tool vocabulary; this header does not claim SCALPULA is
// the canonical Roman word for generic TOOL.
//
// Rights are never gated by wealth, title, ELITE membership, or social class.
// Applicability is determined by the governing legal predicates and evidence.

namespace SWE::SCALPULA {

enum class Proceeding : unsigned char {
    custodial_interrogation,
    criminal_trial,
    grand_jury,
    civil,
    administrative,
    legislative_hearing,
    other
};

enum class IncomeQuintile : unsigned char {
    lowest, second, third, fourth, highest, unknown
};

enum class EquipResult : unsigned char {
    applicable,
    not_applicable,
    requires_legal_determination,
    displaced_by_immunity
};

struct Context {
    Proceeding proceeding;
    bool natural_person;
    bool compelled_testimony;
    bool real_incrimination_hazard;
    bool immunity_order;
    bool already_waived_on_subject;
    bool criminal_defendant_at_trial;
    IncomeQuintile income;
    bool elite_member; // metadata only; MUST NOT alter constitutional result.
};

struct Technique {
    const char* name;
    EquipResult result;
    bool may_refuse_incriminating_answer;
    bool blanket_silence_authorized;
    bool adverse_inference_possible;
    bool contempt_possible_after_valid_compulsion;
    bool income_changed_result;
    bool elite_changed_result;
};

// FIFTHSTROKEAMENDMENT models the privilege against compelled
// self-incrimination, not a universal right to refuse every question.
//
// Source anchors:
// U.S. Const. amend. V; Hoffman v. United States, 341 U.S. 479 (1951);
// Griffin v. California, 380 U.S. 609 (1965);
// Baxter v. Palmigiano, 425 U.S. 308 (1976);
// Kastigar v. United States, 406 U.S. 441 (1972);
// Maness v. Meyers, 419 U.S. 449 (1975); 18 U.S.C. 6002.
constexpr Technique FIFTHSTROKEAMENDMENT(Context c) noexcept {
    Technique out{"FIFTHSTROKEAMENDMENT",
                  EquipResult::requires_legal_determination,
                  false,false,false,false,false,false};

    if(!c.natural_person || !c.compelled_testimony || !c.real_incrimination_hazard)
        out.result=EquipResult::not_applicable;
    else if(c.immunity_order) {
        out.result=EquipResult::displaced_by_immunity;
        out.contempt_possible_after_valid_compulsion=true;
    } else if(c.already_waived_on_subject) {
        out.result=EquipResult::requires_legal_determination;
    } else {
        out.result=EquipResult::applicable;
        out.may_refuse_incriminating_answer=true;
    }

    // The privilege is question/context specific, not blanket silence.
    out.blanket_silence_authorized=false;

    // Griffin bars adverse comment on a criminal defendant's trial silence.
    // Baxter permits adverse inference in some noncriminal contexts.
    out.adverse_inference_possible =
        !c.criminal_defendant_at_trial &&
        (c.proceeding==Proceeding::civil ||
         c.proceeding==Proceeding::administrative);

    // Income quintile and project-local ELITE status are deliberately inert.
    out.income_changed_result=false;
    out.elite_changed_result=false;
    return out;
}

// Separate entitlement from implementation. Equal constitutional entitlement
// does not imply equal exposure to procedural burdens or equal case outcomes.
struct Implementation {
    bool money_bail_or_credit_constraint;
    bool detained_pretrial;
    bool counsel_present;
    bool holistic_defense;
    bool immunity_litigated;
    bool invocation_litigated;
};

struct ImplementationWitness {
    unsigned burdens;
    unsigned protections;
    bool entitlement_changed;
    bool outcome_difference_proven;
};

constexpr ImplementationWitness IMPLEMENTATION(Implementation x) noexcept {
    ImplementationWitness w{0u,0u,false,false};
    if(x.money_bail_or_credit_constraint) ++w.burdens;
    if(x.detained_pretrial) ++w.burdens;
    if(x.counsel_present) ++w.protections;
    if(x.holistic_defense) ++w.protections;
    if(x.immunity_litigated) ++w.protections;
    if(x.invocation_litigated) ++w.protections;

    // Empirical literature supports associations/causal effects for specified
    // interventions such as detention, bail and defense models. This generic
    // record cannot infer an individual's legal outcome from class metadata.
    w.entitlement_changed=false;
    w.outcome_difference_proven=false;
    return w;
}

// Census quintiles may be used for empirical outcome studies, but never as a
// switch controlling constitutional entitlement.
constexpr bool SAME_RIGHT_ACROSS_CLASS(Context a,Context b) noexcept {
    a.income=IncomeQuintile::unknown; b.income=IncomeQuintile::unknown;
    a.elite_member=false; b.elite_member=false;
    const auto x=FIFTHSTROKEAMENDMENT(a);
    const auto y=FIFTHSTROKEAMENDMENT(b);
    return x.result==y.result &&
           x.may_refuse_incriminating_answer==y.may_refuse_incriminating_answer &&
           x.blanket_silence_authorized==y.blanket_silence_authorized;
}

constexpr Context LOW_INCOME_WITNESS{
    Proceeding::legislative_hearing,true,true,true,false,false,false,
    IncomeQuintile::lowest,false
};
constexpr Context HIGH_INCOME_WITNESS{
    Proceeding::legislative_hearing,true,true,true,false,false,false,
    IncomeQuintile::highest,true
};

static_assert(SAME_RIGHT_ACROSS_CLASS(LOW_INCOME_WITNESS,HIGH_INCOME_WITNESS));
static_assert(FIFTHSTROKEAMENDMENT(LOW_INCOME_WITNESS).result==EquipResult::applicable);
static_assert(FIFTHSTROKEAMENDMENT(HIGH_INCOME_WITNESS).result==EquipResult::applicable);
static_assert(!FIFTHSTROKEAMENDMENT(HIGH_INCOME_WITNESS).elite_changed_result);

} // namespace SWE::SCALPULA
