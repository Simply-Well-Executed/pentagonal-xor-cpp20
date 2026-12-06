// SPDX-License-Identifier: 0BSD
#pragma once
#include "HUMANISM_COREAO.hpp"
namespace SWE::BIOLOGY::PLATELETS {
using SOURCE=HUMANISM_COREAO::SOURCE;
inline constexpr SOURCE SOURCES[]{
 {1,"https://pubmed.ncbi.nlm.nih.gov/12787144/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/32068954/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/41544231/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/29442539/"},
 {2,"https://doi.org/10.1152/physrev.00067.2017"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/31078121/"},
 {3,"https://www.ncbi.nlm.nih.gov/books/NBK470443/"},
 {3,"https://www.ncbi.nlm.nih.gov/books/NBK535406/"},
 {3,"https://www.ncbi.nlm.nih.gov/books/NBK482198/"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
inline constexpr char SERIALIZED[]="PLATELETS/COREAO|HEMOSTASIS>SIGNALING>REMODELING";
inline constexpr char PHASES[]="HEMOSTASIS|INFLAMMATION|PROLIFERATION|REMODELING";
inline constexpr char HEAL[]="HEAL/COREAO|INJURY>PROTECT>SUPPORT>REPAIR>REMODEL>REVIEW";
enum class LANE : unsigned char { HEMOSTASIS, SIGNALING, REMODELING };
enum class EVIDENCE : unsigned char { UNKNOWN, REPORTED, CONTRADICTED };
struct RECORD { LANE lane; EVIDENCE evidence; unsigned source_id; };
struct REPORT { RECORD record[3]; unsigned reported,unknown,contradicted; bool valid; };
constexpr REPORT REVIEW(const RECORD (&r)[3]) noexcept {
 REPORT out{{r[0],r[1],r[2]},0,0,0,false};
 for(unsigned i=0;i<3;++i){
  if(static_cast<unsigned>(r[i].lane)!=i)return out;
  if(r[i].evidence==EVIDENCE::UNKNOWN){++out.unknown;continue;}
  if(!r[i].source_id||r[i].source_id>9)return out;
  if(r[i].evidence==EVIDENCE::REPORTED)++out.reported;
  else if(r[i].evidence==EVIDENCE::CONTRADICTED)++out.contradicted;
  else return out;
 }
 out.valid=true;return out;
}
// Parallel logical evidence lanes; neither clocks nor biological kinetics.
inline constexpr RECORD FIXTURE[]{
 {LANE::HEMOSTASIS,EVIDENCE::REPORTED,4},
 {LANE::SIGNALING,EVIDENCE::REPORTED,2},
 {LANE::REMODELING,EVIDENCE::UNKNOWN,0}
};
static_assert(REVIEW(FIXTURE).valid&&REVIEW(FIXTURE).unknown==1);
inline constexpr bool PHASES_OVERLAP=true;
inline constexpr bool PLATELETS_ALONE_SUFFICIENT=false;
inline constexpr bool HUMAN_HEALING_PREDICTED=false;
inline constexpr bool HEART_REGENERATION_INFERRED_FROM_SKIN=false;
inline constexpr bool PARALLEL_PROCESSORS_IMPLEMENTED=false;
inline constexpr bool BIG_BANG_IS_BIOLOGICAL_EVIDENCE=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
