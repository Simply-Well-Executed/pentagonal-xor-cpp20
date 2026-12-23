// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_MEMORY_JOB.hpp"
namespace M=PRINTEXAS::MEMORY_ADMISSION;
// Test-only child. No scanner, printer, network, or large committed allocation.
int wmain(int argc,wchar_t** argv){
 if(argc==2&&lstrcmpW(argv[1],L"--worker")==0){
  BOOL member=FALSE;
  if(!IsProcessInJob(GetCurrentProcess(),nullptr,&member)||!member)return 1;
  void* p=VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
  if(!p)return 2;
  static_cast<volatile unsigned char*>(p)[4095]=0x5a;
  return VirtualFree(p,0,MEM_RELEASE)?0:3;
 }
 if(argc!=1)return 4;
 M::JOB_LIMIT job;if(!job.create()||!job.configured())return 5;
 wchar_t exe[32768]{};DWORD n=GetModuleFileNameW(nullptr,exe,32768);
 if(!n||n>=32768)return 6;
 wchar_t command[]=L"job-fixture --worker";
 STARTUPINFOW start{};start.cb=sizeof(start);PROCESS_INFORMATION p{};
 if(!CreateProcessW(exe,command,nullptr,nullptr,FALSE,CREATE_SUSPENDED,nullptr,nullptr,&start,&p))return 7;
 bool ok=job.assign_worker(p.hProcess)&&job.configured();
 if(ok)ok=ResumeThread(p.hThread)==1;
 if(ok)ok=WaitForSingleObject(p.hProcess,10000)==WAIT_OBJECT_0;
 DWORD result=99;if(ok)ok=GetExitCodeProcess(p.hProcess,&result)&&result==0;
 // Only the test's own child is terminated on failure; no unrelated process.
 if(!ok){TerminateProcess(p.hProcess,99);WaitForSingleObject(p.hProcess,10000);}
 CloseHandle(p.hThread);CloseHandle(p.hProcess);
 return ok?0:8;
}
