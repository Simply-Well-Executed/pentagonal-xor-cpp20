// SPDX-License-Identifier: 0BSD
#pragma once
// TASKMASTER/1: single-owner local scheduler; no threading or GPU claims.
// 4094 logical layers share one global 128-slot execution budget.
// Generation references form a DAG: every dependency has a strictly older
// global generation. Display timestamps are independent of generation order.
namespace BOOLEANSTAR::ENGINE::SCHEDULE_INTEGRITY_TASKMASTER {
using U64=unsigned long long;
static_assert(sizeof(U64)==8);
inline constexpr unsigned ALIVE_MAX=128,LAYER_MAX=4094,LAYER_BITS=12;
enum class FRAME:unsigned {STATIC,I_FRAME,P_FRAME,B_FRAME};
enum class STATE:unsigned {INVALID,HOLD,EXACT,FULL,STALE,CONTRADICTED};
struct REF {unsigned layer{};U64 generation{};};
struct TICKET {unsigned slot{};REF ref{};U64 lease{};};
struct SPEC {FRAME frame{FRAME::STATIC};REF left{},right{};U64 deadline{};};
struct LAYER {SPEC spec{};U64 generation{},committed{};bool dirty{},admitted{};};
struct SLOT {REF ref{};U64 lease{};bool occupied{};};
constexpr bool VALID_LAYER(unsigned id) noexcept {return id>=1&&id<=LAYER_MAX;}
constexpr bool EMPTY(REF r) noexcept {return !r.layer&&!r.generation;}
constexpr bool SAME(REF a,REF b) noexcept {return a.layer==b.layer&&a.generation==b.generation;}
class TASKMASTER {
    LAYER layers_[LAYER_MAX+1]{};
    SLOT slots_[ALIVE_MAX]{};
    unsigned alive_{};
    U64 generation_{},lease_{},now_{};
    constexpr bool known(REF r) const noexcept {
        if(!VALID_LAYER(r.layer)||!r.generation)return false;
        const auto& l=layers_[r.layer];
        return l.generation==r.generation||l.committed==r.generation;
    }
    constexpr bool committed(REF r) const noexcept {
        return VALID_LAYER(r.layer)&&r.generation&&layers_[r.layer].committed==r.generation;
    }
    constexpr bool ready(const SPEC& s) const noexcept {
        switch(s.frame){
        case FRAME::I_FRAME:return true;
        case FRAME::P_FRAME:return committed(s.left);
        case FRAME::B_FRAME:return committed(s.left)&&committed(s.right);
        default:return false;
        }
    }
    // A reference can be retired only when no outstanding work needs it.
    constexpr bool pinned(REF r,unsigned except=0) const noexcept {
        if(!r.generation)return false;
        for(unsigned i=1;i<=LAYER_MAX;++i){
            if(i==except)continue;
            const auto& l=layers_[i];
            if(l.dirty&&(SAME(l.spec.left,r)||SAME(l.spec.right,r)))return true;
        }
        return false;
    }
    constexpr bool matches(TICKET t) const noexcept {
        if(t.slot>=ALIVE_MAX||!t.lease)return false;
        const auto& s=slots_[t.slot];
        return s.occupied&&s.lease==t.lease&&SAME(s.ref,t.ref);
    }
    constexpr void release(unsigned slot) noexcept {
        layers_[slots_[slot].ref.layer].admitted=false;
        slots_[slot]=SLOT{};--alive_;
    }
public:
    constexpr unsigned alive() const noexcept {return alive_;}
    constexpr U64 now() const noexcept {return now_;}
    constexpr U64 committed_generation(unsigned id) const noexcept {
        return VALID_LAYER(id)?layers_[id].committed:0;
    }
    constexpr STATE advance(U64 tick) noexcept {
        if(tick<now_)return STATE::INVALID;
        now_=tick;return STATE::EXACT;
    }
    // A pending generation is immutable until completion or explicit cancel.
    // Dependencies must already exist; submission does not require readiness.
    // Only one committed generation per layer is retained by this metadata
    // kernel. Two references to one layer cannot be used by a B-frame.
    // Pin-related HOLD may require explicit cancellation of downstream work;
    // this is not a general deadlock-free scheduler or a payload store.
    [[nodiscard]] constexpr STATE submit(unsigned id,SPEC spec,REF& out) noexcept {
        if(!VALID_LAYER(id)||!spec.deadline||spec.deadline<=now_)return STATE::INVALID;
        auto& l=layers_[id];
        if(l.dirty||l.admitted||generation_==~0ULL)return STATE::HOLD;
        switch(spec.frame){
        case FRAME::I_FRAME:
            if(!EMPTY(spec.left)||!EMPTY(spec.right))return STATE::INVALID;
            break;
        case FRAME::P_FRAME:
            if(!known(spec.left)||!EMPTY(spec.right))return STATE::INVALID;
            break;
        case FRAME::B_FRAME:
            if(!known(spec.left)||!known(spec.right)||spec.left.layer==spec.right.layer)return STATE::INVALID;
            break;
        default:return STATE::INVALID;
        }
        l.spec=spec;l.generation=++generation_;l.dirty=true;
        out={id,l.generation};return STATE::EXACT;
    }
    [[nodiscard]] constexpr STATE admit(REF ref,TICKET& out) noexcept {
        if(!VALID_LAYER(ref.layer)||!ref.generation)return STATE::INVALID;
        auto& l=layers_[ref.layer];
        if(l.generation!=ref.generation||!l.dirty)return STATE::STALE;
        if(l.admitted||!ready(l.spec)||now_>=l.spec.deadline||
           lease_==~0ULL||pinned({ref.layer,l.committed},ref.layer))return STATE::HOLD;
        if(alive_>=ALIVE_MAX)return STATE::FULL;
        for(unsigned i=0;i<ALIVE_MAX;++i)if(!slots_[i].occupied){
            slots_[i]={ref,++lease_,true};l.admitted=true;++alive_;
            out={i,ref,lease_};return STATE::EXACT;
        }
        return STATE::CONTRADICTED;
    }
    // Completion witness is supplied by the caller's separate payload validator.
    // Failure/late completion releases capacity but leaves work pending.
    [[nodiscard]] constexpr STATE complete(TICKET t,bool payload_verified) noexcept {
        if(!matches(t))return STATE::STALE;
        auto& l=layers_[t.ref.layer];
        if(!payload_verified||now_>=l.spec.deadline||!ready(l.spec)||
           pinned({t.ref.layer,l.committed},t.ref.layer)){
            release(t.slot);return STATE::HOLD;
        }
        l.committed=l.generation;l.dirty=false;release(t.slot);
        return STATE::EXACT;
    }
    [[nodiscard]] constexpr STATE retry(TICKET t) noexcept {
        if(!matches(t))return STATE::STALE;
        release(t.slot);return STATE::EXACT;
    }
    [[nodiscard]] constexpr STATE cancel(REF r) noexcept {
        if(!VALID_LAYER(r.layer)||!r.generation)return STATE::INVALID;
        auto& l=layers_[r.layer];
        if(!l.dirty||l.generation!=r.generation)return STATE::STALE;
        if(l.admitted||pinned(r))return STATE::HOLD;
        l.dirty=false;l.generation=l.committed;l.spec=SPEC{};
        return STATE::EXACT;
    }
    constexpr bool audit() const noexcept {
        unsigned count=0;
        for(unsigned i=0;i<ALIVE_MAX;++i){
            const auto& s=slots_[i];if(!s.occupied)continue;
            if(!VALID_LAYER(s.ref.layer)||!s.lease)return false;
            const auto& l=layers_[s.ref.layer];
            if(!l.admitted||!l.dirty||l.generation!=s.ref.generation)return false;
            for(unsigned j=i+1;j<ALIVE_MAX;++j)
                if(slots_[j].occupied&&(slots_[j].ref.layer==s.ref.layer||slots_[j].lease==s.lease))return false;
            ++count;
        }
        unsigned marked=0;
        for(unsigned id=1;id<=LAYER_MAX;++id)if(layers_[id].admitted)++marked;
        return count==alive_&&marked==count&&count<=ALIVE_MAX;
    }
};
}
