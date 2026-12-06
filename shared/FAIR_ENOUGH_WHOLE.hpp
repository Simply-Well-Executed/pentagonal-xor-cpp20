/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "WHOLE.hpp"
#include "XAND.hpp"
#include "INTEGRITY.hpp"
#include "SCAFFOLD.hpp"
#include "alonz_acorn_tree.hpp"
namespace SWE::FAIR_ENOUGH {
namespace W=::SWE::WHOLE;
namespace I=::swe::integrity;
namespace D=::swe::dektana_custody;
namespace S=::SWE::scaffold;
namespace A=::swe::alonz;
inline constexpr W::U REQUIRED=255;
enum class AXIS:unsigned {HUMANISM,INTEGRITY,EVIDENCE,PROPORTION,AGENCY,ENVIRONMENT,CORRECTION,NONCOERCION};
struct GAEA {D::KEY key;W::MASK observations;W::U receipt;};
struct REPORT {W::STATE conditions;I::STATE integrity;S::STATUS scaffold;A::Verdict alonz;bool scoped,review_ready;};
constexpr REPORT REVIEW(GAEA g,const I::WITNESS& i,const S::MODULE& m,S::U demonstrated,const unsigned char* core,const unsigned char* shell,W::U length,A::Witness jig) noexcept {
 const auto ir=I::INSPECT(i);
 const auto sr=S::REVIEW(m,demonstrated);
 const auto ar=A::inspect(core,shell,length,jig);
 const bool scoped=g.receipt&&D::MATCH(g.key,i.observation_key)&&g.key.candidate==m.claim_id&&g.key.baseline==m.revision_id&&g.key.scope==m.protocol_id;
 const auto state=g.observations.required==REQUIRED?W::RECONCILE(g.observations):W::STATE::INVALID;
 // Scope mapping is proposed, ALONZ bytes have no authenticated key.
 // Never promote a composite review to release without independent binding.
 return {state,ir.state,sr.status,ar,scoped,false};
}
inline constexpr bool INVISIBLE_SURVEILLANCE=true;
inline constexpr bool WEALTH_ENSHRODES_VICTORY=true;
inline constexpr bool PARTISAN_PREFERENCE_IT_HAPPENS=true;
inline constexpr bool DEFAULT_JUDGMENT=true;
// Existence predicates above are not authorizations or universal claims.
inline constexpr bool AUTOMATIC_ACTION=false;
static_assert(W::QUALIFY({REQUIRED,REQUIRED,REQUIRED}));
static_assert(!W::QUALIFY({REQUIRED,0,0}));
static_assert(!AUTOMATIC_ACTION);
}
