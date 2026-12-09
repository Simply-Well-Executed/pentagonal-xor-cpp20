// SPDX-License-Identifier: 0BSD
#pragma once
#include "FRESH_GitBlob_SHA1.hpp"
namespace FRESH_GitBlob::Newline {
// Observe only. CRLF across chunk boundaries is counted exactly once.
struct Counts {
    U64 bytes{},lf{},cr{},crlf{},nul{};
    Byte last{};
    constexpr bool update(const Byte* p,U64 n) noexcept {
        if((!p&&n)||n>max_bytes-bytes) return false;
        for(U64 i=0;i<n;++i) {
            Byte b=p[i];
            if(b==10) {++lf;if(bytes&&last==13) ++crlf;}
            if(b==13) ++cr;
            if(b==0) ++nul;
            last=b;++bytes;
        }
        return true;
    }
    constexpr bool same(const Counts& b) const noexcept {
        return bytes==b.bytes&&lf==b.lf&&cr==b.cr&&crlf==b.crlf&&nul==b.nul&&last==b.last;
    }
};
enum class Shape { unavailable, canonical_lf_shape, full_crlf_shape,
                   partial_crlf_shape, other_discrepancy };
// Shape describes counts, never proves the cause or recovers a hash.
constexpr Shape classify(const Counts& c,U64 bytes,U64 lf,bool complete) noexcept {
    if(!complete) return Shape::unavailable;
    if(!lf||lf>bytes||bytes>max_bytes-lf||c.nul||c.last!=10||
       c.lf!=lf||c.cr!=c.crlf||c.crlf>lf||c.bytes!=bytes+c.crlf)
        return Shape::other_discrepancy;
    if(!c.crlf) return Shape::canonical_lf_shape;
    if(c.crlf==lf) return Shape::full_crlf_shape;
    return Shape::partial_crlf_shape;
}
constexpr const char* label(Shape s) noexcept {
    switch(s) {
    case Shape::canonical_lf_shape:return "LF_SHAPE";
    case Shape::full_crlf_shape:return "CRLF_FULL_SHAPE";
    case Shape::partial_crlf_shape:return "CRLF_PARTIAL_SHAPE";
    case Shape::other_discrepancy:return "OTHER_DISCREPANCY";
    default:return "UNAVAILABLE";
    }
}
}
