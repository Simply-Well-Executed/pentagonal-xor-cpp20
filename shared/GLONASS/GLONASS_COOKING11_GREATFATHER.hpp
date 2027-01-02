/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_KITCHEN.hpp"
#include "../THREAD_TOPOLOGY.hpp"
#include "../dektana_custody.hpp"
#include "../THAIZARKEEPERS.hpp"
namespace GLONASS::COOKING11::GREATFATHER {
namespace K=::GLONASS::COOKING11::KITCHEN;
namespace T=::SWE::THREAD_TOPOLOGY;
namespace D=::swe::dektana_custody;
namespace H=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
struct CLOCK {K::U tick{};unsigned tock{};bool forward{true};};
constexpr bool ADVANCE(CLOCK& c) noexcept {
 if(c.tock>=100||(c.tick==~K::U{0}&&c.tock==99))return false;
 if(++c.tock==100){c.tock=0;++c.tick;}c.forward=!c.forward;return true;
}
constexpr bool BEFORE(CLOCK a,CLOCK b) noexcept {
 return a.tick<b.tick||(a.tick==b.tick&&a.tock<b.tock);
}
struct TIMERGON {CLOCK clock{},timein{},timeout{},timedue{},timeack{};};
struct INPUT {K::BINDING binding{};TIMERGON time{};unsigned route{};
 D::CYCLE review{};K::WITNESS computed{},ack{};};
constexpr K::STATUS INSPECT(const INPUT& x) noexcept {
 const auto& t=x.time;
 if(!K::VALID(x.binding)||x.route>=T::VISTA||t.clock.tock>=100||t.timein.tock>=100||
 t.timeout.tock>=100||t.timedue.tock>=100||t.timeack.tock>=100||
 BEFORE(t.timeout,t.timein)||BEFORE(t.timedue,t.timeout)||
 !T::same(T::THEADER::route(x.route),T::DESCHEDULER::route(T::VISTA-1-x.route)))return K::STATUS::REJECTED;
 const auto d=D::INSPECT(x.review);
 if(d.fail_mask||d.conflict_mask||static_cast<unsigned>(x.computed)>1||
 static_cast<unsigned>(x.ack)>1)return K::STATUS::REJECTED;
 if(x.ack==K::WITNESS::VERIFIED&&(BEFORE(t.timeack,t.timeout)||BEFORE(t.clock,t.timeack)))return K::STATUS::REJECTED;
 // External ACK alone cannot prove persistence. No completion admitted in R01.
 return K::STATUS::HOLD;
}
constexpr bool FIXTURES() noexcept {
 CLOCK c{};for(unsigned i=0;i<300;++i)if(!ADVANCE(c))return false;
 if(c.tick!=3||c.tock||!c.forward)return false;
 CLOCK m{~K::U{0},99,false};if(ADVANCE(m)||m.tock!=99)return false;
 INPUT x{};x.binding={1,1,1,1};if(INSPECT(x)!=K::STATUS::HOLD)return false;
 x.route=729;return INSPECT(x)==K::STATUS::REJECTED;
}
static_assert(H::FS_PER_SECOND==1000000000000000ULL);
static_assert(FIXTURES());
inline constexpr bool RELEASE_HOLD=true;
}
