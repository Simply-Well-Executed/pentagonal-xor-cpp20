// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/ALLISEE_LOT21_COORDINATOR.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21::NATIVE {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool append(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;while(*s){if(p.n>=1023)return false;p.text[p.n++]=*s++;}p.text[p.n]=0;return true;
}
bool number(PATH& p,U v) noexcept {
 wchar_t d[21]{};unsigned n=0;do{d[n++]=wchar_t(L'0'+v%10);v/=10;}while(v);
 wchar_t s[21]{};for(unsigned i=0;i<n;++i)s[i]=d[n-1-i];return append(p,s);
}
// Trusted private existing local directory; one custody namespace per service.
// Names are derived only from canonical session/epoch/sequence, not printer text.
bool name(PATH& p,const wchar_t* dir,const RECORD& r,const wchar_t* suffix) noexcept {
 const auto q=r.intent.request;
 return dir&&*dir&&append(p,dir)&&append(p,L"\\allisee-")&&number(p,q.session)&&append(p,L"-")&&number(p,q.epoch)&&append(p,L"-")&&number(p,q.sequence)&&append(p,suffix);
}
OBSERVED read(const PATH& p) noexcept {
 OBSERVED o{};HANDLE h=CreateFileW(p.text,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE){o.state=GetLastError()==ERROR_FILE_NOT_FOUND?PRESENCE::MISSING:PRESENCE::UNREADABLE;return o;}
 LARGE_INTEGER size{};DWORD n=0;
 bool ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&ReadFile(h,o.wire.bytes,SIZE,&n,nullptr)&&n==SIZE;
 if(!CloseHandle(h))ok=false;o.state=ok?PRESENCE::PRESENT:PRESENCE::UNREADABLE;return o;
}
OBSERVED observe(const wchar_t* dir,const RECORD& r,KIND kind) noexcept {
 if(!valid_record(r)||(kind!=KIND::INTENT&&kind!=KIND::RESULT))return {PRESENCE::UNREADABLE,{}};
 PATH p{},pending{};
 if(!name(p,dir,r,kind==KIND::INTENT?L".intent":L".result")||
    !name(pending,dir,r,kind==KIND::INTENT?L".intent.pending":L".result.pending"))
  return {PRESENCE::UNREADABLE,{}};
 const auto staging=read(pending);
 if(staging.state!=PRESENCE::MISSING)return {PRESENCE::UNREADABLE,{}};
 return read(p);
}
bool equal_wire(const WIRE& a,const WIRE& b) noexcept {
 for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;
}
STATUS write_new(const PATH& temp,const PATH& final,const WIRE& w) noexcept {
 if(read(final).state!=PRESENCE::MISSING)return STATUS::CONFLICT;
 HANDLE h=CreateFileW(temp.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return STATUS::IO_FAILED;
 DWORD n=0;bool ok=WriteFile(h,w.bytes,SIZE,&n,nullptr)&&n==SIZE;
 if(ok)ok=FlushFileBuffers(h)!=0;
 if(!CloseHandle(h))ok=false;
 if(!ok||!MoveFileExW(temp.text,final.text,MOVEFILE_WRITE_THROUGH))return STATUS::IO_FAILED;
 const auto o=read(final);return o.state==PRESENCE::PRESENT&&equal_wire(o.wire,w)?STATUS::COMMITTED:STATUS::IO_FAILED;
}
STATUS publish(const wchar_t* dir,const RECORD& r) noexcept {
 WIRE w{};if(!encode(r,w))return STATUS::INVALID;
 PATH lock{},intent{},result{},temp{};
 if(!name(lock,dir,r,L".lock")||!name(intent,dir,r,L".intent")||
 !name(result,dir,r,L".result")||!name(temp,dir,r,r.kind==KIND::INTENT?L".intent.pending":L".result.pending"))return STATUS::INVALID;
 HANDLE guard=CreateFileW(lock.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(guard==INVALID_HANDLE_VALUE)return STATUS::HOLD;
 STATUS s=STATUS::CONFLICT;
 if(r.kind==KIND::INTENT){
  if(read(result).state==PRESENCE::MISSING)s=write_new(temp,intent,w);
 }else{
  const auto o=read(intent);RECORD prior{};
  if(o.state==PRESENCE::PRESENT&&decode(o.wire,prior)&&prior.kind==KIND::INTENT&&same_intent(prior,r))
   s=write_new(temp,result,w);
 }
 if(!CloseHandle(guard))return STATUS::IO_FAILED;return s;
}
// Existing records and interrupted staging files are never overwritten.
// COMMITTED is a write/flush/rename/readback observation, not power-loss proof.
}
