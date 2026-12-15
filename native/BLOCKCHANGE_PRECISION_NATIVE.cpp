// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_PRECISION_NATIVE.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::NATIVE {
namespace {
struct PATH {wchar_t text[1024]{};unsigned n{};};
bool add(PATH& p,const wchar_t* s) noexcept {
 if(!s)return false;
 while(*s){if(p.n>=1023)return false;p.text[p.n++]=*s++;}
 p.text[p.n]=0;return true;
}
bool hex(PATH& p,const H::Byte* bytes,unsigned count) noexcept {
 constexpr wchar_t digits[]=L"0123456789abcdef";
 for(unsigned j=0;j<count;++j){
  wchar_t pair[]={digits[bytes[j]>>4],digits[bytes[j]&15],0};
  if(!add(p,pair))return false;
 }
 return true;
}
bool name(PATH& p,const wchar_t* dir,const CONTEXT& c,const SLOT& s) noexcept {
 if(!dir||!*dir||!valid(c)||!valid(s))return false;
 H::Stream h;H::Digest key{};
 H::Byte coordinates[16]{};
 WIRE::put(coordinates,s.target);WIRE::put(coordinates+8,s.pass);
 // Filename commits to the full context and executable, not just HEAD.
 const H::Byte domain[]={0x42,0x43,0x50,0x01};
 if(!h.update(domain,4)||!h.update(c.commit.bytes,20)||!h.update(c.tree.bytes,20)||
 !h.update(c.configuration.bytes,32)||!h.update(c.protocol.bytes,32)||
 !h.update(coordinates,16)||!h.update(s.executable.bytes,32)||!h.finish(key))return false;
 return add(p,dir)&&add(p,L"\\precision-")&&hex(p,key.bytes,32)&&add(p,L".receipt");
}
bool plain(HANDLE h) noexcept {
 BY_HANDLE_FILE_INFORMATION i{};
 return GetFileInformationByHandle(h,&i)&&i.nNumberOfLinks==1&&
 !(i.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
bool read_frame(HANDLE h,WIRE::FRAME& f) noexcept {
 LARGE_INTEGER extent{},zero{};DWORD n=0;
 return plain(h)&&GetFileSizeEx(h,&extent)&&extent.QuadPart==static_cast<LONGLONG>(WIRE::SIZE)&&
 SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&
 ReadFile(h,f.bytes,static_cast<DWORD>(WIRE::SIZE),&n,nullptr)&&n==WIRE::SIZE;
}
}
IO publish(const wchar_t* dir,const RECEIPT& r) noexcept {
 PATH p{};WIRE::FRAME f{},back{};
 if(!name(p,dir,r.context,r.slot)||!WIRE::encode(r,f))return IO::INVALID;
 HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,
 FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){
  const auto e=GetLastError();
  return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?IO::CONFLICT:IO::UNCERTAIN;
 }
 DWORD n=0;
 bool ok=plain(h)&&WriteFile(h,f.bytes,static_cast<DWORD>(WIRE::SIZE),&n,nullptr)&&
 n==WIRE::SIZE&&FlushFileBuffers(h)&&read_frame(h,back);
 if(ok)for(U j=0;j<WIRE::SIZE;++j)if(f.bytes[j]!=back.bytes[j]){ok=false;break;}
 if(!CloseHandle(h))ok=false;
 return ok?IO::OBSERVED:IO::UNCERTAIN;
}
IO retrieve(const wchar_t* dir,const CONTEXT& c,const SLOT& s,RECEIPT& out) noexcept {
 PATH p{};if(!name(p,dir,c,s))return IO::INVALID;
 HANDLE h=CreateFileW(p.text,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return IO::UNCERTAIN;
 WIRE::FRAME f{};bool ok=read_frame(h,f);
 if(!CloseHandle(h))ok=false;
 if(!ok)return IO::UNCERTAIN;
 RECEIPT r{};
 if(!WIRE::decode(f,r)||assess(c,s,&r)==RESULT::INVALID)return IO::CONFLICT;
 out=r;return IO::OBSERVED;
}
IO hash_file(const wchar_t* path,H::Digest& out) noexcept {
 if(!path||!*path)return IO::INVALID;
 HANDLE h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return IO::UNCERTAIN;
 H::Stream stream;H::Digest candidate{};H::Byte buffer[4096]{};
 bool ok=plain(h);
 while(ok){
  DWORD n=0;
  if(!ReadFile(h,buffer,sizeof(buffer),&n,nullptr)){ok=false;break;}
  if(!n)break;
  if(!stream.update(buffer,n)){ok=false;break;}
 }
 if(ok)ok=stream.finish(candidate);
 if(!CloseHandle(h))ok=false;
 if(!ok)return IO::UNCERTAIN;
 out=candidate;return IO::OBSERVED;
}
}
