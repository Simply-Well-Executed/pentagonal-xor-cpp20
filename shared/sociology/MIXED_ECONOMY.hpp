/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::sociology::mixed_economy {
// Combination of market and public coordination mechanisms.
// Source: https://en.wikipedia.org/wiki/Mixed_economy
// Proposed display palette, not a universal political standard.
inline constexpr char AXIS[]="economic_system";
inline constexpr char COLOR[]="#64748b";
struct MIXED_ECONOMY final { bool market_mechanism; bool public_mechanism; };
constexpr bool QUALIFY(MIXED_ECONOMY x) noexcept { return x.market_mechanism && x.public_mechanism; }
static_assert(!QUALIFY({}));
static_assert(QUALIFY({true,true}));
}
