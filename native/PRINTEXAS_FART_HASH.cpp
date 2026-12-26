// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include "PRINTEXAS_FART_TRANSFER.hpp"
namespace PRINTEXAS::FART_RX {
bool hash_file_bounded(const wchar_t* path,U64 cap,DIGEST& digest,U64& length,long& error) noexcept {
 error=0;
 if(!path||!*path||!cap){error=ERROR_INVALID_PARAMETER;return false;}
 HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
 FILE_FLAG_SEQUENTIAL_SCAN|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(file==INVALID_HANDLE_VALUE){error=static_cast<long>(GetLastError());return false;}
 BCRYPT_ALG_HANDLE alg=nullptr; BCRYPT_HASH_HANDLE hash=nullptr;
 DIGEST candidate{}; U64 total=0; bool ok=false;
 BY_HANDLE_FILE_INFORMATION info{};LARGE_INTEGER size{};
 if(GetFileType(file)!=FILE_TYPE_DISK||!GetFileInformationByHandle(file,&info)||
 (info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||!GetFileSizeEx(file,&size)||size.QuadPart<0||U64(size.QuadPart)>cap){
  error=ERROR_INVALID_DATA;
 }else{
  NTSTATUS s=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0);
  if(s>=0)s=BCryptCreateHash(alg,&hash,nullptr,0,nullptr,0,0);
  if(s<0)error=s;
  else{
   unsigned char buffer[65536]{};
   for(;;){
    DWORD n=0;
    if(!ReadFile(file,buffer,sizeof(buffer),&n,nullptr)){error=static_cast<long>(GetLastError());break;}
    if(!n){s=BCryptFinishHash(hash,candidate.value,32,0);if(s<0)error=s;else ok=true;break;}
    if(total>cap||U64(n)>cap-total){error=ERROR_ARITHMETIC_OVERFLOW;break;}
    s=BCryptHashData(hash,buffer,n,0);if(s<0){error=s;break;}total+=n;
   }
  }
 }
 if(hash)BCryptDestroyHash(hash);
 if(alg)BCryptCloseAlgorithmProvider(alg,0);
 if(!CloseHandle(file)){error=static_cast<long>(GetLastError());ok=false;}
 if(ok&&total!=U64(size.QuadPart)){error=ERROR_INVALID_DATA;ok=false;}
 if(ok){digest=candidate;length=total;}
 return ok;
}
bool hash_file(const wchar_t* path,DIGEST& digest,U64& length,long& error) noexcept {
 return hash_file_bounded(path,~U64{0},digest,length,error);
}
}
