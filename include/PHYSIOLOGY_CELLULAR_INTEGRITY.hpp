// SPDX-License-Identifier: 0BSD
#pragma once
#include "PHYSIOLOGY_MITOCHONDRIA_LYSOSOME.hpp"
#include "../shared/GOLGEYE.hpp"
#include "../shared/coreao.hpp"
// CELLULAR_INTEGRITY/1. Read-only composition of existing witnesses.
// Receipt IDs are caller assertions, not signatures or proof of independence.
// Scalar COREAO is a separate numerical diagnostic, never integer capacity proof.
namespace BOOLEANSTAR::ENGINE::PHYSIOLOGY::CELLULAR_INTEGRITY {
namespace M=CELL_METABOLISM;
namespace W=WHOLE_BODY;
namespace C=::SWE::BIOLOGY::CELL;
namespace G=::SWE::BIOLOGY::GOLGEYE;
namespace I=::swe::integrity;
namespace J=::SWE::JSTAR::SIGNAL;
namespace S=::swe::computation_signal_custody;
namespace A=::swe::coreao;
using W::SYSTEM;
enum class REVIEW:unsigned {HOLD,CONTRADICTED,REVIEWABLE};
struct KEY {SYSTEM system{};T::REF ref{};U64 receipt{};};
// Explicit new adapter convention, not a reinterpretation of historical keys.
constexpr I::D::KEY scope(KEY k) noexcept {
    return {k.receipt,U64(unsigned(k.system))+1,k.ref.generation,k.ref.layer,true};
}
constexpr bool bound(KEY k,const I::WITNESS& w,const J::EVIDENCE& e) noexcept {
    return W::valid(k.system)&&T::VALID_LAYER(k.ref.layer)&&k.ref.generation&&k.receipt&&
        I::D::MATCH(scope(k),w.observation_key)&&w.receipt==k.receipt&&
        e.source_id==k.receipt&&e.protocol_id==k.ref.layer;
}
struct EVIDENCE {
    C::INPUT cell{};
    J::EVIDENCE signal{};
    I::WITNESS integrity{};
    ::swe::deca_sigma::Trace trace{};
};
struct REPORT {
    C::RECEIPT cell{};
    I::REPORT integrity{};
    A::Result scalar{};
    J::STATE signal{J::STATE::HOLD};
    G::STATE golgeye{G::STATE::HOLD};
    REVIEW state{REVIEW::HOLD};
};
constexpr REPORT inspect(KEY k,const EVIDENCE& e,const S::COMPOSITION& route) noexcept {
    REPORT r{};
    r.cell=C::OBSERVE(e.cell);
    r.integrity=I::INSPECT(e.integrity);
    r.scalar=A::inspect(e.trace);
    r.signal=J::COREAO(e.signal);
    if(!bound(k,e.integrity,e.signal))return r;
    if(r.integrity.state==I::STATE::BREACH||r.signal==J::STATE::CONFLICT||
       r.signal==J::STATE::INVALID||(r.scalar.admissible&&!r.scalar.passed())){
        r.state=REVIEW::CONTRADICTED;return r;
    }
    if(r.cell.result!=C::RESULT::EXPRESSED||!r.cell.retained||
       !C::F::CHEEK(r.cell.folded)||r.integrity.state!=I::STATE::INTACT||
       r.signal!=J::STATE::REVIEWABLE||!r.scalar.passed())return r;
    G::WITNESS g{r.cell,route,k.receipt,k.receipt,k.ref.layer,true};
    r.golgeye=G::INSPECT(g);
    if(e.cell.destination==C::DESTINATION::SECRETORY){
        // The supplied route must match the same actual source and evidence.
        const auto& s=route.signal.source.source;
        if(!I::D::MATCH(s.key,scope(k))||s.workload!=k.ref.generation||
           s.protocol!=k.ref.layer||s.receipt!=k.receipt||
           J::COREAO(route.signal.evidence)!=J::STATE::REVIEWABLE||
           route.signal.evidence.source_id!=k.receipt||
           route.signal.evidence.protocol_id!=k.ref.layer||
           r.golgeye!=G::STATE::REVIEWABLE||
           G::INTEGRITY(g,e.integrity).integrity.state!=I::STATE::INTACT)return r;
    }else if(r.golgeye!=G::STATE::NOT_SECRETORY)return r;
    r.state=REVIEW::REVIEWABLE;return r;
}
class ORGANISM {
    M::CELL cell_;
public:
    explicit constexpr ORGANISM(U64 units,U64 credits) noexcept:cell_(units,credits){}
    constexpr bool audit() const noexcept{return cell_.audit();}
    constexpr auto budget() const noexcept{return cell_.budget();}
    constexpr auto balance() const noexcept{return cell_.balance();}
    constexpr unsigned alive() const noexcept{return cell_.alive();}
    [[nodiscard]] constexpr STATE quota(SYSTEM s,U64 n) noexcept{return cell_.quota(s,n);}
    [[nodiscard]] constexpr T::STATE advance(U64 n) noexcept{return cell_.advance(n);}
    [[nodiscard]] constexpr T::STATE submit(SYSTEM s,unsigned id,T::SPEC spec,T::REF& out) noexcept{return cell_.submit(s,id,spec,out);}
    [[nodiscard]] constexpr T::STATE cancel(SYSTEM s,T::REF r) noexcept{return cell_.cancel(s,r);}
    [[nodiscard]] constexpr T::STATE admit(SYSTEM s,T::REF r,U64 units,U64 credits,T::TICKET& out) noexcept{return cell_.admit(s,r,units,credits,out);}
    [[nodiscard]] constexpr T::STATE retry(SYSTEM s,T::TICKET t,U64 used) noexcept{return cell_.retry(s,t,used);}
    // Explicit caller authorization remains necessary; REVIEWABLE is not a grant.
    // Unqualified evidence leaves the lease intact for review or explicit retry.
    [[nodiscard]] constexpr T::STATE complete(SYSTEM s,T::TICKET t,U64 used,
        const EVIDENCE& e,const S::COMPOSITION& route,bool authorized,
        const COLON_RECYCLER& disposition,bool release_authorized) noexcept {
        auto r=inspect({s,t.ref,t.lease},e,route);
        if(r.state==REVIEW::CONTRADICTED)return T::STATE::CONTRADICTED;
        if(!authorized||r.state!=REVIEW::REVIEWABLE)return T::STATE::HOLD;
        return cell_.complete(s,t,used,true,disposition,release_authorized);
    }
    [[nodiscard]] constexpr STATE recycle(const M::LYSOSOME& l,const EVIDENCE& e,
        const S::COMPOSITION& route,bool authorized) noexcept {
        auto r=inspect({l.system,l.ref,l.sequence},e,route);
        if(r.state==REVIEW::CONTRADICTED)return STATE::CONTRADICTED;
        if(!authorized||r.state!=REVIEW::REVIEWABLE)return STATE::HOLD;
        return cell_.recycle(l,true);
    }
};
}
