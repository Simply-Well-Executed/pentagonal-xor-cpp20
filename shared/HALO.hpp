/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once

namespace swe::halo {
// Local bounded synthetic evidence inspection. No text normalization,
// identity inference, network, logging, allocation, or evidence mutation.
using BYTE = unsigned char;
inline constexpr unsigned LIMIT = 4096u;
enum class STATE : unsigned char { HOLD, QUALIFIED_LOCAL };
enum class KIND : unsigned char { BINARY, UTF8 };
struct HEAD {
    const BYTE* bytes{};
    unsigned size{};
    KIND kind{};
};
struct REVIEW {
    bool authorized{};
    bool synthetic_fixture{};
    bool provenance_reviewed{};
    bool privacy_reviewed{};
    bool disclosure_reviewed{};
};
struct TAIL {
    STATE state{STATE::HOLD};
    unsigned size{};
    unsigned controls{};
    unsigned isolates{};
    unsigned joiners{};
    bool valid_utf8{};
    bool balanced{};
};
struct CODEPOINT { unsigned value{}; unsigned width{}; };
constexpr CODEPOINT DECODE(const BYTE* p,unsigned n) noexcept {
    if (!p || !n) return {};
    const unsigned a=p[0];
    if(a<128u) return {a,1u};
    unsigned w=0u,v=0u,min=0u;
    if(a>=0xC2u&&a<=0xDFu){w=2u;v=a&31u;min=128u;}
    else if(a>=0xE0u&&a<=0xEFu){w=3u;v=a&15u;min=2048u;}
    else if(a>=0xF0u&&a<=0xF4u){w=4u;v=a&7u;min=65536u;}
    else return {};
    if(n<w) return {};
    for(unsigned i=1u;i<w;++i){
        if((p[i]&0xC0u)!=0x80u) return {};
        v=(v<<6u)|(p[i]&63u);
    }
    if(v<min||v>0x10FFFFu||(v>=0xD800u&&v<=0xDFFFu)) return {};
    return {v,w};
}
constexpr TAIL INSPECT(HEAD h, REVIEW r) noexcept {
    TAIL t{};
    if(!r.authorized||!r.synthetic_fixture||!r.provenance_reviewed||
       !r.privacy_reviewed||!r.disclosure_reviewed||
       !h.bytes||!h.size||h.size>LIMIT) return t;
    t.size=h.size;
    // Binary is not text; no byte-derived claims or publication.
    if(h.kind!=KIND::UTF8) return t;
    unsigned depth=0u;
    for(unsigned i=0u;i<h.size;){
        const auto c=DECODE(h.bytes+i,h.size-i);
        if(!c.width) return t;
        i+=c.width;
        const unsigned v=c.value;
        if(v>=0x2066u&&v<=0x2068u){++depth;++t.isolates;}
        else if(v==0x2069u){
            ++t.isolates;
            if(!depth) return t;
            --depth;
        } else if((v==10u||v==13u||v==0x2029u||v==0x2028u||
                   v==0x85u)&&depth) return t;
        if(v==0x200Cu||v==0x200Du) ++t.joiners;
        if(v==0u|| (v<32u&&v!=9u&&v!=10u&&v!=13u)||
           (v>=127u&&v<=159u)||(v>=0x202Au&&v<=0x202Eu))
            ++t.controls;
    }
    t.valid_utf8=true;
    t.balanced=depth==0u;
    if(t.balanced&&!t.controls) t.state=STATE::QUALIFIED_LOCAL;
    return t;
}
// Only a coarse decision leaves the local inspection boundary.
// Even a qualified fixture is not permission to publish raw evidence.
constexpr STATE PUBLIC_DECISION(TAIL t) noexcept {
    return t.state==STATE::QUALIFIED_LOCAL && t.valid_utf8 &&
           t.balanced && !t.controls && t.size && t.size<=LIMIT
           ? STATE::QUALIFIED_LOCAL : STATE::HOLD;
}
}
