/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "HUMAN_WELFARE.hpp"
namespace SWE::LEGAL_PROSPECTIVE {
using U64=::SWE::HUMAN_WELFARE::U64;
namespace EQ=::swe::mathematical_models::EQUILIBIRIUM::POLICY;
inline constexpr unsigned DIMENSIONS=4,ORDER=9,CAPACITY=81;
static_assert(EQ::ordinary(DIMENSIONS));
struct COORDINATE {unsigned volume,plane;};
constexpr bool VALID(COORDINATE x) noexcept {return x.volume<ORDER&&x.plane<ORDER;}
constexpr unsigned ADDRESS(COORDINATE x) noexcept {return VALID(x)?x.volume*ORDER+x.plane:CAPACITY;}
constexpr COORDINATE COORD(unsigned address) noexcept {return address<CAPACITY?COORDINATE{address/ORDER,address%ORDER}:COORDINATE{ORDER,ORDER};}
constexpr COORDINATE MIRROR(COORDINATE x) noexcept {return VALID(x)?COORDINATE{ORDER-1-x.volume,ORDER-1-x.plane}:COORDINATE{ORDER,ORDER};}
constexpr bool MATCH(COORDINATE a,COORDINATE b) noexcept {return VALID(a)&&VALID(b)&&a.volume==b.volume&&a.plane==b.plane;}
constexpr bool THROW_CATCH(COORDINATE x) noexcept {return MATCH(x,MIRROR(MIRROR(x)));}
namespace USTITLECODE {
// Project-local Roman volume and parenthesized Roman clause, not a full USC parser.
inline constexpr const char* ROMAN[ORDER]={"I","II","III","IV","V","VI","VII","VIII","IX"};
inline constexpr const char* CLAUSE[ORDER]={"i","ii","iii","iv","v","vi","vii","viii","ix"};
struct DESIGNATION {char text[11];unsigned length;bool valid;};
constexpr DESIGNATION FORMAT(COORDINATE x) noexcept {
 DESIGNATION r{};if(!VALID(x))return r;
 for(unsigned i=0;ROMAN[x.volume][i];++i)r.text[r.length++]=ROMAN[x.volume][i];
 r.text[r.length++]='(';
 for(unsigned i=0;CLAUSE[x.plane][i];++i)r.text[r.length++]=CLAUSE[x.plane][i];
 r.text[r.length++]=')';r.valid=true;return r;
}
constexpr COORDINATE PARSE(const DESIGNATION& d) noexcept {
 if(!d.valid||d.length>10||d.text[d.length]!=0)return {ORDER,ORDER};
 for(unsigned a=0;a<CAPACITY;++a){
  const auto c=COORD(a);const auto f=FORMAT(c);
  if(f.length!=d.length)continue;
  bool same=true;for(unsigned i=0;i<d.length;++i)if(f.text[i]!=d.text[i])same=false;
  if(same)return c;
 }
 return {ORDER,ORDER};
}
}
namespace NEUTRAL_PERSPECTIVE {
struct RATIO {U64 numerator,denominator;bool valid;};
constexpr RATIO INVERSE_SQUARE(U64 distance) noexcept {
 constexpr U64 max=~U64{0};
 if(distance&&distance>(max-1)/distance)return {};
 return {1,1+distance*distance,true};
}
// Distances are qualified question differences, never personal identity or authority rank.
struct QUESTION_DISTANCE {U64 distance,protocol,review_receipt;bool reviewed;};
constexpr RATIO WEIGHT(QUESTION_DISTANCE x) noexcept {
 return x.protocol&&x.review_receipt&&x.reviewed?INVERSE_SQUARE(x.distance):RATIO{};
}
}
enum class STATE:unsigned char {INVALID,HOLD,COMPLETE};
struct PLANE {U64 question,resolution,applicable_authority,provenance_receipt,review_receipt;bool present;};
struct VOLUME {PLANE planes[ORDER];};
struct STACK {VOLUME volumes[ORDER];};
// The provenance receipt is an opaque link to separately retained source identity.
struct WITNESS {unsigned occupied,qualified,missing;STATE state;bool automatic_adjudication;};
constexpr bool EMPTY(PLANE p) noexcept {return !p.question&&!p.resolution&&!p.applicable_authority&&!p.provenance_receipt&&!p.review_receipt&&!p.present;}
constexpr bool QUALIFIED(PLANE p) noexcept {return p.present&&p.question&&p.resolution&&p.applicable_authority&&p.provenance_receipt&&p.review_receipt&&p.review_receipt!=p.provenance_receipt;}
constexpr const PLANE* AT(const STACK& s,COORDINATE x) noexcept {return VALID(x)?&s.volumes[x.volume].planes[x.plane]:nullptr;}
constexpr const PLANE* AT(const STACK&&,COORDINATE) noexcept=delete;
constexpr WITNESS INSPECT(const STACK& s,bool reverse=false) noexcept {
 WITNESS r{};
 for(unsigned i=0;i<CAPACITY;++i){
  const auto x=COORD(i);const auto p=*AT(s,reverse?MIRROR(x):x);
  if(!p.present){if(!EMPTY(p))return {};continue;}
  if(!p.question||!p.provenance_receipt)return {};
  // Reject reused record receipts; source identity itself is not inferred from receipt.
  for(unsigned j=0;j<i;++j){const auto y=COORD(j);const auto q=*AT(s,reverse?MIRROR(y):y);if(q.present&&q.provenance_receipt==p.provenance_receipt)return {};}
  ++r.occupied;if(QUALIFIED(p))++r.qualified;
 }
 r.missing=CAPACITY-r.occupied;r.state=r.qualified==CAPACITY?STATE::COMPLETE:STATE::HOLD;
 return r;
}
inline constexpr bool IDENTITY_DETERMINES_AUTHORITY=false,MIRROR_MUTATES_EVIDENCE=false,AUTOMATIC_ADJUDICATION=false,NATIVE_QUALIFIED=false;
constexpr bool LP01() noexcept {for(unsigned i=0;i<CAPACITY;++i)if(ADDRESS(COORD(i))!=i||!EQ::ordinary(DIMENSIONS))return false;return true;}
constexpr bool LP02() noexcept {for(unsigned i=0;i<CAPACITY;++i)if(!THROW_CATCH(COORD(i))||ADDRESS(MIRROR(COORD(i)))!=CAPACITY-1-i)return false;return MATCH(MIRROR({4,4}),{4,4});}
constexpr bool LP03() noexcept {for(unsigned i=0;i<CAPACITY;++i)if(!MATCH(COORD(i),USTITLECODE::PARSE(USTITLECODE::FORMAT(COORD(i)))))return false;return true;}
constexpr bool LP04() noexcept {auto d=USTITLECODE::FORMAT({3,5});return d.length==6&&d.text[0]=='I'&&d.text[1]=='V'&&d.text[3]=='v'&&d.text[4]=='i'&&!VALID(USTITLECODE::PARSE({"IIII(i)",7,true}))&&!VALID(COORD(81))&&ADDRESS({9,0})==81&&!VALID(MIRROR({0,9}));}
constexpr bool LP05() noexcept {using namespace NEUTRAL_PERSPECTIVE;for(U64 d=0;d<9;++d){auto r=INVERSE_SQUARE(d);if(!r.valid||r.numerator!=1||r.denominator!=1+d*d)return false;}return !WEIGHT({3,0,1,true}).valid&&WEIGHT({3,1,2,true}).denominator==10;}
constexpr bool LP06() noexcept {using namespace NEUTRAL_PERSPECTIVE;constexpr U64 d=4294967295ULL;return INVERSE_SQUARE(d).valid&&!INVERSE_SQUARE(d+1).valid&&!INVERSE_SQUARE(~U64{0}).valid;}
constexpr bool LP07() noexcept {STACK s{};auto a=INSPECT(s);s.volumes[0].planes[0]={1,0,0,2,0,true};auto b=INSPECT(s);return a.state==STATE::HOLD&&a.missing==81&&b.state==STATE::HOLD&&b.occupied==1&&b.qualified==0&&b.missing==80;}
constexpr bool LP08() noexcept {STACK s{};s.volumes[0].planes[0]={1,2,3,4,5,true};s.volumes[8].planes[8]={1,2,3,4,6,true};if(INSPECT(s).state!=STATE::INVALID)return false;s.volumes[8].planes[8]={1,2,3,7,8,true};auto a=INSPECT(s),b=INSPECT(s,true);return a.state==STATE::HOLD&&a.qualified==2&&b.qualified==a.qualified&&AT(s,{0,0})->provenance_receipt==4;}
constexpr bool LP09() noexcept {STACK s{};for(unsigned i=0;i<CAPACITY;++i){auto x=COORD(i);s.volumes[x.volume].planes[x.plane]={1,2,3,i+10u,i+100u,true};}auto a=INSPECT(s),b=INSPECT(s,true);return a.state==STATE::COMPLETE&&b.state==STATE::COMPLETE&&a.qualified==81&&b.qualified==81&&!a.automatic_adjudication&&!AUTOMATIC_ADJUDICATION&&!IDENTITY_DETERMINES_AUTHORITY;}
static_assert(LP01());static_assert(LP02());static_assert(LP03());
static_assert(LP04());static_assert(LP05());static_assert(LP06());
static_assert(LP07());static_assert(LP08());static_assert(LP09());
}
