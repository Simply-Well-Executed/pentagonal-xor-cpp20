// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__) || defined(__INTEL_COMPILER) || defined(__INTEL_LLVM_COMPILER)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/SILVERLINE_BLOCKCHAIN_NATIVE.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN::NATIVE {
namespace E=ENVELOPE;
namespace {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool add(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(p.n>=1023)return false;p.text[p.n++]=*s++;}
 p.text[p.n]=0;return true;
}
bool name(PATH& p,const wchar_t* dir,const C::H::Digest& d) noexcept {
 if(!dir||!*dir||!WIRE::present(d)||!add(p,dir)||!add(p,L"\\mpegf-"))return false;
 constexpr wchar_t digits[]=L"0123456789abcdef";
 for(auto b:d.bytes){
  wchar_t pair[]={digits[b>>4],digits[b&15],0};
  if(!add(p,pair))return false;
 }
 return add(p,L".envelope");
}
bool plain(HANDLE h) noexcept {
 BY_HANDLE_FILE_INFORMATION i{};
 return GetFileType(h)==FILE_TYPE_DISK&&GetFileInformationByHandle(h,&i)&&
 i.nNumberOfLinks==1&&!(i.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
bool agrees(const E::FRAME& f,const C::H::Digest& d) noexcept {
 E::CONTENT x{};if(!E::decode(f,x))return false;
 C::H::Digest seal{};
 for(unsigned j=0;j<32;++j)seal.bytes[j]=f.bytes[E::BODY+j];
 return C::H::equal(seal,d);
}
bool read(HANDLE h,E::FRAME& f) noexcept {
 LARGE_INTEGER extent{},zero{};DWORD n=0;
 return plain(h)&&GetFileSizeEx(h,&extent)&&extent.QuadPart==static_cast<LONGLONG>(E::SIZE)&&
 SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&
 ReadFile(h,f.bytes,static_cast<DWORD>(E::SIZE),&n,nullptr)&&n==E::SIZE;
}
}
IO publish(const wchar_t* dir,const E::FRAME& f,const C::H::Digest& expected) noexcept {
 PATH p{};if(!name(p,dir,expected)||!agrees(f,expected))return IO::INVALID;
 HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,
 FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){
  const DWORD e=GetLastError();
  return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?IO::CONFLICT:IO::UNCERTAIN;
 }
 E::FRAME back{};DWORD n=0;
 bool ok=plain(h)&&WriteFile(h,f.bytes,static_cast<DWORD>(E::SIZE),&n,nullptr)&&
 n==E::SIZE&&FlushFileBuffers(h)&&read(h,back)&&agrees(back,expected);
 if(ok)for(U j=0;j<E::SIZE;++j)if(f.bytes[j]!=back.bytes[j]){ok=false;break;}
 if(!CloseHandle(h))ok=false;
 // Retain partial publication on failure; never delete or overwrite.
 return ok?IO::OBSERVED:IO::UNCERTAIN;
}
IO retrieve(const wchar_t* dir,const C::H::Digest& expected,E::FRAME& out) noexcept {
 PATH p{};if(!name(p,dir,expected))return IO::INVALID;
 HANDLE h=CreateFileW(p.text,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return IO::UNCERTAIN;
 E::FRAME candidate{};bool ok=read(h,candidate);
 if(!CloseHandle(h))ok=false;
 if(!ok)return IO::UNCERTAIN;
 if(!agrees(candidate,expected))return IO::CONFLICT;
 out=candidate;return IO::OBSERVED;
}
}
