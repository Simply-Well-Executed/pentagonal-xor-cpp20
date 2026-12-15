// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH_INSPECT.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
namespace {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool add(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(p.n==1023)return false;p.text[p.n++]=*s++;}
 p.text[p.n]=0;return true;
}
bool path(PATH& p,const wchar_t* d,const wchar_t* n) noexcept{return d&&*d&&add(p,d)&&add(p,L"\\")&&add(p,n);}
bool equal(const wchar_t* a,const wchar_t* b) noexcept {while(*a&&*a==*b){++a;++b;}return *a==*b;}
bool parse(const wchar_t* s,U& seq,unsigned& kind) noexcept {
 const wchar_t* p=L"blockchange-";while(*p){if(*s++!=*p++)return false;}
 if(*s<L'1'||*s>L'9')return false;
 U n=0;while(*s>=L'0'&&*s<=L'9'){n=n*10+U(*s++-L'0');if(n>BATCH_LIMIT)return false;}
 if(equal(s,L".intent"))kind=1;else if(equal(s,L".commit"))kind=2;else return false;
 seq=n;return true;
}
bool name(PATH& p,const wchar_t* d,U n,unsigned kind) noexcept {
 if(!path(p,d,L"blockchange-"))return false;
 wchar_t rev[21]{},num[21]{};unsigned k=0;
 do{rev[k++]=wchar_t(L'0'+n%10);n/=10;}while(n);
 for(unsigned j=0;j<k;++j)num[j]=rev[k-1-j];
 return add(p,num)&&add(p,kind==1?L".intent":L".commit");
}
HANDLE open(const PATH& p) noexcept {
 return CreateFileW(p.text,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
}
bool plain(HANDLE h) noexcept {
 BY_HANDLE_FILE_INFORMATION x{};
 return GetFileInformationByHandle(h,&x)&&x.nNumberOfLinks==1&&
 !(x.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
OBSERVED read_record(const wchar_t* dir,U seq,unsigned kind) noexcept {
 OBSERVED o{};PATH p{};
 if(!name(p,dir,seq,kind)){o.state=PRESENCE::UNREADABLE;return o;}
 HANDLE h=open(p);
 if(h==INVALID_HANDLE_VALUE){o.state=GetLastError()==ERROR_FILE_NOT_FOUND?PRESENCE::MISSING:PRESENCE::UNREADABLE;return o;}
 LARGE_INTEGER size{};DWORD got=0;
 bool ok=plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&
 ReadFile(h,o.wire.bytes,static_cast<DWORD>(SIZE),&got,nullptr)&&got==SIZE;
 if(!CloseHandle(h))ok=false;
 o.state=ok?PRESENCE::PRESENT:PRESENCE::UNREADABLE;return o;
}
}
SCAN inspect_batch(const wchar_t* dir,BATCH_SCAN& out) noexcept {
 if(out.seen||out.key_count||out.reserved.count||out.verified||out.prefix||out.conflict||out.uncertain)return SCAN::HOLD;
 PATH lock{},data{},glob{};
 if(!path(lock,dir,L"blockchange.lock")||!path(data,dir,L"blockchange.pages")||!path(glob,dir,L"*"))return SCAN::HOLD;
 HANDLE guard=open(lock);
 if(guard==INVALID_HANDLE_VALUE)return SCAN::HOLD;
 if(!plain(guard)){CloseHandle(guard);return SCAN::HOLD;}
 unsigned char flags[BATCH_LIMIT]{};U max=0;bool complete=true;
 WIN32_FIND_DATAW item{};HANDLE find=FindFirstFileW(glob.text,&item);
 if(find==INVALID_HANDLE_VALUE)complete=false;
 else {
  do{
   const auto* n=item.cFileName;
   if(equal(n,L".")||equal(n,L".."))continue;
   if(item.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)){complete=false;continue;}
   if(equal(n,L"blockchange.lock")||equal(n,L"blockchange.pages"))continue;
   U seq=0;unsigned kind=0;
   if(!parse(n,seq,kind)){complete=false;continue;}
   if(flags[seq-1]&kind)complete=false;
   flags[seq-1]|=static_cast<unsigned char>(kind);
   if(seq>max)max=seq;
  }while(FindNextFileW(find,&item));
  if(GetLastError()!=ERROR_NO_MORE_FILES)complete=false;
  if(!FindClose(find))complete=false;
 }
 HANDLE h=open(data);LARGE_INTEGER size{};
 bool backing=h!=INVALID_HANDLE_VALUE&&plain(h)&&GetFileSizeEx(h,&size)&&
 size.QuadPart==static_cast<LONGLONG>(W::PAGEFILE_BYTES);
 if(!backing)complete=false;
 for(U seq=1;seq<=max;++seq){
  auto i=read_record(dir,seq,1),c=read_record(dir,seq,2);
  if(((flags[seq-1]&1)!=0)!=(i.state==PRESENCE::PRESENT)||
     ((flags[seq-1]&2)!=0)!=(c.state==PRESENCE::PRESENT))complete=false;
  RECORD r{};BLOCK b{};bool got_block=false;
  if(backing&&i.state==PRESENCE::PRESENT&&decode(i.wire,r)&&
     r.kind==KIND::INTENT&&W::within(r.page.offset,W::PAGE_BYTES)){
   LARGE_INTEGER off{};off.QuadPart=static_cast<LONGLONG>(r.page.offset);DWORD got=0;
   got_block=SetFilePointerEx(h,off,nullptr,FILE_BEGIN)&&
    ReadFile(h,b.bytes,static_cast<DWORD>(W::PAGE_BYTES),&got,nullptr)&&got==W::PAGE_BYTES;
  }
  out.observe(seq,i,c,got_block?&b:nullptr);
 }
 if(h!=INVALID_HANDLE_VALUE&&!CloseHandle(h))complete=false;
 if(!CloseHandle(guard))complete=false;
 return out.result(complete);
}
}
