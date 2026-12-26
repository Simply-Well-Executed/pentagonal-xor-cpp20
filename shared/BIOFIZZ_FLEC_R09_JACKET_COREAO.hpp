/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_QUBIC_TENURE_V02.hpp"
// COREAO JACKET profile: exact rational turns; candidate logical storage policy only.
namespace GLONASS::BIOFIZZ::FLEC_R09::JACKET_COREAO {
namespace V=FLEC_R09::QUBIC_TENURE_V02;namespace H=V::H;
using H::U;
inline constexpr H::Q GAIN{2,1};
inline constexpr unsigned DECIMAL_PLACES=10;
inline constexpr U DECIMAL_SCALE=10000000000ULL,PI_NEAREST=31415926536ULL;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class BOUNDARY:unsigned {FRAMING=0,MARQUE=0,CONTINUTATION=0,CONTINUATION=0};
constexpr bool rainbow(unsigned x,unsigned y,U required,U benchmark,V::RAINBOW& out) noexcept {
 return V::rainbow(x,y,required,benchmark,GAIN,out);
}
// Phases in turns, velocities in turns/second. Positive common direction only.
// Input witness values are not measured or independently authenticated by this function.
struct CORE {H::Q phase{},velocity{};};
struct TRIAD {CORE child{},adult{},grand{};};
constexpr bool valid(CORE c) noexcept {
 return H::valid(c.phase)&&H::cmp(c.phase,{1,1})<0&&H::valid(c.velocity)&&c.velocity.n;
}
constexpr bool ahead(H::Q a,H::Q b,H::Q& out) noexcept {
 if(H::cmp(b,a)>=0)return H::sub(b,a,out);
 H::Q t{};return H::sub({1,1},a,t)&&H::add(t,b,out);
}
constexpr bool harmony(const TRIAD& t) noexcept {
 if(!valid(t.child)||!valid(t.adult)||!valid(t.grand)||
    !H::same(t.child.velocity,t.adult.velocity)||!H::same(t.child.velocity,t.grand.velocity))return false;
 H::Q a{},b{};
 return ahead(t.child.phase,t.adult.phase,a)&&ahead(t.child.phase,t.grand.phase,b)&&
    H::same(a,{1,3})&&H::same(b,{2,3});
}
// 4/4 vs 1/4 logical budget; caller supplies exact triad and an independently
// established evidence verdict. True is not a release authorization.
constexpr bool budget(U capacity,const TRIAD& t,bool independently_verified,U& out) noexcept {
 if(!capacity||capacity>V::LIMIT)return false;
 out=independently_verified&&harmony(t)?capacity:capacity/4;return true;
}
struct LIVEABLE_WAGE {U housing{},living{},total{};};
constexpr bool liveable(U housing,U living,LIVEABLE_WAGE& out) noexcept {
 U total=0;if(!housing||!H::sum(housing,living,total))return false;
 out={housing,living,total};return true;
}
constexpr bool fixture() noexcept {
 const TRIAD t{{{0,1},{2,1}},{{1,3},{2,1}},{{2,3},{2,1}}};
 U b=0;V::RAINBOW r{};LIVEABLE_WAGE w{};
 if(!harmony(t)||!budget(32768,t,true,b)||b!=32768||
    !budget(32768,t,false,b)||b!=8192)return false;
 auto bad=t;bad.adult.velocity={3,1};
 return !harmony(bad)&&budget(32768,bad,true,b)&&b==8192&&
    rainbow(0,3,194000,228000,r)&&H::same(r.gained,{228,97})&&
    liveable(228000,40000,w)&&w.total==268000;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::JACKET_COREAO
