/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_NEIGHBORHOOD_R10.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace N=GLONASS::BIOFIZZ::NEIGHBORHOOD_R10;
using R=N::R::Result;
constexpr N::Link rep(N::U id,N::U segment,unsigned a,unsigned b,bool f=true) noexcept {
 return {id,segment,a,b,N::Control::REP,true,false,true,f};
}
constexpr bool fixtures() noexcept {
 // Abstract 51/52 open paths and 53 closed distribution segment.
 // Two physical links between 0 and 1 are distinct, not duplicate IDs.
 N::Graph g{1,1,6,8,{
 rep(1,51,0,2),rep(2,51,2,3),rep(3,51,3,1,false),
 rep(4,52,0,4),rep(5,52,4,5),rep(6,52,5,1,false),
 rep(7,53,0,1),rep(8,53,0,1,false)}};
 N::Audit a{};N::Route p{};
 if(N::admit(g,a)!=R::PASS||a.forwarding!=5||
 N::route(g,3,5,p)!=R::PASS||p.count!=5||p.station[2]!=0)return false;
 // All three segments can be locally loop-free while a bad boundary
 // creates an overall cycle or breaks reachability.
 auto bad=g;bad.link[2].forward=true;
 if(!N::analyze(bad,a)||!a.loop||N::route(bad,3,5,p)!=R::HOLD||p.count!=5)return false;
 bad=g;bad.link[6].forward=false;bad.link[6].up=false;
 if(!N::analyze(bad,a)||a.connected||N::admit(bad,a)!=R::HOLD)return false;
 bad.link[7].forward=true;
 if(N::admit(bad,a)!=R::PASS)return false;
 // Shared REP/STP boundary: only STP can control the common link.
 bad=g;bad.link[6].stp_domain=true;
 if(!N::analyze(bad,a)||!a.shared_link_error||N::admit(bad,a)!=R::HOLD)return false;
 bad.link[6].control=N::Control::STP;
 if(N::admit(bad,a)!=R::PASS)return false;
 bad.link[7].identity=bad.link[6].identity;
 if(N::admit(bad,a)!=R::REJECTED)return false;
 return N::disjoint_domains(3,12)&&!N::disjoint_domains(3,6)&&!N::disjoint_domains(0,4);
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
