/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::LAMBOSIS {
using U64=unsigned long long;
enum class DOMAIN:unsigned char{PHYSICS,GEOMETRY,MEASUREMENT,BIOLOGY,RESPIRATION,OBSERVATION,OCEANSTREAM};
enum class STATE:unsigned char{UNOBSERVED,WITHIN_TOLERANCE,OUTSIDE_TOLERANCE,CONTRADICTION};
enum class PHASE:unsigned char{THEORY,ALONZ,PRACTUM,OBSERVATION};
struct MODEL{DOMAIN domain{};U64 identity{};const char* path{};};
constexpr bool VALID(MODEL m) noexcept{return static_cast<unsigned>(m.domain)<7&&m.identity&&m.path&&m.path[0];}
struct ANCHOR{DOMAIN domain{};U64 model{},claim{},limitation{},revision{},protocol{},source_receipt{},alonz_receipt{};PHASE phase{};};
constexpr bool BOUND(MODEL m,const ANCHOR& a) noexcept{return VALID(m)&&m.domain==a.domain&&m.identity==a.model&&a.claim&&a.limitation&&a.revision&&a.protocol&&a.source_receipt;}
constexpr bool PRACTUM_REVIEWABLE(MODEL m,const ANCHOR& a) noexcept{return BOUND(m,a)&&a.alonz_receipt&&a.phase==PHASE::ALONZ;}
struct LAMBDA{ANCHOR anchor{};U64 observation_receipt{},calibration_receipt{},unit{},observation{},uncertainty{},tolerance{};};
struct WITNESS{MODEL model{};LAMBDA original{};STATE state{};};
// Nonnegative deviation and upper-bound tolerance, in one declared unit.
// No statistical independence, authentication, physical law or execution authority inferred.
constexpr WITNESS INSPECT(MODEL m,const LAMBDA& l) noexcept{
 WITNESS w{m,l,STATE::UNOBSERVED};
 if(!VALID(m)||m.domain!=l.anchor.domain||m.identity!=l.anchor.model){w.state=STATE::CONTRADICTION;return w;}
 if(!BOUND(m,l.anchor)||!l.anchor.alonz_receipt||l.anchor.phase!=PHASE::OBSERVATION||!l.observation_receipt||!l.calibration_receipt||!l.unit)return w;
 w.state=l.observation>l.tolerance||l.uncertainty>l.tolerance-l.observation?STATE::OUTSIDE_TOLERANCE:STATE::WITHIN_TOLERANCE;return w;
}
constexpr WITNESS PROJECT(MODEL m,const LAMBDA& l,bool source_consistent) noexcept{
 auto w=INSPECT(m,l);if(!source_consistent)w.state=STATE::CONTRADICTION;return w;
}
// A source consistency check is not an independently observed tolerance.
inline constexpr bool THEORY_EQUALS_EVIDENCE=false,OPTIMIZATION_PRECEDES_OBSERVATION=false,ESTABLISHES_PATENT_RIGHTS=false,ESTABLISHES_COPYRIGHT_OWNERSHIP=false,RELEASE_AUTHORIZED=false;
constexpr bool REGRESSION() noexcept{
 constexpr MODEL m{DOMAIN::PHYSICS,1,"fixture"};LAMBDA l{{DOMAIN::PHYSICS,1,1,1,1,1,1,1,PHASE::ALONZ},1,1,1,8,2,10};
 if(!PRACTUM_REVIEWABLE(m,l.anchor)||INSPECT(m,l).state!=STATE::UNOBSERVED)return false;
 l.anchor.phase=PHASE::OBSERVATION;if(INSPECT(m,l).state!=STATE::WITHIN_TOLERANCE)return false;
 l.uncertainty=3;if(INSPECT(m,l).state!=STATE::OUTSIDE_TOLERANCE)return false;
 l.observation=~U64{0};l.tolerance=~U64{0};l.uncertainty=1;if(INSPECT(m,l).state!=STATE::OUTSIDE_TOLERANCE)return false;
 l.anchor.model=2;return INSPECT(m,l).state==STATE::CONTRADICTION;
}
static_assert(REGRESSION());
}
