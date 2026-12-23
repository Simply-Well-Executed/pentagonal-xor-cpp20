// SPDX-License-Identifier: 0BSD
#include "GAS_PERSISTENCE_R30.hpp"
namespace G=milletstoned::lot41;
namespace C=G::custody;
namespace M=milletstoned::lot18;
// Unique directory, retained as evidence. Never delete or overwrite a file.
// Simulated incomplete file, not an actual power loss.
int main(){
 wchar_t root[MAX_PATH]{},dir[MAX_PATH]{},first[MAX_PATH]{},second[MAX_PATH]{},partial[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH)return 1;
 // Use a unique directory name with an exclusive directory creation.
 // 16 prefix + 16 hex + separator + longest leaf (11) + NUL.
 if(n>MAX_PATH-45)return 2;
 for(DWORD i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"milletstoned-r30-";
 unsigned at=n;for(unsigned i=0;prefix[i];++i)dir[at++]=prefix[i];
 FILETIME time{};GetSystemTimeAsFileTime(&time);
 const unsigned long long id=(static_cast<unsigned long long>(time.dwHighDateTime)<<32)|time.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[at++]=L"0123456789abcdef"[(id>>(60-4*i))&15ULL];
 dir[at]=0;
 if(!CreateDirectoryW(dir,nullptr))return 3;
 auto name=[&](wchar_t* out,const wchar_t* tail){unsigned i=0;for(;dir[i];++i){if(i>=MAX_PATH-1)return false;out[i]=dir[i];}if(i>=MAX_PATH-1)return false;out[i++]=L'\\';for(unsigned j=0;tail[j];++j){if(i>=MAX_PATH-1)return false;out[i++]=tail[j];}out[i]=0;return true;};
 if(!name(first,L"one.bin")||!name(second,L"two.bin")||!name(partial,L"partial.bin"))return 14;
 C::Record a{};C::Wire w{},next{};a.generation=1;a.tests.bytes[0]=1;a.room.volume_m3={90,1};
 a.before.mass_mg[0]={100,1};a.before.reservoir_mg={20,1};a.request={{10,1},{1,4},{1,8},false,1};
 if(!G::step(a.room,a.before,a.request,a.witness)||!C::encode(a,w))return 4;
 if(C::persist(first,w,nullptr,nullptr,nullptr)!=M::Publication::observed||C::observe(first,w)!=M::Publication::observed)return 5;
 if(C::persist(first,w,nullptr,nullptr,nullptr)!=M::Publication::conflict||C::observe(first,w)!=M::Publication::observed)return 6;
 auto b=a;b.generation=2;b.previous=C::seal(w);b.before=a.witness.next;b.request={{0,1},{1,4},{1,8},true,2};
 if(!G::step(b.room,b.before,b.request,b.witness)||!C::encode(b,next))return 7;
 auto wrong=b.previous;wrong.bytes[0]^=1;
 if(C::persist(second,next,first,&w,&wrong)!=M::Publication::conflict)return 8;
 // An existing writer must prevent predecessor admission; a failed
 // admission must not create the successor at all.
 HANDLE competing=CreateFileW(first,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(competing==INVALID_HANDLE_VALUE)return 9;
 const auto blocked=C::persist(second,next,first,&w,&b.previous);
 const bool closed=CloseHandle(competing)!=0;
 if(!closed||blocked!=M::Publication::conflict)return 20;
 if(GetFileAttributesW(second)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 24;
 HANDLE h=CreateFileW(partial,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 10;
 DWORD written=0;bool ok=WriteFile(h,w.bytes,C::BODY,&written,nullptr)&&written==C::BODY&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;if(!ok)return 11;
 if(C::observe(partial,w)==M::Publication::observed||C::persist(partial,w,nullptr,nullptr,nullptr)!=M::Publication::conflict)return 12;
 // Independent Windows share-mode probes against the authenticated prior.
 // No write or deletion is performed even if a probe unexpectedly opens.
 {
  C::PredecessorGuard guard;
  if(guard.hold(first,next)||!guard.hold(first,w)||!guard.matches(w)||guard.matches(next))return 15;
  HANDLE writer=CreateFileW(first,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(writer!=INVALID_HANDLE_VALUE){CloseHandle(writer);return 16;}
  if(GetLastError()!=ERROR_SHARING_VIOLATION)return 17;
  HANDLE deleter=CreateFileW(first,DELETE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(deleter!=INVALID_HANDLE_VALUE){CloseHandle(deleter);return 18;}
  if(GetLastError()!=ERROR_SHARING_VIOLATION)return 19;
  // A separate read-sharing guard may coexist with persist's own guard.
  if(C::persist(second,next,first,&w,&b.previous)!=M::Publication::observed||
     !guard.matches(w)||C::observe(second,next)!=M::Publication::observed)return 21;
 }
 HANDLE probe=CreateFileW(first,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(probe==INVALID_HANDLE_VALUE)return 22;
 if(!CloseHandle(probe))return 23;
 return C::observe(first,w)==M::Publication::observed?0:13;
}
