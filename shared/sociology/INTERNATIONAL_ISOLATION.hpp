/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::sociology::international_isolation {
// External or internal separation; preserve cause independently.
// Source: https://en.wikipedia.org/wiki/International_isolation
// Project display color only.
inline constexpr char COLOR[]="#475569";
struct INTERNATIONAL_ISOLATION final { bool separation_documented; bool cause_documented; };
constexpr bool QUALIFY(INTERNATIONAL_ISOLATION x) noexcept { return x.separation_documented && x.cause_documented; }
static_assert(!QUALIFY({}));
static_assert(QUALIFY({true,true}));
}
