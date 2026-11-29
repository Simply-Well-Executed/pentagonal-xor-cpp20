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
struct QAIE final {
    static constexpr ALARM EVALUATE(const QUALITY& q,const EXPERIENCE& e) noexcept {
        const ALARM a[]{q.UI.EVALUATE(),q.UX.EVALUATE(),q.Q.EVALUATE(),e.E.EVALUATE()};
        MEASUREMENT m[4]{};
        for(unsigned i=0;i<4;++i)m[i]=a[i]==ALARM::CALIBRATED?MEASUREMENT::PASS:
            a[i]==ALARM::CORRECTION_REQUIRED?MEASUREMENT::FAIL:MEASUREMENT::UNKNOWN;
        return NUANCES::YONG::EVALUATOR(m);
    }
};
struct EAIQ final {
    struct REVIEW { QUALITY Q; EXPERIENCE E; ALARM STATUS; };
    static constexpr REVIEW ADJUST(const QUALITY& q,const EXPERIENCE& e) noexcept {
        return {q,e,QAIE::EVALUATE(q,e)};
    }
};
struct HAODA final {
    const QUALITY Q;
    const EXPERIENCE E;
    constexpr ALARM EVALUATE() const noexcept {return EAIQ::ADJUST(Q,E).STATUS;}
    constexpr bool VERIFY() const noexcept {return EVALUATE()==ALARM::CALIBRATED;}
};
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
