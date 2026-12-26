// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_MEMORY_JOB.hpp"
namespace M=PRINTEXAS::MEMORY_ADMISSION;
// Two test-owned suspended children, no inherited handles, no device calls.
// Scaled job-wide cap is 64 MiB; each child requests 40 MiB, with an
// independent 128 MiB process cap. Positive control uses the 4 GiB job.
inline constexpr M::U MIB=1024ULL*1024,PROBE=40*MIB;
bool append(wchar_t (&out)[128],const wchar_t* s) noexcept {
 unsigned i=0;while(i<128&&out[i])++i;
 for(unsigned j=0;s[j];++j){if(i>=127)return false;out[i++]=s[j];}if(i>=128)return false;out[i]=0;return true;
}
bool name(const wchar_t* prefix,wchar_t suffix,wchar_t (&out)[128]) noexcept {
 wchar_t tail[]={suffix,0};return append(out,prefix)&&append(out,tail);
}
HANDLE fresh(const wchar_t* prefix,wchar_t suffix) noexcept {
 wchar_t n[128]{};if(!name(prefix,suffix,n))return nullptr;
 HANDLE h=CreateEventW(nullptr,TRUE,FALSE,n);
 if(h&&GetLastError()==ERROR_ALREADY_EXISTS){CloseHandle(h);return nullptr;}return h;
}
HANDLE open_event(const wchar_t* prefix,wchar_t suffix,DWORD access) noexcept {
 wchar_t n[128]{};return name(prefix,suffix,n)?OpenEventW(access,FALSE,n):nullptr;
}
int worker(const wchar_t* prefix,wchar_t id) noexcept {
 HANDLE start=open_event(prefix,L'S',SYNCHRONIZE),release=open_event(prefix,L'R',SYNCHRONIZE),
 ready=open_event(prefix,id,EVENT_MODIFY_STATE);
 bool ok=start&&release&&ready;
 BOOL member=FALSE;if(ok)ok=IsProcessInJob(GetCurrentProcess(),nullptr,&member)&&member;
 if(ok)ok=WaitForSingleObject(start,10000)==WAIT_OBJECT_0;
 void* allocation=nullptr;
 if(ok){allocation=VirtualAlloc(nullptr,static_cast<SIZE_T>(PROBE),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
  if(allocation){auto* p=static_cast<volatile unsigned char*>(allocation);p[0]=0x5a;p[PROBE-1]=0xa5;}
  ok=SetEvent(ready)&&WaitForSingleObject(release,10000)==WAIT_OBJECT_0;
 }
 const bool admitted=allocation!=nullptr;
 if(allocation&&!VirtualFree(allocation,0,MEM_RELEASE))ok=false;
 if(start)CloseHandle(start);if(release)CloseHandle(release);if(ready)CloseHandle(ready);
 return ok?(admitted?0:10):20;
}
bool run(bool scaled,const wchar_t* exe) noexcept {
 M::JOB_LIMIT job;if(!job.create_bounded(scaled?64*MIB:M::LIMIT,128*MIB))return false;
 wchar_t prefix[128]=L"Local\\HYPERNION-multi-";
 FILETIME t{};GetSystemTimeAsFileTime(&t);
 M::U stamp=(M::U(t.dwHighDateTime)<<32)|t.dwLowDateTime;
 wchar_t token[26]{};
 for(unsigned i=0;i<16;++i)token[i]=L"0123456789abcdef"[(stamp>>(60-4*i))&15];
 DWORD pid=GetCurrentProcessId();for(unsigned i=0;i<8;++i)token[16+i]=L"0123456789abcdef"[(pid>>(28-4*i))&15];
 token[24]=scaled?L'1':L'0';if(!append(prefix,token))return false;
 HANDLE start=fresh(prefix,L'S'),release=fresh(prefix,L'R'),ready[2]={fresh(prefix,L'0'),fresh(prefix,L'1')};
 PROCESS_INFORMATION p[2]{};bool ok=start&&release&&ready[0]&&ready[1];
 for(unsigned i=0;ok&&i<2;++i){
  wchar_t cmd[128]=L"worker --probe ";wchar_t id[]={L' ',wchar_t(L'0'+i),0};
  STARTUPINFOW si{};si.cb=sizeof(si);
  ok=append(cmd,prefix)&&append(cmd,id)&&CreateProcessW(exe,cmd,nullptr,nullptr,FALSE,CREATE_SUSPENDED,nullptr,nullptr,&si,&p[i])&&job.assign_worker(p[i].hProcess);
 }
 for(unsigned i=0;ok&&i<2;++i)ok=ResumeThread(p[i].hThread)==1;
 if(ok)ok=SetEvent(start)&&WaitForMultipleObjects(2,ready,TRUE,10000)==WAIT_OBJECT_0;
 if(release)SetEvent(release);
 DWORD code[2]={99,99};
 for(unsigned i=0;i<2;++i)if(p[i].hProcess){
  if(!ok||WaitForSingleObject(p[i].hProcess,10000)!=WAIT_OBJECT_0){
   TerminateProcess(p[i].hProcess,99);WaitForSingleObject(p[i].hProcess,10000);ok=false;
  }
  if(!GetExitCodeProcess(p[i].hProcess,&code[i]))ok=false;
  CloseHandle(p[i].hThread);CloseHandle(p[i].hProcess);
 }
 for(auto h:ready)if(h)CloseHandle(h);if(start)CloseHandle(start);if(release)CloseHandle(release);
 return ok&&job.configured()&&(scaled?((code[0]==0&&code[1]==10)||(code[1]==0&&code[0]==10)):(code[0]==0&&code[1]==0));
}
int wmain(int argc,wchar_t** argv){
 if(argc==4&&lstrcmpW(argv[1],L"--probe")==0&&argv[3][0]&& !argv[3][1]&&(argv[3][0]==L'0'||argv[3][0]==L'1'))return worker(argv[2],argv[3][0]);
 if(argc!=1)return 1;
 wchar_t exe[32768]{};DWORD n=GetModuleFileNameW(nullptr,exe,32768);
 if(!n||n>=32768)return 2;
 return run(false,exe)&&run(true,exe)?0:3;
}
