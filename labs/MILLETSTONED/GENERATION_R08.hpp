#pragma once
// SPDX-License-Identifier: 0BSD
#include "ROLLBACK_INTENT_R08.hpp"
namespace milletstoned::lot19 {
constexpr M::U generation(const wchar_t* s){
 constexpr wchar_t prefix[]=L"milletstoned-";
 if(!s)return 0;
 for(unsigned i=0;prefix[i];++i)if(*s++!=prefix[i])return 0;
 if(*s<L'1'||*s>L'9')return 0;
 M::U n=0;while(*s>=L'0'&&*s<=L'9'){const M::U d=*s++-L'0';if(n>(~M::U(0)-d)/10)return 0;n=n*10+d;}
 constexpr wchar_t suffix[]=L".wal";
 for(unsigned i=0;;++i){if(*s++!=suffix[i])return 0;if(!suffix[i])return n;}
}
enum class DiscoveryStatus {empty,observed,hold,conflict,io};
struct Discovery {DiscoveryStatus status{};unsigned found{};M::U highest{};};
// Explicit expected manifest; no inference of missing generations. Caller
// supplies private directory under cooperative exclusive custody.
template<unsigned N> inline Discovery discover(const wchar_t* dir,const M::Evidence (&expected)[N],unsigned count){
 Discovery d{};if(!dir||!*dir||!count||count>N||count>4096)return {DiscoveryStatus::hold};
 for(unsigned i=0;i<count;++i)if(expected[i].sequence!=i+1||!M::valid(expected[i])||(i&&!M::linked(expected[i-1],expected[i])))return {DiscoveryStatus::conflict};
 M::Path p{};if(!M::append(p,dir)||!M::append(p,L"\\milletstoned-*"))return {DiscoveryStatus::hold};
 WIN32_FIND_DATAW f{};HANDLE h=FindFirstFileW(p.text,&f);
 if(h==INVALID_HANDLE_VALUE)return {GetLastError()==ERROR_FILE_NOT_FOUND?DiscoveryStatus::empty:DiscoveryStatus::io};
 bool seen[N]{};d.status=DiscoveryStatus::observed;
 do{
 const auto n=generation(f.cFileName);
 if(!n||n>count||seen[n-1]||(f.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){d.status=DiscoveryStatus::conflict;break;}
 seen[n-1]=true;++d.found;if(n>d.highest)d.highest=n;
 if(M::observe(dir,expected[n-1])!=M::Publication::observed){d.status=DiscoveryStatus::hold;break;}
 if(!FindNextFileW(h,&f)){if(GetLastError()!=ERROR_NO_MORE_FILES)d.status=DiscoveryStatus::io;break;}
 }while(true);
 if(!FindClose(h))d.status=DiscoveryStatus::io;
 if(d.status==DiscoveryStatus::observed&&d.found!=count)d.status=DiscoveryStatus::hold;
 return d;
}
}
