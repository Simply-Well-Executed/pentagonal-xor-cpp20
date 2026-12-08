// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOPAZ_LASAGNA.hpp"
// Structural hydration only. Never a prime certificate or durable receipt.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::HYDRATION {
    namespace L=LASAGNA;
    using U32=L::U32; using U8=L::U8; using SIZE=L::SIZE;
    inline constexpr unsigned PAGE_SIZE=64;
    enum class STATUS { INVALID, BUDGET, ALLOCATION_FAILED, CONFLICT, RESTORED_UNQUALIFIED };
    struct LIMB { U32 word=0; LIMB* next=nullptr; };
    struct FACTOR { U8 side=0; LIMB* prime=nullptr; LIMB* exponent=nullptr; };
    struct PAGE { FACTOR entry[PAGE_SIZE]; unsigned used=0; PAGE* next=nullptr; };
    struct ALLOCATOR {
        void* context=nullptr;
        LIMB* (*limb)(void*) noexcept=nullptr;
        void (*free_limb)(void*,LIMB*) noexcept=nullptr;
        PAGE* (*page)(void*) noexcept=nullptr;
        void (*free_page)(void*,PAGE*) noexcept=nullptr;
    };
    // Budget is an independently owned, readable mutable LONGA chain.
    // Caller guarantees disjoint storage and exclusive custody.
    class BUDGET {
        LIMB* root;
    public:
        explicit BUDGET(LIMB& r) noexcept:root(&r){}
        BUDGET(const BUDGET&)=delete;
        BUDGET& operator=(const BUDGET&)=delete;
        bool valid() const noexcept {
            const LIMB* s=root;const LIMB* f=root;
            while(f&&f->next){s=s->next;f=f->next->next;if(s==f)return false;}
            return true;
        }
        bool take() noexcept {
            LIMB* p=root;
            while(p&&p->word==0)p=p->next;
            if(!p)return false;
            for(LIMB* q=root;q!=p;q=q->next)q->word=~U32(0);
            --p->word;return true;
        }
    };
    class OWNER {
        ALLOCATOR a;
        LIMB* fields[L::FIELD_COUNT]={};
        PAGE* first=nullptr;
        PAGE* last=nullptr;
        L::PHASE phase=L::PHASE::NUMERATOR;
        bool positive=true;
        bool present=false;
        void clear_chain(LIMB*& p) noexcept {
            while(p){LIMB* q=p;p=p->next;a.free_limb(a.context,q);}
        }
        void clear() noexcept {
            for(unsigned i=0;i<L::FIELD_COUNT;++i)clear_chain(fields[i]);
            while(first){
                PAGE* p=first;first=p->next;
                for(unsigned i=0;i<p->used;++i){
                    clear_chain(p->entry[i].prime);clear_chain(p->entry[i].exponent);
                }
                a.free_page(a.context,p);
            }
            last=nullptr;present=false;
        }
        STATUS copy(const U8* bytes,L::SPAN s,LIMB*& dest,BUDGET& budget) noexcept {
            LIMB** tail=&dest;
            for(SIZE i=s.begin;i<s.end;i+=5){
                if(!budget.take())return STATUS::BUDGET;
                LIMB* p=a.limb(a.context);
                if(!p)return STATUS::ALLOCATION_FAILED;
                p->word=L::word(bytes,i);p->next=nullptr;
                *tail=p;tail=&p->next;
            }
            return STATUS::RESTORED_UNQUALIFIED;
        }
        // Budgeted exact comparison to owned magnitude; null represents zero.
        static STATUS compare(const LIMB* x,const U8* bytes,L::SPAN s,
            BUDGET& budget,int& order) noexcept {
            order=0;SIZE i=s.begin;
            while(x||i<s.end){
                if(!budget.take())return STATUS::BUDGET;
                U32 a=x?x->word:0,b=i<s.end?L::word(bytes,i):0;
                if(a<b)order=-1;if(a>b)order=1;
                if(x)x=x->next;
                if(i<s.end)i+=5;
            }
            return STATUS::RESTORED_UNQUALIFIED;
        }
        void swap(OWNER& b) noexcept {
            for(unsigned i=0;i<L::FIELD_COUNT;++i){
                LIMB* p=fields[i];fields[i]=b.fields[i];b.fields[i]=p;
            }
            PAGE* p=first;first=b.first;b.first=p;
            p=last;last=b.last;b.last=p;
            auto h=phase;phase=b.phase;b.phase=h;
            bool k=positive;positive=b.positive;b.positive=k;
            k=present;present=b.present;b.present=k;
        }
    public:
        explicit OWNER(ALLOCATOR alloc) noexcept:a(alloc){}
        ~OWNER() noexcept {clear();}
        OWNER(const OWNER&)=delete;
        OWNER& operator=(const OWNER&)=delete;
        bool has_checkpoint() const noexcept{return present;}
        bool sign_positive() const noexcept{return positive;}
        L::PHASE factor_phase() const noexcept{return phase;}
        // Expose words by copying scalar limbs only; no mutable chain escapes.
        // Physical offset is not a mathematical LONGA counter.
        bool field_word(unsigned field,SIZE offset,U32& out,BUDGET& budget) const noexcept {
            if(!present||field>=L::FIELD_COUNT||!budget.valid())return false;
            const LIMB* p=fields[field];
            while(p){
                if(!budget.take())return false;
                if(!offset){out=p->word;return true;}
                --offset;p=p->next;
            }
            return false;
        }
        // No allocator callbacks may mutate inputs, budget or this owner.
        // Source bytes must remain readable and immutable for this call.
        // Allocators must return fresh exclusive constructed objects and
        // remain alive until owner destruction. No concurrent readers/writers.
        STATUS restore(const U8* bytes,SIZE size,BUDGET& budget) noexcept {
            if(!bytes||!size||!a.limb||!a.free_limb||!a.page||!a.free_page||
                !budget.valid())return STATUS::INVALID;
            // Precharge one unit per input byte before bounded codec traversal.
            for(SIZE i=0;i<size;++i)if(!budget.take())return STATUS::BUDGET;
            const auto d=L::decode(bytes,size);
            if(d.status!=L::STATUS::READY)return STATUS::INVALID;
            if(present){
                int order=0;
                auto s=compare(fields[L::LINEAGE],bytes,d.field[L::LINEAGE],budget,order);
                if(s!=STATUS::RESTORED_UNQUALIFIED)return s;
                if(order)return STATUS::CONFLICT;
                s=compare(fields[L::GENERATION],bytes,d.field[L::PREDECESSOR],budget,order);
                if(s!=STATUS::RESTORED_UNQUALIFIED)return s;
                if(order)return STATUS::CONFLICT;
                s=compare(fields[L::REVISION],bytes,d.field[L::REVISION],budget,order);
                if(s!=STATUS::RESTORED_UNQUALIFIED)return s;
                if(order>=0)return STATUS::CONFLICT;
            }
            OWNER stage(a);
            stage.phase=d.phase;stage.positive=d.positive;
            for(unsigned i=0;i<L::FIELD_COUNT;++i){
                auto s=stage.copy(bytes,d.field[i],stage.fields[i],budget);
                if(s!=STATUS::RESTORED_UNQUALIFIED)return s;
            }
            L::READER r;r.bytes=bytes;r.size=d.factors_end;r.pos=d.factors_begin;
            while(true){
                U8 side=0;if(!r.get(side))return STATUS::INVALID;
                if(!side)break;
                L::SPAN prime,exponent;
                if(!r.mag(prime)||!r.mag(exponent))return STATUS::INVALID;
                if(!stage.last||stage.last->used==PAGE_SIZE){
                    if(!budget.take())return STATUS::BUDGET;
                    PAGE* p=a.page(a.context);
                    if(!p)return STATUS::ALLOCATION_FAILED;
                    p->used=0;p->next=nullptr;
                    if(stage.last)stage.last->next=p;else stage.first=p;
                    stage.last=p;
                }
                // Count partial entry before allocation so rollback owns it.
                FACTOR& f=stage.last->entry[stage.last->used++];
                f.side=side;f.prime=nullptr;f.exponent=nullptr;
                auto s=stage.copy(bytes,prime,f.prime,budget);
                if(s!=STATUS::RESTORED_UNQUALIFIED)return s;
                s=stage.copy(bytes,exponent,f.exponent,budget);
                if(s!=STATUS::RESTORED_UNQUALIFIED)return s;
            }
            if(r.pos!=d.factors_end)return STATUS::INVALID;
            // No allocation after this point. Old state is released by stage.
            stage.present=true;swap(stage);
            return STATUS::RESTORED_UNQUALIFIED;
        }
        // Logical ordinal remains a LONGA: compare by decrementing a
        // caller-provided scratch index, never by narrowing to a scalar.
        // The index is consumed; zero-based. Outputs only side and one limb.
        STATUS factor_word(BUDGET& ordinal,BUDGET& work,bool exponent,
            SIZE physical_offset,U8& side,U32& word) const noexcept {
            if(!present||&ordinal==&work||!ordinal.valid()||!work.valid())return STATUS::INVALID;
            for(const PAGE* p=first;p;p=p->next){
                for(unsigned i=0;i<p->used;++i){
                    if(!work.take())return STATUS::BUDGET;
                    if(ordinal.take())continue;
                    const FACTOR& f=p->entry[i];
                    const LIMB* q=exponent?f.exponent:f.prime;
                    while(q){
                        if(!work.take())return STATUS::BUDGET;
                        if(!physical_offset){side=f.side;word=q->word;return STATUS::RESTORED_UNQUALIFIED;}
                        --physical_offset;q=q->next;
                    }
                    return STATUS::INVALID;
                }
            }
            return STATUS::INVALID;
        }
    };
}
// Imported records remain structurally restored, NOT admitted as primes.
// Bootstrap lineage authorization, arithmetic reconciliation, canonical
// rational reduction, provenance, native persistence and ACK remain HOLD.
// Logical work units cover input bytes and allocations, not CPU instructions.
// Rollback cleanup is unconditional. Native execution remains unverified.
