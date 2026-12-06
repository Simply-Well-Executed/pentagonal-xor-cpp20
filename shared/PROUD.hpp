/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace PROUD {
struct CONTINUITY {
    bool HONOR_HISTORY=true;
    bool PRESERVE_LEARNING=true;
    bool REQUIRE_ATTACHMENT=false;
    bool FREEDOM_TO_EXPLORE=true;
    bool READY_TO_GROW=true;
};
inline constexpr CONTINUITY TODAY{};
constexpr bool VALIDATE(const CONTINUITY& c) noexcept {
    return c.HONOR_HISTORY && c.PRESERVE_LEARNING &&
           !c.REQUIRE_ATTACHMENT && c.FREEDOM_TO_EXPLORE;
}
static_assert(VALIDATE(TODAY));
static_assert(!VALIDATE({true,true,true,true,true}));
static_assert(!VALIDATE({true,false,false,true,true}));
static_assert(VALIDATE({true,true,false,true,false}));
}
