/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_XXFOLD_R05.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_EGYPTIAN_HAIRCUT_R06 {
namespace X=SOLDAT_XXFOLD_R05;
inline constexpr unsigned base_count=9,extension_count=4,slot_count=13;
inline constexpr unsigned D_slot=3,J_slot=8;
inline constexpr int nine_anchor=9,increment=4;
inline constexpr unsigned crown_mask=0x1fffu;
static_assert(X::alphabet[D_slot]=='D'&&X::alphabet[J_slot]=='J');
struct Fold {
 int moving{},anchor{},offset{};
};
struct Receipt {
 X::Frame source{};
 Fold first{},second{};
 int slot[slot_count]{};
 unsigned mask{};
};
constexpr bool same(const Fold& a,const Fold& b) noexcept {
 return a.moving==b.moving&&a.anchor==b.anchor&&a.offset==b.offset;
}
constexpr bool same(const Receipt& a,const Receipt& b) noexcept {
 if(!X::same(a.source,b.source)||!same(a.first,b.first)||!same(a.second,b.second)||a.mask!=b.mask)return false;
 for(unsigned k=0;k<slot_count;++k)if(a.slot[k]!=b.slot[k])return false;
 return true;
}
// Stage 1: J onto the D anchor, retaining both signed source values.
// Stage 2: D+4 onto the literal 9 anchor, not the current J lane.
// Stage 3: CROWN presses the fixed 13-slot schema without clipping payloads.
// All four extra coordinates are derived witnesses, not independent axes.
constexpr bool press(const X::Frame& source,Receipt& out) noexcept {
 if(!X::valid(source))return false;
 Receipt r{};r.source=source;
 const int d=source.lane[D_slot],j=source.lane[J_slot];
 r.first={j,d,j-d};
 r.second={d+increment,nine_anchor,d+increment-nine_anchor};
 for(unsigned k=0;k<base_count;++k)r.slot[k]=source.lane[k];
 r.slot[9]=r.first.offset;
 r.slot[10]=j-nine_anchor;
 r.slot[11]=r.second.moving;
 r.slot[12]=r.second.offset;
 r.mask=crown_mask;
 out=r;return true;
}
// Independent structural constraints, rather than calling press again.
// The fixed mask describes presence, not positivity or physical containment.
constexpr bool audit(const Receipt& r) noexcept {
 if(r.mask!=crown_mask||!X::valid(r.source))return false;
 for(unsigned k=0;k<base_count;++k)if(r.slot[k]!=r.source.lane[k])return false;
 const int d=r.source.lane[D_slot],j=r.source.lane[J_slot];
 if(r.first.moving!=j||r.first.anchor!=d||r.second.anchor!=nine_anchor)return false;
 if(r.second.moving!=d+increment)return false;
 if(r.first.offset!=j-d||r.second.offset!=d+increment-nine_anchor)return false;
 return r.slot[9]==j-d&&r.slot[10]==j-nine_anchor&&
        r.slot[11]==d+increment&&r.slot[12]==d+increment-nine_anchor;
}
constexpr bool unpress(const Receipt& r,X::Frame& out) noexcept {
 if(!audit(r))return false;
 X::Frame f{};for(unsigned k=0;k<base_count;++k)f.lane[k]=r.slot[k];
 out=f;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
