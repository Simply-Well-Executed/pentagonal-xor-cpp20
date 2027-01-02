// SPDX-License-Identifier: 0BSD
#pragma once
#include "../HUALAO_ACCESSIBILITY.hpp"
#include "../../diaery/pentapi.hpp"
namespace GLONASS::MAX_ACCESSABILITY {
namespace H=::HUALAO_ACCESSIBILITY;
namespace S=::swe::diaery::seals;
inline constexpr bool MAXIMUM_ASSIST=true, LARGE_TEXT=true, LARGE_CONTROLS=true;
inline constexpr bool REDUCED_MOTION=true, WRITTEN_STATUS=true;
inline constexpr unsigned LOTS=11, ACTIONS=S::VISIBLE_TERMINALS;
static_assert(ACTIONS==4);
enum class STATUS { NOT_TESTED, HOLD, CONTRADICTED, VERIFIED };
enum class ACTION { READ_STATUS, READ_ERRORS, READ_EVIDENCE, READ_NEXT_LOT };
inline constexpr const char* LABELS[ACTIONS]={"Read status","Read errors","Read evidence","Read next lot"};
struct LOT { STATUS status=STATUS::NOT_TESTED; unsigned long long receipt{}; };
struct STATE {
 LOT lot[LOTS]{};
 unsigned selected{};
 unsigned long long generation=1, completed{};
 ACTION last=ACTION::READ_STATUS;
 bool root=true, has_completed=false;
};
constexpr bool select(STATE& s,unsigned lot) {
 if(lot>=LOTS||s.generation==~0ULL)return false;
 s.selected=lot;++s.generation;s.root=false;return true;
}
// Read-only navigation: explicit invocation; stale generation cannot execute.
// Return to ROOT automatically; no change to engineering evidence.
constexpr bool complete(STATE& s,ACTION a,unsigned long long generation,bool invoked) {
 if(!invoked||s.root||generation!=s.generation||static_cast<unsigned>(a)>=ACTIONS||
    s.generation==~0ULL||s.completed==~0ULL)return false;
 s.last=a;s.has_completed=true;++s.completed;++s.generation;s.root=true;return true;
}
constexpr bool reset(STATE& s) {
 if(s.generation==~0ULL)return false;
 ++s.generation;s.root=true;return true;
}
constexpr bool accessibility_ready(const H::STREAM& evidence) {
 // Distinct nonzero provenance IDs are required, not proof of independence.
 for(unsigned i=0;i<H::COUNT;++i)for(unsigned j=0;j<i;++j)
  if(evidence.hints[i].provenance==evidence.hints[j].provenance)return false;
 return H::COREAOING(evidence).ready;
}
constexpr bool fixture() {
 STATE s{};s.lot[0]={STATUS::HOLD,17};
 if(!select(s,0)||complete(s,ACTION::READ_STATUS,s.generation,false))return false;
 auto old=s.generation;
 if(!complete(s,ACTION::READ_STATUS,old,true)||!s.root||
    s.completed!=1||s.lot[0].receipt!=17)return false;
 if(!select(s,1)||complete(s,ACTION::READ_STATUS,old,true))return false;
 H::STREAM h{};
 for(unsigned i=0;i<H::COUNT;++i)h.hints[i]={static_cast<H::HINT>(i),H::STATE::PASS,i+1ULL};
 if(!accessibility_ready(h))return false;
 h.hints[0].state=H::STATE::UNKNOWN;
 return !accessibility_ready(h)&&reset(s)&&s.completed==1&&s.lot[0].status==STATUS::HOLD;
}
static_assert(fixture());
inline constexpr bool RELEASE_HOLD=true;
}
