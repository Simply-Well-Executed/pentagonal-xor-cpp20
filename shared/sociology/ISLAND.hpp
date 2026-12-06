/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Geographic separation is distinct from chosen isolationism.
// Remoteness does not establish consent, submissiveness, or lack of agency.
// Preserve physical connectivity and political policy as independent axes.
namespace SWE::sociology::island {
// Geographic classification; no ideology inferred.
// Source: https://en.wikipedia.org/wiki/Island_country
inline constexpr char AXIS[]="geography";
inline constexpr char COLOR[]="#14b8a6";
struct ISLAND final { bool island_territory; bool evidence; };
constexpr bool QUALIFY(ISLAND x) noexcept { return x.island_territory && x.evidence; }
static_assert(!QUALIFY({}));
static_assert(QUALIFY({true,true}));
}
