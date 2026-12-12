// SPDX-License-Identifier: 0BSD
#pragma once
#include "CAREN_GROUPMINE_MINEDMAN.hpp"
namespace CAREN::MINEDMAN::COREAO {
namespace M=::CAREN::MINEDMAN;
namespace G=M::G;
namespace S=M::S;
namespace T=::CAREN::INFINITI_THAILONGA;
namespace H=T::H;
using U=M::U;
using RESULT=M::RESULT;
inline constexpr U PROTOCOL=1;
inline constexpr bool RELEASE_HOLD=true;
struct RECORD {
    U protocol=PROTOCOL;
    U policy_epoch{},revocation_epoch{};
    G::MEMBERSHIP membership{};
    G::TRUST trust{};
    S::POLICY policy{};
    M::PATH path{};
    H::Digest digest{};
};
constexpr bool seal(const RECORD& r,H::Digest& out){
    if(r.protocol!=PROTOCOL||!r.policy_epoch||!r.revocation_epoch||
       !r.path.count||r.path.count>M::CAPACITY)return false;
    H::Stream h;
    const auto& m=r.membership;const auto& t=r.trust;const auto& p=r.policy;
    const U words[]{0x314D4D4F41455243ULL,r.protocol,r.policy_epoch,r.revocation_epoch,
        m.realm,m.principal,m.group,m.service,m.generation,m.rights,m.expires,
        t.realm,t.group,t.service,t.generation,t.rights,t.expires,
        p.principal,p.service,p.generation,p.rights,p.expires,p.max_depth,
        p.remote_allowed?1ULL:0ULL,r.path.count};
    for(U v:words)if(!T::word(h,v))return false;
    for(unsigned i=0;i<r.path.count;++i){
        const auto& q=r.path.hops[i].request;
        // Evidence booleans deliberately excluded: live evidence is required.
        const U fields[]{i,q.principal,q.service,q.generation,q.rights,q.depth,
            static_cast<U>(q.transport)};
        for(U v:fields)if(!T::word(h,v))return false;
    }
    return h.finish(out);
}
struct CURRENT {
    U policy_epoch{},revocation_epoch{};
    G::MEMBERSHIP membership{};
    G::TRUST trust{};
    S::POLICY policy{};
    S::EVIDENCE evidence[M::CAPACITY]{};
    bool membership_verified=false,trust_verified=false,epoch_verified=false;
};
constexpr RESULT verify(const RECORD& r,const H::Digest& anchor,const CURRENT& c,
    const S::REQUEST& expected,U now){
    H::Digest d{};
    if(!seal(r,d)||!H::equal(d,r.digest)||!H::equal(d,anchor))return RESULT::DENY;
    if(!c.epoch_verified)return RESULT::HOLD;
    if(c.policy_epoch!=r.policy_epoch||c.revocation_epoch!=r.revocation_epoch)
        return RESULT::DENY;
    // Compare canonical authority snapshot to independently supplied current one.
    RECORD current=r;
    current.membership=c.membership;current.trust=c.trust;current.policy=c.policy;
    if(!seal(current,d)||!H::equal(d,anchor))return RESULT::DENY;
    for(unsigned i=0;i<current.path.count;++i)current.path.hops[i].evidence=c.evidence[i];
    return M::verify(c.membership,c.trust,c.policy,current.path,expected,now,
        c.membership_verified,c.trust_verified);
}
constexpr bool fixture(){
    RECORD r{};r.policy_epoch=1;r.revocation_epoch=1;
    r.membership={1,2,3,4,5,3,100};r.trust={1,3,4,5,3,100};
    r.policy={2,4,5,3,90,2,false};r.path.count=2;
    r.path.hops[0].request={2,4,5,3,0,S::TRANSPORT::LOCAL};
    r.path.hops[1].request={2,4,5,1,1,S::TRANSPORT::LOCAL};
    if(!seal(r,r.digest))return false;
    const auto anchor=r.digest;const auto leaf=r.path.hops[1].request;
    CURRENT c{};c.policy_epoch=c.revocation_epoch=1;
    c.membership=r.membership;c.trust=r.trust;c.policy=r.policy;
    c.membership_verified=c.trust_verified=c.epoch_verified=true;
    c.evidence[0]=c.evidence[1]={true,true,true,true,true};
    if(verify(r,anchor,c,leaf,10)!=RESULT::MODEL_ALLOW)return false;
    c.evidence[1]={};
    if(verify(r,anchor,c,leaf,10)!=RESULT::HOLD)return false;
    c.evidence[1]=c.evidence[0];++c.revocation_epoch;
    if(verify(r,anchor,c,leaf,10)!=RESULT::DENY)return false;
    --c.revocation_epoch;
    r.path.hops[1].request.rights=2;
    if(!seal(r,r.digest))return false;
    return verify(r,anchor,c,leaf,10)==RESULT::DENY;
}
static_assert(fixture());
constexpr bool execution_authorized(RESULT){return false;}
// Digest is a commitment, not a signature. Anchor and current snapshots
// require trusted external custody. No durable store, ticket or remote call.
}
