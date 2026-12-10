// SPDX-License-Identifier: 0BSD
#pragma once
#include "PHYSIOLOGY_WHOLE_BODY_TASKMASTER.hpp"
// CELL_METABOLISM/1: abstract execution credits, distinct from resource units.
// Credits spent on failed attempts are not refunded. No physical energy model.
// All mutations single-owner. No direct access to the underlying ORGANISM.
namespace BOOLEANSTAR::ENGINE::PHYSIOLOGY::CELL_METABOLISM {
namespace W=WHOLE_BODY;
using W::SYSTEM;
struct MITOCHONDRIA {U64 available{},reserved{},spent{};};
struct LYSOSOME {SYSTEM system{};T::REF ref{};U64 units{},sequence{};};
class CELL {
    W::ORGANISM body_;
    U64 initial_{},available_{},reserved_{},spent_{};
    struct LEASE {T::TICKET ticket{};SYSTEM system{};U64 credit{},units{};bool occupied{};};
    LEASE leases_[T::ALIVE_MAX]{};
    U64 recycled_sequence_[T::LAYER_MAX+1]{};
    constexpr bool match(SYSTEM s,T::TICKET t) const noexcept {
        if(!W::valid(s)||t.slot>=T::ALIVE_MAX)return false;
        const auto& l=leases_[t.slot];
        return l.occupied&&l.system==s&&l.ticket.lease==t.lease&&T::SAME(l.ticket.ref,t.ref);
    }
    constexpr void settle(unsigned slot,U64 used) noexcept {
        auto& l=leases_[slot];
        reserved_-=l.credit;spent_+=used;available_+=l.credit-used;l=LEASE{};
    }
public:
    explicit constexpr CELL(U64 resources,U64 credits) noexcept:
        body_(resources),initial_(credits),available_(credits){}
    CELL(const CELL&)=delete;
    CELL& operator=(const CELL&)=delete;
    constexpr MITOCHONDRIA budget() const noexcept {return {available_,reserved_,spent_};}
    constexpr BALANCE balance() const noexcept {return body_.balance();}
    constexpr unsigned alive() const noexcept {return body_.alive();}
    constexpr W::ACCOUNT account(SYSTEM s) const noexcept {return body_.account(s);}
    [[nodiscard]] constexpr STATE quota(SYSTEM s,U64 limit) noexcept {return body_.quota(s,limit);}
    [[nodiscard]] constexpr T::STATE advance(U64 tick) noexcept {return body_.advance(tick);}
    [[nodiscard]] constexpr T::STATE submit(SYSTEM s,unsigned id,T::SPEC spec,T::REF& out) noexcept {
        return body_.submit(s,id,spec,out);
    }
    [[nodiscard]] constexpr T::STATE cancel(SYSTEM s,T::REF r) noexcept {return body_.cancel(s,r);}
    [[nodiscard]] constexpr T::STATE admit(SYSTEM s,T::REF r,U64 units,U64 credits,T::TICKET& out) noexcept {
        if(!credits||!units)return T::STATE::INVALID;
        if(credits>available_)return T::STATE::HOLD;
        T::TICKET t{};auto result=body_.admit(s,r,units,t);
        if(result==T::STATE::EXACT){
            available_-=credits;reserved_+=credits;
            leases_[t.slot]={t,s,credits,units,true};out=t;
        }
        return result;
    }
    [[nodiscard]] constexpr T::STATE complete(SYSTEM s,T::TICKET t,U64 used,bool verified,
        const COLON_RECYCLER& r,bool release_authorized) noexcept {
        if(!match(s,t))return T::STATE::STALE;
        const auto& l=leases_[t.slot];
        if(used>l.credit)return T::STATE::CONTRADICTED;
        auto check=INTEGRITY(l.units,r);
        if(check==STATE::CONTRADICTED)return T::STATE::CONTRADICTED;
        if(check!=STATE::EXACT||(r.released&&!release_authorized))return T::STATE::HOLD;
        auto result=body_.complete(s,t,verified,r,release_authorized);
        if(result==T::STATE::EXACT||result==T::STATE::HOLD)settle(t.slot,used);
        return result;
    }
    [[nodiscard]] constexpr T::STATE retry(SYSTEM s,T::TICKET t,U64 used) noexcept {
        if(!match(s,t))return T::STATE::STALE;
        if(used>leases_[t.slot].credit)return T::STATE::CONTRADICTED;
        auto result=body_.retry(s,t);if(result==T::STATE::EXACT)settle(t.slot,used);
        return result;
    }
    // Monotonic per-layer receipt sequence prevents replay, including after
    // a generation changes. Caller provides independent custody verification.
    // Reclamation returns capacity to the shared pool, not physical deletion.
    [[nodiscard]] constexpr STATE recycle(const LYSOSOME& r,bool custody_verified) noexcept {
        if(!W::valid(r.system)||!T::VALID_LAYER(r.ref.layer)||!r.ref.generation||
           !r.units||!r.sequence)return STATE::INVALID;
        auto& previous=recycled_sequence_[r.ref.layer];
        if(r.sequence<=previous)return STATE::INVALID;
        auto result=body_.reclaim(r.system,r.ref,r.units,custody_verified);
        if(result==STATE::EXACT)previous=r.sequence;
        return result;
    }
    constexpr bool audit() const noexcept {
        if(!body_.audit()||available_>initial_||reserved_>initial_-available_||
           spent_!=initial_-available_-reserved_)return false;
        U64 remaining=reserved_;unsigned count=0;
        for(unsigned i=0;i<T::ALIVE_MAX;++i){
            const auto& l=leases_[i];if(!l.occupied)continue;
            if(!W::valid(l.system)||l.ticket.slot!=i||!l.ticket.lease||
               !l.credit||!l.units||l.credit>remaining)return false;
            remaining-=l.credit;++count;
        }
        return !remaining&&count==body_.alive();
    }
};
}
