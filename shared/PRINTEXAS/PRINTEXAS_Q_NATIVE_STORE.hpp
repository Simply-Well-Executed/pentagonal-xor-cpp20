// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_PAYLOAD_STORE.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace PRINTEXAS::Q_NATIVE_STORE {
namespace S=Q_PAYLOAD_STORE;
namespace R=S::R;
namespace E=S::E;
using U=S::U;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { HOLD, INVALID, CONFLICT, LOCK_FAILED, WRITE_FAILED,
    FLUSH_FAILED, CLOSE_FAILED, PUBLISH_FAILED, READBACK_FAILED, VERIFIED_FILE };
struct REPORT { STATUS status=STATUS::HOLD; DWORD error{}; U bytes{}; };
struct PATH { wchar_t text[1024]{}; unsigned size{}; };
inline bool append(PATH& p,const wchar_t* s) noexcept {
    if(!s)return false;
    while(*s){if(p.size>=1023)return false;p.text[p.size++]=*s++;}
    p.text[p.size]=0;return true;
}
inline bool number(PATH& p,U n) noexcept {
    wchar_t digits[20]{};unsigned count=0;
    do{digits[count++]=static_cast<wchar_t>(L'0'+n%10);n/=10;}while(n);
    while(count){if(p.size>=1023)return false;p.text[p.size++]=digits[--count];}
    p.text[p.size]=0;return true;
}
// Trusted private existing local directory is a caller precondition.
// Reject UNC, device prefixes, alternate streams and relative paths.
inline bool directory(PATH& p,const wchar_t* dir) noexcept {
    if(!dir||!dir[0]||!((dir[0]>=L'A'&&dir[0]<=L'Z')||(dir[0]>=L'a'&&dir[0]<=L'z'))||
       dir[1]!=L':'||dir[2]!=L'\\')return false;
    for(unsigned i=3;dir[i];++i){
        if(i>=1023||dir[i]==L':'||dir[i]==L'/'||dir[i]==L'*'||dir[i]==L'?')return false;
    }
    return append(p,dir)&&append(p,L"\\printtexas-q-");
}
inline bool name(PATH& p,const wchar_t* dir,S::KEY k,const wchar_t* suffix) noexcept {
    return directory(p,dir)&&number(p,k.lineage)&&append(p,L"-")&&
        number(p,k.endpoint)&&append(p,L"-")&&number(p,k.generation)&&append(p,L"-")&&
        number(p,k.lane)&&append(p,L"-")&&number(p,k.sequence)&&append(p,L"-")&&
        number(p,k.buffer)&&append(p,suffix);
}
inline REPORT fail(STATUS s,DWORD error=0) noexcept {return {s,error,0};}
// No replace, no deletion, no inference of durability from existing files.
inline REPORT publish_locked(const PATH& temp,const PATH& final,
    const char* bytes,unsigned long length) noexcept {
    HANDLE h=CreateFileW(temp.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE)return fail(STATUS::WRITE_FAILED,GetLastError());
    REPORT out{};
    DWORD count=0;
    if(GetFileType(h)!=FILE_TYPE_DISK)out=fail(STATUS::INVALID);
    else if(!WriteFile(h,bytes,length,&count,nullptr))out=fail(STATUS::WRITE_FAILED,GetLastError());
    else if(count!=length)out=fail(STATUS::WRITE_FAILED);
    else if(!FlushFileBuffers(h))out=fail(STATUS::FLUSH_FAILED,GetLastError());
    else out.status=STATUS::VERIFIED_FILE;
    if(!CloseHandle(h))return fail(STATUS::CLOSE_FAILED,GetLastError());
    if(out.status!=STATUS::VERIFIED_FILE)return out;
    if(!MoveFileExW(temp.text,final.text,MOVEFILE_WRITE_THROUGH))
        return fail(STATUS::PUBLISH_FAILED,GetLastError());
    h=CreateFileW(final.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE)return fail(STATUS::READBACK_FAILED,GetLastError());
    char back[S::CAPACITY]{};LARGE_INTEGER size{};DWORD read=0;
    out=fail(STATUS::READBACK_FAILED);
    if(GetFileType(h)==FILE_TYPE_DISK&&GetFileSizeEx(h,&size)&&size.QuadPart==length&&
       FlushFileBuffers(h)&&ReadFile(h,back,length,&read,nullptr)&&read==length){
        bool equal=true;
        for(unsigned i=0;i<length;++i)if(bytes[i]!=back[i])equal=false;
        if(equal)out={STATUS::VERIFIED_FILE,0,length};
        else out=fail(STATUS::CONFLICT);
    }
    if(!CloseHandle(h))return fail(STATUS::CLOSE_FAILED,GetLastError());
    return out;
}
// Re-decode canonical record, then retrieve bytes from the exact store identity.
// Single caller; no concurrent store mutation. One immutable file per key.
inline REPORT publish(const wchar_t* dir,const E::RECORD& record,U lineage,U revision,
    const S::STORE& store,bool active,unsigned ordinal) noexcept {
    const auto v=R::decode(record,lineage,revision);
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)return fail(STATUS::INVALID);
    const auto& inner=v.inner.inner;
    const unsigned n=active?inner.occupied:inner.account.queue.pending;
    if(ordinal>=n||ordinal>=R::D::LANES)return fail(STATUS::INVALID);
    const auto& d=active?inner.active[ordinal]:inner.pending[ordinal];
    char bytes[S::CAPACITY]{};unsigned long length=0;
    const auto result=store.read(v,active,ordinal,bytes,S::CAPACITY,length);
    if(result!=S::STATUS::MATCHED)return fail(result==S::STATUS::CONFLICT?STATUS::CONFLICT:STATUS::HOLD);
    if(!R::payload_matches(v,active,ordinal,bytes,length))return fail(STATUS::CONFLICT);
    const S::KEY key{lineage,inner.endpoint,inner.generation,d.sequence,d.buffer,d.lane};
    PATH temp{},final{},lock{};
    if(!name(temp,dir,key,L".pending")||!name(final,dir,key,L".pdf")||
       !name(lock,dir,key,L".lock"))return fail(STATUS::INVALID);
    HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,nullptr);
    if(guard==INVALID_HANDLE_VALUE)return fail(STATUS::LOCK_FAILED,GetLastError());
    REPORT out=publish_locked(temp,final,bytes,length);
    if(!CloseHandle(guard))return fail(STATUS::CLOSE_FAILED,GetLastError());
    return out;
}
// OS-level file evidence only, not a checkpoint-wide durable acknowledgement.
// No hydration, existing-file requalification, power-loss guarantee, remote
// filesystem detection or untrusted-directory/reparse-point security boundary.
// Native API policy review remains HOLD. No physical printer or network calls.
}
