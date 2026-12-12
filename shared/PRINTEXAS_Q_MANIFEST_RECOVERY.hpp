// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_DURABLE_MANIFEST.hpp"
namespace PRINTEXAS::Q_MANIFEST_RECOVERY {
namespace M=Q_DURABLE_MANIFEST;
namespace N=M::N;
namespace B=M::B;
namespace R=M::R;
namespace E=M::E;
namespace H=E::H;
using U=M::U;
using STATUS=M::STATUS;
using REPORT=M::REPORT;
inline constexpr bool RELEASE_HOLD=true;
// Expected digest is supplied independently, never inferred from the file
// being recovered. It covers the complete canonical R03 record.
inline STATUS read_manifest(const N::PATH& pending,const N::PATH& final,
    U lineage,U revision,const H::Digest& expected,E::RECORD& record,DWORD& error) noexcept {
    error=0;
    const DWORD attrs=GetFileAttributesW(pending.text);
    if(attrs!=INVALID_FILE_ATTRIBUTES)return STATUS::HOLD;
    const DWORD absent=GetLastError();
    if(absent!=ERROR_FILE_NOT_FOUND){error=absent;return STATUS::READBACK_FAILED;}
    HANDLE h=CreateFileW(final.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE){
        error=GetLastError();
        return error==ERROR_FILE_NOT_FOUND?STATUS::HOLD:STATUS::READBACK_FAILED;
    }
    E::RECORD candidate{};LARGE_INTEGER size{};DWORD n=0;
    STATUS status=STATUS::READBACK_FAILED;
    if(GetFileType(h)!=FILE_TYPE_DISK)status=STATUS::INVALID;
    else if(!GetFileSizeEx(h,&size))error=GetLastError();
    else if(size.QuadPart<992||size.QuadPart>E::MAX_ENCODED||size.QuadPart%8)
        status=STATUS::CONFLICT;
    else if(!FlushFileBuffers(h)){error=GetLastError();status=STATUS::FLUSH_FAILED;}
    else {
        candidate.size=static_cast<unsigned>(size.QuadPart);
        if(!ReadFile(h,candidate.bytes,candidate.size,&n,nullptr))error=GetLastError();
        else if(n==candidate.size){
            H::Stream stream;H::Digest actual{};
            if(!stream.update(candidate.bytes,candidate.size)||!stream.finish(actual)||
               !H::equal(actual,expected)||
               R::decode(candidate,lineage,revision).status!=R::STATUS::VERIFIED_CHECKPOINT)
                status=STATUS::CONFLICT;
            else status=STATUS::VERIFIED_FILE;
        }
    }
    if(!CloseHandle(h)){error=GetLastError();return STATUS::CLOSE_FAILED;}
    if(status==STATUS::VERIFIED_FILE)record=candidate;
    return status;
}
// Trusted private local directory and immutable payloads throughout the
// reconciliation interval are required. Caller supplies a selected revision;
// neither directory enumeration nor guessing the latest generation is allowed.
// Output record remains unchanged unless every referenced payload verifies.
inline REPORT recover(const wchar_t* dir,U lineage,U revision,const H::Digest& expected,
    E::RECORD& out) noexcept {
    REPORT report{};
    if(!lineage||!revision){report.status=STATUS::INVALID;return report;}
    N::PATH lock{},pending{},final{};
    if(!M::name(lock,dir,lineage,0,L".lock")||
       !M::name(pending,dir,lineage,revision,L".pending")||
       !M::name(final,dir,lineage,revision,L".r03")){
        report.status=STATUS::INVALID;return report;
    }
    HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,nullptr);
    if(guard==INVALID_HANDLE_VALUE){report.status=STATUS::LOCK_FAILED;report.error=GetLastError();return report;}
    E::RECORD candidate{};
    report.status=read_manifest(pending,final,lineage,revision,expected,candidate,report.error);
    if(report.status==STATUS::VERIFIED_FILE){
        const auto v=R::decode(candidate,lineage,revision);
        if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)report.status=STATUS::CONFLICT;
        else {
            const auto& inner=v.inner.inner;
            report.expected=inner.account.queue.pending+inner.occupied;
            for(unsigned group=0;group<2&&report.status==STATUS::VERIFIED_FILE;++group){
                const unsigned count=group?inner.occupied:inner.account.queue.pending;
                for(unsigned i=0;i<count;++i){
                    char bytes[B::S::CAPACITY]{};unsigned long length=0;
                    const auto receipt=B::requalify(dir,candidate,lineage,revision,group!=0,i,
                        bytes,B::S::CAPACITY,length);
                    if(receipt.status!=STATUS::VERIFIED_FILE){
                        report.status=receipt.status;report.error=receipt.error;break;
                    }
                    ++report.verified;report.payload_bytes+=length;
                }
            }
        }
    }
    if(report.status==STATUS::VERIFIED_FILE&&report.verified!=report.expected)
        report.status=STATUS::HOLD;
    if(!CloseHandle(guard)){report.status=STATUS::CLOSE_FAILED;report.error=GetLastError();}
    report.manifest_verified=report.status==STATUS::VERIFIED_FILE&&report.verified==report.expected;
    if(report.manifest_verified)out=candidate;
    return report;
}
// Independent digest comparison is not a signature or proof of trusted origin.
// No orphan promotion, revision chain validation, queue hydration, dispatch,
// hardware durability guarantee or live acknowledgement.
constexpr R::STATUS recovery_admission(const REPORT&) {return R::STATUS::HOLD;}
}
