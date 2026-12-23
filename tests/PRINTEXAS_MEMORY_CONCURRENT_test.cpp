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
 if(!ok||budget.used()!=M::PAGE)return false;
 if(!budget.reserve(budget.ceiling()-M::PAGE,reuse)||budget.used()!=budget.ceiling())return false;
 reuse.release();baseline.release();return budget.used()==0;
}
int main(){
 // Preserve the original 4 GiB contention test; no actual large allocation.
 M::BUDGET original;
 if(original.ceiling()!=4294967296ULL||!contention(original,3221225472ULL,1073741824ULL))return 1;
 // Independent scaled oracle: 16 pages, one baseline, two workers each
 // request 12 pages. Only one may enter; a further 4 pages cannot fit.
 M::BUDGET small(65536);
 if(small.ceiling()!=65536||!contention(small,49152,16384))return 2;
 M::BUDGET zero(0),unaligned(4097),oversize(4294971392ULL);
 M::BUDGET::LEASE invalid;
 if(zero.ceiling()||unaligned.ceiling()||oversize.ceiling()||
    zero.reserve(1,invalid)||unaligned.reserve(1,invalid)||oversize.reserve(1,invalid)||
    invalid.charged()||zero.used()||unaligned.used()||oversize.used())return 3;
 // Independent literal boundary witnesses: 4097 bytes consumes 8192.
 // A rejected reservation must not change either ledger or its lease.
 M::BUDGET tight(12288),other(4096);
 M::BUDGET::LEASE first,second;
 if(!tight.reserve(4097,first)||first.charged()!=8192||tight.used()!=8192||
    tight.reserve(4097,second)||second.charged()||tight.used()!=8192||
    other.reserve(1,first)||other.used()||first.charged()!=8192)return 4;
 if(!tight.reserve(1,second)||tight.used()!=12288||second.charged()!=4096)return 5;
 first.release();first.release();
 if(tight.used()!=4096||first.charged()||!other.reserve(1,first)||other.used()!=4096)return 6;
 first.release();second.release();
 return tight.used()||other.used()?7:0;
}
