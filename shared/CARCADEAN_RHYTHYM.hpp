// SPDX-License-Identifier: 0BSD
#pragma once
#include "MANUFACTURING.hpp"
namespace SWE::CARCADEAN_RHYTHYM {
// Project spelling retained. Scientific term: circadian rhythm.
// Human time is not a manufacturing resource or a conserved task counter.
inline constexpr char SERIALIZED[]="CARCADEAN_RHYTHYM/CORE|YANG:ACTIVITY>YING:RECOVERY";
inline constexpr const char* YANG[4][9]{{"LIGHT","PHASE","PERIOD","ENTRAINMENT","SCN","CLOCK_GENES","TEMPERATURE","HORMONES","CHRONOTYPE"},
{"ATTENTION","MOVEMENT","LEARNING","MEMORY","WORK","MEALS","SOCIAL_CONTEXT","PACE","ADAPTATION"},
{"READINESS","DEMAND","DURATION","INTENSITY","ACCESSIBILITY","VARIABILITY","BREAKS","LIMITS","HANDOFF"},
{"BASELINE","TIMESTAMP","MEASURE","CONTEXT","PROVENANCE","UNCERTAINTY","COMPARE","REPORT","REVIEW"}};
inline constexpr const char* YING[4][9]{{"PRESSURE","ONSET","NREM","REM","DURATION","QUALITY","CONTINUITY","AWAKENING","REGULARITY"},
{"REST","NUTRITION","HYDRATION","METABOLISM","IMMUNE_FUNCTION","MEMORY","REPAIR","RELAXATION","RECOVERY"},
{"SHIFT_WORK","SLEEP_DEBT","LIGHT_AT_NIGHT","STRESS","INTERRUPTION","ILLNESS","MISALIGNMENT","FATIGUE","VARIABILITY"},
{"CONSENT","SAFETY","ACCOMMODATION","BREAKS","SUPPORT","SCHEDULING","REASSESSMENT","LIMITS","CARE"}};
inline constexpr const char* CORE[3][3]{{"PHASE","ALIGNMENT","VARIABILITY"},{"WORKLOAD","READINESS","LIMITS"},{"REST","SUPPORT","REASSESSMENT"}};
inline constexpr const char* SOURCES[]{
"https://nigms.nih.gov/education/Pages/Circadian-Rhythms",
"https://www.nhlbi.nih.gov/health/sleep-deprivation/body-clock",
"https://www.nimh.nih.gov/research/research-funded-by-nimh/rdoc/constructs/circadian-rhythms",
"https://www.cdc.gov/niosh/fatigue/about/",
"https://www.cdc.gov/niosh/bulletin/2016/shift-work.html",
"https://www.cdc.gov/niosh/work-hour-training-for-nurses/longhours/mod2/01.html",
"https://www.nhlbi.nih.gov/health/sleep",
"https://www.cdc.gov/niosh/work-hour-training-for-nurses/longhours/mod2/22.html",
"https://www.cdc.gov/niosh/work-hour-training-for-nurses/longhours/mod2/13.html"
};
static_assert(sizeof(YANG)/sizeof(YANG[0])==4&&sizeof(YANG[0])/sizeof(YANG[0][0])==9);
static_assert(sizeof(YING)/sizeof(YING[0])==4&&sizeof(YING[0])/sizeof(YING[0][0])==9);
enum class EVIDENCE : unsigned char { UNKNOWN, YES, NO };
enum class REVIEW : unsigned char { HOLD, REST_OR_SUPPORT, AVAILABLE_FOR_REVIEW };
struct INPUT { EVIDENCE willing,ready,rest_available,safe; };
constexpr REVIEW CHECK(INPUT i) noexcept {
 if(i.willing==EVIDENCE::NO||i.ready==EVIDENCE::NO||i.rest_available==EVIDENCE::NO||i.safe==EVIDENCE::NO)return REVIEW::REST_OR_SUPPORT;
 if(i.willing==EVIDENCE::YES&&i.ready==EVIDENCE::YES&&i.rest_available==EVIDENCE::YES&&i.safe==EVIDENCE::YES)return REVIEW::AVAILABLE_FOR_REVIEW;
 return REVIEW::HOLD;
}
static_assert(CHECK({})==REVIEW::HOLD);
static_assert(CHECK({EVIDENCE::YES,EVIDENCE::NO,EVIDENCE::YES,EVIDENCE::YES})==REVIEW::REST_OR_SUPPORT);
inline constexpr bool HUMAN_IS_STATION=false;
inline constexpr bool FATIGUE_IS_CONSERVED_ENERGY=false;
inline constexpr bool AUTOMATIC_WORK_AUTHORIZED=false;
inline constexpr bool SOURCE_QUALIFICATION_COMPLETE=false;
}
