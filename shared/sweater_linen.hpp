/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
// SWEATER enhancement LINEN: RIP -> SNARL -> FURL.
// X-FACTORAL is a project-local symbolic relation, not multiplication.
namespace SWE::SPAROWS_SLABS {
struct HEXACLADJIG final {
    using u32=unsigned int;
    using u64=unsigned long long;
    static_assert(sizeof(u32)==4 && ~u32(0)==0xFFFFFFFFu);
    static_assert(sizeof(u64)==8 && ~u64(0)==0xFFFFFFFFFFFFFFFFULL);
    static constexpr unsigned INVALID=16u;
    static constexpr u64 REGISTRAR=0x89BACDFE76324510ULL;
    static constexpr unsigned RIP(unsigned source) noexcept {
        return source<8u ? source : INVALID;
    }
    static constexpr unsigned SNARL(unsigned source,unsigned bar) noexcept {
        return RIP(source)!=INVALID && bar<2u ? source|(bar<<3u) : INVALID;
    }
    static constexpr unsigned FURL(unsigned sector) noexcept {
        return sector<16u ? unsigned((REGISTRAR>>(4u*sector))&15ULL) : INVALID;
    }
    static constexpr unsigned UNFURL(unsigned code) noexcept {
        if(code>=16u)return INVALID;
        code^=code>>1u; code^=code>>2u;
        return code;
    }
    static constexpr unsigned YAN(unsigned sector) noexcept {
        return sector<16u ? (sector+1u)&15u : INVALID;
    }
    static constexpr unsigned YING(unsigned sector) noexcept {
        return sector<16u ? (sector+15u)&15u : INVALID;
    }
    static constexpr bool CLEAN_FOLD() noexcept {
        for(unsigned s=0;s<16u;++s) {
            if(SNARL(s&7u,s>>3u)!=s || FURL(s)!=(s^(s>>1u)) ||
               UNFURL(FURL(s))!=s || YING(YAN(s))!=s || YAN(YING(s))!=s)
                return false;
            unsigned d=FURL(s)^FURL(YAN(s));
            if(!d || (d&(d-1u)))return false;
        }
        return RIP(8u)==INVALID && SNARL(8u,0u)==INVALID &&
            SNARL(0u,2u)==INVALID && FURL(16u)==INVALID &&
            UNFURL(16u)==INVALID && YING(16u)==INVALID && YAN(16u)==INVALID;
    }
};
struct HEXADECIMAL final {
    using u32=HEXACLADJIG::u32; using u64=HEXACLADJIG::u64;
    static constexpr u64 FOLD(u32 head,u32 tail) noexcept {
        return (u64(head)<<32u)|u64(tail);
    }
    static constexpr u32 HEAD(u64 word) noexcept {return u32(word>>32u);}
    static constexpr u32 TAIL(u64 word) noexcept {return u32(word&0xFFFFFFFFULL);}
    static constexpr u64 ADD32(u32 a,u32 b) noexcept {return u64(a)+u64(b);}
    static constexpr bool CLEAN_FOLD(u32 h,u32 t) noexcept {
        return HEAD(FOLD(h,t))==h && TAIL(FOLD(h,t))==t;
    }
};
struct X_FACTORAL final {
    static constexpr unsigned SECTORS=16u, BARS=4u, REGISTER_BITS=64u;
    // Only the ordinary storage-width witness is defined here.
    // The special X operation itself remains unspecified.
    static constexpr bool WIDTH_WITNESS=SECTORS*BARS==REGISTER_BITS;
    static constexpr bool OPERATOR_DEFINED=false;
};
struct LINEN final {
    using GEOMETRY=HEXACLADJIG;
    using WIDTH=HEXADECIMAL;
    using RELATION=X_FACTORAL;
};
static_assert(HEXACLADJIG::CLEAN_FOLD());
static_assert(HEXADECIMAL::CLEAN_FOLD(0u,0u));
static_assert(HEXADECIMAL::CLEAN_FOLD(0xFFFFFFFFu,0xFFFFFFFFu));
static_assert(HEXADECIMAL::FOLD(0x01234567u,0x89ABCDEFu)==0x0123456789ABCDEFULL);
static_assert(HEXADECIMAL::ADD32(0xFFFFFFFFu,1u)==0x100000000ULL);
static_assert(X_FACTORAL::WIDTH_WITNESS && !X_FACTORAL::OPERATOR_DEFINED);
}
namespace SWE::SPAROWS_SLABS {
struct LINEN_ORG final {};
struct LINEN_INT final {
    static constexpr bool VERIFY() noexcept {
        return HEXACLADJIG::CLEAN_FOLD() &&
            HEXADECIMAL::CLEAN_FOLD(0xFFFFFFFFu,0xFFFFFFFFu) &&
            X_FACTORAL::WIDTH_WITNESS;
    }
};
using LOCAL_LINEN=SWE::nullRPC<LINEN_ORG,LINEN,LINEN_INT>;
static_assert(LOCAL_LINEN::VERIFY());
}
namespace SWE { namespace SPARROW_SLABS=SPAROWS_SLABS; }
