/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
 // SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_formulium.hpp"
namespace YEAGERFWA::OPM {
inline constexpr unsigned CAPACITY=256, POSITIONS=4;
struct WITNESS {
    unsigned source_id, position[POSITIONS], mask;
    bool valid, preserved;
};
constexpr WITNESS OBSERVE(unsigned id) noexcept {
    WITNESS w{id,{},0,id<CAPACITY,false};
    if(!w.valid)return w;
    for(unsigned i=0;i<POSITIONS;++i) {
        const unsigned r=(id>>(6-2*i))&3u;
        w.position[i]=r; w.mask|=1u<<r;
    }
    w.preserved=w.mask==15;
    return w;
}
constexpr bool CLIPPING(const WITNESS& w) noexcept {
    const auto r=OBSERVE(w.source_id);
    if(!r.valid||!w.valid||!r.preserved||!w.preserved||w.mask!=r.mask)return false;
    for(unsigned i=0;i<POSITIONS;++i)if(w.position[i]!=r.position[i])return false;
    return true;
}
constexpr unsigned VISIBLE_KEY(const WITNESS& w) noexcept {
    if(!CLIPPING(w))return CAPACITY;
    unsigned key=0;
    for(unsigned p:w.position)key=key*4+(p==3?0:p);
    return key;
}
struct STREAM {
    unsigned long long admitted[4]{}, visible[4]{};
    unsigned permutations{}, unique{};
};
constexpr STREAM SCAN(bool reverse) noexcept {
    STREAM s{};
    for(unsigned i=0;i<CAPACITY;++i) {
        const unsigned id=reverse?CAPACITY-1-i:i;
        const auto w=OBSERVE(id);
        if(!CLIPPING(w))continue;
        s.admitted[id/64]|=1ULL<<(id%64);
        ++s.permutations;
        const unsigned key=VISIBLE_KEY(w);
        const auto bit=1ULL<<(key%64);
        if(!(s.visible[key/64]&bit)){s.visible[key/64]|=bit;++s.unique;}
    }
    return s;
}
struct RECEIPT { STREAM forward, backward; bool reconciled; };
constexpr RECEIPT COREAOING() noexcept {
    const auto f=SCAN(false), b=SCAN(true);
    bool same=f.permutations==24&&b.permutations==24&&f.unique==12&&b.unique==12;
    using C=SWE::PHYSICS_LAB::FORMULIUM::SILVERHAND_JUSTICE;
    for(unsigned i=0;i<4;++i) {
        const auto a=C::COREAO(f.admitted[i],b.admitted[i],0,0);
        const auto v=C::COREAO(f.visible[i],b.visible[i],0,0);
        same=same&&a.shell==0&&v.shell==0;
    }
    return {f,b,same};
}
static_assert(COREAOING().reconciled);
static_assert(!CLIPPING(OBSERVE(256)));
static_assert(!CLIPPING(OBSERVE(0)));
}
