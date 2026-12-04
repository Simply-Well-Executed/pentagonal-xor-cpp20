/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ATOMICTOOLONG.hpp"
namespace A=ATOMICTOOLONG;
constexpr bool check(){
    const auto c=A::H::T::SOURCE();
    for(unsigned i=0;i<c.size;++i){
        const auto r=A::OBSERVE(c.keys[i]);
        if(!A::VALIDATE(A::HUALAO(r)))return false;
        for(unsigned bit=0;bit<64;++bit){
            auto bad=r;bad.display^=1ULL<<bit;
            if(A::VALIDATE(A::HUALAO(bad)))return false;
            bad=r;bad.source.source^=1ULL<<bit;
            if(A::VALIDATE(A::HUALAO(bad)))return false;
        }
    }
    return c.size==12&&!A::VALIDATE(A::HUALAO(A::OBSERVE(256)));
}
static_assert(A::VALIDATE(A::HUALAO(A::EYESNORTH)));
int main(){
    if(!check())return 1;
    const auto c=A::H::T::SOURCE();
    for(unsigned i=0;i<c.size;++i){
        const auto r=A::OBSERVE(c.keys[i]);
        auto x=A::TO_TOOLONG(r);
        if(!A::VALIDATE(A::HUALAO(A::FROM_TOOLONG(x))))return 2;
        x.display+=A::TOOLONG::from_unsigned(~0ULL)+A::TOOLONG{1};
        if(A::VALIDATE(A::HUALAO(A::FROM_TOOLONG(x))))return 3;
    }
    return 0;
}
