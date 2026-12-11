// SPDX-License-Identifier: 0BSD
#pragma once

// FORENSIC_SCIENCES C++20
// Umbrella taxonomy informed by:
// - England & Wales Forensic Science Regulator statutory activity/quality model;
// - Pearson BTEC Level 3 National Diploma in Forensic and Criminal Investigation.
//
// This is a project taxonomy, not professional accreditation, legal authority,
// expert-witness qualification, or a representation that "forensic scientist"
// is a protected UK title.
namespace FORENSIC_SCIENCES {

enum class FORENSIC_DOMAIN : unsigned char {
    CORE_SCIENCE,
    LABORATORY_PROCEDURE,
    INVESTIGATION_SKILLS,
    FORENSIC_INVESTIGATION,
    CRIMINOLOGY,
    CRIMINAL_INVESTIGATION,
    FORENSIC_GENETICS,
    CHEMICAL_ANALYSIS,
    DIGITAL_FORENSICS,
    QUALITY_ASSURANCE,
    EVIDENCE_PRESENTATION
};

struct QUALITY {
    bool method_validated;
    bool personnel_competent;
    bool procedure_controlled;
    bool audit_available;
    bool provenance_preserved;

    constexpr bool reliable_process() const noexcept {
        return method_validated&&personnel_competent&&
               procedure_controlled&&audit_available&&provenance_preserved;
    }
};

struct EVIDENCE_BOUNDARY {
    bool observation;
    bool continuity;
    bool candidate_route;
    bool human_identity_proven;
    bool intent_proven;
    bool ownership_proven;
};

inline constexpr FORENSIC_DOMAIN DIGITAL=FORENSIC_DOMAIN::DIGITAL_FORENSICS;

inline constexpr bool IS_UMBRELLA_MODEL=true;
inline constexpr bool DIGITAL_FORENSICS_IS_WHOLE_FIELD=false;
inline constexpr bool MODEL_IS_PROFESSIONAL_ACCREDITATION=false;
inline constexpr bool MODEL_CONFERS_EXPERT_WITNESS_STATUS=false;
inline constexpr bool FORENSIC_SCIENTIST_PROTECTED_TITLE_CLAIM=false;
inline constexpr bool ACTIVITY_REGULATION_EQUALS_TITLE_PROTECTION=false;
inline constexpr bool EVIDENCE_EQUALS_CONCLUSION=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace FORENSIC_SCIENCES
