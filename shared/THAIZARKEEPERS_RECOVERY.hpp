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

// Canonical decimal serial, no leading zeros, checked overflow.
// Caller passes the suffix following the exact lineage prefix.
enum class KIND { INVALID, PUBLISHED, PENDING };
struct ENTRY { KIND kind=KIND::INVALID; U serial{}; };
constexpr bool SAME(const wchar_t* a,const wchar_t* b) noexcept {
 bool equal=true;
 while(*a&&*b){equal &= *a==*b;++a;++b;}
 return equal&&*a==*b;
}
constexpr ENTRY PARSE(const wchar_t* s) noexcept {
 if(!s||*s<L'1'||*s>L'9')return {};
 U v=0;
 while(*s>=L'0'&&*s<=L'9'){
  U d=U(*s++-L'0');
  if(v>(~U(0)-d)/10)return {};
  v=v*10+d;
 }
 if(SAME(s,L".state"))return {KIND::PUBLISHED,v};
 if(SAME(s,L".pending"))return {KIND::PENDING,v};
 return {};
}
static_assert(PARSE(L"10.state").serial==10);
static_assert(PARSE(L"2.pending").kind==KIND::PENDING);
static_assert(PARSE(L"01.state").kind==KIND::INVALID);
static_assert(PARSE(L"0.state").kind==KIND::INVALID);
static_assert(PARSE(L"18446744073709551616.state").kind==KIND::INVALID);
static_assert(PARSE(L"1.state.bak").kind==KIND::INVALID);
enum class DISCOVERY_STATUS { UNKNOWN, INVALID, LOCK_BUSY, EMPTY, IO_FAILURE,
 CONFLICT, LIMIT, RECOVERABLE };
struct DISCOVERY {
 DISCOVERY_STATUS status=DISCOVERY_STATUS::UNKNOWN;
 P::RECORD latest{};
 U published{},pending{},highest_pending{};
 DWORD error{};
};
// Strict bounded discovery: every published candidate must be canonical.
// No fallback past corrupt evidence; pending files are counted, never promoted.
// Private local directory and cooperative lineage lock are required.
inline DISCOVERY SCAN_LOCKED(const wchar_t* dir,U lineage,U budget) noexcept {
 DISCOVERY out{};
 N::PATH prefix{},pattern{};
 unsigned n=0,m=0;
 if(!N::APPEND(prefix,n,L"state-")||!N::NUMBER(prefix,n,lineage)||
    !N::APPEND(prefix,n,L"-")||!N::APPEND(pattern,m,dir)||
    !N::APPEND(pattern,m,L"\\")||!N::APPEND(pattern,m,prefix.text)||
    !N::APPEND(pattern,m,L"*")){
  out.status=DISCOVERY_STATUS::INVALID;return out;
 }
 WIN32_FIND_DATAW data{};
 HANDLE search=FindFirstFileW(pattern.text,&data);
 if(search==INVALID_HANDLE_VALUE){
  out.error=GetLastError();
  out.status=out.error==ERROR_FILE_NOT_FOUND?DISCOVERY_STATUS::EMPTY:DISCOVERY_STATUS::IO_FAILURE;
  return out;
 }
 U seen=0,lo=0,hi=0,low_revision=0,high_revision=0;
 bool scanning=true;
 while(scanning){
  if(seen==budget){out.status=DISCOVERY_STATUS::LIMIT;break;}
  ++seen;
  unsigned i=0;
  while(i<n&&data.cFileName[i]==prefix.text[i])++i;
  auto e=i==n?PARSE(data.cFileName+i):ENTRY{};
  // The existing writer lock is state-LINEAGE-0.lock.
  if(i==n&&SAME(data.cFileName+i,L"0.lock")){
   // Ignore only the known lock filename.
  }else if(e.kind==KIND::INVALID||
    (data.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){
   out.status=DISCOVERY_STATUS::CONFLICT;break;
  }else if(e.kind==KIND::PENDING){
   ++out.pending;
   if(e.serial>out.highest_pending)out.highest_pending=e.serial;
  }else{
   N::PATH path{};P::S::FLAT bytes{};
   if(!N::NAME(path,dir,lineage,e.serial,L".state")){
    out.status=DISCOVERY_STATUS::INVALID;break;
   }
   if(!N::READ(path,bytes,out.error)){
    out.status=DISCOVERY_STATUS::IO_FAILURE;break;
   }
   auto d=P::DECODE(bytes);
   if(!d.valid||!N::EQUAL(bytes,P::ENCODE(d.record))||
      d.record.channels.lineage!=lineage||d.record.channels.serial!=e.serial){
    out.status=DISCOVERY_STATUS::CONFLICT;break;
   }
   U rev=d.record.snapshot.revision;
   if(!out.published||e.serial<lo){lo=e.serial;low_revision=rev;}
   if(!out.published||e.serial>hi){hi=e.serial;high_revision=rev;out.latest=d.record;}
   ++out.published;
  }
  if(!FindNextFileW(search,&data)){
   out.error=GetLastError();
   if(out.error!=ERROR_NO_MORE_FILES)out.status=DISCOVERY_STATUS::IO_FAILURE;
   else{
    out.error=0;
    if(!out.published)out.status=DISCOVERY_STATUS::EMPTY;
    else if(hi-lo!=out.published-1||high_revision<low_revision||
            high_revision-low_revision<hi-lo)out.status=DISCOVERY_STATUS::CONFLICT;
    else {
     // Verify each adjacent revision in serial order, not enumeration order.
     U previous=0;
     out.status=DISCOVERY_STATUS::RECOVERABLE;
     for(U serial=lo;;++serial){
      N::PATH p{};P::S::FLAT bytes{};
      if(!N::NAME(p,dir,lineage,serial,L".state")||
         !N::READ(p,bytes,out.error)){
       out.status=DISCOVERY_STATUS::IO_FAILURE;break;
      }
      auto d=P::DECODE(bytes);
      if(!d.valid||!N::EQUAL(bytes,P::ENCODE(d.record))||
         d.record.channels.lineage!=lineage||d.record.channels.serial!=serial||
         (serial!=lo&&d.record.snapshot.revision<=previous)){
       out.status=DISCOVERY_STATUS::CONFLICT;break;
      }
      previous=d.record.snapshot.revision;
      if(serial==hi)break;
     }
    }
   }
   break;
  }
 }
 if(!FindClose(search)){out.error=GetLastError();out.status=DISCOVERY_STATUS::IO_FAILURE;}
 if(out.status!=DISCOVERY_STATUS::RECOVERABLE)out.latest={};
 return out;
}
inline DISCOVERY DISCOVER(const wchar_t* dir,U lineage,U budget=4096) noexcept {
 DISCOVERY out{};N::PATH lock{};
 if(!lineage||!budget||!N::NAME(lock,dir,lineage,0,L".lock")){
  out.status=DISCOVERY_STATUS::INVALID;return out;
 }
 HANDLE h=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE){out.error=GetLastError();out.status=DISCOVERY_STATUS::LOCK_BUSY;return out;}
 out=SCAN_LOCKED(dir,lineage,budget);
 if(!CloseHandle(h)){out.error=GetLastError();out.status=DISCOVERY_STATUS::IO_FAILURE;out.latest={};}
 return out;
}
// Discovery identifies a candidate only. No GAME mutation, flush receipt,
// automatic acknowledgement, orphan deletion, or hardware durability claim.
}
