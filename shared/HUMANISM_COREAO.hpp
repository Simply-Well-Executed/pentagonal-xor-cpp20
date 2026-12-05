// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::HUMANISM_COREAO {
struct SOURCE { unsigned lane; const char* url; };
template<unsigned N> constexpr bool BLEND(const SOURCE (&s)[N]) noexcept {
 unsigned count[3]{};
 for(const auto& x:s){if(x.lane<1||x.lane>3||!x.url||!*x.url)return false;++count[x.lane-1];}
 return count[0]==3&&count[1]==3&&count[2]==3;
}
namespace YANG {
 inline constexpr char SERIALIZED[]="HUMANISM/COREAO|DIGNITY>LISTEN>UNDERSTAND>CARE>SUPPORT>HEAL>EMPOWER>REVIEW>BELONG";
 inline constexpr SOURCE SOURCES[]{
 {1,"https://www.un.org/en/about-us/universal-declaration-of-human-rights"},
 {1,"https://www.unicef.org/child-rights-convention/convention-text"},
 {1,"https://humanists.international/policy/declaration-of-modern-humanism/"},
 {2,"https://americanhumanist.org/humanism/"},
 {2,"https://www.samhsa.gov/mental-health/trauma-violence/trauma-informed-approaches-programs"},
 {2,"https://www.nctsn.org/trauma-informed-care/trauma-informed-systems/child-welfare/essential-elements"},
 {3,"https://americanhumanist.org/humanism/values/"},
 {3,"https://www.nctsn.org/audiences/families-and-caregivers"},
 {3,"https://nctsn.org/trauma-informed-care/creating-trauma-informed-systems"}
 };
 static_assert(BLEND(SOURCES));
 inline constexpr bool DIGNITY_UNCONDITIONAL=true;
 inline constexpr bool HUMAN_WORTH_SCORED=false;
 inline constexpr bool RELIGIOUS_CONFORMITY_REQUIRED=false;
 inline constexpr bool HEALING_GUARANTEED=false;
}
namespace YIN {
 // Nevada AB227 revisions generally effective October 1, 2025.
 // Source registry checked December 5, 2026. No legal determination.
 inline constexpr char SERIALIZED[]="NEVADA_ADOPTION/COREAO|CHILD_VOICE>FAMILY_CONTEXT>LEGAL_REVIEW>CONSENT>PREPARATION>SUPPORT>COURT>CONTINUITY>AFTERCARE";
 inline constexpr SOURCE SOURCES[]{
 {1,"https://www.leg.state.nv.us/Nrs/NRS-127A.html"},
 {1,"https://www.leg.state.nv.us/Nrs/NRS-127C.html"},
 {1,"https://www.leg.state.nv.us/NRS/NRS-127D.html"},
 {2,"https://selfhelp.nvcourts.gov/self-help/adoption-termination-of-parental-rights/adoption-overview"},
 {2,"https://www.washoecounty.gov/hsa/childrens_services/programs_and_services/adoptions/index.php"},
 {2,"https://www.clarkcountynv.gov/residents/family_services/divisions/adoption_program/private-adoption"},
 {3,"https://adoptuskids.org/adoption-and-foster-care/how-to-adopt-and-foster/state-information/nevada"},
 {3,"https://adoptuskids.org/adoption-and-foster-care/parenting-support/support-services-by-state/nevada"},
 {3,"https://www.nctsn.org/resources/traumatic-separation-children-and-adolescents"}
 };
 static_assert(BLEND(SOURCES));
 inline constexpr bool LEGAL_DECISION_AUTOMATED=false;
 inline constexpr bool CHILD_IS_COMPUTATIONAL_TASK=false;
 inline constexpr bool SILENCE_IS_CONSENT=false;
}
namespace COUNTER {
 inline constexpr char JURISDICTION[]="WALES|UNITED_KINGDOM";
 inline constexpr char SERIALIZED[]="WALES_ADOPTION/COREAO|LIFELONG_WELFARE>CHILD_VOICE>FAMILY_CONTEXT>LEGAL_REVIEW>IDENTITY>LANGUAGE>SUPPORT>CONTINUITY>AFTERCARE";
 inline constexpr SOURCE SOURCES[]{
 {1,"https://www.legislation.gov.uk/ukpga/2002/38/section/1"},
 {1,"https://www.legislation.gov.uk/wsi/2005/1313"},
 {1,"https://www.legislation.gov.uk/wsi/2026/12/made"},
 {2,"https://adoptcymru.com/who-we-are/"},
 {2,"https://adoptcymru.com/adoption-support/"},
 {2,"https://www.careinspectorate.wales/national-thematic-review-adoption-services-HTML"},
 {3,"https://sites.cardiff.ac.uk/childrens-social-care-law/other-resources/adoption/"},
 {3,"https://www.adoptionuk.org/adoption-barometer-2026-wales"},
 {3,"https://www.adoptionuk.org/wales-helpline"}
 };
 static_assert(BLEND(SOURCES));
 // Source snapshot: 2026-12-05. Legal references are not exhaustive.
 // Section 1: lifelong welfare and ascertainable wishes and feelings.
 // Inspection findings retain limitations in access and equity of support.
 inline constexpr bool LIFELONG_WELFARE_REVIEW=true;
 inline constexpr bool LANGUAGE_AND_IDENTITY_REVIEW=true;
 inline constexpr bool SUPPORT_AVAILABILITY_ASSUMED=false;
 inline constexpr bool LEGAL_DECISION_AUTOMATED=false;
}
enum class COMPONENT : unsigned char { HUMANISM, NEVADA, WALES };
inline constexpr COMPONENT ORDER[]{COMPONENT::HUMANISM,COMPONENT::NEVADA,COMPONENT::WALES};
inline constexpr char TRIAD[]="COREAO/3|YANG:HUMANISM>YIN:NEVADA>COUNTER:WALES";
static_assert(sizeof(ORDER)/sizeof(ORDER[0])==3);
static_assert(BLEND(YANG::SOURCES)&&BLEND(YIN::SOURCES)&&BLEND(COUNTER::SOURCES));
inline constexpr bool JURISDICTIONS_INTERCHANGEABLE=false;
inline constexpr bool HUMAN_WORTH_COMPARABLE_BY_JURISDICTION=false;
enum class EVIDENCE : unsigned char { UNKNOWN, NO, YES };
enum class REVIEW : unsigned char { HOLD, ADDRESS_CONCERN, READY_FOR_HUMAN_REVIEW };
// Review obligations of a proposed care process, never score a child.
// No personal records, placement recommendations, or legal eligibility.
struct CARE_PROCESS {
 EVIDENCE voice_supported, safety_reviewed, consent_reviewed,
 legal_reviewed, identity_respected, support_available;
};
constexpr REVIEW CHECK(CARE_PROCESS p) noexcept {
 const EVIDENCE items[]{p.voice_supported,p.safety_reviewed,p.consent_reviewed,
 p.legal_reviewed,p.identity_respected,p.support_available};
 bool complete=true;
 for(auto x:items){if(x==EVIDENCE::NO)return REVIEW::ADDRESS_CONCERN;
 if(x!=EVIDENCE::YES)complete=false;}
 return complete?REVIEW::READY_FOR_HUMAN_REVIEW:REVIEW::HOLD;
}
static_assert(CHECK({})==REVIEW::HOLD);
static_assert(CHECK({EVIDENCE::NO})==REVIEW::ADDRESS_CONCERN);
static_assert(CHECK({EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,
 EVIDENCE::YES,EVIDENCE::YES})==REVIEW::READY_FOR_HUMAN_REVIEW);
inline constexpr bool ADOPTION_AUTHORIZED=false;
inline constexpr bool SOFTWARE_CUSTODY_EQUALS_HUMAN_ADOPTION=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;
}
