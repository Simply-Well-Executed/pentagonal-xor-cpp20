/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_OMEGA_THETA_ALONZ_CYCLE_R02.hpp"
namespace {
namespace B=SWE::BIOFIZZ::OMEGA_THETA_ALONZ_CYCLE_R02;
using W=B::W;using Q=B::Ratio;using S=B::Stage;
constexpr bool same(Q a,Q b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool check(W m,W x,W b) noexcept {
 B::Cycle c{};
 if(!B::evaluate({7LL,m,x,b,{}},c))return false;
 const W L=m*x,D=2LL*L+b*b,P=D*x*x;
 if(!c.valid||c.cycle!=7LL||c.voltage_role_mx!=L||c.amperual_role_mx!=L||
  c.phase_role_b_squared!=b*b||c.D_total_ohmage_model!=D||c.omega_total_resistance_model!=P||
  c.theta_total.present||!same(c.theta_total.milliamp,{})||
  !same(c.phase.value,{L*P,1LL}))return false;
 B::ModelCurrent q{{7LL,3LL}};
 if(D==0LL){
  if(c.arc.value.d||B::select(c,S::arc_initial,q)||!same(q.value,{7LL,3LL}))return false;
 }else if(c.arc.value.d<=0LL||c.arc.value.n!=L*x*x*c.arc.value.d||
  !B::select(c,S::arc_initial,q)||!same(q.value,c.arc.value))return false;
 if(!B::select(c,S::phase_peek,q)||!same(q.value,c.phase.value))return false;
 q={{7LL,3LL}};
 if(L==0LL){
  if(c.climax.value.d||c.next.available||c.next.from_cycle||c.next.to_cycle||
    B::select(c,S::climax_next,q)||!same(q.value,{7LL,3LL}))return false;
 }else if(c.climax.value.d<=0LL||
  c.climax.value.n*L!=(P+(L+b*b)*L)*c.climax.value.d||
  !B::select(c,S::climax_next,q)||!same(q.value,c.climax.value)||
  !c.next.available||c.next.from_cycle!=7LL||c.next.to_cycle!=8LL||
  !same(c.next.candidate.value,c.climax.value))return false;
 q={{7LL,3LL}};
 return !B::select(c,static_cast<S>(99LL),q)&&same(q.value,{7LL,3LL});
}
constexpr bool guards() noexcept {
 B::Cycle c{};
 if(!B::evaluate({1LL,1LL,3LL,4LL,{true,1LL,42LL,{125LL,2LL}}},c))return false;
 if(c.D_total_ohmage_model!=22LL||c.omega_total_resistance_model!=198LL||
    !same(c.arc.value,{594LL,22LL})||!same(c.phase.value,{594LL,1LL})||
    !same(c.climax.value,{255LL,3LL})||!c.theta_total.present||
    c.theta_total.source_id!=42LL||!same(c.theta_total.milliamp,{125LL,2LL}))return false;
 const B::Input invalid[]={
  {0LL,1LL,3LL,4LL,{}},{B::MAX_CYCLE+1LL,1LL,3LL,4LL,{}},
  {1LL,1LL,0LL,4LL,{}},{1LL,65LL,3LL,4LL,{}},
  {1LL,1LL,3LL,4LL,{true,2LL,42LL,{125LL,2LL}}},
  {1LL,1LL,3LL,4LL,{true,1LL,0LL,{125LL,2LL}}},
  {1LL,1LL,3LL,4LL,{true,1LL,42LL,{125LL,0LL}}},
  {1LL,1LL,3LL,4LL,{true,1LL,42LL,{125LL,B::MAX_OBS_D+1LL}}},
  {1LL,1LL,3LL,4LL,{true,1LL,42LL,{B::MAX_OBS_N+1LL,2LL}}},
  {1LL,1LL,3LL,4LL,{false,1LL,0LL,{0LL,0LL}}}
 };
 for(const auto& v:invalid){
  if(B::evaluate(v,c)||c.cycle!=1LL||c.omega_total_resistance_model!=198LL||
     c.theta_total.source_id!=42LL||!same(c.theta_total.milliamp,{125LL,2LL}))return false;
 }
 if(!B::evaluate({B::MAX_CYCLE,1LL,3LL,4LL,{}},c)||c.next.available||
    c.next.to_cycle||c.theta_total.present)return false;
 return B::evaluate({2LL,1LL,3LL,4LL,{true,2LL,43LL,{0LL,1LL}}},c)&&
   c.theta_total.present&&same(c.theta_total.milliamp,{0LL,1LL});
}
static_assert(guards()&&check(1LL,3LL,4LL)&&check(-2LL,1LL,2LL)&&
 check(0LL,3LL,4LL)&&check(64LL,64LL,64LL)&&check(-64LL,64LL,-64LL));
}
int main(){
 if(B::PHYSICAL_QUALIFIED||B::NATIVE_QUALIFIED||B::INDEPENDENT_PENCE||!B::RELEASE_HOLD)return 30;
 if(!guards())return 1;
 W admitted=0LL,rejected=0LL,arc_unavailable=0LL,carry_unavailable=0LL;
 for(W m=-8LL;m<=8LL;++m)for(W x=-8LL;x<=8LL;++x)for(W b=-8LL;b<=8LL;++b){
  if(x==0LL){B::Cycle c{};if(B::evaluate({7LL,m,x,b,{}},c))return 2;++rejected;continue;}
  if(!check(m,x,b))return 3;
  ++admitted;if(2LL*m*x+b*b==0LL)++arc_unavailable;if(m*x==0LL)++carry_unavailable;
 }
 return admitted==4624LL&&rejected==289LL&&arc_unavailable==56LL&&carry_unavailable==272LL?0:4;
}
