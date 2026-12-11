// SPDX-License-Identifier: 0BSD
#include "timing_r02.hpp"
namespace T=LOOK_OVER_THERE_TIMING;
// Authored callable synthetic fixture. No static_assert evaluation or native execution requested.
bool timing_fixtures_r02() noexcept {
 T::RUN runs[T::COUNT]{};T::REPORT out{};T::U clock=0;
 const auto result=T::expected_result();
 for(unsigned i=0;i<T::COUNT;++i){
  unsigned b=i/9,r=(i/3)%3,p=i%3,m=T::mode_at(b,r,p);
  T::U duration=1000+(m==1?b:m==2?2*b:0);
  runs[i]={1,i+1,10000000,clock,clock+duration,result,b,r,p,m,0,T::CALLS,true};
  clock+=duration+1;
 }
 if(T::analyze(runs,1,0,out)!=T::STATUS::EXACT)return false;
 if(out.contrast[0].mean_seconds.n!=1||out.contrast[0].mean_seconds.d!=2500000||
 out.contrast[0].sample_variance_ticks.n!=90||out.contrast[0].sample_variance_ticks.d!=13||
 out.contrast[1].sample_variance_ticks.n!=360||out.contrast[1].sample_variance_ticks.d!=13)return false;
 runs[0].complete=false;
 if(T::analyze(runs,1,0,out)!=T::STATUS::HOLD||out.state!=T::STATUS::EXACT)return false;
 runs[1].frequency=0;
 return T::analyze(runs,1,0,out)==T::STATUS::INVALID&&out.state==T::STATUS::EXACT;
}
