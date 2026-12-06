/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "winkle_adaptive_bayesian.hpp"
namespace swe::mathematical_models::CROSSBIND {
namespace W=::swe::mathematical_models::WINKLE::adaptive;
namespace D=::swe::dektana_custody;
namespace S=::SWE::scaffold;
namespace I=::swe::integrity;
using U=unsigned long long;
enum class DOMAIN:unsigned char { WINKLE,DEKTANA,SCAFFOLD,INTEGRITY };
enum class STATE:unsigned char { HOLD,CONFLICT,MATCH };
struct KEY { U mechanism,revision,protocol,discovery,baseline,candidate,scope,history_head,generation; };
constexpr bool valid(KEY k) noexcept {
 return k.mechanism&&k.revision&&k.protocol&&k.discovery&&k.baseline&&k.candidate&&k.scope&&k.history_head&&k.generation;
}
constexpr unsigned difference(KEY a,KEY b) noexcept {
 return (a.mechanism!=b.mechanism?1u:0u)|(a.revision!=b.revision?2u:0u)|
 (a.protocol!=b.protocol?4u:0u)|(a.discovery!=b.discovery?8u:0u)|
 (a.baseline!=b.baseline?16u:0u)|(a.candidate!=b.candidate?32u:0u)|
 (a.scope!=b.scope?64u:0u)|(a.history_head!=b.history_head?128u:0u)|
 (a.generation!=b.generation?256u:0u);
}
constexpr bool match(KEY a,KEY b) noexcept {return valid(a)&&valid(b)&&!difference(a,b);}
constexpr unsigned DOMAIN_MASK=(1u<<D::COUNT)-1u;
constexpr bool contains(unsigned requested,unsigned reviewed) noexcept {
 return requested&&!(requested&~DOMAIN_MASK)&&!(reviewed&~DOMAIN_MASK)&&!(requested&~reviewed);
}
struct RECEIPT { DOMAIN domain; KEY key; U source,review,author,reviewer; bool reviewed; };
struct BUNDLE { KEY canonical; RECEIPT witnesses[4]; unsigned requested; };
struct REPORT {
 unsigned mismatch[4],matched_domains,conflict_domains,hold_domains;
 unsigned source_mismatch,source_hold;
 STATE state;
 bool execution_authorized;
};
constexpr REPORT inspect(const BUNDLE& b) noexcept {
 REPORT r{};
 if(!valid(b.canonical)){r.hold_domains=15;return r;}
 for(unsigned i=0;i<4;++i){
  const auto& w=b.witnesses[i];const unsigned bit=1u<<i;
  r.mismatch[i]=difference(b.canonical,w.key);
  bool conflict=static_cast<unsigned>(w.domain)!=i||(w.author&&w.author==w.reviewer)||
    (w.source&&w.source==w.review);
  for(unsigned j=0;j<4;++j)if(j!=i){
   const auto& v=b.witnesses[j];
   if((w.source&&(w.source==v.source||w.source==v.review))||
      (w.review&&(w.review==v.source||w.review==v.review)))conflict=true;
  }
  if(conflict||(valid(w.key)&&r.mismatch[i]))r.conflict_domains|=bit;
  else if(!valid(w.key)||!w.source||!w.review||!w.author||!w.reviewer||!w.reviewed)r.hold_domains|=bit;
  else r.matched_domains|=bit;
 }
 if(r.conflict_domains)r.state=STATE::CONFLICT;
 else if(r.matched_domains==15u)r.state=STATE::MATCH;
 return r;
}
// Reconstruct available coordinates from actual records. Missing crosswalk
// coordinates remain independently reviewed assertions, never inferred equality.
constexpr REPORT bind(const BUNDLE& b,const W::REGISTRY& registry,
 const ::PRINTEXAS::DREAM_WINKLE::LANDING& landing,const D::CYCLE& technical,
 const S::MODULE& module,S::U demonstrated,const I::WITNESS& custody) noexcept {
 auto r=inspect(b);const auto k=b.canonical;
 if(!valid(k))return r;
 const auto w=W::select(registry,{k.mechanism,k.revision,k.protocol});
 if(!w.probability.valid)r.source_hold|=1u;
 else if(w.source_receipt!=k.history_head||w.source_receipt!=b.witnesses[0].source||
         w.review_receipt!=b.witnesses[0].review)r.source_mismatch|=1u;
 if(!landing.generation||!landing.checkpoint_receipt)r.source_hold|=8u;
 else if(landing.generation!=k.generation||landing.checkpoint_receipt!=custody.receipt)r.source_mismatch|=8u;
 if(landing.state!=::PRINTEXAS::DREAM_WINKLE::STATE::WINKLE)r.source_hold|=8u;
 const D::KEY expected{k.discovery,k.baseline,k.candidate,k.scope,true};
 const auto d=D::INSPECT(technical);
 if(!D::VALID(technical.key))r.source_hold|=2u;
 else if(!D::MATCH(expected,technical.key)||d.conflict_mask||d.fail_mask)r.source_mismatch|=2u;
 if(!contains(b.requested,d.pass_mask)||d.state!=D::O::STATE::PASS)r.source_hold|=2u;
 // Explicit project-local crosswalk: claim=candidate, revision=mechanism revision.
 if(!module.claim_id||!module.revision_id||!module.protocol_id)r.source_hold|=4u;
 else if(module.claim_id!=k.candidate||module.revision_id!=k.revision||module.protocol_id!=k.protocol)r.source_mismatch|=4u;
 const auto s=S::REVIEW(module,demonstrated);
 if(s.status==S::STATUS::CONFLICT)r.source_mismatch|=4u;
 else if(s.status!=S::STATUS::INDEPENDENT_PRACTICE)r.source_hold|=4u;
 const auto i=I::INSPECT(custody);
 if(!D::VALID(custody.observation_key)||!D::VALID(custody.discovery.key))r.source_hold|=8u;
 else if(!D::MATCH(expected,custody.observation_key)||!D::MATCH(expected,custody.discovery.key))r.source_mismatch|=8u;
 if(i.state==I::STATE::BREACH)r.source_mismatch|=8u;
 else if(i.state!=I::STATE::INTACT)r.source_hold|=8u;
 if(custody.receipt&&custody.receipt!=b.witnesses[3].source)r.source_mismatch|=8u;
 if(r.source_mismatch||r.conflict_domains)r.state=STATE::CONFLICT;
 else r.state=STATE::HOLD; // No promotion without authenticated crosswalk/replay.
 return r;
}
constexpr KEY K{1,1,1,4,5,6,7,11,9};
constexpr BUNDLE fixture() noexcept {
 BUNDLE b{K,{},DOMAIN_MASK};
 for(unsigned i=0;i<4;++i)b.witnesses[i]={static_cast<DOMAIN>(i),K,11+2*i,12+2*i,101,102+i,true};
 return b;
}
constexpr bool X01() noexcept {return match(K,K)&&inspect(fixture()).matched_domains==15&&inspect(fixture()).state==STATE::MATCH;}
constexpr bool X02() noexcept {
 const KEY keys[9]={{2,1,1,4,5,6,7,11,9},{1,2,1,4,5,6,7,11,9},{1,1,2,4,5,6,7,11,9},
 {1,1,1,8,5,6,7,11,9},{1,1,1,4,8,6,7,11,9},{1,1,1,4,5,8,7,11,9},
 {1,1,1,4,5,6,8,11,9},{1,1,1,4,5,6,7,8,9},{1,1,1,4,5,6,7,11,8}};
 for(unsigned i=0;i<9;++i){auto b=fixture();b.witnesses[0].key=keys[i];
 if(difference(K,keys[i])!=(1u<<i)||match(K,keys[i])||inspect(b).state!=STATE::CONFLICT)return false;}
 return true;
}
constexpr bool X03() noexcept {auto b=fixture();b.witnesses[2].key.scope=0;return inspect(b).hold_domains==4&&inspect(b).state==STATE::HOLD;}
constexpr bool X04() noexcept {auto b=fixture();b.witnesses[1].domain=DOMAIN::WINKLE;return inspect(b).conflict_domains==2;}
constexpr bool X05() noexcept {
 auto b=fixture();b.canonical.history_head=99;for(auto& w:b.witnesses)w.key=b.canonical;
 const auto a=W::append({},W::A);
 return (bind(b,a.registry,{},{},{},0,{}).source_mismatch&1u)!=0;
}
constexpr bool X06() noexcept {
 ::PRINTEXAS::DREAM_WINKLE::LANDING w{};w.generation=8;w.checkpoint_receipt=17;
 return (bind(fixture(),{},w,{},{},0,{}).source_mismatch&8u)!=0;
}
constexpr bool X07() noexcept {return contains(3,7)&&!contains(7,3)&&!contains(0,7)&&!contains(1024,1024);}
constexpr bool X08() noexcept {
 auto b=fixture();b.witnesses[1].review=b.witnesses[0].source;
 if(inspect(b).conflict_domains!=3)return false;
 b=fixture();b.witnesses[3].reviewer=b.witnesses[3].author;
 return inspect(b).conflict_domains==8&&b.witnesses[0].source==11;
}
constexpr bool X09() noexcept {
 const auto b=fixture();const auto r=bind(b,{},{},{},{},0,{});
 return inspect(b).state==STATE::MATCH&&!inspect(b).execution_authorized&&
 r.state==STATE::HOLD&&!r.execution_authorized;
}
static_assert(X01());static_assert(X02());static_assert(X03());
static_assert(X04());static_assert(X05());static_assert(X06());
static_assert(X07());static_assert(X08());static_assert(X09());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_AUTHORIZED=false;
}
