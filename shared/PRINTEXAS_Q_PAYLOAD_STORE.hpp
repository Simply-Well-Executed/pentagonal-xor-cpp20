// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_REPLAY_R03.hpp"
namespace PRINTEXAS::Q_PAYLOAD_STORE {
namespace R=Q_REPLAY_R03;
namespace E=R::E;
namespace H=R::H;
using U=R::U;
inline constexpr unsigned CAPACITY=8192;
inline constexpr unsigned SLOTS=2*R::D::LANES;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { HOLD, INVALID, CONFLICT, STORED, MATCHED, FULL };
struct KEY { U lineage{},endpoint{},generation{},sequence{},buffer{},lane{}; };
constexpr bool same(KEY a,KEY b){
    return a.lineage==b.lineage&&a.endpoint==b.endpoint&&a.generation==b.generation&&
        a.sequence==b.sequence&&a.buffer==b.buffer&&a.lane==b.lane;
}
struct SLOT {
    KEY key{};
    H::Digest digest{};
    unsigned length{};
    char bytes[CAPACITY]{};
};
class STORE {
    SLOT slots_[SLOTS]{};
    unsigned count_{};
    constexpr bool resolve(const R::VIEW& v,bool active,unsigned ordinal,KEY& key,
        U& length,H::Digest& digest) const {
        if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)return false;
        const auto& inner=v.inner.inner;
        const unsigned n=active?inner.occupied:inner.account.queue.pending;
        if(ordinal>=n||ordinal>=R::D::LANES)return false;
        const auto& d=active?inner.active[ordinal]:inner.pending[ordinal];
        key={inner.lineage,inner.endpoint,inner.generation,d.sequence,d.buffer,d.lane};
        length=d.length;digest=active?v.active[ordinal]:v.pending[ordinal];
        return true;
    }
public:
    STORE()=default;
    STORE(const STORE&)=delete;
    STORE& operator=(const STORE&)=delete;
    constexpr unsigned count() const {return count_;}
    // No overwrite, eviction or implicit deduplication across identities.
    constexpr STATUS admit(const R::VIEW& v,bool active,unsigned ordinal,
        const char* bytes,unsigned long length){
        KEY key{};U expected{};H::Digest digest{};
        if(!resolve(v,active,ordinal,key,expected,digest)||!bytes||length!=expected)
            return STATUS::INVALID;
        if(length>CAPACITY)return STATUS::HOLD;
        if(!R::payload_matches(v,active,ordinal,bytes,length))return STATUS::CONFLICT;
        for(unsigned i=0;i<count_;++i)if(same(slots_[i].key,key)){
            const auto& s=slots_[i];
            if(s.length!=length||!H::equal(s.digest,digest))return STATUS::CONFLICT;
            for(unsigned k=0;k<length;++k)if(s.bytes[k]!=bytes[k])return STATUS::CONFLICT;
            return STATUS::MATCHED;
        }
        if(count_==SLOTS)return STATUS::FULL;
        auto& s=slots_[count_];
        s.key=key;s.digest=digest;s.length=static_cast<unsigned>(length);
        for(unsigned i=0;i<length;++i)s.bytes[i]=bytes[i];
        ++count_;return STATUS::STORED;
    }
    constexpr STATUS verify(const R::VIEW& v,bool active,unsigned ordinal) const {
        KEY key{};U length{};H::Digest digest{};
        if(!resolve(v,active,ordinal,key,length,digest))return STATUS::INVALID;
        for(unsigned i=0;i<count_;++i)if(same(slots_[i].key,key)){
            const auto& s=slots_[i];
            return s.length==length&&H::equal(s.digest,digest)&&
                R::payload_matches(v,active,ordinal,s.bytes,s.length)?STATUS::MATCHED:STATUS::CONFLICT;
        }
        return STATUS::HOLD;
    }
    constexpr STATUS read(const R::VIEW& v,bool active,unsigned ordinal,
        char* out,unsigned long capacity,unsigned long& length) const {
        const auto result=verify(v,active,ordinal);
        if(result!=STATUS::MATCHED)return result;
        KEY key{};U n{};H::Digest digest{};
        if(!resolve(v,active,ordinal,key,n,digest)||!out||n>capacity)return STATUS::INVALID;
        for(unsigned i=0;i<count_;++i)if(same(slots_[i].key,key)){
            for(unsigned k=0;k<slots_[i].length;++k)out[k]=slots_[i].bytes[k];
            length=slots_[i].length;return STATUS::MATCHED;
        }
        return STATUS::HOLD;
    }
    constexpr STATUS complete(const R::VIEW& v) const {
        if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)return STATUS::INVALID;
        const auto& inner=v.inner.inner;
        if(inner.account.queue.pending>R::D::LANES||inner.occupied>R::D::LANES)return STATUS::INVALID;
        bool missing=false;
        for(unsigned group=0;group<2;++group){
            const unsigned n=group?inner.occupied:inner.account.queue.pending;
            for(unsigned i=0;i<n;++i){
                const auto s=verify(v,group!=0,i);
                if(s==STATUS::CONFLICT||s==STATUS::INVALID)return s;
                if(s!=STATUS::MATCHED)missing=true;
            }
        }
        return missing?STATUS::HOLD:STATUS::MATCHED;
    }
};
// MEMORYGON sparse codec serializes fixed typed records, not arbitrary PDF
// bytes. Preserve exact raw bytes here; no lossy adaptation or padding inference.
// In-memory candidate only; allocate large STORE outside small thread stacks.
// THAIZARKEEPERS native publication/readback and independent authentication
// remain mandatory separate work. No durable ACK or recovery admission.
constexpr R::STATUS recovery_admission(const STORE&,const R::VIEW&){return R::STATUS::HOLD;}
}
