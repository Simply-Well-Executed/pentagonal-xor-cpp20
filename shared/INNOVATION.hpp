/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace SWE::INNOVATION {
enum class STATE : unsigned char { unknown, inferred, measured };
enum class BIAS : unsigned char { unknown, flat, orb, balanced };
enum class STATUS : unsigned char { hold, provisional, measured };
struct AXIS final {
    BIAS direction;
    STATE evidence;
};
struct MODEL final {
    AXIS presentation, proportions;
    // Comparable loss samples on one explicitly identified metric.
    // Smaller loss is better. Zero is a legitimate measurement.
    struct LOSS final {
        unsigned long long flat, orb;
        unsigned long long metric_id, source_id;
        bool available;
    } loss;
};
struct RESULT final {
    MODEL source;
    BIAS bias;
    STATUS status;
};
constexpr bool VALID(AXIS a) noexcept {
    if(a.evidence==STATE::unknown) return a.direction==BIAS::unknown;
    if(a.evidence!=STATE::inferred&&a.evidence!=STATE::measured) return false;
    return a.direction==BIAS::flat||a.direction==BIAS::orb||a.direction==BIAS::balanced;
}
constexpr RESULT RECONCILE(const MODEL& m) noexcept {
    if(!VALID(m.presentation)||!VALID(m.proportions))
        return {m,BIAS::unknown,STATUS::hold};
    if(m.loss.available) {
        if(!m.loss.metric_id||!m.loss.source_id)
            return {m,BIAS::unknown,STATUS::hold};
        const auto b=m.loss.flat<m.loss.orb?BIAS::flat:
            m.loss.orb<m.loss.flat?BIAS::orb:BIAS::balanced;
        return {m,b,STATUS::measured};
    }
    if(m.presentation.evidence==STATE::unknown||
       m.proportions.evidence==STATE::unknown)
        return {m,BIAS::unknown,STATUS::hold};
    // Qualitative compromise is not equality of measured distortions.
    return {m,m.presentation.direction==m.proportions.direction?
        m.presentation.direction:BIAS::unknown,STATUS::provisional};
}
struct ORG final {using INPUT=MODEL;};
struct IMP final {
    static constexpr RESULT RUN(const MODEL& m) noexcept {return RECONCILE(m);}
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr MODEL m{{BIAS::flat,STATE::inferred},
            {BIAS::orb,STATE::inferred},{0,0,0,0,false}};
        const auto r=IMP::RUN(m);
        return r.status==STATUS::provisional&&r.bias==BIAS::unknown&&
            r.source.presentation.direction==BIAS::flat&&
            r.source.proportions.direction==BIAS::orb;
    }
};
using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
}
