// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_NATIVE_READBACK.hpp"
namespace PRINTEXAS::Q_DURABLE_MANIFEST {
namespace B=Q_NATIVE_READBACK;
namespace N=B::N;
namespace R=B::R;
namespace E=B::E;
using U=B::U;
using STATUS=B::STATUS;
inline constexpr bool RELEASE_HOLD=true;
struct REPORT {
    STATUS status=STATUS::HOLD;
    DWORD error{};
    unsigned expected{},verified{};
    U payload_bytes{};
    bool manifest_verified=false;
};
inline bool name(N::PATH& p,const wchar_t* dir,U lineage,U revision,const wchar_t* suffix) noexcept {
    return N::directory(p,dir)&&N::append(p,L"manifest-")&&N::number(p,lineage)&&
        N::append(p,L"-")&&N::number(p,revision)&&N::append(p,suffix);
}
// Separate manifest buffer capacity: payload publisher is limited to 8192 bytes.
inline STATUS write_manifest(const N::PATH& temp,const N::PATH& final,
    const E::RECORD& record,U lineage,U revision,DWORD& error) noexcept {
    error=0;
    if(R::decode(record,lineage,revision).status!=R::STATUS::VERIFIED_CHECKPOINT)
        return STATUS::INVALID;
    HANDLE h=CreateFileW(temp.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE){error=GetLastError();return STATUS::WRITE_FAILED;}
    DWORD n=0;STATUS s=STATUS::VERIFIED_FILE;
    if(GetFileType(h)!=FILE_TYPE_DISK)s=STATUS::INVALID;
    else if(!WriteFile(h,record.bytes,record.size,&n,nullptr)){error=GetLastError();s=STATUS::WRITE_FAILED;}
    else if(n!=record.size)s=STATUS::WRITE_FAILED;
    else if(!FlushFileBuffers(h)){error=GetLastError();s=STATUS::FLUSH_FAILED;}
    if(!CloseHandle(h)){error=GetLastError();return STATUS::CLOSE_FAILED;}
    if(s!=STATUS::VERIFIED_FILE)return s;
    if(!MoveFileExW(temp.text,final.text,MOVEFILE_WRITE_THROUGH)){
        error=GetLastError();return STATUS::PUBLISH_FAILED;
    }
    h=CreateFileW(final.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE){error=GetLastError();return STATUS::READBACK_FAILED;}
    E::RECORD check{};LARGE_INTEGER size{};n=0;
    s=STATUS::READBACK_FAILED;
    if(GetFileType(h)==FILE_TYPE_DISK&&GetFileSizeEx(h,&size)&&size.QuadPart==record.size&&
       FlushFileBuffers(h)&&ReadFile(h,check.bytes,record.size,&n,nullptr)&&n==record.size){
        check.size=n;bool equal=true;
        for(unsigned i=0;i<n;++i)if(check.bytes[i]!=record.bytes[i])equal=false;
        s=equal&&R::decode(check,lineage,revision).status==R::STATUS::VERIFIED_CHECKPOINT?
            STATUS::VERIFIED_FILE:STATUS::CONFLICT;
    }
    if(!CloseHandle(h)){error=GetLastError();return STATUS::CLOSE_FAILED;}
    return s;
}
// All payloads must already be published. No mutation of queue or payload store.
// Caller guarantees immutable payload files, private local directory, and no
// concurrent external mutations across the complete reconciliation interval.
inline REPORT publish(const wchar_t* dir,const E::RECORD& record,U lineage,U revision) noexcept {
    REPORT report{};
    const auto v=R::decode(record,lineage,revision);
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT){report.status=STATUS::INVALID;return report;}
    const auto& inner=v.inner.inner;
    report.expected=inner.account.queue.pending+inner.occupied;
    N::PATH lock{},temp{},final{};
    if(!name(lock,dir,lineage,0,L".lock")||!name(temp,dir,lineage,revision,L".pending")||
       !name(final,dir,lineage,revision,L".r03")){
        report.status=STATUS::INVALID;return report;
    }
    HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,nullptr);
    if(guard==INVALID_HANDLE_VALUE){report.status=STATUS::LOCK_FAILED;report.error=GetLastError();return report;}
    report.status=STATUS::VERIFIED_FILE;
    for(unsigned group=0;group<2&&report.status==STATUS::VERIFIED_FILE;++group){
        const unsigned count=group?inner.occupied:inner.account.queue.pending;
        for(unsigned i=0;i<count;++i){
            char bytes[B::S::CAPACITY]{};unsigned long length=0;
            const auto receipt=B::requalify(dir,record,lineage,revision,group!=0,i,
                bytes,B::S::CAPACITY,length);
            if(receipt.status!=STATUS::VERIFIED_FILE){
                report.status=receipt.status;report.error=receipt.error;break;
            }
            ++report.verified;report.payload_bytes+=length;
        }
    }
    if(report.status==STATUS::VERIFIED_FILE&&report.verified==report.expected)
        report.status=write_manifest(temp,final,record,lineage,revision,report.error);
    else if(report.status==STATUS::VERIFIED_FILE)report.status=STATUS::HOLD;
    if(!CloseHandle(guard)){report.status=STATUS::CLOSE_FAILED;report.error=GetLastError();}
    report.manifest_verified=report.status==STATUS::VERIFIED_FILE&&report.verified==report.expected;
    return report;
}
// No latest-revision selection, predecessor validation, orphan resolution,
// authenticated origin, crash guarantee or live state acknowledgement.
// Manifest lock coordinates manifest writers only; payload immutability and
// exclusion of external mutations are explicit caller preconditions.
constexpr R::STATUS recovery_admission(const REPORT&) {return R::STATUS::HOLD;}
}
