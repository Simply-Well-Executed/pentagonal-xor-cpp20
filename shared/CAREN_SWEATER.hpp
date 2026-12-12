// SPDX-License-Identifier: 0BSD
#pragma once
#include "CAREN_INFINITI_THAILONGA.hpp"
namespace CAREN::SWEATER {
namespace T=INFINITI_THAILONGA;
using U=T::U;
inline constexpr bool RELEASE_HOLD=true;
enum class TRANSPORT:unsigned { LOCAL=1,RPC=2,RCON=3 };
enum class RESULT { HOLD,DENY,MODEL_ALLOW };
enum class ACTION:unsigned { OBSERVE=1,START=2,STOP=4,CONFIGURE=8 };
inline constexpr U KNOWN=15;
struct POLICY {
    U principal{},service{},generation{},rights{},expires{};
    unsigned max_depth{};
    bool remote_allowed=false;
};
struct REQUEST {
    U principal{},service{},generation{},rights{};
    unsigned depth{};
    TRANSPORT transport{};
};
struct EVIDENCE {
    bool authenticated=false,authorized=false,peer_bound=false;
    bool policy_current=false,channel_protected=false;
};
constexpr bool valid_transport(TRANSPORT t){
    return t==TRANSPORT::LOCAL||t==TRANSPORT::RPC||t==TRANSPORT::RCON;
}
constexpr bool subset(U requested,U ceiling){
    return requested!=0&&(requested&~KNOWN)==0&&(ceiling&~KNOWN)==0&&
        (requested&~ceiling)==0;
}
// Model only: inputs must be independently established by trusted host.
// Never accept a process-provided assertion as authorization evidence.
constexpr RESULT admit(const POLICY& p,const REQUEST& r,const EVIDENCE& e,U now){
    if(!p.principal||!p.service||!p.generation||!p.expires||now>=p.expires||
       p.principal!=r.principal||p.service!=r.service||p.generation!=r.generation||
       !valid_transport(r.transport)||!subset(r.rights,p.rights)||r.depth>p.max_depth)
        return RESULT::DENY;
    if(r.transport!=TRANSPORT::LOCAL&&!p.remote_allowed)return RESULT::DENY;
    if(!e.authenticated||!e.authorized||!e.peer_bound||!e.policy_current||
       !e.channel_protected)return RESULT::HOLD;
    return RESULT::MODEL_ALLOW;
}
// P squared: child remains bound to the original principal and service.
// No amplification, transport change, scope expansion or depth wrap.
constexpr RESULT delegate(const POLICY& p,const REQUEST& parent,const REQUEST& child,
    const EVIDENCE& parent_evidence,const EVIDENCE& child_evidence,U now){
    if(admit(p,parent,parent_evidence,now)!=RESULT::MODEL_ALLOW)return RESULT::DENY;
    if(parent.depth>=p.max_depth||child.depth<=parent.depth||
       child.depth-parent.depth!=1||child.principal!=parent.principal||
       child.service!=parent.service||child.generation!=parent.generation||
       child.transport!=parent.transport||!subset(child.rights,parent.rights))
        return RESULT::DENY;
    return admit(p,child,child_evidence,now);
}
// GREEN is intentionally not an input to either authorization decision.
constexpr bool fixture(){
    POLICY p{1,2,3,3,100,2,false};
    REQUEST a{1,2,3,3,0,TRANSPORT::LOCAL};
    REQUEST b{1,2,3,1,1,TRANSPORT::LOCAL};
    EVIDENCE e{true,true,true,true,true};
    if(admit(p,a,{},10)!=RESULT::HOLD||admit(p,a,e,10)!=RESULT::MODEL_ALLOW||
       delegate(p,a,b,e,e,10)!=RESULT::MODEL_ALLOW)return false;
    auto bad=b;bad.rights=8;
    if(delegate(p,a,bad,e,e,10)!=RESULT::DENY)return false;
    bad=b;bad.principal=9;
    if(delegate(p,a,bad,e,e,10)!=RESULT::DENY)return false;
    bad=b;bad.transport=TRANSPORT::RPC;
    if(admit(p,bad,e,10)!=RESULT::DENY)return false;
    bad.transport=TRANSPORT::RCON;
    if(admit(p,bad,e,10)!=RESULT::DENY)return false;
    return admit(p,a,e,100)==RESULT::DENY&&
        delegate(p,a,b,e,{},10)==RESULT::HOLD;
}
static_assert(fixture());
// No RPC listener, RCON client, privilege assignment, service launch,
// operating-system enforcement or authorization token issuance.
// Host adapter authentication, revocation and audit qualification remain HOLD.
constexpr bool execution_authorized(RESULT){return false;}
}
