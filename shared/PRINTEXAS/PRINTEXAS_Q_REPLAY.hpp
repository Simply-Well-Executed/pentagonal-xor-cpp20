// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_CUSTODY.hpp"
namespace PRINTEXAS::Q_REPLAY {
namespace C=Q_CUSTODY;
namespace A=C::A;
namespace D=C::D;
using U=C::U;
enum class STATUS { HOLD, INVALID, VERIFIED_CHECKPOINT };
struct DESCRIPTOR { U sequence{},buffer{},offset{},bytes{},lane{},length{},stage{}; };
struct VIEW {
    U lineage{},revision{},endpoint{},generation{};
    A::PIPE_ACCOUNT account{};
    DESCRIPTOR pending[D::LANES]{},active[D::LANES]{};
    unsigned occupied{};
    STATUS status=STATUS::INVALID;
};
struct READER {
    const C::RECORD& record;
    unsigned pos{},end{};
    bool valid=true;
    constexpr U get() {
        if(pos>end||end-pos<8){valid=false;return 0;}
        U v=0;
        for(unsigned i=0;i<8;++i)v|=U(record.bytes[pos++])<<(8*i);
        return v;
    }
};
constexpr DESCRIPTOR read(READER& r) {
    return {r.get(),r.get(),r.get(),r.get(),r.get(),r.get(),r.get()};
}
constexpr bool valid(DESCRIPTOR j) {
    return j.sequence&&j.buffer&&j.offset==0&&j.bytes>=15&&
        j.bytes<=4294967295ULL&&j.length==j.bytes&&j.lane<D::LANES;
}
constexpr VIEW decode(const C::RECORD& r,U lineage,U revision) {
    VIEW v{};
    if(!r.valid||r.size<112||r.size>C::CAPACITY||r.size%8||
       !lineage||!revision)return v;
    READER seal{r,r.size-8,r.size};
    if(seal.get()!=C::digest(r,r.size-8))return v;
    READER q{r,0,r.size-8};
    if(q.get()!=0x31514350ULL||q.get()!=C::PROTOCOL)return v;
    v.lineage=q.get();v.revision=q.get();v.endpoint=q.get();v.generation=q.get();
    if(v.lineage!=lineage||v.revision!=revision||!v.endpoint||!v.generation)return v;
    auto& a=v.account;
    a.queue.admitted=q.get();a.queue.transferred=q.get();a.queue.cancelled=q.get();
    const U pending=q.get();a.succeeded=q.get();a.failed=q.get();const U flight=q.get();
    if(pending>D::LANES||flight>D::LANES)return v;
    a.queue.pending=static_cast<unsigned>(pending);a.in_flight=static_cast<unsigned>(flight);
    if(!a.conserved())return v;
    for(unsigned i=0;i<a.queue.pending;++i){
        const auto j=read(q);
        if(!q.valid||!valid(j)||j.stage)return v;
        for(unsigned k=0;k<i;++k)
            if(v.pending[k].buffer==j.buffer||
               (v.pending[k].lane==j.lane&&v.pending[k].sequence>=j.sequence))return v;
        v.pending[i]=j;
    }
    unsigned live=0,retired=0;
    while(q.pos<q.end){
        if(v.occupied==D::LANES)return v;
        const auto j=read(q);
        if(!q.valid||!valid(j)||(j.stage!=1&&j.stage!=3&&j.stage!=7&&j.stage!=15))return v;
        if(v.occupied&&v.active[v.occupied-1].lane>=j.lane)return v;
        for(unsigned k=0;k<v.occupied;++k)if(v.active[k].buffer==j.buffer)return v;
        for(unsigned k=0;k<a.queue.pending;++k)if(v.pending[k].buffer==j.buffer)return v;
        v.active[v.occupied++]=j;
        if(j.stage==15)++retired;else ++live;
    }
    if(!q.valid||q.pos!=q.end||live!=a.in_flight||
       retired>a.queue.transferred-a.in_flight)return v;
    v.status=STATUS::VERIFIED_CHECKPOINT;
    return v;
}
// R01 lacks watermarks, completion details and PDF content binding.
// Never hydrate, dispatch or acknowledge durability from this view.
constexpr STATUS recovery_admission(const VIEW&) {return STATUS::HOLD;}
}
