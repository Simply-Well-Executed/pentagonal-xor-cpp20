/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BM02_02_DUPLEX_DISTURBED_R01.hpp"
namespace SWE::BIOFIZZ::BM02_02_BIVOXUM_R01 {
namespace X=BM02_02_DUPLEX_DISTURBED_R01;namespace R=X::R;
using W=X::W;using C=X::C;
enum class Role:W { root,parent,payload,shadow };
enum class Status:W { invalid_pair,duplex_rejected,candidate_only };
struct Address { Role role{Role::root}; W expanded{-1LL},route{-1LL},cell{-1LL}; };
struct Layout {
 Status status{Status::invalid_pair}; W seed_a{-1LL},seed_b{-1LL};
 W shadow_a{-1LL},shadow_b{-1LL};
 Address slot[64]{};
};
constexpr bool same(Address a,Address b) noexcept {
 return a.role==b.role&&a.expanded==b.expanded&&a.route==b.route&&a.cell==b.cell;
}
constexpr bool valid_cell(W x) noexcept {return x>=0LL&&x<16LL;}
constexpr bool reverse_z_cline(W x,W& out) noexcept {
 if(x<0LL||x>=64LL)return false;
 out=63LL-x;return true;
}
constexpr bool decode(W x,Address& out) noexcept {
 if(x<0LL||x>=64LL)return false;
 const W k=x<32LL?x:63LL-x;
 out={x<32LL?Role::payload:Role::shadow,x,k/16LL,k%16LL};return true;
}
// Scheduling/address projection only. Original SOURCE and seeds remain in custody.
constexpr Layout layout(W a,W b) noexcept {
 Layout r{};
 if(!valid_cell(a)||!valid_cell(b)||a==b)return r;
 r.seed_a=a;r.seed_b=b;r.shadow_a=63LL-a;r.shadow_b=63LL-(16LL+b);
 r.slot[0]={Role::root,-1LL,-1LL,-1LL};r.slot[1]={Role::parent,-1LL,-1LL,-1LL};
 W n=2LL;
 for(W x=0LL;x<64LL;++x){
  if(x==r.shadow_a||x==r.shadow_b)continue;
  if(!decode(x,r.slot[n]))return Layout{};
  ++n;
 }
 if(n!=64LL)return Layout{};
 r.status=Status::candidate_only;return r;
}
// Audit lookup: excluded shadows retain their expanded addresses in Layout.
constexpr bool locate(const Layout& l,W expanded,W& slot) noexcept {
 if(l.status!=Status::candidate_only||expanded<0LL||expanded>=64LL)return false;
 for(W i=2LL;i<64LL;++i)if(l.slot[i].expanded==expanded){slot=i;return true;}
 return false;
}
struct Report {
 Layout addresses{}; X::Report duplex{};
};
// No replacement of the 41-equation residual report with an address census.
constexpr Report bivoxum(const R::Input& source,const R::Witness& base,
 const R::Witness& observed,W a,W b) noexcept {
 Report r{};r.addresses=layout(a,b);
 if(r.addresses.status!=Status::candidate_only)return r;
 r.duplex=X::duplex(source,base,observed,a,b);
 if(r.duplex.status!=X::Status::disturbed_candidate)r.addresses.status=Status::duplex_rejected;
 return r;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
