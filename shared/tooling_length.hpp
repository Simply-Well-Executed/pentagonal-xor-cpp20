/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace SWE::TOOLing {
struct LENGTH final {
    struct RESULT { bool VALID; unsigned VALUE; };
    static constexpr RESULT DIVIDE(unsigned bits,unsigned dimensions) noexcept {
        if(!bits||!dimensions||dimensions>bits||bits%dimensions)return {false,0u};
        return {true,bits/dimensions};
    }
    template<unsigned B,unsigned D> struct EXACT final {
        static constexpr RESULT WITNESS=DIVIDE(B,D);
        static_assert(WITNESS.VALID,"LENGTH requires positive exactly divisible dimensions");
        static constexpr unsigned VALUE=WITNESS.VALUE;
    };
};
struct LENGTH_ORG final {};
struct LENGTH_INT final {
    static constexpr bool VERIFY() noexcept {
        return LENGTH::EXACT<12,1>::VALUE==12&&LENGTH::EXACT<12,2>::VALUE==6&&
            LENGTH::EXACT<12,3>::VALUE==4&&LENGTH::EXACT<12,4>::VALUE==3&&
            LENGTH::EXACT<12,6>::VALUE==2&&LENGTH::EXACT<12,12>::VALUE==1&&
            !LENGTH::DIVIDE(12,0).VALID&&!LENGTH::DIVIDE(12,5).VALID&&
            !LENGTH::DIVIDE(0,1).VALID&&!LENGTH::DIVIDE(12,13).VALID;
    }
};
using LOCAL_LENGTH=SWE::nullRPC<LENGTH_ORG,LENGTH,LENGTH_INT>;
static_assert(LOCAL_LENGTH::VERIFY());
}
