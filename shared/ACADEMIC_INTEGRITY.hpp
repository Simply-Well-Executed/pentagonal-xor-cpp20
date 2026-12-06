// SPDX-License-Identifier: 0BSD
#pragma once
#include "STANDARDIZATION.hpp"
namespace SWE::academic_integrity {
using U=neat::U;
enum class ROLE : unsigned char { ETHICS, METHOD, MEASUREMENT, THEORY };
struct REFERENCE { ROLE role; const char* organization; const char* locator; };
inline constexpr REFERENCE SOURCES[4]{
 {ROLE::ETHICS,"ICAI","https://academicintegrity.org/"},
 {ROLE::METHOD,"UKRIO","https://ukrio.org/"},
 {ROLE::MEASUREMENT,"NIST","https://www.nist.gov/pml/special-publication-811"},
 {ROLE::THEORY,"OpenStax","https://openstax.org/books/university-physics-volume-2/pages/10-2-resistors-in-series-and-parallel"}
};
enum class GATE : unsigned char {
 SOURCE, ATTRIBUTION, LICENSE, DIMENSION, DERIVATION,
 IMPLEMENTATION, VALIDATION, REPORT, COUNT
};
struct RECEIPT {
 U claim_id, revision_id, evidence_id, author_id, reviewer_id;
 neat::CHECK result;
};
struct MARK {
 neat::NEAT claim;
 standardization::COVERAGE coverage;
 RECEIPT gate[static_cast<unsigned>(GATE::COUNT)];
};
enum class STATUS : unsigned char { HOLD, CONFLICT, REVIEWABLE };
constexpr STATUS REVIEW(const MARK& m) noexcept {
 const auto n=neat::REVIEW(m.claim);
 if(n.status==neat::STATUS::CONFLICT)return STATUS::CONFLICT;
 bool complete=true;
 for(const auto& r:m.gate) {
  const bool bound=r.claim_id==m.claim.claim_id &&
   r.revision_id==m.claim.revision_id && r.evidence_id;
  if(bound && r.result==neat::CHECK::FAIL)return STATUS::CONFLICT;
  if(!bound||!r.author_id||!r.reviewer_id||
     r.author_id==r.reviewer_id||r.result!=neat::CHECK::PASS)
   complete=false;
 }
 if(!complete||n.status!=neat::STATUS::REVIEWABLE||
    standardization::REVIEW(m.coverage)!=standardization::STATUS::REVIEWABLE)
  return STATUS::HOLD;
 return STATUS::REVIEWABLE;
}
// Structural review only. No automated claim of truth or release.
constexpr bool CHEEK(const MARK& m) noexcept {
 return REVIEW(m)==STATUS::REVIEWABLE;
}
inline constexpr bool AUTOMATIC_RELEASE_AUTHORIZED=false;
inline constexpr bool SOURCE_REGISTRATION_IS_QUALIFICATION=false;
inline constexpr bool UK_STUDY_IDENTIFIED=false;
static_assert(!CHEEK({}));
static_assert(REVIEW({})==STATUS::HOLD);
static_assert(!AUTOMATIC_RELEASE_AUTHORIZED);
}
