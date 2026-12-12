// SPDX-License-Identifier: 0BSD
#pragma once
#include "CAREN_SWEATER.hpp"
namespace CAREN::GROUPMINE {
namespace S=::CAREN::SWEATER;
using U=S::U;
inline constexpr bool RELEASE_HOLD=true;
struct MEMBERSHIP {
    U realm{},principal{},group{},service{},generation{},rights{},expires{};
};
struct TRUST {
    U realm{},group{},service{},generation{},rights{},expires{};
};
constexpr bool permits(const MEMBERSHIP& m,const TRUST& t,const S::POLICY& p,U now){
    return m.realm&&m.group&&m.realm==t.realm&&m.group==t.group&&
        m.principal==p.principal&&m.service==p.service&&t.service==p.service&&
        m.generation==p.generation&&t.generation==p.generation&&
        now<m.expires&&now<t.expires&&now<p.expires&&
        p.expires<=m.expires&&p.expires<=t.expires&&
        S::subset(p.rights,m.rights)&&S::subset(p.rights,t.rights);
}
}
namespace CAREN::MINEDMAN {
namespace G=::CAREN::GROUPMINE;
namespace S=G::S;
using U=S::U;
using RESULT=S::RESULT;
inline constexpr unsigned CAPACITY=16;
inline constexpr bool RELEASE_HOLD=true;
struct HOP { S::REQUEST request{}; S::EVIDENCE evidence{}; };
struct PATH { HOP hops[CAPACITY]{}; unsigned count{}; };
// Host independently supplies current membership, trust, policy and evidence.
// Same-realm, same-service model only. No inferred transitive federation.
constexpr RESULT verify(const G::MEMBERSHIP& membership,const G::TRUST& trust,
    const S::POLICY& policy,const PATH& path,const S::REQUEST& expected,U now,
    bool membership_verified,bool trust_verified){
    if(!path.count||path.count>CAPACITY||
       !G::permits(membership,trust,policy,now))return RESULT::DENY;
    const auto& leaf=path.hops[path.count-1].request;
    if(leaf.principal!=expected.principal||leaf.service!=expected.service||
       leaf.generation!=expected.generation||leaf.rights!=expected.rights||
       leaf.depth!=expected.depth||leaf.transport!=expected.transport||
       path.hops[0].request.depth!=0)return RESULT::DENY;
    if(!membership_verified||!trust_verified)return RESULT::HOLD;
    // Walk backward, retaining every original scope and checking attenuation.
    for(unsigned i=path.count;i>1;--i){
        const auto& child=path.hops[i-1];const auto& parent=path.hops[i-2];
        const auto r=S::delegate(policy,parent.request,child.request,parent.evidence,child.evidence,now);
        if(r!=RESULT::MODEL_ALLOW)return r;
    }
    return S::admit(policy,path.hops[0].request,path.hops[0].evidence,now);
}
constexpr bool fixture(){
    G::MEMBERSHIP m{1,2,3,4,5,3,100};
    G::TRUST t{1,3,4,5,3,100};
    S::POLICY p{2,4,5,3,90,2,false};
    S::EVIDENCE e{true,true,true,true,true};
    PATH path{};path.count=2;
    path.hops[0]={{2,4,5,3,0,S::TRANSPORT::LOCAL},e};
    path.hops[1]={{2,4,5,1,1,S::TRANSPORT::LOCAL},e};
    auto leaf=path.hops[1].request;
    if(verify(m,t,p,path,leaf,10,true,true)!=RESULT::MODEL_ALLOW||
       verify(m,t,p,path,leaf,10,false,true)!=RESULT::HOLD||
       verify(m,t,p,path,leaf,90,true,true)!=RESULT::DENY)return false;
    auto bad=leaf;bad.rights=8;path.hops[1].request=bad;
    return verify(m,t,p,path,bad,10,true,true)==RESULT::DENY;
}
static_assert(fixture());
// No credentials, directory queries, tickets, remote calls or OS enforcement.
// No signed path or persistent revocation proof yet.
constexpr bool execution_authorized(RESULT){return false;}
}
