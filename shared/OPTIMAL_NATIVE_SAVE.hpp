// SPDX-License-Identifier: 0BSD
#pragma once
#include "OPTIMAL_STATE_SAVE.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER)
#error OPTIMAL_NATIVE_SAVE requires native Windows MSVC
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace DAVINCI::OPTIMAL::NATIVE_SAVE {
namespace P=PERSISTENCE;
namespace S=P::S;
using U=P::U;
enum class STATUS { NOT_ATTEMPTED, INVALID, LOCK_BUSY, READ_FAILED, CONFLICT,
 WRITE_FAILED, FLUSH_FAILED, CLOSE_FAILED, PUBLISH_FAILED, READBACK_FAILED, COMMITTED };
struct REPORT { STATUS status=STATUS::NOT_ATTEMPTED; DWORD os_error{}; U revision{},lineage{},serial{}; };
struct PATH { wchar_t text[1024]{}; };
inline bool APPEND(PATH& p,unsigned& n,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(n>=1023)return false;p.text[n++]=*s++;}p.text[n]=0;return true;
}
inline bool NUMBER(PATH& p,unsigned& n,U v) noexcept {
 wchar_t digits[20]{};unsigned k=0;
 do{digits[k++]=wchar_t(L'0'+v%10);v/=10;}while(v);
 while(k){if(n>=1023)return false;p.text[n++]=digits[--k];}p.text[n]=0;return true;
}
// Caller supplies a trusted, existing, private local directory.
// No paths from serialized data; immutable lineage/serial filenames.
inline bool NAME(PATH& p,const wchar_t* dir,U lineage,U serial,const wchar_t* suffix) noexcept {
 unsigned n=0;
 return dir&&*dir&&APPEND(p,n,dir)&&APPEND(p,n,L"\\state-")&&NUMBER(p,n,lineage)&&
 APPEND(p,n,L"-")&&NUMBER(p,n,serial)&&APPEND(p,n,suffix);
}
inline bool EQUAL(const S::FLAT& a,const S::FLAT& b) noexcept {
 if(!a.valid||!b.valid||a.size!=b.size||a.size>2048)return false;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
inline bool READ(const PATH& p,S::FLAT& f,DWORD& err) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE){err=GetLastError();return false;}
 LARGE_INTEGER size{};DWORD count=0;
 bool ok=GetFileSizeEx(h,&size)&&size.QuadPart>0&&size.QuadPart<=2048;
 if(ok){f.size=unsigned(size.QuadPart);ok=ReadFile(h,f.bytes,f.size,&count,nullptr)&&count==f.size;}
 err=ok?0:GetLastError();
 if(!CloseHandle(h)){err=GetLastError();ok=false;}
 f.valid=ok;return ok;
}
class STORE {
public:
 // Single-threaded caller contract: no concurrent mutation of game.
 static REPORT SAVE(P::T::GAME& game,const wchar_t* dir,const P::RECORD& prior,
 S::STATE next,S::LOCK lock,ALONZ::CONFIG grid) noexcept {
  auto req=P::PREPARE(game,prior.channels,next,lock,grid);
  auto out=COMMIT(dir,prior,req);
  if(out.status==STATUS::COMMITTED&&game.revision_==out.revision){
   game.acknowledged_=out.revision;game.native_acknowledged_=true;
  }
  return out;
 }
 // Existing generation remains untouched. No overwrite or deletion.
 // Same-directory staging plus write-through rename; crash/power-loss
 // behavior requires native filesystem and device qualification.
 static REPORT COMMIT(const wchar_t* dir,const P::RECORD& prior,const P::REQUEST& request) noexcept {
  REPORT out{};
  auto candidate=P::DECODE(request.bytes);
  if(request.status!=P::SAVE_STATUS::READY_TO_WRITE||!candidate.valid||
     candidate.record.snapshot.revision!=request.revision||!P::VALID(prior)){
   out.status=STATUS::INVALID;return out;}
  auto a=prior.channels,b=candidate.record.channels;
  if(a.lineage!=b.lineage||b.serial<=a.serial||b.serial-a.serial!=1||
     candidate.record.snapshot.revision<=prior.snapshot.revision){
   out.status=STATUS::CONFLICT;return out;}
  out.revision=request.revision;out.lineage=b.lineage;out.serial=b.serial;
  PATH lock{},old{},next{},temp{};
  if(!NAME(lock,dir,b.lineage,0,L".lock")||!NAME(old,dir,a.lineage,a.serial,L".state")||
     !NAME(next,dir,b.lineage,b.serial,L".state")||!NAME(temp,dir,b.lineage,b.serial,L".pending")){
   out.status=STATUS::INVALID;return out;}
  HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(guard==INVALID_HANDLE_VALUE){out.status=STATUS::LOCK_BUSY;out.os_error=GetLastError();return out;}
  out=WRITE_LOCKED(old,next,temp,prior,request,out);
  if(!CloseHandle(guard)&&out.status==STATUS::COMMITTED){out.status=STATUS::CLOSE_FAILED;out.os_error=GetLastError();}
  return out;
 }
private:
 static REPORT WRITE_LOCKED(const PATH& old,const PATH& next,const PATH& temp,
 const P::RECORD& prior,const P::REQUEST& req,REPORT out) noexcept {
  S::FLAT disk{};
  if(!READ(old,disk,out.os_error)){out.status=STATUS::READ_FAILED;return out;}
  if(!EQUAL(disk,P::ENCODE(prior))){out.status=STATUS::CONFLICT;return out;}
  // Existing generation is a conflict; recovery must qualify it separately.
  S::FLAT existing{};
  if(READ(next,existing,out.os_error)){
   if(!EQUAL(existing,req.bytes)){out.status=STATUS::CONFLICT;return out;}
   // Cannot infer previous flush from a matching existing file.
   out.status=STATUS::CONFLICT;return out;
  }
  if(out.os_error!=ERROR_FILE_NOT_FOUND){out.status=STATUS::READ_FAILED;return out;}
  HANDLE h=CreateFileW(temp.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,
   FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
  if(h==INVALID_HANDLE_VALUE){out.status=STATUS::WRITE_FAILED;out.os_error=GetLastError();return out;}
  DWORD count=0;
  bool wrote=WriteFile(h,req.bytes.bytes,req.bytes.size,&count,nullptr)&&count==req.bytes.size;
  if(!wrote){out.status=STATUS::WRITE_FAILED;out.os_error=GetLastError();CloseHandle(h);return out;}
  if(!FlushFileBuffers(h)){out.status=STATUS::FLUSH_FAILED;out.os_error=GetLastError();CloseHandle(h);return out;}
  if(!CloseHandle(h)){out.status=STATUS::CLOSE_FAILED;out.os_error=GetLastError();return out;}
  if(!MoveFileExW(temp.text,next.text,MOVEFILE_WRITE_THROUGH)){
   out.status=STATUS::PUBLISH_FAILED;out.os_error=GetLastError();return out;}
  S::FLAT check{};
  if(!READ(next,check,out.os_error)||!EQUAL(check,req.bytes)||!P::DECODE(check).valid){
   out.status=STATUS::READBACK_FAILED;return out;}
  out.status=STATUS::COMMITTED;out.os_error=0;return out;
 }
};
}
// No network imports. Win32 filesystem calls are explicit native boundary.
// Initial generation provisioning and orphan recovery remain separate.
