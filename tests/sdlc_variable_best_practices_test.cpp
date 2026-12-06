/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/SDLC_VARIABLE_BEST_PRACTICES_MODEL.hpp"
namespace S=SWE::SDLC_VARIABLE_BEST_PRACTICES_MODEL;
constexpr bool verify() noexcept {
    for(long long v=-1;v<=301;++v){
        for(unsigned r=0;r<2;++r){
            unsigned out=999;
            const bool ok=S::RESPIRATION(v,r!=0,out);
            const bool expected=v>=0&&v<=300;
            if(ok!=expected)return false;
            if(out!=(expected?(r?0u:static_cast<unsigned>(v)):999u))return false;
        }
    }
    unsigned long long out=37;
    if(S::USER_TYPE_CASING_NOT_GUESSING(1,2,1,out)||out!=37)return false;
    if(S::USER_TYPE_CASING_NOT_GUESSING(0,-1,1,out)||out!=37)return false;
    constexpr long long hi=9223372036854775807LL;
    constexpr long long lo=-hi-1;
    if(S::USER_TYPE_CASING_NOT_GUESSING(lo,0,hi,out)||out!=37)return false;
    if(!S::USER_TYPE_CASING_NOT_GUESSING(hi,0,hi,out)||out!=static_cast<unsigned long long>(hi))return false;
    return true;
}
static_assert(verify());
int main(){return verify()?0:1;}
