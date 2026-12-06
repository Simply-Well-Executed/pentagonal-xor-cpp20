/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::EDUCATION {
enum class STATUS {HOLD,PASS,FAIL};
enum class SKILL {DEVELOPING,LEARNED};
struct EVIDENCE {STATUS status=STATUS::HOLD;const char* reference=nullptr;};
constexpr bool PRESENT(const char* s){return s&&*s;}
constexpr bool SAME(const char* a,const char* b){
 if(!PRESENT(a)||!PRESENT(b))return false;
 while(*a&&*a==*b){++a;++b;}return *a==*b;
}
constexpr bool VERIFIED(EVIDENCE e){return e.status==STATUS::PASS&&PRESENT(e.reference);}
struct QUALIFICATION {
 unsigned points,maximum;
 const char* standard;
 const char* notes;
 EVIDENCE witness;
};
constexpr bool VALID(const QUALIFICATION& q){
 return q.maximum&&q.points<=q.maximum&&PRESENT(q.standard)&&VERIFIED(q.witness);
}
struct FORMAL_EDUCATION {
 EVIDENCE demonstration,correction,standard,continuity,coverage,effectiveness;
 QUALIFICATION qualification;
};
constexpr bool QUALIFIED(const FORMAL_EDUCATION& f){
 return VERIFIED(f.demonstration)&&VERIFIED(f.correction)&&VERIFIED(f.standard)&&
 VERIFIED(f.continuity)&&VERIFIED(f.coverage)&&VERIFIED(f.effectiveness)&&VALID(f.qualification);
}
struct REQUALIFICATION {QUALIFICATION previous,current;};
struct GROWTH_AND_DEVELOPMENT {bool comparable;unsigned improvement,regression;};
constexpr GROWTH_AND_DEVELOPMENT GROWTH(const REQUALIFICATION& r){
 const auto& p=r.previous;const auto& c=r.current;
 if(!VALID(p)||!VALID(c)||p.maximum!=c.maximum||!SAME(p.standard,c.standard))return {};
 return {true,c.points>p.points?c.points-p.points:0u,p.points>c.points?p.points-c.points:0u};
}
constexpr bool MASTERY(GROWTH_AND_DEVELOPMENT g){return g.comparable&&g.improvement>=1u;}
struct PRACTUM {REQUALIFICATION record;EVIDENCE application,reflection;};
constexpr bool CERTIFIED(const PRACTUM& p){
 return VERIFIED(p.application)&&VERIFIED(p.reflection)&&MASTERY(GROWTH(p.record));
}
constexpr SKILL LEARNING(const PRACTUM& p){return CERTIFIED(p)?SKILL::LEARNED:SKILL::DEVELOPING;}
struct RUNG {PRACTUM experience;};
struct LADDER {RUNG rung;const LADDER* previous=nullptr;};
constexpr bool MATCH(const QUALIFICATION& a,const QUALIFICATION& b){
 return VALID(a)&&VALID(b)&&a.points==b.points&&a.maximum==b.maximum&&SAME(a.standard,b.standard)&&SAME(a.witness.reference,b.witness.reference);
}
// Borrowed immutable chain: bounded walk rejects cycles and excess depth.
constexpr bool VERIFY_LADDER(const LADDER* l,const QUALIFICATION& origin,unsigned limit){
 if(!l||!limit)return false;
 while(l&&limit--){
  const auto& p=l->rung.experience;
  if(!CERTIFIED(p))return false;
  if(!l->previous)return MATCH(p.record.previous,origin);
  if(!MATCH(p.record.previous,l->previous->rung.experience.record.current))return false;
  l=l->previous;
 }
 return false;
}
struct STORIED_EDUCATOR {const LADDER* ladder=nullptr;};
struct PiPi {FORMAL_EDUCATION foundational;STORIED_EDUCATOR developmental;};
struct BRACES {PiPi support;EVIDENCE structural_review;};
struct EXMPLARS {const char* source;const char* relevance;};
struct CAPSTONE {
 EVIDENCE application,integration,skill,safety,independent_review;
 const char* qualification_reference;
};
constexpr bool QUALIFIED(const CAPSTONE& c){
 return VERIFIED(c.application)&&VERIFIED(c.integration)&&VERIFIED(c.skill)&&
 VERIFIED(c.safety)&&VERIFIED(c.independent_review)&&PRESENT(c.qualification_reference);
}
struct COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL {BRACES braces;CAPSTONE capstone;};
constexpr bool QUALIFIED(const COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL& m,unsigned limit){
 const auto& p=m.braces.support;
 return QUALIFIED(p.foundational)&&VERIFIED(m.braces.structural_review)&&
 VERIFY_LADDER(p.developmental.ladder,p.foundational.qualification,limit)&&
 QUALIFIED(m.capstone)&&SAME(m.capstone.qualification_reference,
 p.developmental.ladder->rung.experience.record.current.witness.reference);
}
struct QUANGO {const COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL* source;const char* presentation;};
struct EDUCATOR {EVIDENCE facilitation;}; // Role evidence, not a personal credential.
struct MERITOCRACY {bool role_competence, fair_assessment, access_to_opportunity;};
constexpr bool ELIGIBLE(MERITOCRACY m){return m.role_competence&&m.fair_assessment;}
constexpr bool ACCESSIBLE(MERITOCRACY m){return ELIGIBLE(m)&&m.access_to_opportunity;}

// PRIDE recognises a voluntary return after failure, not perfect scores.
enum class RETURN_STATUS {HOLD,RETURNED,PAUSED,WITHDRAWN};
struct PRIDE {
 EVIDENCE attempt,failure,reflection;
 RETURN_STATUS choice=RETURN_STATUS::HOLD;
 EVIDENCE renewed_attempt,balance_review;
};
constexpr bool REFLECTION(const PRIDE& p){
 return VERIFIED(p.attempt)&&p.failure.status==STATUS::FAIL&&
 PRESENT(p.failure.reference)&&VERIFIED(p.reflection)&&
 p.choice==RETURN_STATUS::RETURNED&&VERIFIED(p.renewed_attempt)&&
 !SAME(p.attempt.reference,p.renewed_attempt.reference)&&VERIFIED(p.balance_review);
}
enum class RECOVERY {UNKNOWN,INDEPENDENT,ASSISTED};
struct VALOR {PRIDE pride;RECOVERY recovery=RECOVERY::UNKNOWN;EVIDENCE recovery_witness;};
constexpr bool PROVES(const VALOR& v){
 return REFLECTION(v.pride)&&v.recovery==RECOVERY::INDEPENDENT&&VERIFIED(v.recovery_witness);
}
constexpr bool EARNED(const VALOR& v){return PROVES(v);}
// Project metaphor: SUBJECTS retain agency regardless of outcome or support.
struct SUBJECTS {const char* reference;};
struct BRITISH {SUBJECTS subject;VALOR practice;}; // not nationality
constexpr bool GREAT(const BRITISH& b){return PRESENT(b.subject.reference)&&EARNED(b.practice);}
// JUGGALO is a work coordination witness, not an additional physical hand.
struct JUGGALO {unsigned completed_hands;EVIDENCE continuity;};
constexpr bool JUGGLED(const JUGGALO& j){return j.completed_hands>=3u&&VERIFIED(j.continuity);}

// LOIAG: consolidate review effort without waiving qualification.
struct LOIAG {
 unsigned original_reviews,consolidated_reviews;
 EVIDENCE provenance,coverage,qualification;
};
constexpr bool EFFICIENT(const LOIAG& l){
 return l.consolidated_reviews>0u&&l.consolidated_reviews<l.original_reviews&&
 VERIFIED(l.provenance)&&VERIFIED(l.coverage)&&VERIFIED(l.qualification);
}
}

namespace SWE::EDUCATION::KUMATE {
enum class MODE:unsigned {NORMALCY=0,MIRROR=90,RUGGED=180,FAKE=270};
constexpr bool VALID(MODE s) noexcept {
 return s==MODE::NORMALCY||s==MODE::MIRROR||s==MODE::RUGGED||s==MODE::FAKE;
}
inline constexpr unsigned HANDS=2,MAX_FLIGHT=5,TASKS=15;
enum class PHASE {QUEUED,IN_FLIGHT,COMPLETE,FAILED};
struct TASK {unsigned id;PHASE phase;};
struct SUNDIAL {MODE mode;TASK tasks[TASKS];unsigned capacity;};
constexpr SUNDIAL START(unsigned capacity) noexcept {
 SUNDIAL s{MODE::NORMALCY,{},capacity};
 for(unsigned i=0;i<TASKS;++i)s.tasks[i]={i+1,PHASE::QUEUED};
 return s;
}
constexpr unsigned COUNT(const SUNDIAL& s,PHASE p) noexcept {
 unsigned n=0;for(auto t:s.tasks)if(t.phase==p)++n;return n;
}
constexpr bool VALID(const SUNDIAL& s) noexcept {
 if(!VALID(s.mode)||!s.capacity||s.capacity>MAX_FLIGHT||
 COUNT(s,PHASE::IN_FLIGHT)>s.capacity)return false;
 for(unsigned i=0;i<TASKS;++i){
  const auto t=s.tasks[i];
  if(t.id!=i+1|| (t.phase!=PHASE::QUEUED&&t.phase!=PHASE::IN_FLIGHT&&
 t.phase!=PHASE::COMPLETE&&t.phase!=PHASE::FAILED))return false;
 }
 return true;
}
constexpr bool ROLL(SUNDIAL& s,MODE mode) noexcept {
 if(!VALID(s)||!VALID(mode))return false;
 s.mode=mode;return true;
}
constexpr bool CAPACITY(SUNDIAL& s,unsigned n) noexcept {
 if(!VALID(s)||!n||n>MAX_FLIGHT||n<COUNT(s,PHASE::IN_FLIGHT))return false;
 s.capacity=n;return true;
}
constexpr bool LAUNCH(SUNDIAL& s,unsigned id) noexcept {
 if(!VALID(s)||!id||id>TASKS||COUNT(s,PHASE::IN_FLIGHT)>=s.capacity||
 s.tasks[id-1].phase!=PHASE::QUEUED)return false;
 s.tasks[id-1].phase=PHASE::IN_FLIGHT;return true;
}
constexpr bool LAND(SUNDIAL& s,unsigned id,bool passed) noexcept {
 if(!VALID(s)||!id||id>TASKS||s.tasks[id-1].phase!=PHASE::IN_FLIGHT)return false;
 s.tasks[id-1].phase=passed?PHASE::COMPLETE:PHASE::FAILED;return true;
}
constexpr bool PERFECT_JUGGLE(const SUNDIAL& s) noexcept {
 return VALID(s)&&COUNT(s,PHASE::COMPLETE)==TASKS;
}
}

namespace SWE::EDUCATION::KUMATE {
// Perspective labels, not a hierarchy or an assessment of a person.
struct SUSPENSE {unsigned identity;MODE mode;};
struct SUSPECT {unsigned identity;MODE mode;};
constexpr bool VALID(SUSPENSE s) noexcept {return s.identity!=0&&VALID(s.mode);}
constexpr bool VALID(SUSPECT s) noexcept {return s.identity!=0&&VALID(s.mode);}
constexpr SUSPECT OTHER_VIEW(SUSPENSE s) noexcept {return {s.identity,s.mode};}
constexpr bool ROLL(SUSPENSE& s,MODE m) noexcept {
 if(!VALID(s)||!VALID(m))return false;
 s.mode=m;return true;
}
// An explicit self-owned update; a copied other-view is not an authorization.
constexpr bool ROLL(SUSPENSE& self,SUNDIAL& tasks,MODE m) noexcept {
 if(!VALID(self)||!VALID(tasks)||self.mode!=tasks.mode||!VALID(m))return false;
 self.mode=m;tasks.mode=m;return true;
}
}
