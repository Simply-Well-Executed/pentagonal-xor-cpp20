/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::sociology::humanism {
// Human dignity, agency and well-being; no mandatory worldview.
// Source: https://en.wikipedia.org/wiki/Humanism
// Proposed display palette, not a universal political standard.
inline constexpr char AXIS[]="ethics";
inline constexpr char COLOR[]="#f1c9a5";
struct HUMANISM final { bool dignity; bool agency; bool wellbeing; bool freedom_of_conscience; };
constexpr bool QUALIFY(HUMANISM x) noexcept { return x.dignity && x.agency && x.wellbeing && x.freedom_of_conscience; }
static_assert(!QUALIFY({}));
static_assert(QUALIFY({true,true,true,true}));
}
