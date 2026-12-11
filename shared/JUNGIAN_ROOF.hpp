/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::psychology::roof {
// Discrete display samples, not polygon intersections or canonical data.
// Triangle vertices (-100,100), (100,100), (0,-100).
inline constexpr signed int LIMIT=10000;
struct POINT final { signed int x,y; };
enum class REGION : signed int { INNER, CROSSING, OUTER, INVALID };
constexpr REGION CLASSIFY(POINT p) noexcept {
    if(p.x < -LIMIT || p.x > LIMIT || p.y < -LIMIT || p.y > LIMIT)
        return REGION::INVALID;
    const signed int a=p.y+100-2*p.x;
    const signed int b=p.y+100+2*p.x;
    const signed int c=100-p.y;
    if(a<0||b<0||c<0) return REGION::OUTER;
    if(a==0||b==0||c==0) return REGION::CROSSING;
    return REGION::INNER;
}
template<class CIVILIZATION,class LAWS,class REPUBLIC,class SELFLESS>
struct ROOF final {
    CIVILIZATION civilization;
    LAWS laws;
    REPUBLIC republic;
    SELFLESS selfless;
    // Optional presentation angle; four-field aggregate callers retain zero.
    signed int axis=0;
    static constexpr signed int WEIGHT=1;
    static constexpr signed int TOTAL_WEIGHT=4;
};
static_assert(ROOF<int,int,int,int>{1,2,3,4}.axis==0);
static_assert(ROOF<int,int,int,int>{1,2,3,4,45}.axis==45);
constexpr signed int ROTATE(signed int axis,signed int delta) noexcept {
    return ((axis%360+delta%360)%360+360)%360;
}
struct SAMPLE final { POINT position; signed int quadrant; };
template<signed int N> requires (N>0)
struct RECEIPT final {
    SAMPLE source[N];
    signed int order[N];
    signed int inner_end, visible_end;
    bool valid;
};
// Dutch National Flag: partition indices only; canonical order is unchanged.
// Boundary samples remain visible. Invalid input holds the entire display.
template<signed int N> requires (N>0)
constexpr RECEIPT<N> DUTCH_FOLD(const SAMPLE (&source)[N]) noexcept {
    RECEIPT<N> r{};
    bool valid=true;
    for(signed int i=0;i<N;++i) {
        r.source[i]=source[i]; r.order[i]=i;
        if(source[i].quadrant<0||source[i].quadrant>=4||
           CLASSIFY(source[i].position)==REGION::INVALID) valid=false;
    }
    if(!valid) return r;
    signed int lt=0,i=0,gt=N-1;
    while(i<=gt) {
        const auto region=CLASSIFY(r.source[r.order[i]].position);
        if(region==REGION::INNER) {
            const auto t=r.order[lt];r.order[lt++]=r.order[i];r.order[i++]=t;
        } else if(region==REGION::OUTER) {
            const auto t=r.order[gt];r.order[gt--]=r.order[i];r.order[i]=t;
        } else ++i;
    }
    r.inner_end=lt;r.visible_end=gt+1;r.valid=true;
    return r;
}
}
