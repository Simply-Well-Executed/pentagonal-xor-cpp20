/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAILONGA.hpp"
#include "nullrpc.hpp"
namespace SWE::vision {
struct HUMAN final { bool context, understanding, consent; };
struct MACHINE final { bool detected, validated, in_domain; };
struct RADIATION final { bool observed, calibrated, in_range; };
constexpr bool HUMAN_VISION(HUMAN h) noexcept {
    return h.context && h.understanding && h.consent;
}
constexpr bool MACHINE_VISION(MACHINE m) noexcept {
    return m.detected && m.validated && m.in_domain;
}
struct RESULT final {
    SWE::THAILONGA<HUMAN,MACHINE> source;
    RADIATION radiation;
    bool reconciled;
    unsigned mask;
};
constexpr RESULT QUANTUM_VISION(HUMAN h,MACHINE m,RADIATION r,
                               bool independent_reconciliation) noexcept {
    const unsigned mask=unsigned(r.observed&&r.calibrated&&r.in_range)
        |(unsigned(MACHINE_VISION(m))<<1)
        |(unsigned(HUMAN_VISION(h))<<2)
        |(unsigned(independent_reconciliation)<<3);
    return {SWE::AND(h,m),r,independent_reconciliation,mask};
}
struct PENTAPI final {
    bool execution, runling, runting, validation, optimizer;
};
struct RECEIPT final {
    RESULT vision;
    PENTAPI skills;
    bool qualified;
};
constexpr RECEIPT RECONCILLIATION_VISIONARI(const RESULT& v,
                                           PENTAPI p) noexcept {
    const auto replay=QUANTUM_VISION(v.source.left,v.source.right,
                                     v.radiation,v.reconciled);
    return {v,p,v.mask==15u && replay.mask==v.mask &&
        p.execution && p.runling && p.runting && p.validation && p.optimizer};
}
struct ORG final { using INPUT=RESULT; };
struct IMP final {
    static constexpr RECEIPT RUN(const ORG::INPUT& v,PENTAPI p) noexcept {
        return RECONCILLIATION_VISIONARI(v,p);
    }
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr auto v=QUANTUM_VISION({true,true,true},{true,true,true},
                                         {true,true,true},true);
        return IMP::RUN(v,{true,true,true,true,true}).qualified &&
            !IMP::RUN(v,{true,true,true,true,false}).qualified;
    }
};
using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
}
