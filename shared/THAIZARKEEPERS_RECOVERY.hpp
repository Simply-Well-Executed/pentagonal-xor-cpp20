// SPDX-License-Identifier: 0BSD
#pragma once
#include "OPTIMAL_NATIVE_SAVE.hpp"
namespace DAVINCI::OPTIMAL::RECOVERY {
namespace N=NATIVE_SAVE;
namespace P=PERSISTENCE;
using U=P::U;
enum class STATUS { UNKNOWN, INVALID, LOCK_BUSY, MISSING, IO_FAILURE, CONFLICT, RECOVERABLE };
struct RESULT { STATUS status=STATUS::UNKNOWN; P::RECORD record{}; DWORD error{}; };
// Recovery evidence is deliberately not a native GAME acknowledgement.
// Read one explicitly selected immutable generation under the writer lock.
inline RESULT INSPECT(const wchar_t* dir,U lineage,U serial) noexcept {
 RESULT out{};
 N::PATH lock{},path{};
 if(!lineage||!serial||!N::NAME(lock,dir,lineage,0,L".lock")||
    !N::NAME(path,dir,lineage,serial,L".state")){
  out.status=STATUS::INVALID;return out;
 }
 HANDLE h=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE){out.error=GetLastError();out.status=STATUS::LOCK_BUSY;return out;}
 P::S::FLAT bytes{};
 if(!N::READ(path,bytes,out.error)){
  out.status=out.error==ERROR_FILE_NOT_FOUND?STATUS::MISSING:STATUS::IO_FAILURE;
 }else{
  auto d=P::DECODE(bytes);
  if(!d.valid||!N::EQUAL(bytes,P::ENCODE(d.record))){
   out.status=STATUS::INVALID;
  }else if(d.record.channels.lineage!=lineage||d.record.channels.serial!=serial){
   out.status=STATUS::CONFLICT;
  }else{out.record=d.record;out.status=STATUS::RECOVERABLE;}
 }
 if(!CloseHandle(h)){out.error=GetLastError();out.status=STATUS::IO_FAILURE;}
 return out;
}
// A recoverable record is not proof that a prior save was acknowledged.
constexpr bool MAY_ACKNOWLEDGE(N::STATUS status,U receipt_revision,U live_revision) noexcept {
 return status==N::STATUS::COMMITTED&&receipt_revision==live_revision;
}
static_assert(!MAY_ACKNOWLEDGE(N::STATUS::NOT_ATTEMPTED,1,1));
static_assert(!MAY_ACKNOWLEDGE(N::STATUS::FLUSH_FAILED,1,1));
static_assert(!MAY_ACKNOWLEDGE(N::STATUS::PUBLISH_FAILED,1,1));
static_assert(!MAY_ACKNOWLEDGE(N::STATUS::READBACK_FAILED,1,1));
static_assert(!MAY_ACKNOWLEDGE(N::STATUS::COMMITTED,1,2));
static_assert(MAY_ACKNOWLEDGE(N::STATUS::COMMITTED,2,2));
}
