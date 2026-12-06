/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/OPENSOURCE_LITTLE_ENDEAN.hpp"
namespace E=BANKING::OPENSOURCE_LITTLE_ENDEAN;
constexpr bool fixtures() noexcept {
    constexpr E::U64 max=~E::U64{0};
    const auto b=E::ENCODE(0x0123456789abcdefULL);
    if(b.value[0]!=0xef || b.value[7]!=1)return false;
    const auto whole=E::LOGIC(100000000,{{10000000,1},1});
    const auto sat=E::LOGIC(1,{{10000000,1},1});
    const auto half=E::LOGIC(50000000,{{10000000,1},1});
    return whole.status==BANKING::STATUS::REPORTED &&
        whole.exact_cents.numerator==10000000 && whole.exact_cents.denominator==1 &&
        sat.exact_cents.numerator==1 && sat.exact_cents.denominator==10 &&
        half.exact_cents.numerator==5000000 && half.exact_cents.denominator==1 &&
        E::LOGIC(max,{{max,1},1}).status==BANKING::STATUS::HOLD &&
        E::LOGIC(1,{{1,0},1}).status==BANKING::STATUS::HOLD &&
        E::LOGIC(1,{{1,1},0}).status==BANKING::STATUS::HOLD &&
        E::LOGIC(1,{{0,1},1}).status==BANKING::STATUS::HOLD &&
        E::LOGIC(0,{{10000000,1},1}).exact_cents.denominator==1 &&
        E::DECODE(E::ENCODE(max))==max &&
        !E::REALIZATION({1,0}).valid;
}
static_assert(fixtures());
int main(){
    if(!fixtures())return 1;
    for(E::U64 i=0;i<65536;++i){
        if(E::DECODE(E::ENCODE(i))!=i)return 2;
        if(E::DECODE(E::ALTERNATOR(E::ALTERNATOR(E::ENCODE(i))))!=i)return 3;
    }
    for(unsigned i=0;i<64;++i) {
        const E::U64 bit=1ULL<<i;
        if(E::DECODE(E::ENCODE(bit))!=bit)return 4;
    }
    for(E::U64 a=0;a<100;++a)for(E::U64 b=1;b<100;++b){
        const auto r=E::REALIZATION({a,b});
        const auto q=a/b,m=a%b;
        const auto d=r.value*b>a?r.value*b-a:a-r.value*b;
        if(!r.valid||r.remainder!=m||r.denominator!=b||d>m||d>b-m||
           (2*m==b&&!(r.value&1))||r.value<q||r.value>q+1)return 5;
    }
    return 0;
}
