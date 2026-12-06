/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PERT_LONGAS_HPP
#define SWE_OCEANSTREAM_PERT_LONGAS_HPP
#include "OCEANSTREAM_PERT_VALIDATION.hpp"
#include "THAILONGA.hpp"
#include "toolong_q62_core.hpp"
#include "slidingtoolong.hpp"
#include "slipslidingtoolong.hpp"
#include "SLOPPY_BIG_BANG.hpp"
namespace OCEANSTREAM::PERT::LONGAS {
namespace S=swe::slidingtoolong;
namespace W=swe::slipslidingtoolong;
namespace J=SLOPPY_BIG_BANG;
using U64=unsigned long long;
static_assert(sizeof(U64)==8);
constexpr W::Register word(U64 v) noexcept {
    auto r=W::make_register(64,1);
    r.limb[0]=static_cast<W::u32>(v);
    r.limb[1]=static_cast<W::u32>(v>>32);
    r.digest=W::checksum(r);return r;
}
// Independent limb-based weighted addition. Never use wrapped output.
constexpr bool arithmetic(const SOURCE& s) noexcept {
    const auto canonical=duration(s);
    if(canonical.state!=STATE::EXACT&&canonical.state!=STATE::OVERFLOW)return false;
    auto sum=word(s.estimate.optimistic);
    const auto m=word(s.estimate.likely);
    for(unsigned i=0;i<5;++i){
        const auto a=W::add(sum,i==4?word(s.estimate.pessimistic):m);
        if(a.status!=W::Result::PASS)return false;
        if(a.carry_or_borrow)return canonical.state==STATE::OVERFLOW;
        sum=a.value;
    }
    return canonical.state==STATE::EXACT&&W::same(sum,word(canonical.ticks));
}
using PAIR=SWE::THAILONGA<SOURCE,EXACT_DURATION>;
constexpr PAIR observe(const SOURCE& s) noexcept {return SWE::AND(s,duration(s));}
constexpr bool transport(U64 v) noexcept {
    const auto p=S::PACK(v,0x50455254u);
    if(!S::PING(p)||S::JOIN(p)!=v)return false;
    for(unsigned b=8;b<=24;b+=8)if(!S::ROUNDTRIP(v,p.lane_tag,b))return false;
    const auto wide=W::project(word(v),512);
    if(wide.status!=W::Result::PASS)return false;
    const auto back=W::project(wide.value,64);
    return back.status==W::Result::PASS&&W::same(back.value,word(v));
}
// JEWELS are complement views of the existing gene mask, not numeric durations.
// Exercise every canonical gene, preserving source identity and NULL semantics.
constexpr bool jewels() noexcept {
    for(unsigned i=0;i<SUPERTOOLONG::GENE_COUNT;++i){
        const J::GENOME g{J::MASK{1}<<i,J::MASK{1}<<i};
        const auto v=J::DISCOVER_5D(J::OBSERVE_5D(i,g,false));
        const auto n=J::DISCOVER_5D(J::OBSERVE_5D(i,g,true));
        if(!v.jewel_is_not||!v.witness_valid||!v.roundtrip_identity||
           !n.null_present||n.roundtrip_identity)return false;
    }
    return true;
}
constexpr bool verify() noexcept {
    using VALIDATION::source;
    constexpr U64 max=~U64{0};
    const SOURCE cases[]{source(1,3,5,9),source(2,0,0,max),
        source(3,0,max/4+1,max/4+1),source(4,max/4,max/4,max/4),
        source(5,0,1,max),source(6,0,0,0)};
    for(const auto& s:cases){
        const auto p=observe(s);
        if(!arithmetic(s)||!transport(s.identity)||!transport(s.estimate.optimistic)||
           !transport(s.estimate.likely)||!transport(s.estimate.pessimistic)||
           !transport(s.estimate.revision)||!transport(s.estimate.receipt))return false;
        if(p.right.state==STATE::EXACT&&!transport(p.right.ticks))return false;
    }
    return jewels();
}
static_assert(verify());
}
#endif
