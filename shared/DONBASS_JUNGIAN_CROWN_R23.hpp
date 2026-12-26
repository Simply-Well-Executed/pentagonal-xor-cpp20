/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "JUNGIAN_ROOF.hpp"
#include "DONBASS_REASONABLE_VISTA_R22.hpp"
// CROWN is an optional logical presentation composition, not governance.
namespace SWE::DONBASS::BUF33::CROWN_R23 {
namespace V=::SWE::DONBASS::BUF33::VISTA_R22;
namespace R=::SWE::psychology::roof;
using U=V::U;
using ROOF=R::ROOF<U,U,U,U>;
struct CROWN {
 ROOF roof{};
 V::NESTED vistas{};
 V::J::JEWLA reasonable{};
 U avatar_label{}; // caller-chosen display reference, not a person identity
 bool mounted{};
};
struct REPORT {
 V::REPORT witnesses{};
 bool presented{};
};
constexpr bool inspect(const CROWN& c,REPORT& out) noexcept {
 if(!c.avatar_label||!V::J::consistent(c.reasonable))return false;
 REPORT r{};
 if(!V::evaluate(c.vistas,c.reasonable,r.witnesses))return false;
 r.presented=c.mounted;
 out=r;return true;
}
// A well-formed UNKNOWN witness grid may be displayed, never promoted.
constexpr bool mount(const ROOF& roof,const V::NESTED& vistas,
 const V::J::JEWLA& reasonable,U avatar_label,bool chosen,CROWN& out) noexcept {
 if(!chosen)return false;
 CROWN c{roof,vistas,reasonable,avatar_label,true};
 REPORT r{};
 if(!inspect(c,r))return false;
 out=c;return true;
}
constexpr bool dismount(CROWN& c) noexcept {
 REPORT r{};
 if(!c.mounted||!inspect(c,r))return false;
 c.mounted=false;return true;
}
constexpr bool remount(CROWN& c,bool chosen) noexcept {
 REPORT r{};
 if(!chosen||c.mounted||!inspect(c,r))return false;
 c.mounted=true;return true;
}
// Only the optional roof presentation angle changes, not ZED or VISTA.
constexpr bool rotate_display(CROWN& c,int delta) noexcept {
 REPORT r{};
 if(!c.mounted||!inspect(c,r))return false;
 c.roof.axis=R::ROTATE(c.roof.axis,delta);return true;
}
inline constexpr unsigned OUTER_STONES=5,FACETS_PER_STONE=5;
inline constexpr unsigned WITNESS_POSITIONS=OUTER_STONES*FACETS_PER_STONE;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
static_assert(WITNESS_POSITIONS==25&&ROOF::TOTAL_WEIGHT==4);
}
