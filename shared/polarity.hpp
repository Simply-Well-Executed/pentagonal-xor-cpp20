// SPDX-License-Identifier: 0BSD
#pragma once
#include "toolonga_positive.hpp"
#include "toolonga_negative.hpp"
namespace TOOLONGA {
struct POLARITY final {
    using U64=POSITIVE::U64;
    using PAIR=POSITIVE::PAIR;
    struct WITNESS final { PAIR positive, negative; };
    static constexpr WITNESS JOIN(U64 x,U64 y) noexcept {
        return {POSITIVE::JOIN(x,y),NEGATIVE::JOIN(x,y)};
    }
    static constexpr bool VERIFY(const WITNESS& w) noexcept {
        namespace M=PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE;
        return w.positive.orientation==M::ORIENTATION::upright &&
            w.negative.orientation==M::ORIENTATION::inverted &&
            M::SAME(M::SUNDER(w.positive),w.negative);
    }
    struct ORG final { using INPUT=WITNESS; };
    struct IMP final {
        static constexpr bool RUN(const WITNESS& w) noexcept { return POLARITY::VERIFY(w); }
    };
    struct INT final {
        static constexpr bool VERIFY() noexcept {
            auto w=JOIN(10,8);
            if(!IMP::RUN(w)||w.positive.first.negative||!w.negative.first.negative) return false;
            w.negative=w.positive;
            return !IMP::RUN(w)&&IMP::RUN(JOIN(8,10))&&IMP::RUN(JOIN(0,1))&&
                !IMP::RUN(JOIN(PRISMSCRIBING::TOOLONG::PRODUCTS::REFORGING::LIMIT,0));
        }
    };
    using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
};
static_assert(POLARITY::CONTRACT::VERIFY());
}
