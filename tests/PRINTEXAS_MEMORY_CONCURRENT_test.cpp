// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_MEMORY_ADMISSION.hpp"
namespace M=PRINTEXAS::MEMORY_ADMISSION;
// Two native worker threads contend for one shared logical ledger.
// No multi-GiB allocation. Each lease is private to one worker.
struct WORK {
 M::BUDGET* budget{};HANDLE start{},ready{},release{};bool accepted{};
};
DWORD WINAPI compete(void* arg) noexcept {
 auto& w=*static_cast<WORK*>(arg);
 M::BUDGET::LEASE lease;
 if(WaitForSingleObject(w.start,5000)!=WAIT_OBJECT_0)return 1;
 w.accepted=w.budget->reserve(3ULL*1024*1024*1024,lease);
 if(!SetEvent(w.ready))return 2;
 return WaitForSingleObject(w.release,5000)==WAIT_OBJECT_0?0:3;
}
int main(){
 M::BUDGET budget;M::BUDGET::LEASE baseline,reuse;
 if(!budget.reserve(M::PAGE,baseline))return 1;
 HANDLE start=CreateEventW(nullptr,TRUE,FALSE,nullptr),release=CreateEventW(nullptr,TRUE,FALSE,nullptr);
 HANDLE ready[2]={CreateEventW(nullptr,TRUE,FALSE,nullptr),CreateEventW(nullptr,TRUE,FALSE,nullptr)};
 WORK workers[2]={{&budget,start,ready[0],release},{&budget,start,ready[1],release}};
 HANDLE threads[2]{};bool ok=start&&release&&ready[0]&&ready[1];
 if(ok){threads[0]=CreateThread(nullptr,0,compete,&workers[0],0,nullptr);threads[1]=CreateThread(nullptr,0,compete,&workers[1],0,nullptr);ok=threads[0]&&threads[1];}
 if(ok)ok=SetEvent(start)&&WaitForMultipleObjects(2,ready,TRUE,5000)==WAIT_OBJECT_0;
 if(ok)ok=workers[0].accepted!=workers[1].accepted&&budget.used()==3ULL*1024*1024*1024+M::PAGE&&
  !budget.reserve(1024ULL*1024*1024,reuse);
 // Always release and join every created worker before stack teardown.
 if(start)SetEvent(start);if(release)SetEvent(release);
 for(auto h:threads)if(h){DWORD result=99;if(WaitForSingleObject(h,INFINITE)!=WAIT_OBJECT_0||!GetExitCodeThread(h,&result)||result)ok=false;CloseHandle(h);}
 for(auto h:ready)if(h)CloseHandle(h);if(start)CloseHandle(start);if(release)CloseHandle(release);
 if(!ok||budget.used()!=M::PAGE)return 2;
 if(!budget.reserve(M::LIMIT-M::PAGE,reuse)||budget.used()!=M::LIMIT)return 3;
 reuse.release();baseline.release();return budget.used()?4:0;
}
