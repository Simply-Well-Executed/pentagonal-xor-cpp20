// SPDX-License-Identifier: 0BSD
#include "fixture.hpp"
#include "timing_r02.hpp"
#include <Windows.h>
#if !defined(LOT_MODE) || LOT_MODE<0 || LOT_MODE>2
#error Timing R02 requires mode 0, 1 or 2
#endif
namespace L=LOOK_OVER_THERE_LAB;
namespace T=LOOK_OVER_THERE_TIMING;
// Exact debugger-readable fields; no timed I/O. External collector binds campaign metadata.
volatile L::U qpc_frequency=0,qpc_start=0,qpc_end=0,result_sink=0;
volatile unsigned completed=0;
int main(){
 LARGE_INTEGER f{},a{},b{};
 if(!QueryPerformanceFrequency(&f)||f.QuadPart<=0)return 2;
 L::U x=17;
 if(!QueryPerformanceCounter(&a)||a.QuadPart<0)return 2;
 for(unsigned i=0;i<T::CALLS;++i){
#if LOT_MODE==0
 x=L::CANONICAL::ADMIT({x}).value;
#elif LOT_MODE==1
 x=L::SELECTIVE::ADMIT({x}).value;
#else
 x=L::FORWARD::ADMIT({x}).value;
#endif
 }
 if(!QueryPerformanceCounter(&b)||b.QuadPart<a.QuadPart)return 2;
 qpc_frequency=static_cast<L::U>(f.QuadPart);
 qpc_start=static_cast<L::U>(a.QuadPart);qpc_end=static_cast<L::U>(b.QuadPart);
 result_sink=x;
 if(x!=T::expected_result())return 1;
 completed=1;return 0;
}
