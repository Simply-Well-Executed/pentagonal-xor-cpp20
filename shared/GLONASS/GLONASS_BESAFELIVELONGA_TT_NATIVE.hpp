// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_BESAFELIVELONGA.hpp"
#include "GLONASS_STORMING_RECOVERY.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER)
#error TT custody requires native Windows MSVC
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace GLONASS::QUARTZE::BESAFELIVELONGA::TT_NATIVE {
namespace S=::GLONASS::STORMING::RECOVERY;
inline constexpr unsigned LIMIT=4096, RECORDS=64, HEADER=80;
struct REQUEST { U route{},generation{},identity{}; unsigned size{}; unsigned char bytes[LIMIT]{}; };
struct FRAME { unsigned size{}; unsigned char bytes[HEADER+LIMIT]{}; };
struct RECEIPT { U revision{},identity{},route{},generation{},admitted{},deferred{}; };
enum class STATUS:unsigned { REJECTED=1,PENDING,DECLINED,IO_FAILED,CONFLICT,COMMITTED,REPLAYED };
constexpr void PUT(FRAME& f,unsigned offset,U v) noexcept {
 for(unsigned j=0;j<8;++j)f.bytes[offset+j]=static_cast<unsigned char>(v>>(8*j));
}
constexpr U GET(const FRAME& f,unsigned offset) noexcept {
 U v=0;for(unsigned j=0;j<8;++j)v|=U(f.bytes[offset+j])<<(8*j);return v;
}
constexpr bool EQUAL(const FRAME& a,const FRAME& b) noexcept {
 if(a.size!=b.size||a.size>HEADER+LIMIT)return false;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
constexpr FRAME ENCODE(U lineage,U revision,U current,const REQUEST& r,bool admitted_route) noexcept {
 FRAME f{};
 if(!lineage||!revision||!r.identity||!r.route||!r.generation||!r.size||r.size>LIMIT||current>MAXIMUM)return f;
 const U admitted=admitted_route?PREDICT(current,r.size).admit:0;
 f.size=HEADER+r.size;
 PUT(f,0,0x315454424c425347ULL);PUT(f,8,lineage);PUT(f,16,revision);PUT(f,24,r.identity);
 PUT(f,32,r.route);PUT(f,40,r.generation);PUT(f,48,current);PUT(f,56,r.size);
 PUT(f,64,admitted);PUT(f,72,admitted_route?1:0);
 for(unsigned i=0;i<r.size;++i)f.bytes[HEADER+i]=r.bytes[i];
 return f;
}
constexpr bool VALID(const FRAME& f,U lineage,U revision,U current,U last) noexcept {
 if(f.size<HEADER||f.size>HEADER+LIMIT||GET(f,0)!=0x315454424c425347ULL||
 GET(f,8)!=lineage||GET(f,16)!=revision||GET(f,24)<=last||GET(f,48)!=current||
 !GET(f,32)||!GET(f,40)||GET(f,72)>1)return false;
 U n=GET(f,56);if(!n||n>LIMIT||f.size!=HEADER+n||current>MAXIMUM)return false;
 return GET(f,64)==(GET(f,72)?PREDICT(current,n).admit:0);
}
struct PATH { wchar_t text[1024]{}; };
inline bool APPEND(PATH& p,unsigned& n,const wchar_t* s) noexcept {
 if(!s)return false;while(*s){if(n>=1023)return false;p.text[n++]=*s++;}p.text[n]=0;return true;
}
inline bool NUMBER(PATH& p,unsigned& n,U v) noexcept {
 wchar_t digits[20]{};unsigned k=0;do{digits[k++]=wchar_t(L'0'+v%10);v/=10;}while(v);
 while(k){if(n>=1023)return false;p.text[n++]=digits[--k];}p.text[n]=0;return true;
}
inline bool NAME(PATH& p,const PATH& dir,U lineage,U revision,const wchar_t* suffix) noexcept {
 unsigned n=0;return APPEND(p,n,dir.text)&&APPEND(p,n,L"\\tt-")&&NUMBER(p,n,lineage)&&
 APPEND(p,n,L"-")&&NUMBER(p,n,revision)&&APPEND(p,n,suffix);
}
inline bool READ(const PATH& p,FRAME& out,DWORD& error) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE){error=GetLastError();return false;}
 FRAME f{};LARGE_INTEGER n{};DWORD got{};
 bool ok=GetFileSizeEx(h,&n)&&n.QuadPart>=HEADER&&n.QuadPart<=HEADER+LIMIT;
 if(ok){f.size=unsigned(n.QuadPart);ok=ReadFile(h,f.bytes,f.size,&got,nullptr)&&got==f.size;}
 error=ok?0:ERROR_INVALID_DATA;
 if(!CloseHandle(h)){error=GetLastError();ok=false;}if(ok)out=f;return ok;
}
inline bool FLUSH_READBACK(const PATH& p,const FRAME& expected) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 bool ok=FlushFileBuffers(h)!=0;if(!CloseHandle(h))ok=false;
 FRAME f{};DWORD err{};return ok&&READ(p,f,err)&&EQUAL(f,expected);
}
// Single cooperating writer; trusted existing private local directory, immutable lineage.
// Complete input is retained (admitted prefix plus TT suffix). No packet forwarding.
class STORE {
 PATH dir_{};U lineage_{},current_{},last_{};unsigned count_{};
 FRAME history_[RECORDS]{};
 bool started_=false;
 bool PATHS(unsigned revision,PATH& lock,PATH& final,PATH& pending)const noexcept {
  return NAME(lock,dir_,lineage_,0,L".lock")&&NAME(final,dir_,lineage_,revision,L".state")&&NAME(pending,dir_,lineage_,revision,L".pending");
 }
 bool PREFIX()const noexcept {
  for(unsigned i=0;i<count_;++i){PATH p{};FRAME f{};DWORD e{};
   if(!NAME(p,dir_,lineage_,i+1,L".state")||!READ(p,f,e)||!EQUAL(f,history_[i]))return false;}
  return true;
 }
 void ACCEPT(const FRAME& f,RECEIPT& out) noexcept {
  history_[count_++]=f;current_+=GET(f,64);last_=GET(f,24);
  out={count_,last_,GET(f,32),GET(f,40),GET(f,64),GET(f,56)-GET(f,64)};
 }
public:
 STORE()=default;STORE(const STORE&)=delete;STORE& operator=(const STORE&)=delete;
 bool START(const wchar_t* dir,U lineage) noexcept {
  if(started_||!dir||!*dir||!lineage)return false;
  unsigned n=0;PATH p{};if(!APPEND(p,n,dir))return false;
  dir_=p;lineage_=lineage;started_=true;return true;
 }
 U CURRENT()const noexcept{return current_;} unsigned COUNT()const noexcept{return count_;}
 bool READ_RECORD(unsigned i,FRAME& out)const noexcept {if(i>=count_)return false;out=history_[i];return true;}
 bool PREVIEW(const S::CONTROLLER& storm,const REQUEST& r,FRAME& out)const noexcept {
  if(!started_||count_>=RECORDS||r.identity<=last_)return false;
  S::FLOW flow{};if(!storm.ROUTE_STATE(r.route,r.generation,flow))return false;
  const auto f=ENCODE(lineage_,count_+1,current_,r,flow==S::FLOW::CIRCULATING||flow==S::FLOW::RESTORED);
  if(!f.size)return false;out=f;return true;
 }
 STATUS SUBMIT(const S::CONTROLLER& storm,const REQUEST& r,const FRAME& expected,CHOICE choice,RECEIPT& out) noexcept {
  FRAME f{};if(!PREVIEW(storm,r,f)||!EQUAL(f,expected)||!VALID(f,lineage_,count_+1,current_,last_))return STATUS::REJECTED;
  if(choice==CHOICE::UNDECIDED)return STATUS::PENDING;
  if(choice==CHOICE::DECLINE)return STATUS::DECLINED;
  if(choice!=CHOICE::ADMIT_AND_DEFER)return STATUS::REJECTED;
  PATH lock{},final{},pending{};if(!PATHS(count_+1,lock,final,pending))return STATUS::REJECTED;
  HANDLE g=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(g==INVALID_HANDLE_VALUE)return STATUS::PENDING;
  STATUS status=STATUS::CONFLICT;FRAME disk{};DWORD err{};
  if(PREFIX()){
   if(READ(final,disk,err)){
    // Existing exact transaction is historical replay, never a fresh admission.
    if(EQUAL(disk,f))status=FLUSH_READBACK(final,f)?STATUS::REPLAYED:STATUS::IO_FAILED;
   }else if(err==ERROR_FILE_NOT_FOUND){
    // A missing generation must not be silently filled beneath later records.
    bool gap=false;
    for(unsigned i=count_+2;i<=RECORDS;++i){
     PATH later{};if(!NAME(later,dir_,lineage_,i,L".state")){gap=true;break;}
     DWORD a=GetFileAttributesW(later.text);
     if(a!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND){gap=true;break;}
    }
    HANDLE h=gap?INVALID_HANDLE_VALUE:CreateFileW(pending.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    status=STATUS::IO_FAILED;
    if(h!=INVALID_HANDLE_VALUE){
     DWORD wrote{};bool ok=WriteFile(h,f.bytes,f.size,&wrote,nullptr)&&wrote==f.size;
     if(ok)ok=FlushFileBuffers(h)!=0;if(!CloseHandle(h))ok=false;
     if(ok&&MoveFileExW(pending.text,final.text,MOVEFILE_WRITE_THROUGH)&&FLUSH_READBACK(final,f))status=STATUS::COMMITTED;
    }
   }else status=STATUS::IO_FAILED;
  }
  if(!CloseHandle(g))return STATUS::IO_FAILED;
  if(status==STATUS::COMMITTED||status==STATUS::REPLAYED)ACCEPT(f,out);
  return status;
 }
 // Recover a historical record against an independently retained exact request and route
 // state through SUBMIT; REPLAYED must never trigger a new external delivery.
 // A changed historical route state or orphan pending file needs explicit reconciliation.
};
}
