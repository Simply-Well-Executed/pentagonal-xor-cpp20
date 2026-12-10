// SPDX-License-Identifier: 0BSD
#pragma once
#if !defined(_WIN64) || !defined(_M_X64) || !defined(_MSC_VER) || defined(__clang__)
#error GLONASS WIN64 requires native Windows x64 MSVC
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winioctl.h>
namespace GLONASS::WIN64 {
using U=unsigned long long;
static_assert(sizeof(U)==8&&sizeof(void*)==8&&sizeof(HANDLE)==8&&sizeof(SIZE_T)==8&&sizeof(DWORD)==4);
inline constexpr U MAX_OFFSET=0x7fffffffffffffffULL;
inline constexpr U TRANSFER_LIMIT=1048576;
struct ADDRESS { DWORD low{},high{}; };
constexpr ADDRESS SPLIT(U offset) noexcept {
 return {static_cast<DWORD>(offset&0xffffffffULL),static_cast<DWORD>(offset>>32)};
}
constexpr U FUSION(ADDRESS a) noexcept {return (U(a.high)<<32)|U(a.low);}
constexpr bool ADMISSIBLE(U offset,U bytes) noexcept {
 return offset<=MAX_OFFSET&&bytes!=0&&bytes<=TRANSFER_LIMIT&&bytes<=MAX_OFFSET-offset;
}
enum class STATUS:unsigned { NOT_ATTEMPTED=1,INVALID,OPEN_FAILED,IO_FAILED,SHORT_TRANSFER,CLOSE_FAILED,COMPLETED,FLUSH_FAILED,MISMATCH,VERIFIED };
struct RECEIPT {
 STATUS status=STATUS::NOT_ATTEMPTED;
 U offset{},requested{},transferred{}; DWORD error{};
 bool awaits_completion=true,awaits_readback=true,awaits_durability=true;
};
class FILE {
 HANDLE file_=INVALID_HANDLE_VALUE;
 bool writable_=false;
 RECEIPT TRANSFER(bool write,unsigned char* dst,const unsigned char* src,U offset,U bytes) noexcept {
  RECEIPT r{};r.offset=offset;r.requested=bytes;
  if(file_==INVALID_HANDLE_VALUE||!ADMISSIBLE(offset,bytes)||(write?(!src||!writable_):!dst)){
   r.status=STATUS::INVALID;r.error=ERROR_INVALID_PARAMETER;return r;
  }
  OVERLAPPED op{};auto a=SPLIT(offset);op.Offset=a.low;op.OffsetHigh=a.high;
  op.hEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
  if(!op.hEvent){r.status=STATUS::IO_FAILED;r.error=GetLastError();return r;}
  BOOL submitted=write?WriteFile(file_,src,static_cast<DWORD>(bytes),nullptr,&op):
                       ReadFile(file_,dst,static_cast<DWORD>(bytes),nullptr,&op);
  DWORD err=submitted?ERROR_SUCCESS:GetLastError();
  if(!submitted&&err!=ERROR_IO_PENDING){r.status=STATUS::IO_FAILED;r.error=err;}
  else{
   DWORD got{};
   // Wait to terminal completion before stack OVERLAPPED or caller buffer may expire.
   BOOL ok=GetOverlappedResult(file_,&op,&got,TRUE);
   r.transferred=got;
   if(!ok){r.status=STATUS::IO_FAILED;r.error=GetLastError();}
   else if(U(got)!=bytes){r.status=STATUS::SHORT_TRANSFER;r.error=write?ERROR_WRITE_FAULT:ERROR_HANDLE_EOF;}
   else{r.status=STATUS::COMPLETED;r.awaits_completion=false;}
  }
  if(!CloseHandle(op.hEvent)){r.status=STATUS::CLOSE_FAILED;r.error=GetLastError();}
  return r;
 }
public:
 FILE()=default;FILE(const FILE&)=delete;FILE& operator=(const FILE&)=delete;
 ~FILE(){if(file_!=INVALID_HANDLE_VALUE)CloseHandle(file_);}
 // Trusted existing private directory, caller-selected path; no replacement.
 bool CREATE(const wchar_t* path,DWORD& error) noexcept {
  if(file_!=INVALID_HANDLE_VALUE||!path||!*path){error=ERROR_INVALID_PARAMETER;return false;}
  file_=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,
                    FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED|FILE_FLAG_WRITE_THROUGH,nullptr);
  if(file_==INVALID_HANDLE_VALUE){error=GetLastError();return false;}
  writable_=true;error=0;return true;
 }
 bool OPEN_READ(const wchar_t* path,DWORD& error) noexcept {
  if(file_!=INVALID_HANDLE_VALUE||!path||!*path){error=ERROR_INVALID_PARAMETER;return false;}
  file_=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED,nullptr);
  if(file_==INVALID_HANDLE_VALUE){error=GetLastError();return false;}
  writable_=false;error=0;return true;
 }
 bool CLOSE(DWORD& error) noexcept {
  if(file_==INVALID_HANDLE_VALUE){error=ERROR_INVALID_HANDLE;return false;}
  if(!CloseHandle(file_)){error=GetLastError();return false;}
  file_=INVALID_HANDLE_VALUE;writable_=false;error=0;return true;
 }
 // Sparse provisioning is explicit; unsupported volumes fail closed before large-offset writes.
 bool MARK_SPARSE(DWORD& error) noexcept {
  if(file_==INVALID_HANDLE_VALUE||!writable_){error=ERROR_INVALID_HANDLE;return false;}
  OVERLAPPED op{};op.hEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
  if(!op.hEvent){error=GetLastError();return false;}
  DWORD got{};
  BOOL submitted=DeviceIoControl(file_,FSCTL_SET_SPARSE,nullptr,0,nullptr,0,nullptr,&op);
  error=submitted?ERROR_SUCCESS:GetLastError();
  bool ok=false;
  if(submitted||error==ERROR_IO_PENDING){
   ok=GetOverlappedResult(file_,&op,&got,TRUE)!=0;
   error=ok?ERROR_SUCCESS:GetLastError();
  }
  if(!CloseHandle(op.hEvent)){error=GetLastError();ok=false;}
  return ok;
 }
 RECEIPT WRITE(const unsigned char* data,U offset,U bytes) noexcept{return TRANSFER(true,nullptr,data,offset,bytes);}
 RECEIPT READ(unsigned char* data,U offset,U bytes) noexcept{return TRANSFER(false,data,nullptr,offset,bytes);}
 bool EXTENT(U& out,DWORD& error)const noexcept {
  if(file_==INVALID_HANDLE_VALUE){error=ERROR_INVALID_HANDLE;return false;}
  LARGE_INTEGER n{};if(!GetFileSizeEx(file_,&n)){error=GetLastError();return false;}
  if(n.QuadPart<0){error=ERROR_INVALID_DATA;return false;}
  out=static_cast<U>(n.QuadPart);error=0;return true;
 }
 // Same-handle flush and independent scratch read; not proof of device power-loss survival.
 // Buffers must be valid for bytes and nonoverlapping. Single cooperating caller.
 RECEIPT WRITE_VERIFY(const unsigned char* data,unsigned char* scratch,U scratch_size,U offset,U bytes) noexcept {
  if(!data||!scratch||scratch_size<bytes||!ADMISSIBLE(offset,bytes))return {STATUS::INVALID,offset,bytes,0,ERROR_INVALID_PARAMETER};
  U a=reinterpret_cast<U>(data),b=reinterpret_cast<U>(scratch);
  if(a<=b?b-a<bytes:a-b<bytes)return {STATUS::INVALID,offset,bytes,0,ERROR_INVALID_PARAMETER};
  auto r=WRITE(data,offset,bytes);if(r.status!=STATUS::COMPLETED)return r;
  if(!FlushFileBuffers(file_)){r.status=STATUS::FLUSH_FAILED;r.error=GetLastError();return r;}
  r.awaits_durability=false; // successful OS flush only
  auto read=READ(scratch,offset,bytes);
  if(read.status!=STATUS::COMPLETED){r.status=read.status;r.error=read.error;return r;}
  for(U i=0;i<bytes;++i)if(data[i]!=scratch[i]){r.status=STATUS::MISMATCH;r.error=ERROR_INVALID_DATA;return r;}
  r.awaits_readback=false;r.status=STATUS::VERIFIED;return r;
 }
};
static_assert(FUSION(SPLIT(4294967297ULL))==4294967297ULL);
static_assert(FUSION(SPLIT(7832108371339071ULL))==7832108371339071ULL);
static_assert(ADMISSIBLE(4294967296ULL,1));
static_assert(!ADMISSIBLE(MAX_OFFSET,1));
static_assert(!ADMISSIBLE(0,TRANSFER_LIMIT+1));
}
