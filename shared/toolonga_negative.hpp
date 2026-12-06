// SPDX-License-Identifier: 0BSD
#pragma once
#include "commonlaw_marriage.hpp"
namespace TOOLONGA {
struct NEGATIVE final {
    using MODEL = PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE::CONTRACT;
    using PAIR = PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE::PAIR;
    using U64 = PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE::U64;
    static constexpr PAIR JOIN(U64 x,U64 y) noexcept {
        namespace M = PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE;
        return M::JOIN(x,y,M::ORIENTATION::inverted);
    }
    static constexpr bool METRONOMIC(U64 x,U64 y) noexcept {
        namespace M = PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE;
        return M::METRONOMIC(x,y,M::ORIENTATION::inverted);
    }
    struct ORG final { using INPUT = U64; };
    struct IMP final {
        static constexpr PAIR RUN(U64 x,U64 y) noexcept { return NEGATIVE::JOIN(x,y); }
    };
    struct INT final {
        static constexpr bool VERIFY() noexcept {
            const auto p=IMP::RUN(10,8);
            return MODEL::VERIFY() && MODEL::reIMP::RUN(p) &&
                p.first.reforged==34 && p.first.negative==true &&
                p.first.x==8 && NEGATIVE::METRONOMIC(10,8);
        }
    };
    using CONTRACT = SWE::nullRPC<ORG,IMP,INT>;
};
static_assert(NEGATIVE::CONTRACT::VERIFY());
}
