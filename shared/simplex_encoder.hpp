/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "tooling_area.hpp"
namespace SWE::SIMPLEX {
struct RAW_OF_INVERSE_VARIANT_SQUARES final {
    static constexpr unsigned BITS=12u,CAPACITY=1u<<BITS;
    template<unsigned WIDTH> struct VARIANT final {
        static_assert(WIDTH>0u && WIDTH<=BITS && BITS%WIDTH==0u);
        static constexpr unsigned DIMENSIONS=BITS/WIDTH,MASK=(1u<<WIDTH)-1u;
        static constexpr auto MEASURE() noexcept {
            SWE::TOOLing::AREA::u64 axes[DIMENSIONS]{};
            for(auto& axis:axes)axis=SWE::TOOLing::WIDTH::POSITIONS(WIDTH).VALUE;
            return SWE::TOOLing::AREA::PRODUCT(axes);
        }
        unsigned RAW;
        constexpr bool VALID() const noexcept {return RAW<CAPACITY;}
        constexpr bool READ(unsigned axis,unsigned& out) const noexcept {
            if(!VALID()||axis>=DIMENSIONS)return false;
            out=(RAW>>(axis*WIDTH))&MASK;return true;
        }
        static constexpr bool ENCODE(const unsigned (&axes)[DIMENSIONS],unsigned& out) noexcept {
            unsigned value=0u;
            for(unsigned i=0;i<DIMENSIONS;++i) {
                if(axes[i]>MASK)return false;
                value|=axes[i]<<(i*WIDTH);
            }
            out=value;return true;
        }
        constexpr bool VERIFY() const noexcept {
            unsigned axes[DIMENSIONS]{},out=0u;
            for(unsigned i=0;i<DIMENSIONS;++i)if(!READ(i,axes[i]))return false;
            return ENCODE(axes,out)&&out==RAW;
        }
    };
    template<unsigned N> struct DIMENSIONAL_WIDTH final {
        static constexpr unsigned VALUE=SWE::TOOLing::LENGTH::EXACT<BITS,N>::VALUE;
    };
    template<unsigned N> using DIMENSIONAL_VARIANT=VARIANT<DIMENSIONAL_WIDTH<N>::VALUE>;
    using TRIANGULAR_VARIANT_EXPRESSION=DIMENSIONAL_VARIANT<2u>;
    using QUADRATIC_VARIANT_EXPRESSION=DIMENSIONAL_VARIANT<3u>;
    using CUBIC_FACILE_CREATIVE_EXPRESSION=DIMENSIONAL_VARIANT<4u>;
    static_assert(TRIANGULAR_VARIANT_EXPRESSION::MEASURE().VALID && TRIANGULAR_VARIANT_EXPRESSION::MEASURE().VALUE==CAPACITY);
    static_assert(QUADRATIC_VARIANT_EXPRESSION::MEASURE().VALID && QUADRATIC_VARIANT_EXPRESSION::MEASURE().VALUE==CAPACITY);
    static_assert(CUBIC_FACILE_CREATIVE_EXPRESSION::MEASURE().VALID && CUBIC_FACILE_CREATIVE_EXPRESSION::MEASURE().VALUE==CAPACITY);
    static_assert(TRIANGULAR_VARIANT_EXPRESSION::MASK==63u);
    static_assert(QUADRATIC_VARIANT_EXPRESSION::MASK==15u);
    static_assert(CUBIC_FACILE_CREATIVE_EXPRESSION::MASK==7u);
    static constexpr bool BOUNDED(unsigned offset,unsigned length) noexcept {
        return offset<=CAPACITY&&length<=CAPACITY-offset;
    }
};
struct ENCODER_INT final {
    static constexpr bool VERIFY() noexcept {
        using R=RAW_OF_INVERSE_VARIANT_SQUARES;
        unsigned out=99u;
        constexpr unsigned invalid[]{64u,0u};
        return R::CAPACITY==4096u&&64u*64u==R::CAPACITY&&16u*16u*16u==R::CAPACITY&&
            8u*8u*8u*8u==R::CAPACITY&&R::TRIANGULAR_VARIANT_EXPRESSION{4095u}.VERIFY()&&
            R::QUADRATIC_VARIANT_EXPRESSION{4095u}.VERIFY()&&R::CUBIC_FACILE_CREATIVE_EXPRESSION{4095u}.VERIFY()&&
            !R::TRIANGULAR_VARIANT_EXPRESSION{4096u}.VERIFY()&&
            !R::TRIANGULAR_VARIANT_EXPRESSION::ENCODE(invalid,out)&&out==99u&&
            !R::TRIANGULAR_VARIANT_EXPRESSION{0u}.READ(2u,out)&&out==99u&&
            R::BOUNDED(4096u,0u)&&!R::BOUNDED(4096u,1u)&&!R::BOUNDED(~0u,1u);
    }
};
struct ENCODER_ORG final {};
using LOCAL=SWE::nullRPC<ENCODER_ORG,RAW_OF_INVERSE_VARIANT_SQUARES,ENCODER_INT>;
static_assert(LOCAL::VERIFY());
}
