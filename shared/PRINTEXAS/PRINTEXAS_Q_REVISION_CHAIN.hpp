// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_REPLAY_R03.hpp"
namespace PRINTEXAS::Q_REVISION_CHAIN {
namespace R=Q_REPLAY_R03;
namespace E=R::E;
namespace H=R::H;
using U=R::U;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { HOLD, INVALID, CONFLICT, VERIFIED_SUCCESSOR };
struct ANCHOR { U lineage{},revision{}; H::Digest digest{}; };
constexpr bool digest(const E::RECORD& r,H::Digest& out){
    if(!r.valid||r.size<992||r.size>E::MAX_ENCODED)return false;
    H::Stream s;
    return s.update(r.bytes,r.size)&&s.finish(out);
}
// Independent trusted anchors are mandatory inputs, not derived from disk.
// This validates a pair, not an authenticated on-disk hash chain.
constexpr STATUS verify(const ANCHOR& prior,const E::RECORD& old,
    const ANCHOR& next,const E::RECORD& candidate){
    if(!prior.lineage||!prior.revision||!next.lineage||!next.revision)
        return STATUS::INVALID;
    if(prior.lineage!=next.lineage||next.revision<=prior.revision||
       next.revision-prior.revision!=1)return STATUS::CONFLICT;
    H::Digest a{},b{};
    if(!digest(old,a)||!digest(candidate,b))return STATUS::INVALID;
    if(!H::equal(a,prior.digest)||!H::equal(b,next.digest))return STATUS::CONFLICT;
    const auto p=R::decode(old,prior.lineage,prior.revision);
    const auto q=R::decode(candidate,next.lineage,next.revision);
    if(p.status!=R::STATUS::VERIFIED_CHECKPOINT||q.status!=R::STATUS::VERIFIED_CHECKPOINT)
        return STATUS::INVALID;
    const auto& x=p.inner.inner;const auto& y=q.inner.inner;
    // Endpoint generation changes need explicit migration protocol.
    if(x.endpoint!=y.endpoint||x.generation!=y.generation)return STATUS::CONFLICT;
    const auto& u=x.account;const auto& v=y.account;
    if(v.queue.admitted<u.queue.admitted||v.queue.transferred<u.queue.transferred||
       v.queue.cancelled<u.queue.cancelled||v.succeeded<u.succeeded||v.failed<u.failed)
        return STATUS::CONFLICT;
    unsigned advanced=0;
    for(unsigned i=0;i<R::D::LANES;++i){
        if(q.inner.watermark[i]<p.inner.watermark[i])return STATUS::CONFLICT;
        if(q.inner.watermark[i]>p.inner.watermark[i])++advanced;
    }
    if(advanced>v.queue.transferred-u.queue.transferred)return STATUS::CONFLICT;
    // A retained identity must retain exact descriptor fields and payload digest.
    for(unsigned g=0;g<2;++g){
        const unsigned count=g?x.occupied:x.account.queue.pending;
        for(unsigned i=0;i<count;++i){
            const auto& d=g?x.active[i]:x.pending[i];
            for(unsigned h=0;h<2;++h){
                const unsigned n=h?y.occupied:y.account.queue.pending;
                for(unsigned j=0;j<n;++j){
                    const auto& e=h?y.active[j]:y.pending[j];
                    if(d.lane!=e.lane||d.sequence!=e.sequence||d.buffer!=e.buffer)continue;
                    if(d.offset!=e.offset||d.bytes!=e.bytes||d.length!=e.length||
                       (g&&(!h||e.stage<d.stage))||
                       !H::equal(g?p.active[i]:p.pending[i],h?q.active[j]:q.pending[j]))
                        return STATUS::CONFLICT;
                    if(g&&(d.stage==7||d.stage==15)){
                        const auto& c=p.inner.completion[d.lane];
                        const auto& f=q.inner.completion[e.lane];
                        if(!c.present||!f.present||c.bytes!=f.bytes||c.success!=f.success)
                            return STATUS::CONFLICT;
                    }
                }
            }
        }
    }
    return STATUS::VERIFIED_SUCCESSOR;
}
// No proof of every intervening operation, latest revision, trusted anchor
// persistence, native disk durability or operational recovery authorization.
constexpr R::STATUS recovery_admission(STATUS){return R::STATUS::HOLD;}
}
