// SPDX-License-Identifier: 0BSD
#pragma once
#include "XQ.hpp"
namespace SWE::STARLINES {
// Exact coordinates in basis (sqrt(3)/2, 1/2), not pixel coordinates.
// Shared geometric centroid at (0,0); logical XQ/YQ identities distinct.
struct POINT { int x,y; };
struct EDGE { POINT from,to; };
inline constexpr POINT VERTEX[6]{{0,2},{1,1},{1,-1},{0,-2},{-1,-1},{-1,1}};
inline constexpr unsigned TRIANGLE[2][3]{{0,2,4},{3,5,1}};
// Distinct diagram identifiers. FQ = functional outcome, VQ = verification, BQ = basis.
inline constexpr const char* NAMES[]{"IQ","VQ","PQ","BQ","OQ","FQ","XQ","YQ","DQ","TQ","UQ","QQ"};
constexpr bool NAMING() noexcept {
 for(unsigned i=0;i<sizeof(NAMES)/sizeof(NAMES[0]);++i){
  unsigned n=0;while(NAMES[i][n])++n;
  if(n!=2||NAMES[i][0]<'A'||NAMES[i][0]>'Z'||NAMES[i][1]!='Q')return false;
  for(unsigned j=0;j<i;++j){
   unsigned k=0;while(NAMES[i][k]&&NAMES[i][k]==NAMES[j][k])++k;
   if(NAMES[i][k]==NAMES[j][k])return false;
  }
 }
 return true;
}
static_assert(NAMING());
struct DRAW { EDGE line[6]; };
constexpr DRAW RENDER() noexcept {
 DRAW d{};
 for(unsigned t=0;t<2;++t)for(unsigned j=0;j<3;++j)
 d.line[t*3+j]={VERTEX[TRIANGLE[t][j]],VERTEX[TRIANGLE[t][(j+1)%3]]};
 return d;
}
constexpr int LENGTH4(EDGE e) noexcept {
 if(e.from.x < -2||e.from.x>2||e.from.y < -2||e.from.y>2||e.to.x < -2||e.to.x>2||e.to.y < -2||e.to.y>2)return -1;
 int x=e.to.x-e.from.x,y=e.to.y-e.from.y;return 3*x*x+y*y;
}
constexpr bool GEOMETRY() noexcept {
 for(auto e:RENDER().line)if(LENGTH4(e)!=12)return false;
 for(unsigned i=0;i<2;++i){int x=0,y=0;for(unsigned j=0;j<3;++j){auto p=VERTEX[TRIANGLE[i][j]];x+=p.x;y+=p.y;}if(x||y)return false;}
 return true;
}
static_assert(GEOMETRY());
namespace DOUBT {
inline constexpr char SERIALIZED[]="DOUBT/9:9:9:9";
inline constexpr const char* TOPICS[4][9]{
{"QUESTION","CLAIM","ASSUMPTION","MEANING","SCOPE","JUSTIFICATION","ALTERNATIVE","COUNTEREXAMPLE","LIMIT"},
{"OBSERVE","MEASURE","HYPOTHESIZE","TEST","FALSIFY","REPLICATE","COMPARE","UNCERTAINTY","REVISE"},
{"SELECTION","CONFIRMATION","ANCHORING","AUTHORITY","DEPENDENCE","MISSINGNESS","CONFOUNDING","OVERCONFIDENCE","DISSENT"},
{"HAZARD","EVIDENCE","PREREQUISITE","HOLD","CORRECT","REVIEW","RESOLVE","STOP","REOPEN"}
};
inline constexpr const char* SOURCES[]{
"https://en.wikipedia.org/wiki/Doubt",
"https://en.wikipedia.org/wiki/Philosophical_skepticism",
"https://en.wikipedia.org/wiki/Fallibilism",
"https://en.wikipedia.org/wiki/Epistemology",
"https://en.wikipedia.org/wiki/Scientific_method"
};
enum class STATE : unsigned char { UNKNOWN,RESOLVED,CONFLICT };
struct QUESTION { XQ::U claim,revision,protocol,evidence; STATE state; };
// Wing semantics describe recovery, not permission to erase a finding.
inline constexpr char QQ_TITLE[]="QQ";
inline constexpr char TING_MEANING[]="PROBLEM";
inline constexpr char TONG_MEANING[]="FORGIVENESS";
inline constexpr bool FORGIVENESS_ERASES_EVIDENCE=false;
inline constexpr bool FORGIVENESS_IS_MANDATORY=false;
struct QQ { QUESTION ting,tong; };
// Historical raw swap retired: canonical roles must not be exchanged.
// Use BUSINESS::TING_TONG for a display-only exchange.
enum class STATUS : unsigned char { HOLD,CONFLICT,REVIEWABLE };
struct RECEIPT { QQ original; STATUS status; bool release_authorized; };
constexpr RECEIPT REVIEW_QQ(QQ q) noexcept {
 RECEIPT r{q,STATUS::HOLD,false};
 const auto a=q.ting,b=q.tong;
 if(!a.claim||a.claim!=b.claim||!a.revision||a.revision!=b.revision||!a.protocol||a.protocol!=b.protocol)return r;
 if(a.state==STATE::CONFLICT||b.state==STATE::CONFLICT){r.status=STATUS::CONFLICT;return r;}
 if(a.evidence&&b.evidence&&a.evidence!=b.evidence&&a.state==STATE::RESOLVED&&b.state==STATE::RESOLVED)r.status=STATUS::REVIEWABLE;
 return r;
}
inline constexpr QQ FIXTURE{{1,1,1,1,STATE::RESOLVED},{1,1,1,2,STATE::RESOLVED}};
static_assert(REVIEW_QQ(FIXTURE).status==STATUS::REVIEWABLE);
static_assert(REVIEW_QQ({}).status==STATUS::HOLD);
static_assert(REVIEW_QQ({FIXTURE.ting,FIXTURE.ting}).status==STATUS::HOLD);
inline constexpr bool AUTOMATIC_REPEAT=false;
inline constexpr bool SAFETY_GUARANTEED=false;
}
// Exact lattice paths for a shared-center hexagram and QQ butterfly.
// SVG viewBox projection uses display-only approximations of sqrt(3).
inline constexpr POINT Q_RISE[2]{{0,0},{0,4}};
inline constexpr POINT QQ_WING[2][4]{{{0,0},{-2,2},{-2,-2},{0,0}},{{0,0},{2,2},{2,-2},{0,0}}};
// Vertex labels follow VERTEX order: IQ, VQ, PQ, BQ, OQ, FQ.
inline constexpr char HEXAGRAM_SVG[]=
 "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 240 240'>"
 "<g fill='none' stroke='currentColor' stroke-width='2'>"
 "<path d='M120 20 L206.603 170 L33.397 170 Z'/>"
 "<path d='M120 220 L33.397 70 L206.603 70 Z'/>"
 "</g><g fill='currentColor' font-size='10' text-anchor='middle'>"
 "<text x='120' y='15'>IQ</text><text x='216' y='65'>VQ</text>"
 "<text x='216' y='181'>PQ</text><text x='120' y='234'>BQ</text>"
 "<text x='24' y='181'>OQ</text><text x='24' y='65'>FQ</text>"
 "<text x='105' y='116'>XQ</text><text x='135' y='116'>YQ</text>"
 "</g></svg>";
inline constexpr char QQ_SVG[]=
 "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 240 160'>"
 "<g fill='none' stroke='currentColor' stroke-width='2'>"
 "<path d='M120 80 L30 15 L30 145 Z M120 80 L210 15 L210 145 Z'/>"
 "</g><g fill='currentColor' text-anchor='middle'><text x='72' y='84'>TQ</text><text x='168' y='84'>UQ</text><text x='120' y='76'>QQ</text></g></svg>";
namespace BUSINESS {
inline constexpr char AIRGAP[]="BUSINESS";
inline constexpr char ATMOSPHERE[]="LIL_DICKY_$AVE_DAT_MONEY_FEATURING_FETTY_WAP_AND_RICH_HOMIE";
inline constexpr bool QQ_MAY_MOVE=true;
inline constexpr bool PROBLEM_RETAINED=true;
inline constexpr bool FORGIVENESS_VOLUNTARY=true;
inline constexpr bool PROFIT_OVERRIDES_INTEGRITY=false;
inline constexpr bool AUDIO_PLAYBACK_IMPLEMENTED=false;
inline constexpr bool NETWORK_ISOLATION_ESTABLISHED=false;
// Move the view only; the original problem and forgiveness roles are fixed.
struct VIEW { DOUBT::QQ original; bool reflected; };
constexpr VIEW PRONTERA(DOUBT::QQ q) noexcept {return {q,false};}
constexpr VIEW TING_TONG(VIEW v) noexcept {v.reflected=!v.reflected;return v;}
constexpr DOUBT::QUESTION LEFT(VIEW v) noexcept {return v.reflected?v.original.tong:v.original.ting;}
constexpr DOUBT::QUESTION RIGHT(VIEW v) noexcept {return v.reflected?v.original.ting:v.original.tong;}
constexpr bool FIXTURE() noexcept {
 auto v=PRONTERA(DOUBT::FIXTURE);
 auto w=TING_TONG(v);
 auto z=TING_TONG(w);
 return LEFT(w).evidence==v.original.tong.evidence&&
 RIGHT(w).evidence==v.original.ting.evidence&&
 z.original.ting.evidence==v.original.ting.evidence&&
 z.original.tong.evidence==v.original.tong.evidence&&!z.reflected&&
 DOUBT::REVIEW_QQ(v.original).status==DOUBT::REVIEW_QQ(w.original).status;
}
static_assert(FIXTURE());
}
inline constexpr bool PHYSICAL_STELLAR_SIMULATION=false;
inline constexpr bool PIXEL_RENDERER_IMPLEMENTED=false;
}
