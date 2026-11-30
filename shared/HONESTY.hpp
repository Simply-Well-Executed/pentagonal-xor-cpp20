/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::HONESTY {
enum class STATUS {HOLD,PASS,FAIL};
struct OBSERVATION {
 const char* scope;
 const char* source_revision;
 const char* inspected_revision;
 const char* evidence;
 unsigned expected,inspected,passed,failed;
};
constexpr bool PRESENT(const char* s){return s&&*s;}
constexpr bool SAME(const char* a,const char* b){
 if(!PRESENT(a)||!PRESENT(b))return false;
 while(*a&&*a==*b){++a;++b;}return *a==*b;
}
// VALID establishes consistency, not completeness or truth of supplied evidence.
constexpr bool VALID(const OBSERVATION& o){
 return PRESENT(o.scope)&&PRESENT(o.evidence)&&
 SAME(o.source_revision,o.inspected_revision)&&o.expected&&
 o.inspected<=o.expected&&o.passed<=o.inspected&&
 o.failed<=o.inspected-o.passed;
}
constexpr STATUS REPORT(const OBSERVATION& o){
 if(!VALID(o))return STATUS::HOLD;
 if(o.failed)return STATUS::FAIL;
 if(o.inspected!=o.expected||o.passed!=o.inspected)return STATUS::HOLD;
 return STATUS::PASS;
}
struct HONESTY {
 OBSERVATION observation;
 STATUS claimed;
};
constexpr bool VERIFY(const HONESTY& h){
 return REPORT(h.observation)==h.claimed;
}

// REDUDANTLY (project spelling): classify repeated work, never erase provenance.
enum class REPEAT {HOLD,DISTINCT,REDUNDANT};
struct REDUDANTLY {
 OBSERVATION previous,current;
 const char* previous_method;
 const char* current_method;
 const char* previous_inputs;
 const char* current_inputs;
};
constexpr REPEAT CLASSIFY(const REDUDANTLY& r){
 if(!VALID(r.previous)||!VALID(r.current)||
 !PRESENT(r.previous_method)||!PRESENT(r.current_method)||
 !PRESENT(r.previous_inputs)||!PRESENT(r.current_inputs))return REPEAT::HOLD;
 const auto& p=r.previous;const auto& c=r.current;
 if(!SAME(p.scope,c.scope)||!SAME(p.source_revision,c.source_revision)||
 !SAME(r.previous_method,r.current_method)||!SAME(r.previous_inputs,r.current_inputs)||
 p.expected!=c.expected)return REPEAT::DISTINCT;
 // An incomplete or failed inspection may need repetition.
 if(REPORT(p)!=STATUS::PASS||REPORT(c)!=STATUS::PASS)return REPEAT::HOLD;
 return REPEAT::REDUNDANT;
}
// EFFICIENTLY: measured reduction in comparable work units with preserved evidence.
struct EFFICIENTLY {
 OBSERVATION baseline,current;
 unsigned previous_work,current_work;
 const char* work_unit;
 const char* equivalence_witness;
};
constexpr bool IMPROVED(const EFFICIENTLY& e){
 return REPORT(e.baseline)==STATUS::PASS&&REPORT(e.current)==STATUS::PASS&&
 SAME(e.baseline.scope,e.current.scope)&&
 SAME(e.baseline.source_revision,e.current.source_revision)&&
 e.baseline.expected==e.current.expected&&
 PRESENT(e.work_unit)&&PRESENT(e.equivalence_witness)&&
 e.current_work>0u&&e.current_work<e.previous_work;
}
// PAIN records friction and chosen response; it does not classify a person.
enum class RESPONSE {HOLD,REVIEW,RETRY,REST,STOP};
struct PAIN {
 const char* observation;
 const char* provenance;
 RESPONSE chosen;
};
constexpr bool VALID(const PAIN& p){
 return PRESENT(p.observation)&&PRESENT(p.provenance)&&
 (p.chosen==RESPONSE::REVIEW||p.chosen==RESPONSE::RETRY||
 p.chosen==RESPONSE::REST||p.chosen==RESPONSE::STOP);
}

// PRIVATE: publication is a separate, explicitly authorised decision.
// Metadata only: do not store confidential payloads in this record.
enum class CONSENT {UNSPECIFIED,GRANTED,DENIED,WITHDRAWN};
struct PRIVATE {
 const char* revision=nullptr;
 const char* destination=nullptr;
 CONSENT consent=CONSENT::UNSPECIFIED;
 const char* authorization_reference=nullptr;
};
constexpr bool PUBLISHABLE(const PRIVATE& p,const char* revision,const char* destination){
 return p.consent==CONSENT::GRANTED&&
 PRESENT(p.authorization_reference)&&SAME(p.revision,revision)&&
 SAME(p.destination,destination);
}
}
