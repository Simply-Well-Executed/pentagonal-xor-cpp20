/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_02_BIVOXUM_R01.hpp"
namespace {
namespace B=SWE::BIOFIZZ::BM02_02_BIVOXUM_R01;namespace R=B::R;
using W=B::W;using S=B::Status;using K=B::Role;
constexpr bool census() noexcept {
 W pairs=0LL;
 for(W a=0LL;a<16LL;++a)for(W b=0LL;b<16LL;++b){
  const auto l=B::layout(a,b);
  if(a==b){if(l.status!=S::invalid_pair)return false;continue;}
  if(l.status!=S::candidate_only||l.seed_a!=a||l.seed_b!=b||
     l.shadow_a!=63LL-a||l.shadow_b!=47LL-b||
     l.slot[0].role!=K::root||l.slot[1].role!=K::parent)return false;
  W kept=0LL,removed=0LL;
  for(W x=0LL;x<64LL;++x){
   W s=-9LL,mirror=-9LL,back=-9LL;B::Address d{},md{};
   if(!B::reverse_z_cline(x,mirror)||!B::reverse_z_cline(mirror,back)||back!=x||
      !B::decode(x,d)||!B::decode(mirror,md)||d.route!=md.route||d.cell!=md.cell||d.role==md.role)return false;
   const bool omitted=x==l.shadow_a||x==l.shadow_b;
   if(B::locate(l,x,s)==omitted)return false;
   if(omitted){if(s!=-9LL||d.role!=K::shadow)return false;++removed;}
   else {if(s<2LL||s>=64LL||!B::same(l.slot[s],d))return false;++kept;}
  }
  if(kept!=62LL||removed!=2LL)return false;++pairs;
 }
 W sentinel=-9LL;B::Address d{};
 return pairs==240LL&&B::layout(-1LL,2LL).status==S::invalid_pair&&
 B::layout(0LL,16LL).status==S::invalid_pair&&
 !B::reverse_z_cline(64LL,sentinel)&&sentinel==-9LL&&!B::decode(-1LL,d);
}
bool integration() noexcept {
 constexpr R::Input x={4LL,{{{1LL,0LL},{}},{{1LL,0LL},{}},{{1LL,0LL},{}},{{-1LL,0LL},{}}}};
 R::Witness b{};if(R::evaluate(x,b)!=R::Status::candidate_only)return false;
 R::Witness o=b;o.joint[0][2].re.a=-1LL;o.joint[2][0].re.a=-1LL;
 const R::Witness before=o;
 const auto r=B::bivoxum(x,b,o,2LL,8LL);
 return r.addresses.status==S::candidate_only&&r.addresses.shadow_a==61LL&&r.addresses.shadow_b==39LL&&
 r.duplex.status==B::X::Status::disturbed_candidate&&R::same(r.duplex.disturbed,before)&&R::same(o,before)&&
 B::bivoxum(x,b,o,2LL,9LL).addresses.status==S::duplex_rejected;
}
}
int main(){return census()&&integration()&&B::RELEASE_HOLD&&!B::NATIVE_QUALIFIED&&!B::INDEPENDENT_PENCE?0:1;}
