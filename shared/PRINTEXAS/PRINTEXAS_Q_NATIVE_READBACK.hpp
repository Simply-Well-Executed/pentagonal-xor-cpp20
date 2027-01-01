// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_NATIVE_STORE.hpp"
namespace PRINTEXAS::Q_NATIVE_READBACK {
namespace N=Q_NATIVE_STORE;
namespace S=N::S;
namespace R=N::R;
namespace E=N::E;
using U=N::U;
using STATUS=N::STATUS;
using REPORT=N::REPORT;
inline constexpr bool RELEASE_HOLD=true;
// Caller supplies trusted private local directory, canonical checkpoint and
// independent lineage/revision. No mutation of published payload bytes.
// A pending object is never promoted or discarded by this readback path.
inline REPORT read_locked(const N::PATH& pending,const N::PATH& final,
    const R::VIEW& v,bool active,unsigned ordinal,char* out,
    unsigned long capacity,unsigned long& length) noexcept {
    const DWORD attrs=GetFileAttributesW(pending.text);
    if(attrs!=INVALID_FILE_ATTRIBUTES)return N::fail(STATUS::HOLD);
    const DWORD absent=GetLastError();
    if(absent!=ERROR_FILE_NOT_FOUND)return N::fail(STATUS::READBACK_FAILED,absent);
    const auto& d=active?v.inner.inner.active[ordinal]:v.inner.inner.pending[ordinal];
    if(!out||d.length>S::CAPACITY||d.length>capacity||!d.length)
        return N::fail(STATUS::INVALID);
    const auto n=static_cast<unsigned long>(d.length);
    HANDLE h=CreateFileW(final.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE){
        const DWORD err=GetLastError();
        return N::fail(err==ERROR_FILE_NOT_FOUND?STATUS::HOLD:STATUS::READBACK_FAILED,err);
    }
    char back[S::CAPACITY]{};
    LARGE_INTEGER size{};DWORD read=0;
    REPORT result=N::fail(STATUS::READBACK_FAILED);
    if(GetFileType(h)!=FILE_TYPE_DISK)result=N::fail(STATUS::INVALID);
    else if(!GetFileSizeEx(h,&size))result=N::fail(STATUS::READBACK_FAILED,GetLastError());
    else if(size.QuadPart!=n)result=N::fail(STATUS::CONFLICT);
    else if(!FlushFileBuffers(h))result=N::fail(STATUS::FLUSH_FAILED,GetLastError());
    else if(!ReadFile(h,back,n,&read,nullptr))result=N::fail(STATUS::READBACK_FAILED,GetLastError());
    else if(read!=n)result=N::fail(STATUS::READBACK_FAILED);
    else if(!R::payload_matches(v,active,ordinal,back,n))result=N::fail(STATUS::CONFLICT);
    else result={STATUS::VERIFIED_FILE,0,n};
    if(!CloseHandle(h))return N::fail(STATUS::CLOSE_FAILED,GetLastError());
    if(result.status!=STATUS::VERIFIED_FILE)return result;
    for(unsigned i=0;i<n;++i)out[i]=back[i];
    length=n;return result;
}
inline REPORT requalify(const wchar_t* dir,const E::RECORD& record,U lineage,U revision,
    bool active,unsigned ordinal,char* out,unsigned long capacity,unsigned long& length) noexcept {
    const auto v=R::decode(record,lineage,revision);
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)return N::fail(STATUS::INVALID);
    const auto& inner=v.inner.inner;
    const unsigned n=active?inner.occupied:inner.account.queue.pending;
    if(ordinal>=n||ordinal>=R::D::LANES||!out)return N::fail(STATUS::INVALID);
    const auto& d=active?inner.active[ordinal]:inner.pending[ordinal];
    if(d.length>S::CAPACITY||d.length>capacity)return N::fail(STATUS::INVALID);
    const S::KEY key{lineage,inner.endpoint,inner.generation,d.sequence,d.buffer,d.lane};
    N::PATH pending{},final{},lock{};
    if(!N::name(pending,dir,key,L".pending")||!N::name(final,dir,key,L".pdf")||
       !N::name(lock,dir,key,L".lock"))return N::fail(STATUS::INVALID);
    HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,nullptr);
    if(guard==INVALID_HANDLE_VALUE)return N::fail(STATUS::LOCK_FAILED,GetLastError());
    char verified[S::CAPACITY]{};unsigned long verified_length=0;
    auto result=read_locked(pending,final,v,active,ordinal,verified,S::CAPACITY,verified_length);
    if(!CloseHandle(guard))return N::fail(STATUS::CLOSE_FAILED,GetLastError());
    if(result.status!=STATUS::VERIFIED_FILE)return result;
    for(unsigned i=0;i<verified_length;++i)out[i]=verified[i];
    length=verified_length;
    return result;
}
// No checkpoint publication, hydration, automatic redispatch or durable ACK.
// Fresh OS-level flush/readback does not establish crash/power-loss durability.
// Cooperating writers only; no remote volume or reparse-point guarantee.
}
