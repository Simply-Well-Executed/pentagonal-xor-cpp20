/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ci.hpp"
namespace CULTURES::NUANCES {
enum class MEASUREMENT { UNKNOWN,PASS,FAIL };
enum class ALARM { HOLD,CALIBRATED,CORRECTION_REQUIRED };
struct YONG final {
    template<unsigned N> static constexpr ALARM EVALUATOR(const MEASUREMENT (&eyes)[N]) noexcept {
        bool incomplete=false;
        for(const auto eye:eyes) {
            if(eye==MEASUREMENT::FAIL)return ALARM::CORRECTION_REQUIRED;
            if(eye!=MEASUREMENT::PASS)incomplete=true;
        }
        return incomplete?ALARM::HOLD:ALARM::CALIBRATED;
    }
};
struct TING final {
    template<unsigned N> static constexpr bool CHALLENGE(const MEASUREMENT (&e)[N]) noexcept {
        return YONG::EVALUATOR(e)!=ALARM::CALIBRATED;
    }
};
struct TONG final {
    template<unsigned N> static constexpr bool CONTRADICTION(const MEASUREMENT (&e)[N]) noexcept {
        return YONG::EVALUATOR(e)==ALARM::CORRECTION_REQUIRED;
    }
};
struct NUANCES_INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr MEASUREMENT pass[]{MEASUREMENT::PASS};
        constexpr MEASUREMENT hold[]{MEASUREMENT::UNKNOWN};
        constexpr MEASUREMENT fail[]{MEASUREMENT::UNKNOWN,MEASUREMENT::FAIL};
        return !TING::CHALLENGE(pass)&&TING::CHALLENGE(hold)&&
            !TONG::CONTRADICTION(hold)&&TONG::CONTRADICTION(fail);
    }
};
using LOCAL=SWE::nullRPC<CALIBRATION_ORG,YONG,NUANCES_INT>;
static_assert(LOCAL::VERIFY());
}
namespace CULTURES {
using NUANCES::MEASUREMENT;
using NUANCES::ALARM;
struct QUALITSUMS final {
    MEASUREMENT ACCESSIBLE,UNDERSTANDABLE,RESPONSIVE,RELIABLE,RECOVERABLE;
    constexpr ALARM EVALUATE() const noexcept {
        const MEASUREMENT e[]{ACCESSIBLE,UNDERSTANDABLE,RESPONSIVE,RELIABLE,RECOVERABLE};
        return NUANCES::YONG::EVALUATOR(e);
    }
};
struct QUALITY final { QUALITSUMS UI,UX,Q; };
struct EXPERIENCE final { QUALITSUMS E; };
// UNIDIALIZED: both poles use one ternary evidence domain; no numeric scores.
struct CROSS_PRODUCT_MULTIPLY final {
    static constexpr unsigned WIDTH=5u;
    struct POLE { MEASUREMENT AXIS[WIDTH]; };
    struct PRODUCT { MEASUREMENT CELL[WIDTH][WIDTH]; };
    static constexpr POLE UNIDIALIZED(const QUALITSUMS& q) noexcept {
        return {{q.ACCESSIBLE,q.UNDERSTANDABLE,q.RESPONSIVE,q.RELIABLE,q.RECOVERABLE}};
    }
    static constexpr MEASUREMENT MULTIPLY(MEASUREMENT a,MEASUREMENT b) noexcept {
        const MEASUREMENT pair[]{a,b};
        const auto result=NUANCES::YONG::EVALUATOR(pair);
        return result==ALARM::CALIBRATED?MEASUREMENT::PASS:
            result==ALARM::CORRECTION_REQUIRED?MEASUREMENT::FAIL:MEASUREMENT::UNKNOWN;
    }
    static constexpr PRODUCT CAST(const POLE& a,const POLE& b) noexcept {
        PRODUCT out{};
        for(unsigned i=0;i<WIDTH;++i)
            for(unsigned j=0;j<WIDTH;++j)out.CELL[i][j]=MULTIPLY(a.AXIS[i],b.AXIS[j]);
        return out;
    }
    static constexpr PRODUCT TRANSPOSE(const PRODUCT& p) noexcept {
        PRODUCT out{};
        for(unsigned i=0;i<WIDTH;++i)
            for(unsigned j=0;j<WIDTH;++j)out.CELL[i][j]=p.CELL[j][i];
        return out;
    }
    static constexpr ALARM EVALUATE(const PRODUCT& p) noexcept {
        MEASUREMENT eyes[WIDTH*WIDTH]{};
        for(unsigned i=0;i<WIDTH;++i)
            for(unsigned j=0;j<WIDTH;++j)eyes[i*WIDTH+j]=p.CELL[i][j];
        return NUANCES::YONG::EVALUATOR(eyes);
    }
    static constexpr bool VERIFY_TRANSPOSE(const PRODUCT& a,const PRODUCT& b) noexcept {
        for(unsigned i=0;i<WIDTH;++i)
            for(unsigned j=0;j<WIDTH;++j)if(a.CELL[i][j]!=b.CELL[j][i])return false;
        return true;
    }
};
struct QAIE final {
    using IMP=CROSS_PRODUCT_MULTIPLY;
    static constexpr IMP::PRODUCT CAST(const QUALITY& q,const EXPERIENCE& e) noexcept {
        return IMP::CAST(IMP::UNIDIALIZED(q.Q),IMP::UNIDIALIZED(e.E));
    }
    static constexpr ALARM EVALUATE(const QUALITY& q,const IMP::PRODUCT& product) noexcept {
        const ALARM a[]{q.UI.EVALUATE(),q.UX.EVALUATE(),IMP::EVALUATE(product)};
        MEASUREMENT m[3]{};
        for(unsigned i=0;i<3;++i)m[i]=a[i]==ALARM::CALIBRATED?MEASUREMENT::PASS:
            a[i]==ALARM::CORRECTION_REQUIRED?MEASUREMENT::FAIL:MEASUREMENT::UNKNOWN;
        return NUANCES::YONG::EVALUATOR(m);
    }
    static constexpr ALARM EVALUATE(const QUALITY& q,const EXPERIENCE& e) noexcept {
        return EVALUATE(q,CAST(q,e));
    }
};
struct EAIQ final {
    using IMP=CROSS_PRODUCT_MULTIPLY;
    struct REVIEW { QUALITY Q; EXPERIENCE E; IMP::PRODUCT REVERSE; ALARM STATUS; };
    static constexpr REVIEW ADJUST(const QUALITY& q,const EXPERIENCE& e,const IMP::PRODUCT& forward) noexcept {
        const auto reverse=IMP::CAST(IMP::UNIDIALIZED(e.E),IMP::UNIDIALIZED(q.Q));
        return {q,e,reverse,QAIE::EVALUATE(q,forward)};
    }
    static constexpr REVIEW ADJUST(const QUALITY& q,const EXPERIENCE& e) noexcept {
        return ADJUST(q,e,QAIE::CAST(q,e));
    }
};
struct HAODA final {
    using IMP=CROSS_PRODUCT_MULTIPLY;
    const QUALITY Q;
    const EXPERIENCE E;
    constexpr ALARM EVALUATE() const noexcept {
        const auto forward=QAIE::CAST(Q,E);
        const auto review=EAIQ::ADJUST(Q,E,forward);
        if(!IMP::VERIFY_TRANSPOSE(forward,review.REVERSE))return ALARM::CORRECTION_REQUIRED;
        return review.STATUS;
    }
    constexpr bool VERIFY() const noexcept {return EVALUATE()==ALARM::CALIBRATED;}
};
struct CROSS_PRODUCT_INT final {
    static constexpr bool VERIFY() noexcept {
        using I=CROSS_PRODUCT_MULTIPLY;
        constexpr MEASUREMENT states[]{MEASUREMENT::UNKNOWN,MEASUREMENT::PASS,MEASUREMENT::FAIL};
        for(auto a:states)for(auto b:states) {
            const auto expected=a==MEASUREMENT::FAIL||b==MEASUREMENT::FAIL?MEASUREMENT::FAIL:
                a==MEASUREMENT::PASS&&b==MEASUREMENT::PASS?MEASUREMENT::PASS:MEASUREMENT::UNKNOWN;
            if(I::MULTIPLY(a,b)!=expected||I::MULTIPLY(b,a)!=expected)return false;
        }
        constexpr I::POLE q{{MEASUREMENT::PASS,MEASUREMENT::FAIL,MEASUREMENT::UNKNOWN,MEASUREMENT::PASS,MEASUREMENT::PASS}};
        constexpr I::POLE e{{MEASUREMENT::PASS,MEASUREMENT::PASS,MEASUREMENT::PASS,MEASUREMENT::UNKNOWN,MEASUREMENT::PASS}};
        const auto f=I::CAST(q,e),r=I::CAST(e,q);
        return I::VERIFY_TRANSPOSE(f,r)&&f.CELL[1][3]==MEASUREMENT::FAIL&&
            f.CELL[2][0]==MEASUREMENT::UNKNOWN&&f.CELL[0][0]==MEASUREMENT::PASS&&
            I::EVALUATE(f)==ALARM::CORRECTION_REQUIRED;
    }
};
using LOCAL_CROSS_PRODUCT=SWE::nullRPC<CALIBRATION_ORG,CROSS_PRODUCT_MULTIPLY,CROSS_PRODUCT_INT>;
static_assert(LOCAL_CROSS_PRODUCT::VERIFY());
struct HAODA_INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr auto p=MEASUREMENT::PASS;
        constexpr QUALITSUMS good{p,p,p,p,p};
        constexpr QUALITSUMS bad{p,p,p,p,MEASUREMENT::FAIL};
        constexpr QUALITSUMS unknown{p,p,p,p,MEASUREMENT::UNKNOWN};
        return HAODA{{good,good,good},{good}}.VERIFY() &&
            HAODA{{good,good,good},{bad}}.EVALUATE()==ALARM::CORRECTION_REQUIRED &&
            HAODA{{good,good,unknown},{good}}.EVALUATE()==ALARM::HOLD;
    }
};
using LOCAL_HAODA=SWE::nullRPC<CALIBRATION_ORG,HAODA,HAODA_INT>;
static_assert(LOCAL_HAODA::VERIFY());
}
namespace SWE::PHYSICS_LAB::UNITS {
class PARTICLE_ATOM_OBSERVED final {
public:
    static constexpr bool THEORETICAL=true;
    static constexpr bool PHYSICAL=false;
    const CULTURES::HAODA OBSERVATION;
    constexpr CULTURES::ALARM EVALUATE() const noexcept {return OBSERVATION.EVALUATE();}
};
struct UNITS_INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr auto p=CULTURES::MEASUREMENT::PASS;
        constexpr CULTURES::QUALITSUMS q{p,p,p,p,p};
        constexpr PARTICLE_ATOM_OBSERVED atom{{{q,q,q},{q}}};
        return atom.THEORETICAL && !atom.PHYSICAL && atom.EVALUATE()==CULTURES::ALARM::CALIBRATED;
    }
};
using LOCAL=SWE::nullRPC<CULTURES::CALIBRATION_ORG,PARTICLE_ATOM_OBSERVED,UNITS_INT>;
static_assert(LOCAL::VERIFY());
}
