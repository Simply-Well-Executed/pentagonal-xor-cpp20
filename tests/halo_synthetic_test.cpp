/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/HALO.hpp"
namespace {
using namespace swe::halo;
constexpr REVIEW allowed{true,true,true,true,true};
template<unsigned N> constexpr bool expect(const BYTE (&b)[N], STATE want) noexcept {
    BYTE copy[N]{};
    for(unsigned i=0;i<N;++i) copy[i]=b[i];
    const auto t=INSPECT({copy,N,KIND::UTF8},allowed);
    for(unsigned i=0;i<N;++i) if(copy[i]!=b[i]) return false;
    return t.state==want && PUBLIC_DECISION(t)==want;
}
constexpr bool policy() noexcept {
    constexpr BYTE b[]{65};
    unsigned accepted=0;
    for(unsigned m=0;m<32;++m){
        REVIEW r{bool(m&1),bool(m&2),bool(m&4),bool(m&8),bool(m&16)};
        const auto t=INSPECT({b,1,KIND::UTF8},r);
        const auto want=m==31?STATE::QUALIFIED_LOCAL:STATE::HOLD;
        if(t.state!=want||PUBLIC_DECISION(t)!=want) return false;
        if(m!=31 && (t.size||t.controls||t.isolates||t.joiners||
                     t.valid_utf8||t.balanced)) return false;
        if(t.state==STATE::QUALIFIED_LOCAL) ++accepted;
    }
    return accepted==1 &&
        INSPECT({nullptr,1,KIND::UTF8},allowed).state==STATE::HOLD &&
        INSPECT({b,0,KIND::UTF8},allowed).state==STATE::HOLD &&
        INSPECT({b,1,KIND::BINARY},allowed).state==STATE::HOLD &&
        INSPECT({b,1,static_cast<KIND>(255)},allowed).state==STATE::HOLD;
}
constexpr bool encoding() noexcept {
    constexpr BYTE valid[]{0x41,0xC2,0xA0,0xE4,0xB8,0xAD,0xF0,0x9F,0x98,0x80};
    constexpr BYTE upper[]{0xF4,0x8F,0xBF,0xBF};
    constexpr BYTE stray[]{0x80};
    constexpr BYTE over2[]{0xC0,0xAF};
    constexpr BYTE over3[]{0xE0,0x80,0xAF};
    constexpr BYTE over4[]{0xF0,0x80,0x80,0xAF};
    constexpr BYTE surrogate[]{0xED,0xA0,0x80};
    constexpr BYTE beyond[]{0xF4,0x90,0x80,0x80};
    constexpr BYTE badlead[]{0xF5,0x80,0x80,0x80};
    constexpr BYTE truncated[]{0xE2,0x82};
    constexpr BYTE badcont[]{0xE2,0x41,0x82};
    constexpr BYTE nul[]{0};
    constexpr BYTE c0[]{1};
    constexpr BYTE c1[]{0xC2,0x85};
    constexpr BYTE embedding[]{0xE2,0x80,0xAE};
    constexpr BYTE whitespace[]{9,10,13,65};
    return expect(valid,STATE::QUALIFIED_LOCAL)&&expect(upper,STATE::QUALIFIED_LOCAL)&&
        expect(whitespace,STATE::QUALIFIED_LOCAL)&&expect(stray,STATE::HOLD)&&
        expect(over2,STATE::HOLD)&&expect(over3,STATE::HOLD)&&expect(over4,STATE::HOLD)&&
        expect(surrogate,STATE::HOLD)&&expect(beyond,STATE::HOLD)&&expect(badlead,STATE::HOLD)&&
        expect(truncated,STATE::HOLD)&&expect(badcont,STATE::HOLD)&&
        expect(nul,STATE::HOLD)&&expect(c0,STATE::HOLD)&&expect(c1,STATE::HOLD)&&
        expect(embedding,STATE::HOLD);
}
constexpr bool bidi() noexcept {
    constexpr BYTE nested[]{0xE2,0x81,0xA6,0xE2,0x81,0xA7,0xE2,0x81,0xA8,
        65,0xE2,0x80,0x8C,0xE2,0x80,0x8D,0xE2,0x81,0xA9,0xE2,0x81,0xA9,0xE2,0x81,0xA9};
    constexpr BYTE extra[]{0xE2,0x81,0xA9};
    constexpr BYTE open[]{0xE2,0x81,0xA6};
    constexpr BYTE newline[]{0xE2,0x81,0xA6,10,0xE2,0x81,0xA9};
    constexpr BYTE cr[]{0xE2,0x81,0xA6,13,0xE2,0x81,0xA9};
    constexpr BYTE nel[]{0xE2,0x81,0xA6,0xC2,0x85,0xE2,0x81,0xA9};
    constexpr BYTE ls[]{0xE2,0x81,0xA6,0xE2,0x80,0xA8,0xE2,0x81,0xA9};
    constexpr BYTE ps[]{0xE2,0x81,0xA6,0xE2,0x80,0xA9,0xE2,0x81,0xA9};
    constexpr BYTE literal[]{'&','#','x','6','1',';'};
    const auto t=INSPECT({nested,sizeof(nested),KIND::UTF8},allowed);
    return expect(nested,STATE::QUALIFIED_LOCAL)&&t.isolates==6&&t.joiners==2&&
        t.size==sizeof(nested)&&t.valid_utf8&&t.balanced&&!t.controls&&
        expect(extra,STATE::HOLD)&&expect(open,STATE::HOLD)&&expect(newline,STATE::HOLD)&&
        expect(cr,STATE::HOLD)&&expect(nel,STATE::HOLD)&&expect(ls,STATE::HOLD)&&
        expect(ps,STATE::HOLD)&&expect(literal,STATE::QUALIFIED_LOCAL);
}
constexpr bool output() noexcept {
    const TAIL good{STATE::QUALIFIED_LOCAL,1,0,0,0,true,true};
    if(PUBLIC_DECISION(good)!=STATE::QUALIFIED_LOCAL) return false;
    for(unsigned m=0;m<32;++m){
        TAIL t=good;
        if(m&1)t.state=STATE::HOLD;
        if(m&2)t.valid_utf8=false;
        if(m&4)t.balanced=false;
        if(m&8)t.controls=1;
        if(m&16)t.size=0;
        if(PUBLIC_DECISION(t)!=(m?STATE::HOLD:STATE::QUALIFIED_LOCAL))return false;
    }
    auto t=good;t.size=LIMIT+1;
    return PUBLIC_DECISION(t)==STATE::HOLD;
}
static_assert(policy()&&encoding()&&bidi()&&output());
}
int main(){
    if(!policy()||!encoding()||!bidi()||!output()) return 1;
    BYTE b[LIMIT+1]{};
    for(unsigned i=0;i<LIMIT+1;++i)b[i]=65;
    if(INSPECT({b,LIMIT,KIND::UTF8},allowed).state!=STATE::QUALIFIED_LOCAL)return 2;
    if(INSPECT({b,LIMIT+1,KIND::UTF8},allowed).state!=STATE::HOLD)return 3;
    for(unsigned i=0;i<LIMIT+1;++i)if(b[i]!=65)return 4;
    return 0;
}
