#pragma once
// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "WAL_R07.hpp"
namespace milletstoned::lot18 {
enum class Publication {invalid,conflict,io_uncertain,observed};
struct Path {wchar_t text[1024]{};unsigned used{};};
inline bool append(Path& p,const wchar_t* s){
 if(!s)return false;while(*s){if(p.used==1023)return false;p.text[p.used++]=*s++;}
 p.text[p.used]=0;return true;
}
inline bool path(Path& p,const wchar_t* dir,U seq){
 if(!dir||!*dir||!seq||!append(p,dir)||!append(p,L"\\milletstoned-"))return false;
 wchar_t digits[21]{};unsigned n=0;
 do{digits[n++]=wchar_t(L'0'+seq%10);seq/=10;}while(seq);
 while(n){wchar_t d[2]{digits[--n],0};if(!append(p,d))return false;}
 return append(p,L".wal");
}
inline bool plain(HANDLE h){
 BY_HANDLE_FILE_INFORMATION i{};
 return GetFileInformationByHandle(h,&i)&&i.nNumberOfLinks==1&&
 !(i.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
inline bool read_exact(HANDLE h,Journal& j){
 LARGE_INTEGER size{},zero{};DWORD n=0;
 return plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==WAL_SIZE&&
 SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,j.bytes,WAL_SIZE,&n,nullptr)&&n==WAL_SIZE;
}
// Trusted private local directory, cooperative single writer.
// No overwrite, deletion, or retry of uncertain generation.
inline Publication observe(const wchar_t* dir,const Evidence& expected){
 Path p{};Journal canonical{};if(!path(p,dir,expected.sequence)||!journal(expected,canonical))return Publication::invalid;
 HANDLE h=CreateFileW(p.text,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return Publication::io_uncertain;
 Journal j{};bool ok=read_exact(h,j);if(!CloseHandle(h))ok=false;
 if(!ok)return Publication::io_uncertain;
 return scan(j.bytes,WAL_SIZE,expected)==Recovery::verified?Publication::observed:Publication::conflict;
}
inline Publication publish(const wchar_t* dir,const Evidence* prior,const Evidence& next){
 Path p{};Journal j{};
 if(!path(p,dir,next.sequence)||!journal(next,j))return Publication::invalid;
 if(prior){if(!linked(*prior,next)||observe(dir,*prior)!=Publication::observed)return Publication::conflict;}
 else if(next.sequence!=1)return Publication::invalid;
 HANDLE h=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,
 FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?Publication::conflict:Publication::io_uncertain;}
 DWORD n=0;Journal back{};
 // WAL ordering: flush intent before writing commit marker.
 bool ok=plain(h)&&WriteFile(h,j.bytes,SIZE,&n,nullptr)&&n==SIZE&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,j.bytes+SIZE,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=read_exact(h,back)&&scan(back.bytes,WAL_SIZE,next)==Recovery::verified;
 if(!CloseHandle(h))ok=false;
 return ok?Publication::observed:Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
}
