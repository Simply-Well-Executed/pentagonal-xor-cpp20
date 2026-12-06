// SPDX-License-Identifier: 0BSD
#pragma once
#include "polarity.hpp"
namespace TOOLONGA {
struct TSAR final {
    using U64=POLARITY::U64;
    enum class STATUS : unsigned char { verified, hold };
    struct RESULT final { U64 magnitude; bool negative; STATUS status; };
    // K(x,y)+K(y,x)=0. Do not add unsigned magnitudes or narrow to signed.
    static constexpr RESULT CANCEL(const POLARITY::WITNESS& w) noexcept {
        if(!POLARITY::VERIFY(w)) return {0,false,STATUS::hold};
        const auto& a=w.positive.first;
        const auto& b=w.negative.first;
        if(a.reforged!=b.reforged) return {0,false,STATUS::hold};
        if(a.reforged==0 ? (a.negative||b.negative) : (a.negative==b.negative))
            return {0,false,STATUS::hold};
        return {0,false,STATUS::verified};
    }
    static constexpr RESULT RUN(U64 x,U64 y) noexcept {
        return CANCEL(POLARITY::JOIN(x,y));
    }
    struct ORG final { using INPUT=POLARITY::WITNESS; };
    struct IMP final {
        static constexpr RESULT RUN(const ORG::INPUT& w) noexcept { return CANCEL(w); }
    };
    struct INT final {
        static constexpr bool VERIFY() noexcept {
            const auto a=TSAR::RUN(10,8), b=TSAR::RUN(8,10), c=TSAR::RUN(0,1);
            auto w=POLARITY::JOIN(10,8);
            w.negative=w.positive;
            return a.status==STATUS::verified && !a.negative && a.magnitude==0 &&
                b.status==STATUS::verified && c.status==STATUS::verified &&
                IMP::RUN(w).status==STATUS::hold &&
                TSAR::RUN(~U64{0},0).status==STATUS::hold;
        }
    };
    using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
};
static_assert(TSAR::CONTRACT::VERIFY());
}
