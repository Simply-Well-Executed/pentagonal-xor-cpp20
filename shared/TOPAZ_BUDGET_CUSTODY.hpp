// SPDX-License-Identifier: 0BSD
#pragma once
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::BUDGET_CUSTODY {
    using U32=unsigned int;
    using SIZE=decltype(sizeof(0));
    static_assert(sizeof(U32)==4);
    // Private nodes allocated by C++ new; no borrowed mutable chains and
    // no allocator callbacks can introduce aliasing into budget storage.
    // Native MSVC exception support required for allocation failure handling.
    enum class STATUS { READY, INVALID, ALLOCATION_FAILED };
    class OWNER final {
        struct NODE { U32 word=0; NODE* next=nullptr; };
        NODE* root=nullptr;
        bool initialized=false;
        static void clear(NODE* p) noexcept {
            while(p){NODE* q=p;p=p->next;delete q;}
        }
    public:
        OWNER() noexcept=default;
        ~OWNER() noexcept {clear(root);}
        OWNER(const OWNER&)=delete;
        OWNER& operator=(const OWNER&)=delete;
        OWNER(OWNER&&)=delete;
        OWNER& operator=(OWNER&&)=delete;
        bool valid() const noexcept{return initialized;}
        // Source is read-only contiguous physical storage; count is its
        // actual accessible length, not a bound on mathematical magnitude.
        // Optional physical allocation quota enables deterministic fault
        // injection. Zero magnitude is represented by an empty chain.
        STATUS reset(const U32* words,SIZE count,SIZE allocation_quota=~SIZE(0)) noexcept {
            if(count&&!words)return STATUS::INVALID;
            while(count&&words[count-1]==0)--count;
            NODE* staged=nullptr;NODE** tail=&staged;
            for(SIZE i=0;i<count;++i){
                if(!allocation_quota){clear(staged);return STATUS::ALLOCATION_FAILED;}
                --allocation_quota;
                NODE* p=nullptr;
                try {p=new NODE;} catch(...) {clear(staged);return STATUS::ALLOCATION_FAILED;}
                if(!p){clear(staged);return STATUS::ALLOCATION_FAILED;}
                p->word=words[i];*tail=p;tail=&p->next;
            }
            NODE* previous=root;root=staged;initialized=true;clear(previous);
            return STATUS::READY;
        }
        bool consume() noexcept {
            if(!initialized)return false;
            NODE* p=root;
            while(p&&p->word==0)p=p->next;
            if(!p)return false;
            for(NODE* q=root;q!=p;q=q->next)q->word=~U32(0);
            --p->word;return true;
        }
        bool take() noexcept{return consume();}
        // Value-only inspection; no pointer into private storage escapes.
        bool word_at(SIZE offset,U32& out) const noexcept {
            if(!initialized)return false;
            const NODE* p=root;
            while(p&&offset){p=p->next;--offset;}
            if(!p)return false;
            out=p->word;return true;
        }
    };
    inline bool fixture() noexcept {
        U32 seed[3]={0,0,1};OWNER a,b;
        bool ok=true;U32 word=0;
        ok &= a.reset(seed,3)==STATUS::READY;
        ok &= b.reset(seed,3)==STATUS::READY;
        seed[2]=9;
        ok &= a.consume()&&a.word_at(0,word)&&word==~U32(0);
        ok &= a.word_at(1,word)&&word==~U32(0);
        ok &= a.word_at(2,word)&&word==0;
        ok &= b.word_at(2,word)&&word==1;
        for(SIZE i=0;i<3;++i){
            ok &= a.reset(seed,3,i)==STATUS::ALLOCATION_FAILED;
            ok &= a.word_at(0,word)&&word==~U32(0);
            ok &= a.word_at(2,word)&&word==0;
        }
        ok &= a.reset(nullptr,0)==STATUS::READY&&!a.consume();
        ok &= b.consume()&&b.word_at(0,word)&&word==~U32(0);
        return ok;
    }
}
// Native fixture execution and allocation-policy qualification remain HOLD.
