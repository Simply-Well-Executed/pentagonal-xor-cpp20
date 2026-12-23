// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS_NORP.hpp"
namespace N=PRINTEXAS::NORP;namespace J=N::J;namespace B=N::B;
constexpr bool fixtures() noexcept {
 J::INPUT in{{1,2,3,4,1789,30000},5*J::GRID,J::BRANCH::POSITIVE};
 J::RESULT p{},n{};
 if(!J::solve(in,p)||!J::validate(in,p)||p.x.lo!=317890000||p.x.hi!=317890000||
 p.y.lo!=314159265||p.y.hi!=314159266||p.z.lo!=224164902||p.z.hi!=224164904||
 p.z2_lo!=50249903486341244ULL||p.z2_hi!=50249904114659775ULL)return false;
 in.branch=J::BRANCH::NEGATIVE;
 if(!J::solve(in,n)||n.z.lo!=-p.z.hi||n.z.hi!=-p.z.lo)return false;
 auto bad=in;bad.branch=J::BRANCH::UNSELECTED;
 if(J::solve(bad,n)||n.z.lo!=-224164904)return false;
 bad=in;bad.radius_grid=4*J::GRID;
 if(J::solve(bad,n))return false;
 bad=in;bad.frame.i=0;if(J::solve(bad,n))return false;
 auto corrupt=n;corrupt.z.lo++;if(J::validate(in,corrupt))return false;
 B::ARCHIVE a{99,0,0,0};B::EVENT e{99,1,1,B::MAGIC::PRECISION,B::CHOICE::ACCEPT};
 B::WITNESS w[5]{};N::RECORD r{};
 if(N::annotate(a,e,w,in,r)!=B::STATUS::HOLD||r.after.story_subject)return false;
 for(auto& v:w)v.present=true;
 e.choice=B::CHOICE::REFUSE;
 if(N::annotate(a,e,w,in,r)!=B::STATUS::HOLD)return false;
 e.choice=B::CHOICE::WITHDRAW;
 if(N::annotate(a,e,w,in,r)!=B::STATUS::HOLD)return false;
 e.choice=B::CHOICE::UNDECIDED;
 if(N::annotate(a,e,w,in,r)!=B::STATUS::HOLD)return false;
 e.choice=B::CHOICE::ACCEPT;
 if(N::annotate(a,e,w,in,r)!=B::STATUS::STORY_EVENT||!N::validate(r)||
 r.after.events!=1||a.events!=0||r.geometry.input.frame.source!=2||
 r.after.story_subject!=99)return false;
 auto changed=r;changed.witnesses[0].present=false;if(N::validate(changed))return false;
 changed=r;changed.geometry.z.lo++;if(N::validate(changed))return false;
 e.magic=B::MAGIC::MEMORYGON;
 if(N::annotate(a,e,w,in,r)!=B::STATUS::REJECTED||r.after.events!=1)return false;
 return !N::CLINICAL_USE&&!N::FLIGHT_AUTHORIZED&&N::RELEASE_HOLD;
}
static_assert(fixtures());
int main(){
 if(!fixtures())return 1;
 // Separate inequality oracle for outward square-root bounds.
 for(J::U d=2;d<=32;++d)for(J::U n=1;n<d;++n){
  J::INPUT in{{1,2,3,4,n,d},8*J::GRID,J::BRANCH::POSITIVE};
  J::RESULT v{};if(!J::solve(in,v))return 2;
  const J::U l=J::U(v.z.lo),h=J::U(v.z.hi);
  const J::U r=in.radius_grid*in.radius_grid;
  if(l*l>v.z2_lo||(l+1)*(l+1)<=v.z2_lo||h*h<v.z2_hi||
    (h-1)*(h-1)>=v.z2_hi||
    v.z2_lo+J::U(v.x.hi)*J::U(v.x.hi)+J::U(v.y.hi)*J::U(v.y.hi)!=r||
    v.z2_hi+J::U(v.x.lo)*J::U(v.x.lo)+J::U(v.y.lo)*J::U(v.y.lo)!=r)return 3;
 }
 return 0;
}
