/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FACTORIO.hpp"
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::PRODUCTION {
namespace F=::SWE::FACTORIO;
namespace K=::GLONASS::COOKING11::KITCHEN;
struct PLAN {F::REPORT allocation{};K::STATUS status{K::STATUS::HOLD};};
constexpr PLAN PREPARE(K::BINDING b,unsigned component,F::WORKER a,F::WORKER c) noexcept {
 PLAN p{};
 if(!K::VALID(b)){p.status=K::STATUS::REJECTED;return p;}
 p.allocation=F::PLAN(F::LINE_FOR(component),a,c);
 if(!p.allocation.valid||p.allocation.assigned+p.allocation.retained!=F::BATCH)
  p.status=K::STATUS::REJECTED;
 // Even a fully assigned batch is not completed work.
 return p;
}
constexpr bool FIXTURES() noexcept {
 auto a=PREPARE({1,1,1,1},0,{1,30,true},{2,30,false});
 auto b=PREPARE({1,1,1,1},0,{1,30,true},{2,30,true});
 return a.status==K::STATUS::HOLD&&a.allocation.assigned==30&&a.allocation.retained==6&&
 b.status==K::STATUS::HOLD&&b.allocation.assigned==36&&b.allocation.retained==0&&
 PREPARE({1,1,1,1},0,{1,30,true},{1,30,true}).status==K::STATUS::REJECTED;
}
static_assert(FIXTURES());
inline constexpr bool RELEASE_HOLD=true;
}
