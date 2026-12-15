// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE.hpp"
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
bool seek(HANDLE h,U offset) noexcept {
 LARGE_INTEGER at{};at.QuadPart=static_cast<LONGLONG>(offset);
 return SetFilePointerEx(h,at,nullptr,FILE_BEGIN)!=0;
}
bool write_exact(HANDLE h,const F::Byte* p,DWORD n) noexcept {
 DWORD actual=0;
 return WriteFile(h,p,n,&actual,nullptr)&&actual==n&&FlushFileBuffers(h);
}
bool read_exact(HANDLE h,F::Byte* p,DWORD n) noexcept {
 DWORD actual=0;return ReadFile(h,p,n,&actual,nullptr)&&actual==n;
}
bool publish(const PATH& name,const WIRE& w) noexcept {
 HANDLE h=CreateFileW(name.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 WIRE back{};
 bool ok=write_exact(h,w.bytes,static_cast<DWORD>(SIZE))&&seek(h,0)&&
 read_exact(h,back.bytes,static_cast<DWORD>(SIZE));
 if(ok)for(U j=0;j<SIZE;++j)if(w.bytes[j]!=back.bytes[j]){ok=false;break;}
 if(!CloseHandle(h))ok=false;
 return ok;
}
}
RESULT create_first(const wchar_t* dir,const RECORD& intent,const F::FRAME& frame) noexcept {
 if(intent.sequence!=1)return RESULT::INVALID;
 BLOCK block{},back{};
 if(!build_block(intent,frame,block))return RESULT::INVALID;
 auto commit=intent;commit.kind=KIND::COMMIT;
 WIRE i{},c{};if(!encode(intent,i)||!encode(commit,c))return RESULT::INVALID;
 PATH guard{},data{},journal_i{},journal_c{};
 if(!path(guard,dir,L"\\blockchange.lock")||
 !path(data,dir,L"\\blockchange.pages")||
 !path(journal_i,dir,L"\\blockchange-1.intent")||
 !path(journal_c,dir,L"\\blockchange-1.commit"))return RESULT::INVALID;
 // Permanent fresh-store marker. Never removed even after failure.
 HANDLE lock=CreateFileW(guard.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(lock==INVALID_HANDLE_VALUE)return RESULT::CONFLICT;
 RESULT result=RESULT::IO_UNCERTAIN;
 // CREATE_NEW prevents overwriting any prior data file. The full logical
 // region is sized before data admission; physical allocation is not assumed.
 HANDLE h=CreateFileW(data.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h!=INVALID_HANDLE_VALUE){
  bool ok=seek(h,W::PAGEFILE_BYTES)&&SetEndOfFile(h)&&FlushFileBuffers(h);
  LARGE_INTEGER size{};
  ok=ok&&GetFileSizeEx(h,&size)&&size.QuadPart==static_cast<LONGLONG>(W::PAGEFILE_BYTES);
  ok=ok&&publish(journal_i,i);
  ok=ok&&seek(h,intent.page.offset)&&write_exact(h,block.bytes,static_cast<DWORD>(W::PAGE_BYTES));
  ok=ok&&seek(h,intent.page.offset)&&read_exact(h,back.bytes,static_cast<DWORD>(W::PAGE_BYTES));
  ok=ok&&equal_block(block,back);
  if(!CloseHandle(h))ok=false;
  if(ok&&publish(journal_c,c))result=RESULT::OBSERVED;
 }
 if(!CloseHandle(lock))result=RESULT::IO_UNCERTAIN;
 return result;
}
}
