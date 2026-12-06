// SPDX-License-Identifier: 0BSD
#pragma once
#include "CBT_HEAL.hpp"
namespace SWE::BIOLOGY::TISSUES {
using SOURCE=HUMANISM_COREAO::SOURCE;
// Three reference roles per tissue; not three original experiments.
namespace EPITHELIAL {
inline constexpr SOURCE SOURCES[]{
 {1,"https://openstax.org/books/anatomy-and-physiology-2e/pages/4-2-epithelial-tissue"},
 {2,"https://www.ncbi.nlm.nih.gov/sites/books/NBK559063/"},
 {3,"https://openstax.org/books/anatomy-and-physiology-2e/pages/4-introduction"}
};
static_assert(sizeof(SOURCES)/sizeof(SOURCES[0])==3);
}
namespace CONNECTIVE {
inline constexpr SOURCE SOURCES[]{
 {1,"https://openstax.org/books/anatomy-and-physiology-2e/pages/4-3-connective-tissue-supports-and-protects"},
 {2,"https://www.ncbi.nlm.nih.gov/sites/books/NBK542226/"},
 {3,"https://www.ncbi.nlm.nih.gov/sites/books/NBK538534/"}
};
static_assert(sizeof(SOURCES)/sizeof(SOURCES[0])==3);
}
namespace MUSCULAR {
inline constexpr SOURCE SOURCES[]{
 {1,"https://www.ncbi.nlm.nih.gov/sites/books/NBK537195/"},
 {2,"https://openstax.org/books/biology-2e/pages/33-2-animal-primary-tissues"},
 {3,"https://openstax.org/books/anatomy-and-physiology-2e/pages/4-chapter-review"}
};
static_assert(sizeof(SOURCES)/sizeof(SOURCES[0])==3);
}
namespace NERVOUS {
inline constexpr SOURCE SOURCES[]{
 {1,"https://openstax.org/books/anatomy-and-physiology-2e/pages/13-4-the-peripheral-nervous-system"},
 {2,"https://openstax.org/books/anatomy-and-physiology-2e/pages/4-1-types-of-tissues"},
 {3,"https://www.ncbi.nlm.nih.gov/books/NBK554382/"}
};
static_assert(sizeof(SOURCES)/sizeof(SOURCES[0])==3);
}
inline constexpr char SERIALIZED[]="TISSUES/WHOLE_CONTEXT|EPITHELIAL>CONNECTIVE>MUSCULAR>NERVOUS";
inline constexpr unsigned SOURCE_ENTRIES=12;
inline constexpr bool BLOOD_IS_CONNECTIVE_TISSUE=true;
inline constexpr bool TISSUE_TYPE_ASSIGNED_TO_PERSON=false;
}
namespace SWE::FAMILY_SYSTEMS_HEAL {
using SOURCE=HUMANISM_COREAO::SOURCE;
// Source lanes are project roles, not independent studies or strict publication classes.
// Related reports and guidance may share evidence; do not pool source counts.
namespace NINZA {
inline constexpr SOURCE SOURCES[]{
 {1,"https://www.thebowencenter.org/introduction-eight-concepts"},
 {1,"https://www.thebowencenter.org/differentiation-of-self"},
 {1,"https://www.thebowencenter.org/core-concepts-diagrams"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/39248794/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/41052468/"},
 {2,"https://doi.org/10.1111/1467-6427.12481"},
 {3,"https://www.thefsi.com.au/definitions-from-bowen-theory/"},
 {3,"https://www.aamft.org/AAMFT/web/About-Marriage---Family-Therapy/About-Marriage---Family-Therapists.aspx"},
 {3,"https://www.theafsp.org/get-help/what-is-family-and-systemic-therapy/"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
namespace MINZA {
inline constexpr SOURCE SOURCES[]{
 {1,"https://pubmed.ncbi.nlm.nih.gov/20215934/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/28545756/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/30768418/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/36053279/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/40177611/"},
 {2,"https://doi.org/10.1111/1467-6427.12476"},
 {3,"https://pubmed.ncbi.nlm.nih.gov/34304083/"},
 {3,"https://www.northlondonmentalhealth.nhs.uk/family-therapy/"},
 {3,"https://skillsengland.education.gov.uk/apprenticeship-standards/st1310-v1-1?view=standard"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
namespace PERSONS {
inline constexpr SOURCE SOURCES[]{
 {1,"https://www.who.int/publications/i/item/9789240025707/"},
 {1,"https://www.nice.org.uk/guidance/ng197/chapter/Recommendations"},
 {1,"https://www.nice.org.uk/guidance/ph50/chapter/Recommendations"},
 {2,"https://www.nice.org.uk/guidance/cg136/chapter/Recommendations"},
 {2,"https://www.nice.org.uk/guidance/cg138/chapter/Recommendations"},
 {2,"https://www.nice.org.uk/guidance/ng86/chapter/Recommendations"},
 {3,"https://www.who.int/publications/i/item/9789240025783"},
 {3,"https://www.who.int/publications/i/item/9789240025806"},
 {3,"https://www.who.int/publications/i/item/9789240025684"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
namespace SUICIDE_PREVENTION {
inline constexpr SOURCE SOURCES[]{
 {1,"https://pubmed.ncbi.nlm.nih.gov/29449180/"},
 {1,"https://jamanetwork.com/journals/jamapsychiatry/fullarticle/2687370"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/28142085/"},
 {2,"https://jamanetwork.com/journals/jamapsychiatry/fullarticle/2767408"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/34710242/"},
 {2,"https://www.nice.org.uk/guidance/ng225/chapter/recommendations"},
 {3,"https://www.nimh.nih.gov/health/publications/5-action-steps-to-help-someone-having-thoughts-of-suicide"},
 {3,"https://www.cdc.gov/suicide/resources/prevention.html"},
 {3,"https://988lifeline.org/help-someone-else/"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
inline constexpr char SERIALIZED[]="FAMILY_SYSTEMS_HEAL/9:9:9:9|NINZA>MINZA>PERSONS>SUICIDE_PREVENTION";
inline constexpr char BRIDGE[]="PLATELETS:TISSUES>CBT:WHOLE_CONTEXT>NINZA>MINZA>PERSONS";
inline constexpr unsigned SOURCE_ENTRIES=36;
inline constexpr bool BIOLOGICAL_ANALOGY_IS_CLINICAL_EVIDENCE=false;
inline constexpr bool FAMILY_THERAPY_UNIVERSALLY_PREVENTS_SUICIDE=false;
// Retain negative evidence: SHIFT 2018 did not reduce repeat self-harm
// hospital attendance versus usual care. ABFT 2019 did not show superiority
// over its active comparator for suicidal ideation.
// A process checklist is not a person assessment, risk score or treatment gate.
enum class EVIDENCE : unsigned char { UNKNOWN, YES, NO };
enum class REVIEW : unsigned char { HOLD, ADDRESS_PROCESS_CONCERN, HUMAN_REVIEW };
struct PROCESS {
 EVIDENCE independent_voice, consent, privacy, safe_participation,
 accessibility, chosen_support, professional_support, limitations_retained;
};
constexpr REVIEW CHECK(PROCESS p) noexcept {
 const EVIDENCE fields[]{p.independent_voice,p.consent,p.privacy,p.safe_participation,
 p.accessibility,p.chosen_support,p.professional_support,p.limitations_retained};
 bool complete=true;
 for(auto e:fields){if(e==EVIDENCE::NO)return REVIEW::ADDRESS_PROCESS_CONCERN;
 if(e!=EVIDENCE::YES)complete=false;}
 return complete?REVIEW::HUMAN_REVIEW:REVIEW::HOLD;
}
static_assert(CHECK({})==REVIEW::HOLD);
static_assert(CHECK({EVIDENCE::NO})==REVIEW::ADDRESS_PROCESS_CONCERN);
static_assert(CHECK({EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,
 EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES})==REVIEW::HUMAN_REVIEW);
inline constexpr bool EQUAL_DIGNITY=true;
inline constexpr bool FAMILY_PARTICIPATION_MANDATORY=false;
inline constexpr bool URGENT_SUPPORT_DEPENDS_ON_CHECKLIST=false;
inline constexpr bool SUICIDE_RISK_PREDICTION_IMPLEMENTED=false;
inline constexpr bool AUTOMATED_TREATMENT_AUTHORIZED=false;
inline constexpr bool CLINICAL_QUALIFICATION_ESTABLISHED=false;
}
