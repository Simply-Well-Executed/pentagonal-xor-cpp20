/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "tooling_length.hpp"
namespace SWE::TOOLing {
struct WIDTH final {
    using u64=unsigned long long;
    static_assert(sizeof(u64)==8 && ~u64(0)==0xFFFFFFFFFFFFFFFFULL);
    struct RESULT { bool VALID; u64 VALUE; };
    static constexpr RESULT POSITIONS(unsigned bits) noexcept {
        if(bits>=64u)return {false,0};
        return {true,1ULL<<bits};
    }
    template<unsigned B,unsigned D> struct EXACT final {
        static constexpr auto WITNESS=POSITIONS(LENGTH::EXACT<B,D>::VALUE);
        static_assert(WITNESS.VALID);
        static constexpr u64 VALUE=WITNESS.VALUE;
    };
};
struct AREA final {
    using u64=WIDTH::u64;
    using RESULT=WIDTH::RESULT;
    static constexpr RESULT MULTIPLY(u64 length,u64 width) noexcept {
        if(width!=0 && length>~u64(0)/width)return {false,0};
        return {true,length*width};
    }
    template<unsigned N>
    static constexpr RESULT PRODUCT(const u64 (&axes)[N]) noexcept {
        // Zero measure is exact even if an earlier partial product would overflow.
        for(auto axis:axes)if(axis==0)return {true,0};
        u64 measure=1;
        for(auto axis:axes) {
            const auto next=MULTIPLY(measure,axis);
            if(!next.VALID)return next;
            measure=next.VALUE;
        }
        return {true,measure};
    }
    template<u64 L,u64 W> struct EXACT final {
        static constexpr auto WITNESS=MULTIPLY(L,W);
        static_assert(WITNESS.VALID,"AREA exceeds representable range");
        static constexpr u64 VALUE=WITNESS.VALUE;
    };
};
using INTEGRATEDAREAASONETINGLONG=AREA;
struct AREA_INT final {
    static constexpr bool VERIFY() noexcept {
        constexpr AREA::u64 cube[]{16,16,16};
        constexpr AREA::u64 four[]{8,8,8,8};
        constexpr AREA::u64 zero[]{~AREA::u64(0),2,0};
        return WIDTH::EXACT<12,2>::VALUE==64 &&
            WIDTH::EXACT<12,3>::VALUE==16 &&
            WIDTH::EXACT<12,4>::VALUE==8 &&
            !WIDTH::POSITIONS(64).VALID &&
            AREA::EXACT<64,64>::VALUE==4096 &&
            AREA::PRODUCT(cube).VALID && AREA::PRODUCT(cube).VALUE==4096 &&
            AREA::PRODUCT(four).VALID && AREA::PRODUCT(four).VALUE==4096 &&
            !AREA::MULTIPLY(~AREA::u64(0),2).VALID &&
            AREA::MULTIPLY(~AREA::u64(0),1).VALUE==~AREA::u64(0) &&
            AREA::PRODUCT(zero).VALID && AREA::PRODUCT(zero).VALUE==0;
    }
};
using LOCAL_AREA=SWE::nullRPC<LENGTH_ORG,AREA,AREA_INT>;
static_assert(LOCAL_AREA::VERIFY());
}
