// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_STANDARDS_SLICE_OF_PIE.hpp"
namespace T=PRINTEXAS::STANDARDS;
namespace P=T::SLICE_OF_PIE;
constexpr bool mapping(){
 constexpr T::U n=16;
 for(unsigned q=0;q<4;++q)for(T::U x=0;x<=n;++x)for(T::U y=0;y<=n;++y){
  P::SOURCE s{q,x,y},back{9,99,99};P::FOLD f{99,99};
  const bool expected=x+y>n&&x*x+y*y<=n*n;
  if(P::fold(n,s,f)!=expected)return false;
  if(!expected){if(f.u!=99||f.w!=99)return false;continue;}
  if((f.u>0)!=(q%2!=0)||(f.w>0)!=(q<2))return false;
  if(!P::unfold(n,f,back)||back.quadrant!=q||back.x!=x||back.y!=y)return false;
 }
 // Enumerate the image independently, including parity and invalid points.
 for(T::S u=-32;u<=32;++u)for(T::S w=-16;w<=16;++w){
  P::SOURCE s{9,99,99};
  if(P::unfold(n,{u,w},s)){
   P::FOLD f{};if(!P::fold(n,s,f)||f.u!=u||f.w!=w)return false;
  }else if(s.quadrant!=9||s.x!=99||s.y!=99)return false;
 }
 T::U r=0;if(!P::round_odd(5,2,r)||r!=3||!P::round_odd(7,2,r)||r!=3)return false;
 return !P::round_odd(1,0,r)&&r==3;
}
// Independent cell enumeration: lower cells have entire square inside
// disk; upper cells have interior potentially inside disk.
constexpr bool cell_oracle(){
 for(T::U n=4;n<=32;n+=2){
  T::U lo=0,hi=0,d=n*n;
  for(T::U x=0;x<n;++x)for(T::U y=0;y<n;++y){
   if((x+1)*(x+1)+(y+1)*(y+1)<=d)++lo;
   if(x*x+y*y<d)++hi;
  }
  P::CERTIFICATE a{};
  if(!P::enclose(n,a)||a.denominator!=d||
     a.pi_lo!=(lo<d/2?2*d:4*lo)||a.pi_hi!=4*hi||
     a.pi_lo!=2*d+a.cap_lo||a.pi_hi!=2*d+a.cap_hi)return false;
 }
 return true;
}
// Keep exhaustive fixtures at runtime to avoid depending on a modified
// MSVC constexpr evaluation budget. Small exact witness at compile time.
static_assert([]() constexpr {
 P::FOLD f{};P::SOURCE back{};P::CERTIFICATE a{};
 return P::fold(8,{0,5,5},f)&&P::unfold(8,f,back)&&
 back.quadrant==0&&back.x==5&&back.y==5&&P::enclose(4,a)&&a.denominator==16;
}());
int main(){
 if(!mapping()||!cell_oracle())return 1;
 P::RESULT r{};
 if(P::compute(4,r)||r.rounded)return 2;
 if(!P::compute(P::MAX_GRID,r)||r.rounded!=314159||
    r.area.denominator!=17592186044416ULL||
    r.area.pi_lo!=55267465652424ULL||r.area.pi_hi!=55267499206852ULL)return 3;
 T::INTERVAL ref{};T::U lo=0,hi=0;
 if(!T::pi_bound(192,ref)||!P::round_odd(T::U(ref.lo),T::SCALE/P::DECIMAL_SCALE,lo)||
    !P::round_odd(T::U(ref.hi),T::SCALE/P::DECIMAL_SCALE,hi)||lo!=r.rounded||hi!=r.rounded)return 4;
 P::RESULT rejected{};
 if(P::validate(P::MAX_GRID,314789,rejected)||rejected.rounded)return 5;
 if(!P::validate(P::MAX_GRID,314159,rejected)||rejected.rounded!=314159)return 6;
 if(P::compute(P::MAX_GRID+2,r)||r.rounded!=314159)return 7;
 return 0;
}
