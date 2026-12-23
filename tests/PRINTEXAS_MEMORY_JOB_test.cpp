// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_MEMORY_JOB.hpp"
namespace M=PRINTEXAS::MEMORY_ADMISSION;
// Test-only children. Scaled 64 MiB rejection probe and positive control; no 4 GiB allocation.
inline constexpr M::U SMALL=64ULL*1024*1024;
int wmain(int argc,wchar_t** argv){
 if(argc==2&&(lstrcmpW(argv[1],L"--worker")==0||lstrcmpW(argv[1],L"--pressure")==0)){
  BOOL member=FALSE;
  if(!IsProcessInJob(GetCurrentProcess(),nullptr,&member)||!member)return 1;
  void* p=VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
  if(!p)return 2;
  static_cast<volatile unsigned char*>(p)[4095]=0x5a;
  if(!VirtualFree(p,0,MEM_RELEASE))return 3;
  // Positive control in the 4 GiB job; scaled job has a 128 MiB
  // per-process cap, so the 64 MiB request isolates the lower job cap.
  void* probe=VirtualAlloc(nullptr,static_cast<SIZE_T>(SMALL),MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
  if(lstrcmpW(argv[1],L"--pressure")==0){
   if(probe){VirtualFree(probe,0,MEM_RELEASE);return 9;}
   p=VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
   if(!p)return 10;return VirtualFree(p,0,MEM_RELEASE)?0:11;
  }
  return probe&&VirtualFree(probe,0,MEM_RELEASE)?0:16;
 }
 if(argc!=1)return 4;
 // Independent arithmetic ledger fixture: three component reservations and
 // one-page boundary. No allocation of the charged capacity occurs.
 {M::BUDGET budget;M::BUDGET::LEASE baseline,first,second,overflow;
  if(!budget.reserve(4096,baseline)||!budget.reserve(2ULL*1024*1024*1024,first)||
   !budget.reserve(2ULL*1024*1024*1024-4096,second)||budget.used()!=M::LIMIT||budget.reserve(1,overflow))return 13;
  first.release();if(!budget.reserve(1,overflow)||overflow.charged()!=M::PAGE||budget.used()!=2ULL*1024*1024*1024+M::PAGE)return 14;
  overflow.release();second.release();baseline.release();if(budget.used())return 15;
 }
 M::JOB_LIMIT invalid;if(invalid.create_bounded(0)||invalid.create_bounded(M::LIMIT+M::PAGE)||invalid.create_bounded(4097))return 12;
 for(unsigned mode=0;mode<2;++mode){
 M::JOB_LIMIT job;if(!(mode?job.create_bounded(SMALL,2*SMALL):job.create())||!job.configured())return 5;
 wchar_t exe[32768]{};DWORD n=GetModuleFileNameW(nullptr,exe,32768);
 if(!n||n>=32768)return 6;
 wchar_t worker[]=L"job-fixture --worker",pressure[]=L"job-fixture --pressure";
 wchar_t* command=mode?pressure:worker;
 STARTUPINFOW start{};start.cb=sizeof(start);PROCESS_INFORMATION p{};
 if(!CreateProcessW(exe,command,nullptr,nullptr,FALSE,CREATE_SUSPENDED,nullptr,nullptr,&start,&p))return 7;
 bool ok=job.assign_worker(p.hProcess)&&job.configured();
 if(ok)ok=ResumeThread(p.hThread)==1;
 if(ok)ok=WaitForSingleObject(p.hProcess,10000)==WAIT_OBJECT_0;
 DWORD result=99;if(ok)ok=GetExitCodeProcess(p.hProcess,&result)&&result==0;
 // Only the test's own child is terminated on failure; no unrelated process.
 if(!ok){TerminateProcess(p.hProcess,99);WaitForSingleObject(p.hProcess,10000);}
 CloseHandle(p.hThread);CloseHandle(p.hProcess);
 if(!ok)return 8;
 }
 return 0;
}
