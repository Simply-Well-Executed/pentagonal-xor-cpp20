/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace CULTURES {
struct MONEY final { bool KID,CHILD,ADULT,PARENT; };
template<class T> struct ARIRANG final { T YIN,YANG; };
template<class T> struct NORMAL final {
    const ARIRANG<T> WITNESS;
    static constexpr NORMAL CAPTURE(const T& yin,const T& yang) {
        return {{yin,yang}};
    }
};
enum class CALIBRATION { MATCH, DRIFT, HOLD };
template<class T> struct CALIBRATING final {
    const NORMAL<T> REFERENCE;
    template<class Equal> constexpr CALIBRATION COMPARE(
        const NORMAL<T>& current, bool reference_valid, bool current_valid,
        const Equal& equal) const {
        if(!reference_valid || !current_valid)return CALIBRATION::HOLD;
        return equal(REFERENCE.WITNESS.YIN,current.WITNESS.YIN) &&
               equal(REFERENCE.WITNESS.YANG,current.WITNESS.YANG)
            ? CALIBRATION::MATCH : CALIBRATION::DRIFT;
    }
};
// Request recurrence is recorded independently from permission.
struct QEMATIZING final {
    bool REPEATED;
    bool AUTHORIZED;
    constexpr bool MAY_PROCEED() const noexcept {return AUTHORIZED;}
};
struct CALIBRATION_ORG final {};
struct CALIBRATION_INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr CALIBRATING<unsigned> c{NORMAL<unsigned>::CAPTURE(3u,5u)};
        constexpr auto eq=[](unsigned a,unsigned b){return a==b;};
        return c.COMPARE(NORMAL<unsigned>::CAPTURE(3u,5u),true,true,eq)==CALIBRATION::MATCH &&
            c.COMPARE(NORMAL<unsigned>::CAPTURE(5u,3u),true,true,eq)==CALIBRATION::DRIFT &&
            c.COMPARE(NORMAL<unsigned>::CAPTURE(3u,5u),false,true,eq)==CALIBRATION::HOLD &&
            !QEMATIZING{true,false}.MAY_PROCEED();
    }
};
using LOCAL_CALIBRATION=SWE::nullRPC<CALIBRATION_ORG,CALIBRATING<unsigned>,CALIBRATION_INT>;
static_assert(LOCAL_CALIBRATION::VERIFY());
}
