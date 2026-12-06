// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATELETS.hpp"
namespace SWE::CBT_HEAL {
using SOURCE=HUMANISM_COREAO::SOURCE;
// Project source roles: primary study or guidance, synthesis, context.
// Analogy only; not biological equivalence or a clinical treatment algorithm.
namespace REMODELING {
inline constexpr SOURCE SOURCES[]{
 {1,"https://pubmed.ncbi.nlm.nih.gov/21819813/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/16881773/"},
 {1,"https://www.cambridge.org/core/journals/the-british-journal-of-psychiatry/article/cognitive-and-behavioural-skills-to-prevent-major-depression-among-adults-with-subthreshold-depression-50week-followup-analysis-of-smartphone-cbt-randomised-trials-resilient-trial/C4D285AD1072A78996DE06633442C1F3"},
 {2,"https://pmc.ncbi.nlm.nih.gov/articles/PMC10440210/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/34264703/"},
 {2,"https://www.nature.com/articles/s44271-025-00251-4"},
 {3,"https://www.ncbi.nlm.nih.gov/sites/books/NBK470241/"},
 {3,"https://www.apa.org/ptsd-guideline/patients-and-families/cognitive-behavioral.html"},
 {3,"https://www.nhs.uk/tests-and-treatments/cognitive-behavioural-therapy-cbt/"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
namespace SIGNALING {
inline constexpr SOURCE SOURCES[]{
 {1,"https://pubmed.ncbi.nlm.nih.gov/27461440/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/18540740/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/43038898/"},
 {2,"https://www.cochrane.org/evidence/CD013305_behavioural-activation-therapy-depression-adults"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/32138802/"},
 {2,"https://doi.org/10.1080/16506073.2025.2518427"},
 {3,"https://mentalhealth.va.gov/get-help/treatment/ebt.asp"},
 {3,"https://www.nimh.nih.gov/health/topics/psychotherapies"},
 {3,"https://www.nhs.uk/tests-and-treatments/talking-therapies/"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
namespace HEMOSTASIS {
inline constexpr SOURCE SOURCES[]{
 {1,"https://www.nice.org.uk/guidance/ng222/chapter/Recommendations"},
 {1,"https://www.nice.org.uk/guidance/ng116/chapter/Recommendations"},
 {1,"https://pmc.ncbi.nlm.nih.gov/articles/PMC6902236/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/36162683/"},
 {2,"https://pmc.ncbi.nlm.nih.gov/articles/PMC12004241/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/37770471/"},
 {3,"https://www.nice.org.uk/guidance/qs8/chapter/Quality-statement-3-Preventing-relapse"},
 {3,"https://www.ncbi.nlm.nih.gov/books/NBK567941/"},
 {3,"https://pubmed.ncbi.nlm.nih.gov/23459093/"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
namespace PERSON {
inline constexpr SOURCE SOURCES[]{
 {1,"https://www.nice.org.uk/guidance/ng197/chapter/Recommendations"},
 {1,"https://www.who.int/publications/i/item/9789240025707"},
 {1,"https://pmc.ncbi.nlm.nih.gov/articles/PMC13312743/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/29792475/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/25189522/"},
 {2,"https://doi.org/10.1002/14651858.CD007297.pub3"},
 {3,"https://www.samhsa.gov/substance-use/recovery/about"},
 {3,"https://www.who.int/news-room/questions-and-answers/item/mental-health-promoting-and-protecting-human-rights"},
 {3,"https://www.nice.org.uk/guidance/cg136/chapter/Recommendations"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
}
inline constexpr char SERIALIZED[]="CBT/HEAL|C:REMODELING>B:SIGNALING>T:HEMOSTASIS>PERSON:WHOLE_CONTEXT";
inline constexpr char ANALOGY_DEPENDENCY[]="B:SIGNALING>T:HEMOSTASIS";
inline constexpr unsigned COMPONENTS=4;
inline constexpr unsigned SOURCE_ENTRIES=36;
enum class EVIDENCE : unsigned char { UNKNOWN, YES, NO };
enum class REVIEW : unsigned char { HOLD, ADDRESS_CONCERN, HUMAN_REVIEW };
struct PROCESS {
 EVIDENCE consent,voice,accessibility,qualified_review,context,limitations;
 bool withdrawn;
};
constexpr REVIEW CHECK(PROCESS p) noexcept {
 if(p.withdrawn)return REVIEW::ADDRESS_CONCERN;
 const EVIDENCE e[]{p.consent,p.voice,p.accessibility,p.qualified_review,p.context,p.limitations};
 bool complete=true;
 for(auto x:e){if(x==EVIDENCE::NO)return REVIEW::ADDRESS_CONCERN;
 if(x!=EVIDENCE::YES)complete=false;}
 return complete?REVIEW::HUMAN_REVIEW:REVIEW::HOLD;
}
static_assert(CHECK({})==REVIEW::HOLD);
static_assert(CHECK({EVIDENCE::NO})==REVIEW::ADDRESS_CONCERN);
static_assert(CHECK({EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,true})==REVIEW::ADDRESS_CONCERN);
inline constexpr bool CLINICAL_ORDER_MANDATED=false;
inline constexpr bool URGENT_SUPPORT_MUST_WAIT_FOR_SIGNALING=false;
inline constexpr bool HUMAN_WORTH_SCORED=false;
inline constexpr bool AUTOMATED_TREATMENT_AUTHORIZED=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;
}
