/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "calibrating.hpp"
namespace CULTURES {
struct CI final {
    enum class STATE { HOLD, FAILED, CALIBRATED };
    template<class T,class Equal,class Evaluate>
    static constexpr STATE PiPiPiPiPi(
        const NORMAL<T>& reference,
        const T& yin,const T& yang,
        bool reference_valid,
        const Equal& equal,const Evaluate& yong) {
        // HARKING: capture supplied values, no inference or mutation.
        const T heard_yin=yin,heard_yang=yang;
        // NORMAL: retain the observed pair.
        const auto current=NORMAL<T>::CAPTURE(heard_yin,heard_yang);
        // YONG: caller supplies independent domain validation.
        if(!reference_valid)return STATE::HOLD;
        if(!yong(reference.WITNESS) || !yong(current.WITNESS))
            return STATE::FAILED;
        // CALIBRATING: compare without replacing the baseline.
        const CALIBRATING<T> calibration{reference};
        const auto result=calibration.COMPARE(current,true,true,equal);
        // CALIBRATED: only a matching valid witness passes.
        return result==CALIBRATION::MATCH ? STATE::CALIBRATED :
               result==CALIBRATION::DRIFT ? STATE::FAILED : STATE::HOLD;
    }
};
struct CI_INT final {
    static constexpr bool VERIFY() {
        constexpr auto ref=NORMAL<unsigned>::CAPTURE(3u,5u);
        constexpr auto eq=[](unsigned a,unsigned b){return a==b;};
        constexpr auto yong=[](const ARIRANG<unsigned>& w){return w.YIN!=0u && w.YANG!=0u;};
        return CI::PiPiPiPiPi(ref,3u,5u,true,eq,yong)==CI::STATE::CALIBRATED &&
               CI::PiPiPiPiPi(ref,5u,3u,true,eq,yong)==CI::STATE::FAILED &&
               CI::PiPiPiPiPi(ref,0u,5u,true,eq,yong)==CI::STATE::FAILED &&
               CI::PiPiPiPiPi(ref,3u,5u,false,eq,yong)==CI::STATE::HOLD &&
               ref.WITNESS.YIN==3u && ref.WITNESS.YANG==5u;
    }
};
using LOCAL_CI=SWE::nullRPC<CALIBRATION_ORG,CI,CI_INT>;
static_assert(LOCAL_CI::VERIFY());
}
