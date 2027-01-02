// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_NORP.hpp"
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
namespace E=J::ELEVATION;
constexpr bool elevation_fixture() noexcept {
 E::INPUT in{{1,2,3,4,1789,30000},42,5*J::GRID,1000,0,J::BRANCH::POSITIVE};
 E::RESULT datum{},below{},above{};
 if(!E::solve(in,datum)||datum.height_layer!=E::LAYER::DATUM||
 datum.radius_grid.lo!=500000000||datum.radius_grid.hi!=500000000)return false;
 in.height_mm=-1;
 if(!E::solve(in,below)||!E::validate(in,below)||
 below.height_layer!=E::LAYER::SUBTERRA||below.radius_grid.lo!=499999999||
 below.radius_grid.hi!=500000000||below.z.lo>datum.z.lo)return false;
 in.height_mm=1;
 if(!E::solve(in,above)||above.height_layer!=E::LAYER::ABOVE_DATUM||
 above.radius_grid.lo!=500000000||above.radius_grid.hi!=500000001||
 above.z.hi<datum.z.hi)return false;
 in.height_mm=-6371000000LL;
 if(!E::solve(in,below)||below.radius_grid.lo!=493629000||
 below.radius_grid.hi!=493629000)return false;
 in.height_mm=6371000000LL;
 if(!E::solve(in,above)||above.radius_grid.lo!=506371000)return false;
 in.height_mm=-6371000000LL;in.branch=J::BRANCH::NEGATIVE;
 if(!E::solve(in,above)||above.z.lo!=-below.z.hi||above.z.hi!=-below.z.lo)return false;
 auto wrong=in;wrong.datum_id++;
 if(E::validate(wrong,above))return false;
 wrong=in;wrong.height_mm=0;if(E::validate(wrong,above))return false;
 wrong=in;wrong.millimetres_per_tick=0;if(E::solve(wrong,above))return false;
 wrong=in;wrong.height_mm=(-9223372036854775807LL-1);
 if(E::magnitude(wrong.height_mm)!=9223372036854775808ULL||E::solve(wrong,above))return false;
 wrong.height_mm=9223372036854775807LL;if(E::solve(wrong,above))return false;
 B::ARCHIVE a{99,0,0,0};B::EVENT e{99,1,1,B::MAGIC::PRECISION,B::CHOICE::ACCEPT};
 B::WITNESS w[5]{};N::ELEVATION_RECORD rec{};
 if(N::annotate_elevation(a,e,w,in,rec)!=B::STATUS::HOLD)return false;
 for(auto& witness:w)witness.present=true;
 if(N::annotate_elevation(a,e,w,in,rec)!=B::STATUS::STORY_EVENT||
 !N::validate_elevation(in,rec)||rec.geometry.input.height_mm!=-6371000000LL||
 rec.after.events!=1||a.events!=0)return false;
 e.choice=B::CHOICE::WITHDRAW;
 if(N::annotate_elevation(a,e,w,in,rec)!=B::STATUS::HOLD||rec.after.events!=1)return false;
 return true;
}
static_assert(elevation_fixture());
int main(){
 if(!fixtures()||!elevation_fixture())return 1;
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
