/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_QUEUE_CUSTODY_HPP
#define SWE_QUEUE_CUSTODY_HPP
#include "CORNERSTONE.hpp"
#include "atomic_bond_custody.hpp"
namespace swe::queue_custody {
namespace Q=SWE::natural_reasons;
namespace A=swe::atomic_bond_custody;
using U64=A::U64;
enum class PHASE:unsigned char { UNKNOWN, WAITING, ADMITTED, COMPLETED, WITHDRAWN };
enum class RESULT:unsigned char { HOLD, ACCEPTED, FULL, CONFLICT, REPLAY };
struct EVENT {
    A::FINGERPRINT fingerprint{};
    U64 ticket{},tick{},workload{};
    PHASE phase{};
    bool observed{};
};
struct ENVELOPE { unsigned char bytes[127]{}; };
constexpr ENVELOPE ENCODE(const EVENT& e) noexcept {
    ENVELOPE out{};unsigned at=0;
    out.bytes[at++]=1;
    const auto a=A::ENCODE(e.fingerprint);
    for(auto b:a.bytes)out.bytes[at++]=b;
    const U64 values[]{e.ticket,e.tick,e.workload};
    for(auto v:values)for(unsigned i=0;i<8;++i)out.bytes[at++]=static_cast<unsigned char>(v>>(8*i));
    out.bytes[at++]=static_cast<unsigned char>(e.phase);
    out.bytes[at++]=e.observed;
    return out;
}
constexpr bool VALID(const EVENT& e) noexcept {
    return e.observed&&A::VALID(e.fingerprint)&&e.ticket&&e.workload&&
        e.phase>=PHASE::WAITING&&e.phase<=PHASE::WITHDRAWN;
}
constexpr bool EXACT(const EVENT& a,const EVENT& b) noexcept {
    auto x=ENCODE(a),y=ENCODE(b);
    for(unsigned i=0;i<sizeof(x.bytes);++i)if(x.bytes[i]!=y.bytes[i])return false;
    return true;
}
constexpr swe::alonz::Verdict ALONZ(const EVENT& e,const ENVELOPE& shell,swe::alonz::Witness w) noexcept {
    if(!VALID(e))return swe::alonz::Verdict::Reject;
    const auto core=ENCODE(e);
    return swe::alonz::inspect(core.bytes,shell.bytes,sizeof(core.bytes),w);
}
// One serialized admission boundary. External locking and durable publication required.
template<unsigned N> requires(N>0)
class QUEUE final {
    Q::QUEUE waiting_{};
    EVENT history_[N]{};
    unsigned used_{};
public:
    constexpr QUEUE() noexcept=default;
    QUEUE(const QUEUE&)=delete;
    QUEUE& operator=(const QUEUE&)=delete;
    constexpr unsigned SIZE()const noexcept{return used_;}
    constexpr const EVENT* AT(unsigned i)const noexcept{return i<used_?&history_[i]:nullptr;}
    constexpr const Q::QUEUE& WAITING()const noexcept{return waiting_;}
    constexpr bool ADMITTED(U64 ticket,U64 workload)const noexcept {
        for(unsigned i=used_;i>0;--i)if(history_[i-1].ticket==ticket)
            return history_[i-1].workload==workload&&history_[i-1].phase==PHASE::ADMITTED;
        return false;
    }
    constexpr RESULT SUBMIT(const EVENT& e,const ENVELOPE& shell,swe::alonz::Witness w) noexcept {
        if(ALONZ(e,shell,w)!=swe::alonz::Verdict::Accept)return RESULT::HOLD;
        const EVENT* previous=nullptr;
        for(unsigned i=0;i<used_;++i){
            const auto& old=history_[i];
            if(A::SAME(old.fingerprint.identity,e.fingerprint.identity))
                return EXACT(old,e)?RESULT::REPLAY:RESULT::CONFLICT;
            if(old.ticket==e.ticket)previous=&old;
        }
        if(used_==N)return RESULT::FULL;
        if(used_&&history_[used_-1].tick>e.tick)return RESULT::HOLD;
        if(previous&&(previous->workload!=e.workload||previous->tick>e.tick||
            previous->fingerprint.identity.issuer!=e.fingerprint.identity.issuer||
            previous->fingerprint.identity.stream!=e.fingerprint.identity.stream||
            previous->fingerprint.identity.sequence>=e.fingerprint.identity.sequence))return RESULT::CONFLICT;
        Q::RECEIPT r{waiting_,waiting_};
        switch(e.phase){
            case PHASE::WAITING:
                if(previous)return RESULT::CONFLICT;
                r=Q::ENTER(waiting_,{e.ticket,e.tick});
                if(r.status==Q::RESULT::FULL)return RESULT::FULL;
                if(r.status!=Q::RESULT::ACCEPTED)return RESULT::HOLD;
                break;
            case PHASE::ADMITTED:
                if(!previous||previous->phase!=PHASE::WAITING||!waiting_.size||
                   waiting_.waiting[0].id!=e.ticket)return RESULT::HOLD;
                r=Q::DISPATCH(waiting_,1,e.tick);
                if(r.status!=Q::RESULT::DISPATCHED)return RESULT::HOLD;
                break;
            case PHASE::WITHDRAWN:
                if(!previous||previous->phase!=PHASE::WAITING)return RESULT::HOLD;
                r=Q::EXIT(waiting_,e.ticket,e.tick);
                if(r.status!=Q::RESULT::EXITED)return RESULT::HOLD;
                break;
            case PHASE::COMPLETED:
                if(!previous||previous->phase!=PHASE::ADMITTED)return RESULT::HOLD;
                break;
            default:return RESULT::HOLD;
        }
        history_[used_++]=e;waiting_=r.after;
        return RESULT::ACCEPTED;
    }
};
constexpr EVENT FIXTURE(U64 ticket,U64 seq,PHASE phase) noexcept {
    auto f=A::FIXTURE();f.identity.sequence=seq;
    return {f,ticket,seq,9,phase,true};
}
constexpr bool VERIFY() noexcept {
    QUEUE<8> q;
    constexpr swe::alonz::Witness w{swe::alonz::JigEvidence::IndependentlyVerified,true};
    auto submit=[&](EVENT e) constexpr {return q.SUBMIT(e,ENCODE(e),w);};
    auto a=FIXTURE(1,1,PHASE::WAITING);
    if(submit(a)!=RESULT::ACCEPTED||submit(a)!=RESULT::REPLAY)return false;
    auto b=FIXTURE(2,2,PHASE::WAITING);
    if(submit(b)!=RESULT::ACCEPTED)return false;
    if(submit(FIXTURE(2,3,PHASE::ADMITTED))!=RESULT::HOLD)return false;
    if(submit(FIXTURE(1,3,PHASE::ADMITTED))!=RESULT::ACCEPTED)return false;
    if(submit(FIXTURE(2,4,PHASE::ADMITTED))!=RESULT::ACCEPTED)return false;
    if(!q.ADMITTED(1,9)||!q.ADMITTED(2,9)||q.ADMITTED(1,8))return false;
    if(submit(FIXTURE(2,5,PHASE::COMPLETED))!=RESULT::ACCEPTED)return false;
    if(submit(FIXTURE(1,6,PHASE::COMPLETED))!=RESULT::ACCEPTED)return false;
    auto altered=a;altered.phase=PHASE::WITHDRAWN;
    return submit(altered)==RESULT::CONFLICT&&q.SIZE()==6&&q.WAITING().size==0&&
        EXACT(*q.AT(0),a)&&!q.ADMITTED(1,9);
}
struct ORG final {};
struct INT final {static constexpr bool VERIFY() noexcept{return swe::queue_custody::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,EVENT,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
