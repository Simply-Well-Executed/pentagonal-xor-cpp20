// SPDX-License-Identifier: 0BSD
#pragma once
#include "PROCESSOR.hpp"

namespace SWE::cornerstone {
namespace P=SWE::processor_model;
namespace D=SWE::directed_discovery;
using U=D::U;
using Ratio=D::Ratio;
enum class DOMAIN : unsigned char { CS, EE, STAT };
enum class UNIT : unsigned char { CPU_CYCLES_PER_SECOND, SIGNAL_CYCLES_PER_SECOND, OBSERVATION_SHARE };
enum class KIND : unsigned char { RESEARCH, ENCYCLOPEDIA, BLOG, TECHNICAL_GUIDE, GAME_MANUAL };
enum class FINDING : unsigned char { UNKNOWN, SUPPORTS, LIMITS, CONTRADICTS };
struct SOURCE { U id; KIND kind; FINDING finding; };
struct QUADITIONARY { SOURCE lanes[4]; };
inline constexpr QUADITIONARY CS_RESEARCH{{
    {401,KIND::RESEARCH,FINDING::SUPPORTS},{402,KIND::ENCYCLOPEDIA,FINDING::SUPPORTS},
    {403,KIND::TECHNICAL_GUIDE,FINDING::LIMITS},{404,KIND::TECHNICAL_GUIDE,FINDING::SUPPORTS}}};
inline constexpr QUADITIONARY EE_RESEARCH{{
    {411,KIND::RESEARCH,FINDING::SUPPORTS},{412,KIND::ENCYCLOPEDIA,FINDING::SUPPORTS},
    {413,KIND::BLOG,FINDING::LIMITS},{414,KIND::TECHNICAL_GUIDE,FINDING::SUPPORTS}}};
inline constexpr QUADITIONARY STAT_RESEARCH{{
    {421,KIND::RESEARCH,FINDING::SUPPORTS},{422,KIND::ENCYCLOPEDIA,FINDING::SUPPORTS},
    {423,KIND::BLOG,FINDING::SUPPORTS},{424,KIND::BLOG,FINDING::LIMITS}}};
constexpr D::STATUS REVIEW(const QUADITIONARY& q) noexcept {
    bool conflict=false, complete=true;
    for(unsigned i=0;i<4;++i) {
        const auto s=q.lanes[i];
        if(!s.id || static_cast<unsigned>(s.kind)>static_cast<unsigned>(KIND::GAME_MANUAL) ||
           (s.finding!=FINDING::SUPPORTS&&s.finding!=FINDING::LIMITS&&s.finding!=FINDING::CONTRADICTS))
            complete=false;
        for(unsigned j=0;j<i;++j)if(q.lanes[j].id==s.id)complete=false;
        if(s.id&&static_cast<unsigned>(s.kind)<=static_cast<unsigned>(KIND::GAME_MANUAL)&&s.finding==FINDING::CONTRADICTS)conflict=true;
    }
    if(conflict)return D::STATUS::CONFLICT;
    if(!complete)return D::STATUS::HOLD;
    return q.lanes[0].kind==KIND::RESEARCH&&q.lanes[0].finding==FINDING::SUPPORTS&&
           q.lanes[1].kind==KIND::ENCYCLOPEDIA?D::STATUS::PASS:D::STATUS::HOLD;
}
struct COUNT { U source_id, events, exposure, counter_hz; DOMAIN domain; };
struct FREQUENCY { COUNT source; UNIT unit; Ratio value; bool valid; };
constexpr FREQUENCY MEASURE(COUNT c,DOMAIN expected) noexcept {
    const UNIT unit=expected==DOMAIN::CS?UNIT::CPU_CYCLES_PER_SECOND:
                    expected==DOMAIN::EE?UNIT::SIGNAL_CYCLES_PER_SECOND:UNIT::OBSERVATION_SHARE;
    FREQUENCY r{c,unit,D::INVALID(),false};
    if(static_cast<unsigned>(expected)>static_cast<unsigned>(DOMAIN::STAT)||!c.source_id||!c.exposure||c.domain!=expected)return r;
    if(expected==DOMAIN::STAT) {
        if(c.counter_hz||c.events>c.exposure)return r;
        r.value=REDUX::fraction(c.events,c.exposure);
    } else {
        U n=0;
        if(!c.counter_hz||!D::MUL(c.events,c.counter_hz,n))return r;
        r.value=REDUX::fraction(n,c.exposure);
    }
    r.valid=true;return r;
}
// Equal presentation edges; never average quantities of unlike dimension.
struct CORNERSTONE {
    FREQUENCY vertex[3];
    QUADITIONARY research[3];
    D::STATUS status;
};
constexpr CORNERSTONE NINZA(COUNT cs,COUNT ee,COUNT stat) noexcept {
    CORNERSTONE r{{MEASURE(cs,DOMAIN::CS),MEASURE(ee,DOMAIN::EE),MEASURE(stat,DOMAIN::STAT)},
        {CS_RESEARCH,EE_RESEARCH,STAT_RESEARCH},D::STATUS::HOLD};
    if(cs.source_id==ee.source_id||cs.source_id==stat.source_id||ee.source_id==stat.source_id)return r;
    for(unsigned i=0;i<3;++i)if(!r.vertex[i].valid||REVIEW(r.research[i])!=D::STATUS::PASS)return r;
    r.status=D::STATUS::PASS;return r;
}
struct PROCESSOR_FREQUENCY { P::PROCESSOR processor; CORNERSTONE frequency; D::STATUS status; };
constexpr PROCESSOR_FREQUENCY BOND(const P::INPUT& p,COUNT cs,COUNT ee,COUNT stat) noexcept {
    const auto processor=P::INSPECT(p);
    const auto frequency=NINZA(cs,ee,stat);
    const auto status=processor.status==D::STATUS::CONFLICT?D::STATUS::CONFLICT:
        processor.status==D::STATUS::PASS&&frequency.status==D::STATUS::PASS?D::STATUS::PASS:D::STATUS::HOLD;
    return {processor,frequency,status};
}
}

namespace SWE::natural_reasons {
namespace C=SWE::cornerstone;
namespace D=SWE::directed_discovery;
using U=D::U;
inline constexpr C::QUADITIONARY QUEUE_RESEARCH{{
    {431,C::KIND::RESEARCH,C::FINDING::SUPPORTS},{432,C::KIND::ENCYCLOPEDIA,C::FINDING::SUPPORTS},
    {433,C::KIND::GAME_MANUAL,C::FINDING::SUPPORTS},{434,C::KIND::TECHNICAL_GUIDE,C::FINDING::LIMITS}}};
enum class RESULT : unsigned char { HOLD, ACCEPTED, FULL, EMPTY, DISPATCHED, EXITED };
struct TICKET { U id, arrival; };
inline constexpr unsigned CAPACITY=64;
struct QUEUE { TICKET waiting[CAPACITY]{}; unsigned size{}; U last_time{}; };
struct RECEIPT { QUEUE before,after; TICKET moved[CAPACITY]{}; unsigned count{}; RESULT status=RESULT::HOLD; };
constexpr bool VALID(const QUEUE& q) noexcept {
    if(q.size>CAPACITY)return false;
    for(unsigned i=0;i<q.size;++i) {
        if(!q.waiting[i].id||q.waiting[i].arrival>q.last_time||
           (i&&q.waiting[i].arrival<q.waiting[i-1].arrival))return false;
        for(unsigned j=0;j<i;++j)if(q.waiting[i].id==q.waiting[j].id)return false;
    }
    return true;
}
constexpr RECEIPT ENTER(const QUEUE& q,TICKET t) noexcept {
    RECEIPT r{q,q};
    if(!VALID(q)||!t.id||t.arrival<q.last_time)return r;
    for(unsigned i=0;i<q.size;++i)if(q.waiting[i].id==t.id)return r;
    if(q.size==CAPACITY){r.status=RESULT::FULL;return r;}
    r.after.waiting[r.after.size++]=t;r.after.last_time=t.arrival;
    r.moved[0]=t;r.count=1;r.status=RESULT::ACCEPTED;return r;
}
constexpr RECEIPT DISPATCH(const QUEUE& q,unsigned seats,U now) noexcept {
    RECEIPT r{q,q};
    if(!VALID(q)||!seats||seats>CAPACITY||now<q.last_time)return r;
    if(!q.size){r.status=RESULT::EMPTY;return r;}
    r.count=seats<q.size?seats:q.size;
    for(unsigned i=0;i<r.count;++i)r.moved[i]=q.waiting[i];
    r.after.size=q.size-r.count;
    for(unsigned i=0;i<r.after.size;++i)r.after.waiting[i]=q.waiting[i+r.count];
    for(unsigned i=r.after.size;i<q.size;++i)r.after.waiting[i]={};
    r.after.last_time=now;r.status=RESULT::DISPATCHED;return r;
}
constexpr RECEIPT EXIT(const QUEUE& q,U id,U now) noexcept {
    RECEIPT r{q,q};
    if(!VALID(q)||!id||now<q.last_time)return r;
    unsigned i=0;while(i<q.size&&q.waiting[i].id!=id)++i;
    if(i==q.size)return r;
    r.moved[0]=q.waiting[i];r.count=1;
    for(unsigned j=i+1;j<q.size;++j)r.after.waiting[j-1]=q.waiting[j];
    r.after.waiting[--r.after.size]={};r.after.last_time=now;r.status=RESULT::EXITED;return r;
}
struct NATURAL_REASONS { C::QUADITIONARY evidence; D::STATUS review; bool real_world_validated; };
constexpr NATURAL_REASONS REVIEW_QUEUE() noexcept {
    return {QUEUE_RESEARCH,C::REVIEW(QUEUE_RESEARCH),false};
}
// Explicit composition, without equating a queue to physical isolation.
struct PROCESSOR_QUEUE { C::PROCESSOR_FREQUENCY cornerstone; QUEUE airgap_buffer; NATURAL_REASONS reasons; D::STATUS status; };
constexpr PROCESSOR_QUEUE BOND(const C::PROCESSOR_FREQUENCY& p,const QUEUE& q) noexcept {
    const auto r=REVIEW_QUEUE();
    return {p,q,r,p.status==D::STATUS::CONFLICT?D::STATUS::CONFLICT:
        p.status==D::STATUS::PASS&&VALID(q)&&r.review==D::STATUS::PASS?D::STATUS::PASS:D::STATUS::HOLD};
}
}
