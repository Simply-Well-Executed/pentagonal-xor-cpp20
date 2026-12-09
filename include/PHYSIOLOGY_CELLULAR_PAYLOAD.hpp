// SPDX-License-Identifier: 0BSD
#pragma once
#include "PHYSIOLOGY_CELLULAR_INTEGRITY.hpp"
// CELLULAR_INTEGRITY/2: exact 36-byte symbolic payload, not arbitrary GPU data.
// Independent arithmetic oracle reads the original strands, not folded output.
// Single-owner process-local custody; no signature or external identity proof.
namespace BOOLEANSTAR::ENGINE::PHYSIOLOGY::CELLULAR_INTEGRITY::PAYLOAD {
static_assert(sizeof(unsigned)==4&&sizeof(U64)==8);
struct BYTES {unsigned char data[36]{};};
constexpr bool same(const BYTES& a,const BYTES& b) noexcept {
    for(unsigned i=0;i<36;++i)if(a.data[i]!=b.data[i])return false;
    return true;
}
constexpr void put(BYTES& b,unsigned at,U64 x,unsigned n) noexcept {
    for(unsigned i=0;i<n;++i)b.data[at+i]=static_cast<unsigned char>(x>>(8*i));
}
// Canonical output is logical position order, independent of display/fold order.
constexpr bool encode(const C::RECEIPT& r,BYTES& out) noexcept {
    if(r.result!=C::RESULT::EXPRESSED||!C::F::CHEEK(r.folded))return false;
    BYTES b{};
    for(const auto& d:r.folded.folded){
        put(b,d.position*12,d.token,4);put(b,d.position*12+4,d.origin,8);
    }
    out=b;return true;
}
// Independent oracle: direct mask selection and division/remainder encoding.
constexpr bool oracle(const C::INPUT& in,BYTES& out) noexcept {
    const auto& s=in.source;
    if(!in.boundary_open||!in.budget||
       (in.destination!=C::DESTINATION::CYTOSOL&&in.destination!=C::DESTINATION::SECRETORY)||
       !s.valid||s.mask>=8||!s.original[0].source||!s.original[1].source||
       s.original[0].source==s.original[1].source)return false;
    BYTES b{};
    for(unsigned i=0;i<3;++i){
        unsigned lane=(s.mask/(1u<<i))%2;
        U64 token=s.original[lane].token[i],origin=s.original[lane].source;
        if(s.token[i]!=token||s.origin[i]!=origin)return false;
        for(unsigned j=0;j<4;++j){b.data[i*12+j]=static_cast<unsigned char>(token%256);token/=256;}
        for(unsigned j=0;j<8;++j){b.data[i*12+4+j]=static_cast<unsigned char>(origin%256);origin/=256;}
    }
    out=b;return true;
}
// Recompute the route from raw queue, module and cycle; never accept a
// caller-populated COMPOSITION as the strict secretory qualification.
template<unsigned N> constexpr S::COMPOSITION route(KEY k,const EVIDENCE& e,
        const S::R::SOURCE& source,const S::Q::QUEUE<N>& queue,
        const S::R::S::MODULE& module) noexcept {
    if(source.ticket!=k.receipt)return {};
    bool found=false;
    for(unsigned i=0;i<queue.SIZE();++i){
        const auto* event=queue.AT(i);
        if(event&&event->ticket==source.ticket){
            found=event->workload==k.ref.generation&&
                event->fingerprint.continuity.protocol==k.ref.layer&&
                event->phase==S::Q::PHASE::WAITING;
        }
    }
    if(!found)return {};
    return S::IMP(source,queue,e.integrity.discovery,module,e.signal,true,
        I::C::OUTCOME::SUCCESS,true);
}
struct SNAPSHOT {
    T::REF ref{};SYSTEM system{};BYTES bytes{};
    C::DESTINATION destination{};bool present{};
};
class STRICT_ORGANISM {
    ORGANISM body_;
    struct ACTIVE {T::TICKET ticket{};SNAPSHOT payload{};};
    ACTIVE active_[T::ALIVE_MAX]{};
    SNAPSHOT retained_[T::LAYER_MAX+1]{};
    U64 retained_units_[T::LAYER_MAX+1]{};
public:
    explicit constexpr STRICT_ORGANISM(U64 units,U64 credits) noexcept:body_(units,credits){}
    constexpr bool audit() const noexcept{return body_.audit();}
    constexpr auto budget() const noexcept{return body_.budget();}
    constexpr auto balance() const noexcept{return body_.balance();}
    constexpr unsigned alive() const noexcept{return body_.alive();}
    [[nodiscard]] constexpr STATE quota(SYSTEM s,U64 n) noexcept{return body_.quota(s,n);}
    [[nodiscard]] constexpr T::STATE advance(U64 n) noexcept{return body_.advance(n);}
    [[nodiscard]] constexpr T::STATE submit(SYSTEM s,unsigned id,T::SPEC spec,T::REF& out) noexcept{return body_.submit(s,id,spec,out);}
    [[nodiscard]] constexpr T::STATE cancel(SYSTEM s,T::REF r) noexcept{return body_.cancel(s,r);}
    [[nodiscard]] constexpr T::STATE admit(SYSTEM s,T::REF r,U64 units,U64 credits,
            const C::INPUT& source,T::TICKET& out) noexcept {
        BYTES expected{};if(!oracle(source,expected))return T::STATE::INVALID;
        T::TICKET t{};auto result=body_.admit(s,r,units,credits,t);
        if(result==T::STATE::EXACT){active_[t.slot]={t,{r,s,expected,source.destination,true}};out=t;}
        return result;
    }
    [[nodiscard]] constexpr T::STATE retry(SYSTEM s,T::TICKET t,U64 used) noexcept {
        auto result=body_.retry(s,t,used);
        if(result==T::STATE::EXACT)active_[t.slot]=ACTIVE{};
        return result;
    }
    template<unsigned N> [[nodiscard]] constexpr T::STATE complete(SYSTEM s,T::TICKET t,U64 used,
        const EVIDENCE& e,const S::R::SOURCE& src,const S::Q::QUEUE<N>& q,
        const S::R::S::MODULE& module,const BYTES& actual,bool authorized,
        const COLON_RECYCLER& disposition,bool release_authorized) noexcept {
        if(t.slot>=T::ALIVE_MAX)return T::STATE::STALE;
        const auto a=active_[t.slot];
        if(!a.payload.present||a.payload.system!=s||a.ticket.lease!=t.lease||
           !T::SAME(a.ticket.ref,t.ref))return T::STATE::STALE;
        BYTES observed{},independent{};
        if(e.cell.destination!=a.payload.destination||!oracle(e.cell,independent)||
           !encode(C::OBSERVE(e.cell),observed)||!same(a.payload.bytes,independent)||
           !same(observed,independent)||!same(actual,independent))return T::STATE::CONTRADICTED;
        auto before=body_.alive();
        auto r=body_.complete(s,t,used,e,route({s,t.ref,t.lease},e,src,q,module),
            authorized,disposition,release_authorized);
        if(r==T::STATE::EXACT&&disposition.retained){
            retained_[t.ref.layer]=a.payload;retained_units_[t.ref.layer]=disposition.retained;
        }
        if(body_.alive()!=before)active_[t.slot]=ACTIVE{};
        return r;
    }
    template<unsigned N> [[nodiscard]] constexpr STATE recycle(const M::LYSOSOME& l,const EVIDENCE& e,
        const S::R::SOURCE& src,const S::Q::QUEUE<N>& q,const S::R::S::MODULE& module,
        const BYTES& actual,bool authorized) noexcept {
        if(!T::VALID_LAYER(l.ref.layer))return STATE::INVALID;
        const auto& r=retained_[l.ref.layer];
        if(!r.present||r.system!=l.system||!T::SAME(r.ref,l.ref)||
           !l.units||l.units>retained_units_[l.ref.layer])return STATE::INVALID;
        BYTES expected{},observed{};
        if(e.cell.destination!=r.destination||!oracle(e.cell,expected)||
           !encode(C::OBSERVE(e.cell),observed)||!same(expected,r.bytes)||
           !same(actual,expected)||!same(observed,expected))return STATE::CONTRADICTED;
        auto state=body_.recycle(l,e,route({l.system,l.ref,l.sequence},e,src,q,module),authorized);
        if(state==STATE::EXACT){
            retained_units_[l.ref.layer]-=l.units;
            if(!retained_units_[l.ref.layer])retained_[l.ref.layer]=SNAPSHOT{};
        }
        return state;
    }
};
}
