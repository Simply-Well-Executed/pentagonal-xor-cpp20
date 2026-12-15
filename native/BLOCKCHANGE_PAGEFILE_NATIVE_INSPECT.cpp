// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_INSPECT.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
namespace {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool append(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(p.n>=1023)return false;p.text[p.n++]=*s++;}
 p.text[p.n]=0;return true;
}
bool path(PATH& p,const wchar_t* dir,const wchar_t* suffix) noexcept {
 return dir&&*dir&&append(p,dir)&&append(p,suffix);
}
bool plain(HANDLE h) noexcept {
 BY_HANDLE_FILE_INFORMATION info{};
 return GetFileInformationByHandle(h,&info)&&
 !(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))&&
 info.nNumberOfLinks==1;
}
HANDLE open_read(const PATH& p) noexcept {
 return CreateFileW(p.text,GENERIC_READ,0,nullptr,OPEN_EXISTING,
 FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
}
OBSERVED observe(const PATH& p) noexcept {
 OBSERVED o{};HANDLE h=open_read(p);
 if(h==INVALID_HANDLE_VALUE){
  o.state=GetLastError()==ERROR_FILE_NOT_FOUND?PRESENCE::MISSING:PRESENCE::UNREADABLE;
  return o;
 }
 LARGE_INTEGER len{};DWORD got=0;
 bool ok=plain(h)&&GetFileSizeEx(h,&len)&&len.QuadPart==SIZE&&
 ReadFile(h,o.wire.bytes,static_cast<DWORD>(SIZE),&got,nullptr)&&got==SIZE;
 if(!CloseHandle(h))ok=false;
 o.state=ok?PRESENCE::PRESENT:PRESENCE::UNREADABLE;return o;
}
bool same(const wchar_t* a,const wchar_t* b) noexcept {
 while(*a&&*a==*b){++a;++b;}return *a==*b;
}
// First-write protocol permits exactly these four names. Unknown objects,
// alternate sequences or enumeration errors prevent complete observation.
bool enumerate(const wchar_t* dir) noexcept {
 PATH p{};if(!path(p,dir,L"\\*"))return false;
 WIN32_FIND_DATAW item{};HANDLE h=FindFirstFileW(p.text,&item);
 if(h==INVALID_HANDLE_VALUE)return false;
 unsigned seen=0;bool ok=true;
 do{
  const auto* n=item.cFileName;
  if(same(n,L".")||same(n,L".."))continue;
  unsigned bit=0;
  if(same(n,L"blockchange.lock"))bit=1;
  else if(same(n,L"blockchange.pages"))bit=2;
  else if(same(n,L"blockchange-1.intent"))bit=4;
  else if(same(n,L"blockchange-1.commit"))bit=8;
  if(!bit||(seen&bit)||(item.dwFileAttributes&
     (FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY)))ok=false;
  seen|=bit;
 }while(FindNextFileW(h,&item));
 if(GetLastError()!=ERROR_NO_MORE_FILES)ok=false;
 if(!FindClose(h))ok=false;
 return ok&&(seen&3)==3;
}
}
INSPECTION inspect_first(const wchar_t* dir,INVENTORY& inventory) noexcept {
 INSPECTION result{};
 if(inventory.state!=SCAN::HOLD||inventory.reserved.count||
 inventory.verified||inventory.unresolved||inventory.last_sequence)return result;
 PATH marker{},data{},pi{},pc{};
 if(!path(marker,dir,L"\\blockchange.lock")||
 !path(data,dir,L"\\blockchange.pages")||
 !path(pi,dir,L"\\blockchange-1.intent")||
 !path(pc,dir,L"\\blockchange-1.commit"))return result;
 HANDLE guard=open_read(marker);
 if(guard==INVALID_HANDLE_VALUE)return result;
 if(!plain(guard)){CloseHandle(guard);return result;}
 bool complete=enumerate(dir);
 const OBSERVED i=observe(pi),c=observe(pc);
 BLOCK block{};RECORD r{};
 HANDLE h=open_read(data);
 bool read_ok=false;
 if(h!=INVALID_HANDLE_VALUE){
  LARGE_INTEGER size{};
  if(plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart>=0){
   result.extent=static_cast<U>(size.QuadPart);
   if(result.extent==W::PAGEFILE_BYTES&&i.state==PRESENCE::PRESENT&&
      decode(i.wire,r)&&r.kind==KIND::INTENT&&W::within(r.page.offset,W::PAGE_BYTES)){
    LARGE_INTEGER offset{};offset.QuadPart=static_cast<LONGLONG>(r.page.offset);
    DWORD got=0;
    read_ok=SetFilePointerEx(h,offset,nullptr,FILE_BEGIN)&&
     ReadFile(h,block.bytes,static_cast<DWORD>(W::PAGE_BYTES),&got,nullptr)&&
     got==W::PAGE_BYTES;
   }
  }
  if(!CloseHandle(h))read_ok=false;
 }
 complete=complete&&read_ok;
 // Do not misrepresent an unavailable block as actual zero-filled bytes.
 OBSERVED commit=c;
 if(!read_ok&&i.state==PRESENCE::PRESENT&&c.state==PRESENCE::PRESENT){
  RECORD a{},b{};
  if(decode(i.wire,a)&&decode(c.wire,b)&&a.kind==KIND::INTENT&&
     b.kind==KIND::COMMIT&&matches(a,b))commit.state=PRESENCE::UNREADABLE;
 }
 result.state=scan(inventory,&i,&commit,&block,1,complete);
 if(!CloseHandle(guard)&&result.state==SCAN::CONSISTENT)
  result.state=inventory.state=SCAN::RECONCILE;
 result.reserved=inventory.reserved.count;result.verified=inventory.verified;
 return result;
}
}
