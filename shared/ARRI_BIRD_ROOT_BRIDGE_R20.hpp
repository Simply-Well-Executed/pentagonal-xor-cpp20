/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_BIRD_TWIN_WEIGHT_MAP_R19.hpp"
// Offline structural identity and tag-pair address algebra only.
namespace SWE::ARRI_BIRD_ROOT_BRIDGE_R20 {
namespace B=ARRI_BIRD_TWIN_WEIGHT_MAP_R19;
using U=B::U;
struct Identity {U source{};unsigned canonical{};};
constexpr bool same(Identity a,Identity b) noexcept {
 return a.source==b.source&&a.canonical==b.canonical;
}
struct View {
 Identity identity{};unsigned requested{},physical{},parent=B::none;
 bool map_view{},root{};U absolute_height{};B::I weight{};
};
constexpr bool resolve(const B::Map& m,unsigned index,View& out) noexcept {
 if(!B::valid(m)||index>=m.count)return false;
 const unsigned canonical=index==0?1:index;
 const auto& r=m.record[canonical];
 View z{{m.record[0].source,canonical},index,canonical,r.parent,
 index==0,canonical==1,r.height,r.weight};
 out=z;return true;
}
constexpr bool twin(const B::Map& m,unsigned a,unsigned b) noexcept {
 View x{},y{};
 return resolve(m,a,x)&&resolve(m,b,y)&&!same(x.identity,y.identity)&&
 !x.root&&!y.root&&x.parent==y.parent&&x.absolute_height==y.absolute_height;
}
struct Count {unsigned slots{},identities{},edges{};};
constexpr bool count(const B::Map& m,Count& out) noexcept {
 if(!B::valid(m))return false;
 out={m.count,m.count-1,m.count-2};return true;
}
// The MAP view is not a forwarding edge. Root has no parent.
// Fixed offline tag-pair namespace; no Ethernet stack or MST implementation.
inline constexpr unsigned vid_max=4094,pair_count=vid_max*vid_max;
struct TagPair {unsigned outer{},inner{};};
constexpr bool encode(TagPair v,unsigned& out) noexcept {
 if(!v.outer||v.outer>vid_max||!v.inner||v.inner>vid_max)return false;
 out=(v.outer-1)*vid_max+v.inner-1;return true;
}
constexpr bool decode(unsigned address,TagPair& out) noexcept {
 if(address>=pair_count)return false;
 out={address/vid_max+1,address%vid_max+1};return true;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
