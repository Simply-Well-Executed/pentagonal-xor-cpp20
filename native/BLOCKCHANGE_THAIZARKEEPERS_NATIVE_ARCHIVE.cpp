// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE::ARCHIVE {
namespace {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool add(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(p.n==1023)return false;p.text[p.n++]=*s++;}
 p.text[p.n]=0;return true;
}
bool number(PATH& p,U v) noexcept {
 wchar_t rev[21]{},digits[21]{};unsigned n=0;
 do{rev[n++]=wchar_t(L'0'+v%10);v/=10;}while(v);
 for(unsigned j=0;j<n;++j)digits[j]=rev[n-1-j];
 return add(p,digits);
}
bool name(PATH& p,const wchar_t* dir,const REQUEST& q) noexcept {
 return dir&&*dir&&reconcile(q,nullptr)!=STATUS::CONTRADICTED&&
 add(p,dir)&&add(p,L"\\receipt-")&&number(p,q.source)&&add(p,L"-")&&
 number(p,q.revision)&&add(p,L".tk");
}
bool plain(HANDLE h) noexcept {
 BY_HANDLE_FILE_INFORMATION x{};
 return GetFileInformationByHandle(h,&x)&&x.nNumberOfLinks==1&&
 !(x.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
bool read_wire(HANDLE h,WIRE& w) noexcept {
 LARGE_INTEGER size{},zero{};DWORD n=0;
 return plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==static_cast<LONGLONG>(SIZE)&&
 SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&
 ReadFile(h,w.bytes,static_cast<DWORD>(SIZE),&n,nullptr)&&n==SIZE;
}
bool same_request(const REQUEST& a,const REQUEST& b) noexcept {
 return a.source==b.source&&a.revision==b.revision&&a.expected==b.expected&&
 a.clock.seconds==b.clock.seconds&&a.clock.femtoseconds==b.clock.femtoseconds;
}
}
PUBLICATION publish_new(const wchar_t* dir,const OBSERVATION& o) noexcept {
 PATH p{};WIRE w{};
 if(!name(p,dir,o.receipt.request)||!encode(o,w))return PUBLICATION::INVALID;
 HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,
 FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){
  const DWORD err=GetLastError();
  return err==ERROR_FILE_EXISTS||err==ERROR_ALREADY_EXISTS?
   PUBLICATION::CONFLICT:PUBLICATION::IO_UNCERTAIN;
 }
 DWORD n=0;WIRE back{};OBSERVATION decoded{};
 bool ok=plain(h)&&WriteFile(h,w.bytes,static_cast<DWORD>(SIZE),&n,nullptr)&&
 n==SIZE&&FlushFileBuffers(h)&&read_wire(h,back)&&decode(back,decoded);
 if(ok)for(U j=0;j<SIZE;++j)if(w.bytes[j]!=back.bytes[j]){ok=false;break;}
 if(!CloseHandle(h))ok=false;
 // Any partial file is retained for independent review.
 return ok?PUBLICATION::OBSERVED:PUBLICATION::IO_UNCERTAIN;
}
PUBLICATION read_existing(const wchar_t* dir,const REQUEST& expected,
 OBSERVATION& out) noexcept {
 PATH p{};if(!name(p,dir,expected))return PUBLICATION::INVALID;
 HANDLE h=CreateFileW(p.text,GENERIC_READ,0,nullptr,OPEN_EXISTING,
 FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return PUBLICATION::IO_UNCERTAIN;
 WIRE w{};OBSERVATION candidate{};
 bool ok=read_wire(h,w);
 if(!CloseHandle(h))ok=false;
 if(!ok)return PUBLICATION::IO_UNCERTAIN;
 if(!decode(w,candidate)||!same_request(expected,candidate.receipt.request))
  return PUBLICATION::CONFLICT;
 out=candidate;return PUBLICATION::OBSERVED;
}
}
