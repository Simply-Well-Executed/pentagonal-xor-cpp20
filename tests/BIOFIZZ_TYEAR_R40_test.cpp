// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_ARRI_XX_R40.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R40;namespace T=X::T;namespace D=X::D;namespace R=T::R;namespace J=T::J;
using S=D::Status;using O=D::Op;
constexpr bool same(D::Ratio a,D::Ratio b){return a.n==b.n&&a.d==b.d;}
constexpr bool plan(){
 D::Context c{7,8,9,D::Kind::QUICKDRAW,D::Policy::AUTO};
 T::Quickdraw a{},b{};if(T::quickdraw(c,{5,1},a)!=S::PASS||!same(a.value,{30,1})||a.routes.dagger!=6||a.routes.jie)return false;
 c.policy=D::Policy::INDUCE_JIE;
 if(T::quickdraw(c,{5,1},b)!=S::PASS||!same(a.value,b.value)||!same(a.polynomial,b.polynomial)||b.routes.jie!=6||b.routes.dagger)return false;
 auto stale=c;stale.ticket=~0ULL;
 if(T::quickdraw(stale,{5,1},b)!=S::REJECTED||!same(b.value,{30,1}))return false;
 D::T::Program p{};p.count=3;p.inputs=2;p.node[0]={O::INPUT,0,0,{}};p.node[1]={O::INPUT,1,0,{}};p.node[2]={O::ADD,0,1,{}};
 R::RATIONAL<3> in[2]{},out{};T::Counts k{};
 if(R::make(false,~0ULL,1,in[0])!=R::STATE::EXACT||R::make(false,1,1,in[1])!=R::STATE::EXACT)return false;
 c.policy=D::Policy::AUTO;
 if(T::eval(c,p,in,2,out,k)!=S::PASS||out.numerator.limb[2]!=1||out.numerator.limb[0]||out.numerator.limb[1]||k.jie!=1)return false;
 p.node[2].a=2;if(T::eval(c,p,in,2,out,k)!=S::REJECTED||out.numerator.limb[2]!=1||k.jie!=1)return false;
 return true;
}
constexpr bool vectors(){
 D::Context c{7,8,9,D::Kind::VECTORLONGA,D::Policy::AUTO};
 T::V::Six s{7,8,9,{{1,1},{2,1},{3,1},{4,1},{5,1},{6,1}}};T::SixView w{};
 if(T::six(c,s,{{2,0,4}},w)!=S::PASS||w.routes.dagger!=6||w.lane[5].n!=6||w.original.selected.value.n.x[0]!=3)return false;
 T::V::Operand a{7,8,9,{{{1,2,3}},2}},b{10,8,9,{{{4,5,6}},3}};T::Cross cross{};
 if(T::cross(c,a,b,cross)!=S::PASS||!same(cross.axis[0],{-1,2})||!same(cross.axis[1],{1,1})||
 !same(cross.axis[2],{-1,2})||cross.routes.dagger!=9)return false;
 b.unit++;return T::cross(c,a,b,cross)==S::REJECTED&&same(cross.axis[1],{1,1});
}
static_assert(plan());static_assert(vectors());
int main(){
 if(!plan()||!vectors())return 1;
 using M=X::M;
 M::B::Map m{};if(!M::B::initialize(7,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(M::B::children(m,i,1,-1)!=X::Result::PASS)return 3;
 M::D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<M::I>(i)-31};
 X::X::X::X::Request base{{{31789,10000},{355,113},{22,7}},{{1,2},{1,3},{1,4}},5,7,215};
 X::Request req{};req.prior.clocks={{{0,12,1},{4,12,2},{8,12,-1}},12};req.prior.step=3;
 req.prior.view=X::A::View::CHAOSSEUM;req.prior.arena={7,8,9,4096};req.prior.from={0,1};req.prior.to={1,2};
 req.route={7,9,100,D::Kind::QUICKDRAW,D::Policy::AUTO};req.quickdraw_ratio={100149,13908};
 X::P::Settings settings{};X::Preview p{};
 if(X::preview(m,s,q,{7,8,8},{7,10,20,{0,0,0}},false,false,settings,{1,7,3,4},base,{0,1,12,12},3,req,p)!=X::Result::PASS||
 p.baseline.count!=64||!same(p.integral[0],{4,5})||p.integral_routes.dagger!=5||p.native_accepted||p.publish_authorized)return 4;
 req.route.policy=D::Policy::INDUCE_JIE;X::Preview forced{};
 if(X::preview(m,s,q,{7,8,8},{7,10,20,{0,0,0}},false,false,settings,{1,7,3,4},base,{0,1,12,12},3,req,forced)!=X::Result::PASS||
 forced.integral_routes.jie!=5||!same(forced.quickdraw.value,p.quickdraw.value))return 5;
 return 0;
}
