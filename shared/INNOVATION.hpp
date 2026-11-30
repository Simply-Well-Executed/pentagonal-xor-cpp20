/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace SWE {
namespace innovation {
enum class STATE : unsigned char { unknown, inferred, measured };
enum class BIAS : unsigned char { unknown, flat, orb, balanced };
enum class STATUS : unsigned char { hold, provisional, measured };
struct AXIS final { BIAS direction; STATE evidence; };
struct LOSS final {
    unsigned long long flat, orb, metric_id, source_id;
    bool available;
};
struct RESULT final {
    AXIS presentation, proportions;
    LOSS loss;
    BIAS bias;
    STATUS status;
};
constexpr bool VALID(AXIS a) noexcept {
    if(a.evidence==STATE::unknown) return a.direction==BIAS::unknown;
    if(a.evidence!=STATE::inferred&&a.evidence!=STATE::measured) return false;
    return a.direction==BIAS::flat||a.direction==BIAS::orb||a.direction==BIAS::balanced;
}
}
// Direct production function; inputs retained in every result, including HOLD.
constexpr innovation::RESULT INNOVATION(
    innovation::AXIS presentation, innovation::AXIS proportions,
    innovation::LOSS loss={}) noexcept {
    using namespace innovation;
    RESULT r{presentation,proportions,loss,BIAS::unknown,STATUS::hold};
    if(!VALID(presentation)||!VALID(proportions)) return r;
    if(loss.available) {
        if(!loss.metric_id||!loss.source_id) return r;
        r.bias=loss.flat<loss.orb?BIAS::flat:
               loss.orb<loss.flat?BIAS::orb:BIAS::balanced;
        r.status=STATUS::measured;
    } else if(presentation.evidence!=STATE::unknown&&
              proportions.evidence!=STATE::unknown) {
        if(presentation.direction==proportions.direction)
            r.bias=presentation.direction;
        r.status=STATUS::provisional;
    }
    return r;
}
namespace innovation {
struct ORG final {using INPUT=AXIS;};
struct IMP final {
    static constexpr RESULT RUN(AXIS a,AXIS b,LOSS loss={}) noexcept {
        return SWE::INNOVATION(a,b,loss);
    }
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr auto r=IMP::RUN({BIAS::flat,STATE::inferred},
                                  {BIAS::orb,STATE::inferred});
        return r.status==STATUS::provisional&&r.bias==BIAS::unknown&&
            r.presentation.direction==BIAS::flat&&r.proportions.direction==BIAS::orb;
    }
};
using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
}
}
