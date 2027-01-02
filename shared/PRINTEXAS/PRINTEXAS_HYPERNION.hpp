// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_VEC9A.hpp"
namespace PRINTEXAS::HYPERNION {
using U=unsigned long long;
// User-defined semantic labels; not verified Intel historical terminology.
enum class CELL:unsigned { INT,FLOAT,CHAR_ARRAY,PARALLEL,PROVANARD,STRING,ORDER,PAYBAND,TREASURE };
inline constexpr CELL MATRIX[9]={CELL::INT,CELL::FLOAT,CELL::CHAR_ARRAY,
 CELL::PARALLEL,CELL::PROVANARD,CELL::STRING,CELL::ORDER,CELL::PAYBAND,CELL::TREASURE};
enum class FAMILY:unsigned { QS=1,PS=2,PQS=3,QQPPS=4 };
inline constexpr unsigned STATIONS=5,FAMILIES=4;
enum class STATE:unsigned { UNKNOWN, PASS, FAIL };
struct WITNESS { U source{},revision{}; STATE state{}; };
struct STATION {
 unsigned id{}; WITNESS p{},q{},pq{},qq{},pp{},qqpps{};
};
// Q denotes review here, not a timing variable in GOLDILOCKS or FART.
struct MODEL { U generation{}; STATION station[STATIONS]{}; };
constexpr bool pass(WITNESS w) noexcept {
 return w.source&&w.revision&&w.state==STATE::PASS;
}
constexpr bool distinct(WITNESS a,WITNESS b) noexcept {
 return a.source!=b.source;
}
constexpr bool paired(WITNESS a,WITNESS b) noexcept {
 return pass(a)&&pass(b)&&distinct(a,b)&&a.revision==b.revision;
}
// Proposed QQPPS semantics: two review and two implementation witnesses,
// followed by independent reconciliation. Identity labels alone do not
// authenticate independence. No promotion of release state.
constexpr bool station_ready(const STATION& s,unsigned id) noexcept {
 if(s.id!=id||!paired(s.p,s.q)||!paired(s.qq,s.pp)||
 !pass(s.pq)||!pass(s.qqpps))return false;
 const WITNESS all[]={s.p,s.q,s.pq,s.qq,s.pp,s.qqpps};
 for(unsigned i=0;i<6;++i){
  if(all[i].revision!=s.p.revision)return false;
  for(unsigned j=0;j<i;++j)if(!distinct(all[i],all[j]))return false;
 }
 return true;
}
constexpr bool ready(const MODEL& m) noexcept {
 if(!m.generation)return false;
 for(unsigned i=0;i<STATIONS;++i)if(!station_ready(m.station[i],i+1))return false;
 return true;
}
constexpr bool compose(const STATION (&s)[STATIONS],U generation,MODEL& out) noexcept {
 MODEL candidate{};candidate.generation=generation;
 for(unsigned i=0;i<STATIONS;++i)candidate.station[i]=s[i];
 if(!ready(candidate))return false;out=candidate;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
