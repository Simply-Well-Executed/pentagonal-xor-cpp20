// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::LITERACY {
using U=unsigned long long;
static_assert(sizeof(U)==8);
enum class STATUS:unsigned { HOLD=1,REJECTED,READY,OVER_BUDGET };
enum class SKILL:unsigned { READING=1,COMPREHENSION,INTERPRETATION,COMPOSITION,GRAMMAR,PROOFING,CONCISE };
enum class EVIDENCE:unsigned { UNKNOWN=1,SUPPORTED,CONTRADICTED };
enum class CLASSIFICATION:unsigned { FACT=1,INFERENCE,OPINION,EMOTION,REQUEST,QUOTATION };
enum class DEFECT:unsigned { NONE,REDUNDANCY,AMBIGUITY,UNSUPPORTED_ASSERTION,CONTRADICTION,IRRELEVANCE,SENSITIVE_DISCLOSURE,MEANING_LOSS,MISSING_ACTION,INCORRECT_AUTHORITY };
inline constexpr unsigned CAPACITY=4096;
struct TEXT { unsigned char bytes[CAPACITY]{};unsigned size{}; };
constexpr bool VALID(const TEXT& t) noexcept {return t.size<=CAPACITY;}
constexpr bool SAME(const TEXT& a,const TEXT& b) noexcept {
 if(!VALID(a)||!VALID(b)||a.size!=b.size)return false;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
struct DIGEST { unsigned char bytes[32]{}; };
struct SOURCE { U document{},revision{},receipt{};DIGEST digest{}; };
constexpr bool VALID(const SOURCE& s) noexcept{return s.document&&s.revision&&s.receipt;}
struct SPAN {unsigned begin{},length{};};
constexpr bool VALID(SPAN s,const TEXT& t) noexcept {
 return VALID(t)&&s.length&&s.begin<=t.size&&s.length<=t.size-s.begin;
}
namespace SILVERHAND {
struct BRIEFCASE {SOURCE source{};TEXT original{};};
constexpr bool VALID(const BRIEFCASE& b) noexcept{return LITERACY::VALID(b.source)&&LITERACY::VALID(b.original);}
}
namespace COMPREHENSION {
struct CLAIM {
 U identity{},source_receipt{};SPAN location{};
 CLASSIFICATION classification=CLASSIFICATION::INFERENCE;
 EVIDENCE support=EVIDENCE::UNKNOWN;bool essential=true;
};
}
namespace PROOFING {
struct FINDING {U claim{};DEFECT defect=DEFECT::NONE;SPAN location{};bool awaits_review=true;};
enum class DIMENSION:unsigned {PURPOSE=1,FACT,EVIDENCE,REQUEST,DEADLINE};
struct PENTAGON {
 EVIDENCE purpose=EVIDENCE::UNKNOWN,fact=EVIDENCE::UNKNOWN,evidence=EVIDENCE::UNKNOWN,
 request=EVIDENCE::UNKNOWN,deadline=EVIDENCE::UNKNOWN;
};
constexpr STATUS QUALIFY(const PENTAGON& p) noexcept {
 bool pending=false;
 const EVIDENCE states[5]={p.purpose,p.fact,p.evidence,p.request,p.deadline};
 for(auto s:states){
  if(s==EVIDENCE::CONTRADICTED)return STATUS::REJECTED;
  if(s==EVIDENCE::UNKNOWN)pending=true;
  else if(s!=EVIDENCE::SUPPORTED)return STATUS::REJECTED;
 }
 return pending?STATUS::HOLD:STATUS::READY;
}
}
namespace PROVENANCE {
struct REVISION {
 SOURCE original{},successor{};U editor{},previous_receipt{};
 bool awaits_semantic_review=true,awaits_author_approval=true;
};
constexpr bool VALID(const REVISION& r) noexcept {
 return LITERACY::VALID(r.original)&&LITERACY::VALID(r.successor)&&
 r.original.document==r.successor.document&&r.successor.revision>r.original.revision&&
 r.successor.receipt!=r.original.receipt&&r.previous_receipt==r.original.receipt&&r.editor;
}
}
namespace SILVERTONGUE {
struct REVIEW {
 PROOFING::PENTAGON dimensions{};PROVENANCE::REVISION provenance{};
 EVIDENCE meaning=EVIDENCE::UNKNOWN,no_new_assertions=EVIDENCE::UNKNOWN;
 unsigned unresolved_findings{};
 STATUS budget=STATUS::HOLD;
};
constexpr STATUS QUALIFY(const REVIEW& r) noexcept {
 auto p=PROOFING::QUALIFY(r.dimensions);
 const EVIDENCE semantic[2]={r.meaning,r.no_new_assertions};
 bool pending=false;
 for(auto s:semantic){
  if(s==EVIDENCE::CONTRADICTED)return STATUS::REJECTED;
  if(s==EVIDENCE::UNKNOWN)pending=true;
  else if(s!=EVIDENCE::SUPPORTED)return STATUS::REJECTED;
 }
 if(p==STATUS::REJECTED||!PROVENANCE::VALID(r.provenance)||r.budget==STATUS::REJECTED)
  return STATUS::REJECTED;
 if(r.budget!=STATUS::READY&&r.budget!=STATUS::HOLD&&r.budget!=STATUS::OVER_BUDGET)
  return STATUS::REJECTED;
 if(pending||p==STATUS::HOLD||r.budget!=STATUS::READY||r.unresolved_findings||
 r.provenance.awaits_semantic_review||r.provenance.awaits_author_approval)return STATUS::HOLD;
 return STATUS::READY;
}
}
}
