// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOPAZ_LASAGNA.hpp"
#include "TOPAZ_NATIVE_RECEIPT.hpp"
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::THAIZARKEEPERS::NATIVE_TOPAZ {
    namespace L=LASAGNA;
    namespace A=ACK_CUSTODY;
    namespace N=::DAVINCI::OPTIMAL::NATIVE_SAVE;
    enum class STATUS { INVALID, CONFLICT, LOCK_FAILED, PRIOR_FAILED,
        WRITE_FAILED, FLUSH_FAILED, CLOSE_FAILED, PUBLISH_FAILED,
        READBACK_FAILED, BUDGET, PUBLISHED_UNQUALIFIED };
    struct REPORT {
        STATUS status=STATUS::INVALID;
        A::EVIDENCE stage=A::EVIDENCE::UNKNOWN,flush=A::EVIDENCE::UNKNOWN,
            publication=A::EVIDENCE::UNKNOWN,readback=A::EVIDENCE::UNKNOWN,
            provenance=A::EVIDENCE::UNKNOWN,durability=A::EVIDENCE::UNKNOWN;
        A::STATUS acknowledgement=A::STATUS::PENDING;
    };
    // Hex filenames encode exact canonical magnitude, not a truncated scalar.
    // Path/component length limits reject large identities without aliasing.
    inline bool hex(N::PATH& p,unsigned& n,const L::U8* b,L::SPAN s) noexcept {
        constexpr wchar_t digits[]=L"0123456789abcdef";
        if(s.begin==s.end)return N::APPEND(p,n,L"0");
        for(L::SIZE i=s.end;i>s.begin;){
            i-=5;L::U32 w=L::word(b,i);
            for(unsigned j=8;j>0;--j){
                wchar_t ch[2]={digits[(w>>(4*(j-1)))&15],0};
                if(!N::APPEND(p,n,ch))return false;
            }
        }
        return true;
    }
    inline bool name(N::PATH& p,const wchar_t* dir,const L::U8* b,
        const L::RECORD& d,const wchar_t* suffix,bool lock=false) noexcept {
        unsigned n=0;
        if(!dir||!*dir||!N::APPEND(p,n,dir)||!N::APPEND(p,n,L"\\topaz-")||
            !hex(p,n,b,d.field[L::LINEAGE]))return false;
        if(!lock&&(!N::APPEND(p,n,L"-")||!hex(p,n,b,d.field[L::GENERATION])))return false;
        return N::APPEND(p,n,suffix);
    }
    inline bool equal_span(const L::U8* a,L::SPAN x,const L::U8* b,L::SPAN y) noexcept {
        if(x.end-x.begin!=y.end-y.begin)return false;
        for(L::SIZE i=0;i<x.end-x.begin;++i)if(a[x.begin+i]!=b[y.begin+i])return false;
        return true;
    }
    inline bool match(const L::U8* b,L::SPAN s,const A::LIMB* value,
        A::INFINITILONGA_BUDGET& budget) noexcept {
        for(L::SIZE i=s.begin;i<s.end;i+=5){
            if(!budget.consume()||!value||value->word!=L::word(b,i))return false;
            value=value->next;
        }
        return value==nullptr;
    }
    inline bool exact_disk(const N::PATH& path,const L::U8* bytes,L::SIZE size) noexcept {
        HANDLE h=CreateFileW(path.text,GENERIC_READ,FILE_SHARE_READ,nullptr,
            OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(h==INVALID_HANDLE_VALUE)return false;
        LARGE_INTEGER length;
        bool ok=GetFileSizeEx(h,&length)&&length.QuadPart>=0&&
            static_cast<unsigned long long>(length.QuadPart)==size;
        L::U8 scratch[4096];
        for(L::SIZE i=0;ok&&i<size;){
            DWORD n=static_cast<DWORD>(size-i>sizeof(scratch)?sizeof(scratch):size-i),got=0;
            ok=ReadFile(h,scratch,n,&got,nullptr)&&got==n;
            for(DWORD j=0;ok&&j<n;++j)ok=scratch[j]==bytes[i+j];
            i+=n;
        }
        if(!CloseHandle(h))ok=false;
        return ok;
    }
    // Private trusted local directory, immutable byte buffers and exclusive
    // caller custody required. Prior checkpoint is mandatory (bootstrap HOLD).
    // The ACK is deliberately not mutated: authenticity and device durability
    // must be established independently for these exact bytes.
    inline REPORT save(const wchar_t* dir,const L::U8* prior,L::SIZE prior_size,
        const L::U8* next,L::SIZE next_size,const A::LIMB* generation,
        const A::LIMB* revision,A::INFINITILONGA_BUDGET& budget) noexcept {
        REPORT out;
        if(!budget.valid()||!prior||!next||!prior_size||!next_size)return out;
        for(L::SIZE i=0;i<prior_size;++i)if(!budget.consume()){out.status=STATUS::BUDGET;return out;}
        for(L::SIZE i=0;i<next_size;++i)if(!budget.consume()){out.status=STATUS::BUDGET;return out;}
        auto p=L::decode(prior,prior_size),d=L::decode(next,next_size);
        if(p.status!=L::STATUS::READY||d.status!=L::STATUS::READY)return out;
        if(!equal_span(prior,p.field[L::LINEAGE],next,d.field[L::LINEAGE])||
            !equal_span(prior,p.field[L::GENERATION],next,d.field[L::PREDECESSOR])||
            !match(next,d.field[L::GENERATION],generation,budget)||
            !match(next,d.field[L::REVISION],revision,budget)){
            out.status=STATUS::CONFLICT;return out;
        }
        // Cross-buffer monotonic revision comparison, most significant first.
        auto x=p.field[L::REVISION],y=d.field[L::REVISION];
        L::SIZE xn=x.end-x.begin,yn=y.end-y.begin;
        int order=xn==yn?0:(xn<yn?-1:1);
        if(xn==yn)for(L::SIZE i=0;i<xn;i+=5){
            auto u=L::word(prior,x.begin+i),v=L::word(next,y.begin+i);
            if(u<v)order=-1;if(u>v)order=1;
        }
        if(order>=0){out.status=STATUS::CONFLICT;return out;}
        N::PATH lock,old,final,temp;
        if(!name(lock,dir,next,d,L".lock",true)||!name(old,dir,prior,p,L".tpzl")||
            !name(final,dir,next,d,L".tpzl")||!name(temp,dir,next,d,L".pending"))return out;
        HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
            OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(guard==INVALID_HANDLE_VALUE){out.status=STATUS::LOCK_FAILED;return out;}
        do {
            if(!exact_disk(old,prior,prior_size)){out.status=STATUS::PRIOR_FAILED;break;}
            HANDLE h=CreateFileW(temp.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,
                FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
            if(h==INVALID_HANDLE_VALUE){out.status=STATUS::WRITE_FAILED;break;}
            bool wrote=true;
            for(L::SIZE i=0;i<next_size;){
                DWORD n=static_cast<DWORD>(next_size-i>4096?4096:next_size-i),got=0;
                if(!WriteFile(h,next+i,n,&got,nullptr)||got!=n){wrote=false;break;}
                i+=n;
            }
            if(!wrote){CloseHandle(h);out.status=STATUS::WRITE_FAILED;break;}
            out.stage=A::EVIDENCE::VERIFIED;
            if(!FlushFileBuffers(h)){CloseHandle(h);out.status=STATUS::FLUSH_FAILED;break;}
            out.flush=A::EVIDENCE::VERIFIED;
            if(!CloseHandle(h)){out.status=STATUS::CLOSE_FAILED;break;}
            // Never replace a destination or delete a prior/staging witness.
            if(!MoveFileExW(temp.text,final.text,MOVEFILE_WRITE_THROUGH)){
                out.status=STATUS::PUBLISH_FAILED;break;
            }
            out.publication=A::EVIDENCE::VERIFIED;
            if(!exact_disk(final,next,next_size)){out.status=STATUS::READBACK_FAILED;break;}
            out.readback=A::EVIDENCE::VERIFIED;
            out.status=STATUS::PUBLISHED_UNQUALIFIED;
            out.acknowledgement=A::STATUS::EVIDENCE_MISSING;
        }while(false);
        if(!CloseHandle(guard))out.status=STATUS::CLOSE_FAILED;
        return out;
    }
}
// No native test, authenticated bootstrap, power-loss certification or ACK
// publication is inferred from this source. Failed staging files retained.
