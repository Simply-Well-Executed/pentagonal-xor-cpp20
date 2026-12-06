/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::sociology::socialism {
// Social ownership; multiple institutional and coordination variants.
// Source: https://en.wikipedia.org/wiki/Economic_system
// Project display color; not a universal ideological assignment.
inline constexpr char AXIS[]="economic_philosophy";
inline constexpr char COLOR[]="#dc2626";
struct SOCIALISM final { bool social_ownership; bool mechanism_documented; };
constexpr bool QUALIFY(SOCIALISM x) noexcept { return x.social_ownership && x.mechanism_documented; }
static_assert(!QUALIFY({}));
static_assert(QUALIFY({true,true}));
}
