/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS_COOKING11_OZZUS_GEOMETRY.hpp"
namespace O=GLONASS::COOKING11::OZZUS;
namespace G=O::GEOMETRY;
constexpr bool CHECK() noexcept {
 constexpr O::K::BINDING b{23,1,7,9};
 O::J::RECORD r{};r.custody={23,1,7};
 O::STATE s{};if(!O::BEGIN(s,b,r,{2,80,true})||!O::SEEK(s,r,b,56))return false;
 auto v=G::PROJECT({G::vertices[4],s.clock,s.seam});
 if(!G::BIND(v,s,r,b))return false;
 auto bad=v;bad.time.tock++;if(G::BIND(bad,s,r,b))return false;
 bad=v;bad.seam++;if(G::BIND(bad,s,r,b))return false;
 if(G::BIND(v,s,r,{23,1,7,10}))return false;
 G::POINT5 q{};auto max=G::PROJECT({{G::Q::EDGE-1,G::Q::EDGE-1,G::Q::EDGE-1},s.clock,113});
 if(!G::UNPROJECT(max,q)||q.xyz.x!=G::Q::EDGE-1||q.xyz.y!=G::Q::EDGE-1||q.xyz.z!=G::Q::EDGE-1)return false;
 return G::TOPOLOGY()&&G::FIXTURES();
}
static_assert(CHECK());
int main(){return CHECK()?0:1;}
