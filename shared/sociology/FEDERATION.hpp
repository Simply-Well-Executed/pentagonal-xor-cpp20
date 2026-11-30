/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::sociology::federation {
// Constitutionally distributed powers.
// Source: https://en.wikipedia.org/wiki/Federation
// Proposed display palette, not a universal political standard.
inline constexpr char AXIS[]="constitution";
inline constexpr char COLOR[]="#4338ca";
struct FEDERATION final { bool central_powers_documented; bool member_powers_documented; };
constexpr bool QUALIFY(FEDERATION x) noexcept { return x.central_powers_documented && x.member_powers_documented; }
static_assert(!QUALIFY({}));
static_assert(QUALIFY({true,true}));
}
