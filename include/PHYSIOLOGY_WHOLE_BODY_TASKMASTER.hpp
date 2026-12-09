// SPDX-License-Identifier: 0BSD
#pragma once
#include "GUTBIOME_COLON_RECYCLER_HOMEOSTASIS.hpp"
// WHOLE_BODY/1: twelve logical service classes, not a physiological simulation.
// One BODY, one TASKMASTER, one ALIVE128 limit. Per-system quotas cap active
// units only; free capacity is shared. Retained units stay generation-bound.
// Single-owner calls; no actual memory allocation, payload validation or GPU.
namespace BOOLEANSTAR::ENGINE::PHYSIOLOGY::WHOLE_BODY {
enum class SYSTEM:unsigned {
    NERVOUS,ENDOCRINE,CARDIOVASCULAR,RESPIRATORY,DIGESTIVE,GUTBIOME,
    URINARY,IMMUNE_LYMPHATIC,MUSCULAR,SKELETAL,INTEGUMENTARY,REPRODUCTIVE,COUNT
};
inline constexpr unsigned COUNT=12;
static_assert(unsigned(SYSTEM::COUNT)==COUNT);
constexpr bool valid(SYSTEM s) noexcept {return unsigned(s)<COUNT;}
struct ACCOUNT {U64 quota{},active{},retained{},released{};unsigned leases{};};
struct RETENTION {T::REF ref{};SYSTEM system{};U64 units{};};
struct BINDING {T::REF ref{};SYSTEM system{};bool pending{};};
struct LEASE {T::TICKET ticket{};SYSTEM system{};U64 units{};bool occupied{};};
class ORGANISM {
    BODY body_;
    ACCOUNT accounts_[COUNT]{};
    BINDING bindings_[T::LAYER_MAX+1]{};
    RETENTION retained_[T::LAYER_MAX+1]{};
    LEASE leases_[T::ALIVE_MAX]{};
    constexpr bool matches(SYSTEM s,T::TICKET t) const noexcept {
        if(!valid(s)||t.slot>=T::ALIVE_MAX)return false;
        const auto& l=leases_[t.slot];
        return l.occupied&&l.system==s&&l.ticket.lease==t.lease&&T::SAME(l.ticket.ref,t.ref);
    }
    constexpr void retire(unsigned slot) noexcept {
        auto& l=leases_[slot];auto& a=accounts_[unsigned(l.system)];
        a.active-=l.units;--a.leases;l=LEASE{};
    }
public:
    explicit constexpr ORGANISM(U64 capacity) noexcept:body_(capacity){
        for(auto& a:accounts_)a.quota=capacity;
    }
    ORGANISM(const ORGANISM&)=delete;
    ORGANISM& operator=(const ORGANISM&)=delete;
    constexpr BALANCE balance() const noexcept {return body_.balance();}
    constexpr unsigned alive() const noexcept {return body_.alive();}
    constexpr U64 committed_generation(unsigned id) const noexcept {return body_.committed_generation(id);}
    constexpr ACCOUNT account(SYSTEM s) const noexcept {return valid(s)?accounts_[unsigned(s)]:ACCOUNT{};}
    [[nodiscard]] constexpr STATE quota(SYSTEM s,U64 limit) noexcept {
        if(!valid(s))return STATE::INVALID;
        auto& a=accounts_[unsigned(s)];if(limit<a.active)return STATE::HOLD;
        a.quota=limit;return STATE::EXACT;
    }
    [[nodiscard]] constexpr T::STATE advance(U64 tick) noexcept {return body_.advance(tick);}
    [[nodiscard]] constexpr T::STATE submit(SYSTEM s,unsigned layer,T::SPEC spec,T::REF& out) noexcept {
        if(!valid(s)||!T::VALID_LAYER(layer))return T::STATE::INVALID;
        if(bindings_[layer].pending||retained_[layer].units)return T::STATE::HOLD;
        T::REF ref{};auto state=body_.submit(layer,spec,ref);
        if(state==T::STATE::EXACT){bindings_[layer]={ref,s,true};out=ref;}
        return state;
    }
    [[nodiscard]] constexpr T::STATE admit(SYSTEM s,T::REF ref,U64 units,T::TICKET& out) noexcept {
        if(!valid(s)||!T::VALID_LAYER(ref.layer)||!units)return T::STATE::INVALID;
        const auto& b=bindings_[ref.layer];
        if(!b.pending||b.system!=s||!T::SAME(b.ref,ref))return T::STATE::STALE;
        auto& a=accounts_[unsigned(s)];
        if(units>a.quota-a.active)return T::STATE::HOLD;
        T::TICKET t{};auto state=body_.admit(ref,units,t);
        if(state==T::STATE::EXACT){
            a.active+=units;++a.leases;leases_[t.slot]={t,s,units,true};out=t;
        }
        return state;
    }
    [[nodiscard]] constexpr T::STATE complete(SYSTEM s,T::TICKET t,bool verified,
            const COLON_RECYCLER& r,bool release_authorized) noexcept {
        if(!matches(s,t))return T::STATE::STALE;
        auto check=INTEGRITY(leases_[t.slot].units,r);
        if(check==STATE::CONTRADICTED)return T::STATE::CONTRADICTED;
        if(check!=STATE::EXACT||(r.released&&!release_authorized))return T::STATE::HOLD;
        auto state=body_.complete(t,verified,r,release_authorized);
        if(state==T::STATE::EXACT){
            auto& a=accounts_[unsigned(s)];
            a.retained+=r.retained;a.released+=r.released;
            if(r.retained)retained_[t.ref.layer]={t.ref,s,r.retained};
            bindings_[t.ref.layer]=BINDING{};retire(t.slot);
        }else if(state==T::STATE::HOLD)retire(t.slot);
        return state;
    }
    [[nodiscard]] constexpr T::STATE retry(SYSTEM s,T::TICKET t) noexcept {
        if(!matches(s,t))return T::STATE::STALE;
        auto state=body_.retry(t);if(state==T::STATE::EXACT)retire(t.slot);
        return state;
    }
    [[nodiscard]] constexpr T::STATE cancel(SYSTEM s,T::REF ref) noexcept {
        if(!valid(s)||!T::VALID_LAYER(ref.layer))return T::STATE::INVALID;
        const auto& b=bindings_[ref.layer];
        if(!b.pending||b.system!=s||!T::SAME(b.ref,ref))return T::STATE::STALE;
        auto state=body_.cancel(ref);if(state==T::STATE::EXACT)bindings_[ref.layer]=BINDING{};
        return state;
    }
    // This is capacity accounting, not deletion of the referenced payload.
    // External custody validation must establish safe reclamation.
    [[nodiscard]] constexpr STATE reclaim(SYSTEM s,T::REF ref,U64 units,bool custody_verified) noexcept {
        if(!valid(s)||!T::VALID_LAYER(ref.layer)||!units)return STATE::INVALID;
        auto& r=retained_[ref.layer];
        if(r.system!=s||!T::SAME(r.ref,ref)||units>r.units||
           body_.committed_generation(ref.layer)!=ref.generation)return STATE::INVALID;
        auto state=body_.reclaim(units,custody_verified);
        if(state==STATE::EXACT){
            accounts_[unsigned(s)].retained-=units;r.units-=units;
            if(!r.units)r=RETENTION{};
        }
        return state;
    }
    constexpr bool audit() const noexcept {
        if(!body_.audit())return false;
        auto b=body_.balance();U64 active=b.active,retained=b.retained,released=b.released;
        unsigned count=0;
        for(const auto& a:accounts_){
            if(a.active>a.quota||a.active>active||a.retained>retained||a.released>released||
               a.leases>T::ALIVE_MAX-count)return false;
            active-=a.active;retained-=a.retained;released-=a.released;count+=a.leases;
        }
        if(active||retained||released||count!=body_.alive())return false;
        U64 actual_active[COUNT]{},actual_retained[COUNT]{};unsigned actual_count[COUNT]{};
        for(unsigned i=0;i<T::ALIVE_MAX;++i){
            const auto& l=leases_[i];if(!l.occupied)continue;
            if(!valid(l.system)||l.ticket.slot!=i||!T::VALID_LAYER(l.ticket.ref.layer)||!l.units)return false;
            const auto& bind=bindings_[l.ticket.ref.layer];
            if(!bind.pending||bind.system!=l.system||!T::SAME(bind.ref,l.ticket.ref))return false;
            unsigned s=unsigned(l.system);
            if(l.units>accounts_[s].active-actual_active[s])return false;
            actual_active[s]+=l.units;++actual_count[s];
        }
        for(unsigned i=1;i<=T::LAYER_MAX;++i){
            const auto& r=retained_[i];if(!r.units)continue;
            if(!valid(r.system)||r.ref.layer!=i||r.ref.generation!=body_.committed_generation(i)||
               bindings_[i].pending)return false;
            unsigned s=unsigned(r.system);
            if(r.units>accounts_[s].retained-actual_retained[s])return false;
            actual_retained[s]+=r.units;
        }
        for(unsigned i=0;i<COUNT;++i)
            if(actual_active[i]!=accounts_[i].active||actual_retained[i]!=accounts_[i].retained||
               actual_count[i]!=accounts_[i].leases)return false;
        return true;
    }
};
}
