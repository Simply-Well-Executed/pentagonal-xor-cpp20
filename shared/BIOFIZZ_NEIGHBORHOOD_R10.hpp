/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TRANSPORT_RING_R10.hpp"
// One VLAN-like forwarding snapshot. This is not a Cisco wire protocol.
namespace GLONASS::BIOFIZZ::NEIGHBORHOOD_R10 {
namespace R=TRANSPORT_RING_R10;
using U=R::U;
inline constexpr unsigned max_nodes=16,max_links=24;
enum class Control:unsigned {REP=1,STP=2};
struct Link {
 U identity{},segment{};unsigned a{},b{};
 Control control{};bool rep_domain{},stp_domain{},up{},forward{};
};
struct Graph {U epoch{},scope{};unsigned nodes{},count{};Link link[max_links]{};};
struct Audit {unsigned forwarding{},components{};bool loop{},connected{},shared_link_error{};};
constexpr bool empty(const Link& a) noexcept {
 return !a.identity&&!a.segment&&!a.a&&!a.b&&static_cast<unsigned>(a.control)==0&&
 !a.rep_domain&&!a.stp_domain&&!a.up&&!a.forward;
}
constexpr bool analyze(const Graph& g,Audit& out) noexcept {
 if(!g.epoch||!g.scope||g.nodes<2||g.nodes>max_nodes||!g.count||g.count>max_links)return false;
 Audit z{};z.components=g.nodes;
 unsigned component[max_nodes]{};
 for(unsigned i=0;i<g.nodes;++i)component[i]=i;
 for(unsigned i=0;i<max_links;++i){
  const auto& e=g.link[i];
  if(i>=g.count){if(!empty(e))return false;continue;}
  if(!e.identity||e.a>=g.nodes||e.b>=g.nodes||e.a==e.b||(!e.rep_domain&&!e.stp_domain)||
   (e.forward&&!e.up)||(e.rep_domain&&!e.segment)||(!e.rep_domain&&e.segment)||
   (e.control!=Control::REP&&e.control!=Control::STP))return false;
  for(unsigned j=0;j<i;++j)if(g.link[j].identity==e.identity)return false;
  if((e.stp_domain&&e.control!=Control::STP)||(!e.stp_domain&&e.control!=Control::REP))z.shared_link_error=true;
  if(e.forward){
   ++z.forwarding;
   const unsigned a=component[e.a],b=component[e.b];
   if(a==b)z.loop=true;
   else{for(unsigned j=0;j<g.nodes;++j)if(component[j]==b)component[j]=a;--z.components;}
  }
 }
 z.connected=z.components==1;out=z;return true;
}
constexpr R::Result admit(const Graph& g,Audit& out) noexcept {
 Audit z{};if(!analyze(g,z))return R::Result::REJECTED;
 if(z.loop||!z.connected||z.shared_link_error)return R::Result::HOLD;
 out=z;return R::Result::PASS;
}
// Candidate route audit, separate from local token authority. Unique path
// in a connected tree; no route returned for a cycle or partition.
struct Route {unsigned count{},station[max_nodes]{};U edge[max_nodes-1]{};};
constexpr R::Result route(const Graph& g,unsigned source,unsigned target,Route& out) noexcept {
 if(source>=g.nodes||target>=g.nodes)return R::Result::REJECTED;
 Audit a{};const auto result=admit(g,a);if(result!=R::Result::PASS)return result;
 unsigned queue[max_nodes]{},parent[max_nodes]{};U edge[max_nodes]{};
 for(unsigned i=0;i<g.nodes;++i)parent[i]=max_nodes;
 unsigned head=0,tail=1;queue[0]=source;parent[source]=source;
 while(head<tail){
  const unsigned u=queue[head++];
  for(unsigned i=0;i<g.count;++i){
   const auto& e=g.link[i];if(!e.forward)continue;
   const unsigned v=e.a==u?e.b:e.b==u?e.a:max_nodes;
   if(v>=g.nodes||parent[v]!=max_nodes)continue;
   if(tail>=max_nodes)return R::Result::HOLD;
   parent[v]=u;edge[v]=e.identity;queue[tail++]=v;
  }
 }
 if(parent[target]==max_nodes)return R::Result::HOLD;
 unsigned rev[max_nodes]{},n=0,at=target;
 for(;;){if(n>=max_nodes)return R::Result::HOLD;rev[n++]=at;if(at==source)break;at=parent[at];}
 Route z{};z.count=n;
 for(unsigned i=0;i<n;++i){z.station[i]=rev[n-i-1];if(i)z.edge[i-1]=edge[z.station[i]];}
 out=z;return R::Result::PASS;
}
// PRP-inspired prerequisite: failure-domain labels are explicit claims,
// not proof of physical independence. Reject overlapping declared domains.
constexpr bool disjoint_domains(U lan_a,U lan_b) noexcept {return lan_a&&lan_b&&!(lan_a&lan_b);}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
