/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ECONOMY.hpp"
namespace SWE::elitism {
// Exceptional review is an additional obligation, never a waiver.
struct REVIEW final {
    bool exceptional;
    bool invariants;
    bool attribution;
    bool independent;
    bool authorized;
    bool special_review;
};
template<class ECONOMY>
struct ELITISM final {
    ECONOMY evidence;
    REVIEW review;
    bool qualified;
};
template<class ECONOMY>
constexpr ELITISM<ECONOMY> QUALIFY(const ECONOMY& evidence, REVIEW r) {
    return {evidence,r,r.invariants && r.attribution && r.independent &&
        r.authorized && (!r.exceptional || r.special_review)};
}
}
