// SPDX-License-Identifier: 0BSD
#pragma once
#include "SCHEDULE_INTEGRITY_TASKMASTER.hpp"
// PHYSIOLOGY/RECYCLER/1: bio-inspired software resource accounting only.
// Units are abstract reusable capacity, not bytes, energy or biological mass.
// Single owner; TASKMASTER is encapsulated so no admission bypass is exposed.
// No canonical data deletion, payload storage or physical memory reclamation.
namespace BOOLEANSTAR::ENGINE::PHYSIOLOGY {
namespace T=SCHEDULE_INTEGRITY_TASKMASTER;
using U64=T::U64;
enum class STATE:unsigned {INVALID,HOLD,EXACT,CONTRADICTED};
struct GUTBIOME {U64 absorbed{},transformed{};};
struct COLON_RECYCLER {GUTBIOME biome{};U64 retained{},released{};};
constexpr STATE INTEGRITY(U64 incoming,const COLON_RECYCLER& r) noexcept {
    U64 remaining=incoming;
    const U64 channels[4]{r.biome.absorbed,r.biome.transformed,r.retained,r.released};
    for(U64 x:channels){if(x>remaining)return STATE::CONTRADICTED;remaining-=x;}
    return remaining?STATE::HOLD:STATE::EXACT;
}
struct BALANCE {U64 free{},active{},retained{},released{};};
constexpr bool HOMEOSTASIS(U64 capacity,BALANCE b) noexcept {
    U64 remaining=capacity;
    const U64 channels[4]{b.free,b.active,b.retained,b.released};
    for(U64 x:channels){if(x>remaining)return false;remaining-=x;}
    return remaining==0;
}
class BODY {
    T::TASKMASTER task_{};
    struct LEASE {T::TICKET ticket{};U64 units{};bool occupied{};};
    LEASE leases_[T::ALIVE_MAX]{};
    U64 capacity_{},free_{},active_{},retained_{},released_{};
    constexpr bool match(T::TICKET t) const noexcept {
        if(t.slot>=T::ALIVE_MAX)return false;
        const auto& l=leases_[t.slot];
        return l.occupied&&l.ticket.lease==t.lease&&T::SAME(l.ticket.ref,t.ref);
    }
    constexpr void settle(unsigned slot,const COLON_RECYCLER& r) noexcept {
        auto units=leases_[slot].units;
        active_-=units;
        free_+=r.biome.absorbed;
        free_+=r.biome.transformed;
        retained_+=r.retained;released_+=r.released;
        leases_[slot]=LEASE{};
    }
public:
    explicit constexpr BODY(U64 capacity) noexcept:capacity_(capacity),free_(capacity){}
    BODY(const BODY&)=delete;
    BODY& operator=(const BODY&)=delete;
    constexpr BALANCE balance() const noexcept {return {free_,active_,retained_,released_};}
    constexpr unsigned alive() const noexcept {return task_.alive();}
    constexpr U64 committed_generation(unsigned id) const noexcept {return task_.committed_generation(id);}
    [[nodiscard]] constexpr T::STATE advance(U64 tick) noexcept {return task_.advance(tick);}
    [[nodiscard]] constexpr T::STATE submit(unsigned id,T::SPEC spec,T::REF& out) noexcept {
        return task_.submit(id,spec,out);
    }
    [[nodiscard]] constexpr T::STATE cancel(T::REF ref) noexcept {return task_.cancel(ref);}
    [[nodiscard]] constexpr T::STATE admit(T::REF ref,U64 units,T::TICKET& out) noexcept {
        if(!units)return T::STATE::INVALID;
        if(units>free_)return T::STATE::HOLD;
        T::TICKET t{};
        auto state=task_.admit(ref,t);
        if(state!=T::STATE::EXACT)return state;
        free_-=units;active_+=units;
        leases_[t.slot]={t,units,true};out=t;
        return state;
    }
    // Successful completion requires exact partition and explicit permission
    // for capacity leaving the pool. Failed or late work returns all units;
    // its proposed disposition is never applied. Caller owns payload evidence.
    [[nodiscard]] constexpr T::STATE complete(T::TICKET t,bool payload_verified,
            const COLON_RECYCLER& r,bool release_authorized) noexcept {
        if(!match(t))return T::STATE::STALE;
        auto check=INTEGRITY(leases_[t.slot].units,r);
        if(check==STATE::CONTRADICTED)return T::STATE::CONTRADICTED;
        if(check!=STATE::EXACT||(r.released&&!release_authorized))return T::STATE::HOLD;
        auto state=task_.complete(t,payload_verified);
        if(state==T::STATE::EXACT)settle(t.slot,r);
        else if(state==T::STATE::HOLD)settle(t.slot,{{leases_[t.slot].units,0},0,0});
        return state;
    }
    [[nodiscard]] constexpr T::STATE retry(T::TICKET t) noexcept {
        if(!match(t))return T::STATE::STALE;
        auto state=task_.retry(t);
        if(state==T::STATE::EXACT)settle(t.slot,{{leases_[t.slot].units,0},0,0});
        return state;
    }
    // Retained units cannot be reclaimed merely because a lease ended.
    // An independent caller must establish reference/payload custody first.
    [[nodiscard]] constexpr STATE reclaim(U64 units,bool custody_verified) noexcept {
        if(!units||units>retained_)return STATE::INVALID;
        if(!custody_verified)return STATE::HOLD;
        retained_-=units;free_+=units;return STATE::EXACT;
    }
    constexpr bool audit() const noexcept {
        if(!task_.audit()||!HOMEOSTASIS(capacity_,balance()))return false;
        U64 remaining=active_;unsigned count=0;
        for(unsigned i=0;i<T::ALIVE_MAX;++i){
            const auto& l=leases_[i];if(!l.occupied)continue;
            if(l.ticket.slot!=i||!l.ticket.lease||!l.units||l.units>remaining)return false;
            remaining-=l.units;++count;
        }
        return !remaining&&count==task_.alive()&&count<=T::ALIVE_MAX;
    }
};
static_assert(INTEGRITY(128,{{64,32},16,16})==STATE::EXACT);
static_assert(INTEGRITY(~0ULL,{{~0ULL,1},0,0})==STATE::CONTRADICTED);
static_assert(HOMEOSTASIS(128,{64,32,16,16}));
}
