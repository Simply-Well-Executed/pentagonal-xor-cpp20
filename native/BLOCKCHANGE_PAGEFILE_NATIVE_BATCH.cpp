// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
namespace {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool append(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(p.n>=1023)return false;p.text[p.n++]=*s++;}
 p.text[p.n]=0;return true;
}
bool base(PATH& p,const wchar_t* dir,const wchar_t* suffix) noexcept {
 return dir&&*dir&&append(p,dir)&&append(p,suffix);
}
bool journal(PATH& p,const wchar_t* dir,U sequence,KIND kind) noexcept {
 if(!base(p,dir,L"\\blockchange-"))return false;
 wchar_t digits[21]{},forward[21]{};unsigned n=0;
 do{digits[n++]=wchar_t(L'0'+sequence%10);sequence/=10;}while(sequence);
 for(unsigned j=0;j<n;++j)forward[j]=digits[n-1-j];
 return append(p,forward)&&append(p,kind==KIND::INTENT?L".intent":L".commit");
}
bool seek(HANDLE h,U pos) noexcept {
 LARGE_INTEGER x{};x.QuadPart=static_cast<LONGLONG>(pos);
 return SetFilePointerEx(h,x,nullptr,FILE_BEGIN)!=0;
}
bool write_flush(HANDLE h,const F::Byte* bytes,DWORD size) noexcept {
 DWORD n=0;return WriteFile(h,bytes,size,&n,nullptr)&&n==size&&FlushFileBuffers(h);
}
bool read_exact(HANDLE h,F::Byte* bytes,DWORD size) noexcept {
 DWORD n=0;return ReadFile(h,bytes,size,&n,nullptr)&&n==size;
}
bool publish(const PATH& p,const WIRE& w) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,
 FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 WIRE observed{};
 bool ok=write_flush(h,w.bytes,static_cast<DWORD>(SIZE))&&seek(h,0)&&
 read_exact(h,observed.bytes,static_cast<DWORD>(SIZE));
 if(ok)for(U j=0;j<SIZE;++j)if(w.bytes[j]!=observed.bytes[j]){ok=false;break;}
 if(!CloseHandle(h))ok=false;
 return ok;
}
struct STORE {
 const wchar_t* directory{};HANDLE data{};
 bool persist_new(const RECORD& r,const WIRE& w) noexcept {
  PATH p{};return journal(p,directory,r.sequence,r.kind)&&publish(p,w);
 }
 bool write_flush_read(U offset,const BLOCK& b,BLOCK& out) noexcept {
  return W::within(offset,W::PAGE_BYTES)&&seek(data,offset)&&
   write_flush(data,b.bytes,static_cast<DWORD>(W::PAGE_BYTES))&&seek(data,offset)&&
   read_exact(data,out.bytes,static_cast<DWORD>(W::PAGE_BYTES));
 }
};
}
BATCH_RESULT create_batch(const wchar_t* dir,const ITEM* items,unsigned count) noexcept {
 if(!items||!count||count>BATCH_LIMIT)return {RESULT::INVALID,0};
 PATH marker{},data{};
 if(!base(marker,dir,L"\\blockchange.lock")||!base(data,dir,L"\\blockchange.pages"))
  return {RESULT::INVALID,0};
 // Validate entire batch before any file creation.
 ALLOCATOR preflight{};
 for(unsigned j=0;j<count;++j){
  const auto& r=items[j].intent;BLOCK b{};PATH i{},c{};
  if(r.sequence!=U(j)+1||!build_block(r,items[j].frame,b)||
     !journal(i,dir,r.sequence,KIND::INTENT)||!journal(c,dir,r.sequence,KIND::COMMIT))
   return {RESULT::INVALID,0};
  if(!preflight.reserve(r.page.offset))return {RESULT::CONFLICT,0};
  for(unsigned k=0;k<j;++k)if(T::same(items[k].intent.page.key,r.page.key))
   return {RESULT::CONFLICT,0};
 }
 HANDLE guard=CreateFileW(marker.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(guard==INVALID_HANDLE_VALUE)return {RESULT::CONFLICT,0};
 BATCH_RESULT result{RESULT::IO_UNCERTAIN,0};
 HANDLE h=CreateFileW(data.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,
 CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h!=INVALID_HANDLE_VALUE){
  LARGE_INTEGER size{};
  if(seek(h,W::PAGEFILE_BYTES)&&SetEndOfFile(h)&&FlushFileBuffers(h)&&
     GetFileSizeEx(h,&size)&&size.QuadPart==static_cast<LONGLONG>(W::PAGEFILE_BYTES)){
   STORE store{dir,h};
   SESSION<BATCH_LIMIT> session{};
   for(unsigned j=0;j<count;++j){
    if(session.append(store,items[j].intent,items[j].frame)!=WRITEBACK::OBSERVED)break;
    ++result.observed;
   }
   if(result.observed==count)result.state=RESULT::OBSERVED;
  }
  if(!CloseHandle(h))result.state=RESULT::IO_UNCERTAIN;
 }
 if(!CloseHandle(guard))result.state=RESULT::IO_UNCERTAIN;
 return result;
}
}
