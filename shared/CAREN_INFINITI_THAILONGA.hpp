// SPDX-License-Identifier: 0BSD
#pragma once
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace CAREN::INFINITI_THAILONGA {
namespace H=::JSTAR::IndependentSHA256;
using U=H::U64;
inline constexpr bool RELEASE_HOLD=true;
enum class STATE { HOLD, WAITING, GREEN, STALE, CONFLICT, STOPPED };
struct ID { U process{},birth{},generation{}; };
constexpr bool valid(ID i){return i.process&&i.birth&&i.generation;}
constexpr bool same(ID a,ID b){return a.process==b.process&&a.birth==b.birth&&a.generation==b.generation;}
struct BALL { ID id{}; U sequence{},challenge{},issued{},deadline{}; };
struct RETURN { BALL ball{}; U progress{}; };
constexpr bool same(BALL a,BALL b){
    return same(a.id,b.id)&&a.sequence==b.sequence&&a.challenge==b.challenge&&
        a.issued==b.issued&&a.deadline==b.deadline;
}
constexpr bool word(H::Stream& s,U v){
    H::Byte b[8]{};
    for(unsigned i=0;i<8;++i)b[i]=static_cast<H::Byte>(v>>(8*i));
    return s.update(b,8);
}
struct RECEIPT { RETURN response{}; U observed{}; H::Digest previous{},digest{}; };
constexpr bool seal(const RECEIPT& r,H::Digest& out){
    H::Stream s;const auto& b=r.response.ball;
    return word(s,0x3147545241454843ULL)&&s.update(r.previous.bytes,32)&&
        word(s,b.id.process)&&word(s,b.id.birth)&&word(s,b.id.generation)&&
        word(s,b.sequence)&&word(s,b.challenge)&&word(s,b.issued)&&word(s,b.deadline)&&
        word(s,r.response.progress)&&word(s,r.observed)&&s.finish(out);
}
// Single serialized manager owner. Monotonic clock, unique launch identity,
// challenge source and peer identity must come from trusted host adapters.
// No process creation, command execution, privilege grant or automatic restart.
class MANAGER {
    ID id_{};
    U sequence_{},last_clock_{},progress_{},lease_{},budget_{},rounds_{};
    BALL pending_{};
    H::Digest head_{};
    STATE state_=STATE::HOLD;
    constexpr bool clock(U now){
        if(now<last_clock_){state_=STATE::CONFLICT;return false;}
        last_clock_=now;return true;
    }
public:
    constexpr MANAGER(ID id,U budget):id_(id),budget_(budget){}
    MANAGER(const MANAGER&)=delete;
    MANAGER& operator=(const MANAGER&)=delete;
    constexpr STATE status(U now){
        if(state_==STATE::STOPPED||state_==STATE::CONFLICT)return state_;
        if(!clock(now))return state_;
        if((state_==STATE::WAITING&&now>=pending_.deadline)||
           (state_==STATE::GREEN&&now>=lease_))state_=STATE::STALE;
        return state_;
    }
    constexpr STATE toss(U now,U ttl,U challenge,BALL& out){
        const auto st=status(now);
        if(st!=STATE::HOLD&&st!=STATE::GREEN)return st;
        if(!valid(id_)||!ttl||!challenge||ttl>~U(0)-now||
           sequence_==~U(0)){state_=STATE::CONFLICT;return state_;}
        if(rounds_>=budget_){state_=STATE::STOPPED;return state_;}
        pending_={id_,++sequence_,challenge,now,now+ttl};
        ++rounds_;state_=STATE::WAITING;out=pending_;return state_;
    }
    // Peer binding is a host assertion, not derived from the response.
    // Progress must be observed at a meaningful work-loop checkpoint.
    constexpr STATE catch_ball(U now,ID observed_peer,const RETURN& r,RECEIPT& out){
        if(status(now)!=STATE::WAITING)return state_;
        if(!same(observed_peer,id_)||!same(r.ball,pending_)||r.progress<=progress_){
            state_=STATE::CONFLICT;return state_;
        }
        RECEIPT next{r,now,head_,{}};
        if(!seal(next,next.digest)){state_=STATE::CONFLICT;return state_;}
        head_=next.digest;progress_=r.progress;lease_=pending_.deadline;
        state_=STATE::GREEN;out=next;return state_;
    }
    constexpr void stop(){state_=STATE::STOPPED;}
    constexpr H::Digest head()const{return head_;}
};
constexpr bool fixture(){
    constexpr ID id{7,8,9};MANAGER m(id,2);
    BALL b{};RECEIPT r{};
    if(m.toss(10,5,123,b)!=STATE::WAITING||
       m.catch_ball(11,id,{b,1},r)!=STATE::GREEN||
       m.status(14)!=STATE::GREEN)return false;
    if(m.toss(14,5,124,b)!=STATE::WAITING||
       m.catch_ball(15,id,{b,2},r)!=STATE::GREEN||
       m.toss(16,5,125,b)!=STATE::STOPPED)return false;
    MANAGER stale(id,2);
    if(stale.toss(10,5,123,b)!=STATE::WAITING||stale.status(15)!=STATE::STALE)return false;
    MANAGER wrong(id,2);
    return wrong.toss(10,5,123,b)==STATE::WAITING&&
        wrong.catch_ball(11,{7,80,9},{b,1},r)==STATE::CONFLICT;
}
static_assert(fixture());
// Green = fresh peer-bound progress receipt, not proof of correctness.
// Digest chaining is not authentication. Host IPC and clock qualification,
// replay/restart custody and resource limits remain independent gates.
}
