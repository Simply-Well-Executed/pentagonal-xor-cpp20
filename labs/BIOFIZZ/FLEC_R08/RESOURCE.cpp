/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R08_RESOURCE.hpp"
namespace R=GLONASS::BIOFIZZ::FLEC_R08::RESOURCE;
namespace D=R::D;namespace M=R::M;
constexpr bool fixture() noexcept {
 D::WITNESS w[3]{};
 for(unsigned i=0;i<3;++i){w[i].token={i+1,i+1};w[i].result=true;w[i].phase=D::PHASE::RELEASED;}
 w[0].begin=10;w[0].end=20;w[1].begin=15;w[1].end=25;w[2].begin=25;w[2].end=30;
 R::OVERLAP t{};
 if(!R::overlap(w,3,t)||t.comparable_pairs!=3||t.positive_pairs!=1)return false;
 w[2].token=w[1].token;
 if(R::overlap(w,3,t)||t.positive_pairs!=1)return false;
 R::SAMPLE s{};s.reserved_pages=M::MAX_PAGES;s.private_commit=M::CEILING;
 if(!R::within_sample(s))return false;
 s.private_commit++;
 if(R::within_sample(s))return false;
 s.reserved_pages=1;s.private_commit=M::PAGE+1;
 return !R::within_sample(s);
}
static_assert(fixture());
int main(){return fixture()&&D::RELEASE_HOLD?0:1;}
