// SPDX-License-Identifier: 0BSD
#include "fixture.hpp"
#include <Windows.h>
namespace L=LOOK_OVER_THERE_LAB;
#if !defined(LOT_MODE) || LOT_MODE<0 || LOT_MODE>3
#error LOT_MODE must be 0 direct, 1 selective, 2 forwarding, 3 optional-used
#endif
volatile L::U result_sink=0;
volatile L::U elapsed_ticks=0;
int main() {
 LARGE_INTEGER start{},end{},frequency{};
 if(!QueryPerformanceFrequency(&frequency)||frequency.QuadPart<=0)return 2;
 L::U x=17;
 if(!QueryPerformanceCounter(&start))return 2;
 for(unsigned i=0;i<1000000;++i){
#if LOT_MODE==0
  x=L::CANONICAL::ADMIT({x}).value;
#elif LOT_MODE==1
  x=L::SELECTIVE::ADMIT({x}).value;
#elif LOT_MODE==2
  x=L::FORWARD::ADMIT({x}).value;
#else
  x=L::ALL::OPTIONAL({x}).value;
#endif
 }
 if(!QueryPerformanceCounter(&end)||end.QuadPart<start.QuadPart)return 2;
 elapsed_ticks=static_cast<L::U>(end.QuadPart-start.QuadPart);
 result_sink=x;
 L::U expected=17;
 for(unsigned i=0;i<1000000;++i)
  expected=LOT_MODE==3?expected*97ULL+101ULL:expected*33ULL+17ULL;
 // Debugger captures sink, elapsed_ticks and frequency; no timed I/O.
 return x==expected?0:1;
}
