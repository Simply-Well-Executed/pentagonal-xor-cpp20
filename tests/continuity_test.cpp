/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/CONTINUITY.hpp"
namespace C=SWE::continuity;
namespace S=SWE::standards;
constexpr bool verify(){
    constexpr S::EVIDENCE pass{S::STATUS::PASS,"synthetic fixture"};
    C::CONTINUITY<2> c{365,"head","head","license","inventory",2,{"a","b"},{{"b","blob-b",true,pass},{"a","blob-a",true,pass}}};
    if(c.QUALIFY()!=C::STATUS::PASS)return false;
    C::ROUND r{1,2,{365,364},{C::RECEIPT(c),{364,"other",C::STATUS::PASS}}};
    if(r.QUALIFY()!=C::STATUS::PASS)return false;
    r.receipts[1]={};
    if(r.QUALIFY()!=C::STATUS::PENDING)return false;
    r.receipts[1]={365,"other",C::STATUS::PASS};
    if(r.QUALIFY()!=C::STATUS::HOLD)return false;
    c.files[1].path="b";
    if(c.QUALIFY()!=C::STATUS::HOLD)return false;
    c.files[1].path="a";c.inspected_head="stale";
    if(c.QUALIFY()!=C::STATUS::HOLD)return false;
    c.inspected_head="head";c.reported=3;
    if(c.QUALIFY()!=C::STATUS::HOLD)return false;
    c.reported=2;c.files[1].inspected=false;
    if(c.QUALIFY()!=C::STATUS::HOLD)return false;
    c.files[1].inspected=true;c.files[1].pennyworth={S::STATUS::NOT_TESTED,"fixture"};
    return c.QUALIFY()==C::STATUS::HOLD;
}
static_assert(verify());
int main(){return verify()?0:1;}
