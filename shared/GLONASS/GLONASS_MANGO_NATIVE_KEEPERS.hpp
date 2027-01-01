// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MANGO_KEEPERS.hpp"
#include "../OPTIMAL_NATIVE_SAVE.hpp"
namespace GLONASS::MANGO::KEEPERS::NATIVE {
namespace N=::DAVINCI::OPTIMAL::NATIVE_SAVE;
enum class RESULT { HOLD=1,INVALID,CONFLICT,IO_FAILED,ACKNOWLEDGED };
inline bool NAME(N::PATH& p,const wchar_t* dir,U epoch,U revision,const wchar_t* suffix) noexcept {
 unsigned n=0;return dir&&*dir&&N::APPEND(p,n,dir)&&N::APPEND(p,n,L"\\mango-")&&
 N::NUMBER(p,n,epoch)&&N::APPEND(p,n,L"-")&&N::NUMBER(p,n,revision)&&N::APPEND(p,n,suffix);
}
inline bool READ(const N::PATH& p,FRAME& out,DWORD& err) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE){err=GetLastError();return false;}
 FRAME f{};LARGE_INTEGER size{};DWORD got{};
 bool ok=GetFileSizeEx(h,&size)&&size.QuadPart>0&&size.QuadPart<=256;
 if(ok){f.size=unsigned(size.QuadPart);ok=ReadFile(h,f.bytes,f.size,&got,nullptr)&&got==f.size;}
 err=ok?0:GetLastError();if(!CloseHandle(h)){err=GetLastError();ok=false;}
 if(ok)out=f;return ok;
}
// Trusted existing private local directory; cooperating single writer per epoch.
// A recovery acknowledgement requires a fresh successful flush of the
// published file, exact readback and canonical replay; pending files never qualify.
class STORE {
 U epoch_{};
 unsigned acknowledged_{};
public:
 explicit STORE(U epoch) noexcept:epoch_(epoch){}
 STORE(const STORE&)=delete;STORE& operator=(const STORE&)=delete;
 unsigned ACKNOWLEDGED() const noexcept{return acknowledged_;}
 RESULT SAVE(const wchar_t* dir,const TIMELINE& t,unsigned revision) noexcept {
  if(!epoch_||revision!=acknowledged_+1||revision>63)return RESULT::INVALID;
  auto f=PREPARE(t,revision);EVENT e{};
  if(!DECODE(f,e)||e.season.epoch!=epoch_)return RESULT::INVALID;
  N::PATH lock{},final{},pending{};
  if(!NAME(lock,dir,epoch_,0,L".lock")||!NAME(final,dir,epoch_,revision,L".state")||
     !NAME(pending,dir,epoch_,revision,L".pending"))return RESULT::INVALID;
  HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(guard==INVALID_HANDLE_VALUE)return RESULT::HOLD;
  auto r=WRITE(dir,t,revision,f,final,pending);
  if(!CloseHandle(guard))return RESULT::IO_FAILED;
  if(r==RESULT::ACKNOWLEDGED)acknowledged_=revision;
  return r;
 }
 // Recover into a fresh timeline only, one contiguous generation at a time.
 // Caller discards destination on any failed replay and never treats a partial
 // timeline as the complete recovered world.
 RESULT RECOVER_NEXT(const wchar_t* dir,TIMELINE& t) noexcept {
  unsigned revision=acknowledged_+1;
  if(!epoch_||revision>63||t.COUNT()!=acknowledged_)return RESULT::INVALID;
  N::PATH lock{},final{};
  if(!NAME(lock,dir,epoch_,0,L".lock")||!NAME(final,dir,epoch_,revision,L".state"))return RESULT::INVALID;
  HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(guard==INVALID_HANDLE_VALUE)return RESULT::HOLD;
  FRAME f{};EVENT e{};DWORD err{};
  RESULT r=RESULT::IO_FAILED;
  if(!READ(final,f,err))r=err==ERROR_FILE_NOT_FOUND?RESULT::HOLD:RESULT::IO_FAILED;
  else if(!DECODE(f,e)||e.season.epoch!=epoch_||e.season.revision!=revision)r=RESULT::CONFLICT;
  else if(FLUSH_READBACK(final,f))r=RESULT::ACKNOWLEDGED;
  if(!CloseHandle(guard))return RESULT::IO_FAILED;
  if(r!=RESULT::ACKNOWLEDGED)return r;
  if(REPLAY(t,e)!=STATUS::READY)return RESULT::CONFLICT;
  acknowledged_=revision;return RESULT::ACKNOWLEDGED;
 }
private:
 static bool FLUSH_READBACK(const N::PATH& p,const FRAME& expected) noexcept {
  HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  bool ok=FlushFileBuffers(h)!=0;if(!CloseHandle(h))ok=false;
  FRAME f{};EVENT e{};DWORD err{};
  return ok&&READ(p,f,err)&&EQUAL(f,expected)&&DECODE(f,e);
 }
 RESULT WRITE(const wchar_t* dir,const TIMELINE& t,unsigned revision,const FRAME& f,
              const N::PATH& final,const N::PATH& pending) noexcept {
  DWORD err{};FRAME disk{};
  // Check every prior generation against the authoritative timeline.
  for(unsigned i=1;i<revision;++i){
   N::PATH old{};if(!NAME(old,dir,epoch_,i,L".state")||!READ(old,disk,err)||
    !EQUAL(disk,PREPARE(t,i)))return RESULT::CONFLICT;
  }
  if(READ(final,disk,err)){
   if(!EQUAL(disk,f))return RESULT::CONFLICT;
   return FLUSH_READBACK(final,f)?RESULT::ACKNOWLEDGED:RESULT::IO_FAILED;
  }
  if(err!=ERROR_FILE_NOT_FOUND)return RESULT::IO_FAILED;
  HANDLE h=CreateFileW(pending.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
  if(h==INVALID_HANDLE_VALUE)return RESULT::HOLD;
  DWORD wrote{};bool ok=WriteFile(h,f.bytes,f.size,&wrote,nullptr)&&wrote==f.size;
  if(ok)ok=FlushFileBuffers(h)!=0;
  if(!CloseHandle(h))ok=false;
  if(!ok)return RESULT::IO_FAILED;
  if(!MoveFileExW(pending.text,final.text,MOVEFILE_WRITE_THROUGH))return RESULT::IO_FAILED;
  return FLUSH_READBACK(final,f)?RESULT::ACKNOWLEDGED:RESULT::IO_FAILED;
 }
};
}
