/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_COORDINATION_R01.hpp"
namespace {
namespace C=SWE::BIOFIZZ::COORDINATION_R01;
namespace M=C::M;namespace O=C::O;
using W=M::W;using U=M::U;
constexpr bool ratio(M::Ratio a,W n,W d) noexcept {return a.n==n&&a.d==d;}
constexpr bool exact(M::Exact a,W s,M::Form f) noexcept {return a.sign==s&&a.form==f;}
constexpr bool angles() noexcept {
 using F=M::Form;
 constexpr W sine_sign[16]={0,1,1,1,1,1,1,1,0,-1,-1,-1,-1,-1,-1,-1};
 constexpr F sine_form[16]={F::zero,F::small,F::root2_half,F::large,F::one,F::large,F::root2_half,F::small,
 F::zero,F::small,F::root2_half,F::large,F::one,F::large,F::root2_half,F::small};
 constexpr W tan_sign[8]={0,1,1,1,0,-1,-1,-1};
 constexpr F tan_form[8]={F::zero,F::root2_minus_one,F::one,F::root2_plus_one,
 F::zero,F::root2_plus_one,F::one,F::root2_minus_one};
 M::HalfAngle h{};M::Harmonics t{};
 for(W q=-32LL;q<=32LL;++q){
  const W k=(q+32LL)%16LL,j=(k+4LL)%16LL,m=k%8LL;
  if(!M::half_angle(q,h)||h.source_quarts!=q||!ratio(h.angle.source,q,2LL)||
     !exact(h.sine,sine_sign[k],sine_form[k])||!exact(h.cosine,sine_sign[j],sine_form[j])||
     h.pole!=(m==4LL)||!exact(h.tangent,tan_sign[m],tan_form[m]))return false;
  if(!M::harmonics(q,t)||t.source_quarts!=q)return false;
  // On integer QUART, 2 and 6 cancel for odd q; for even q they coincide.
  // Independently sum the original integer-quart vectors using half-grid table at 2*n*q.
  W su=0LL,sr=0LL,cu=0LL,cr=0LL;constexpr W n[3]={2LL,9LL,6LL};
  for(U i=0ULL;i<3ULL;++i){
   const W a=(2LL*n[i]*k)%16LL,b=(a+4LL)%16LL;
   if(sine_form[a]==F::one)su+=sine_sign[a];if(sine_form[a]==F::root2_half)sr+=sine_sign[a];
   if(sine_form[b]==F::one)cu+=sine_sign[b];if(sine_form[b]==F::root2_half)cr+=sine_sign[b];
  }
  if(t.sine.unit!=su||t.sine.root2_half!=sr||t.cosine.unit!=cu||t.cosine.root2_half!=cr||
     t.denominator_zero!=(cu==0LL&&cr==0LL)||t.numerator_zero!=(su==0LL&&sr==0LL))return false;
 }
 if(!M::harmonics(1LL,t)||t.sine.unit||t.cosine.unit||t.sine.root2_half!=1LL||t.cosine.root2_half!=1LL)return false;
 return !M::half_angle(1000001LL,h)&&h.source_quarts==32LL&&
 !M::harmonics(-1000001LL,t)&&t.source_quarts==1LL;
}
constexpr bool geometry() noexcept {
 M::Triangle t{};M::Cube cube{};C::JigLayout l{};
 if(!M::triangle(M::Jig::standard,40LL,{3LL,4LL,5LL},t)||!ratio(t.adjacent,120LL,5LL)||
 !ratio(t.opposite,160LL,5LL)||!ratio(t.hypotenuse,40LL,1LL))return false;
 if(!M::triangle(M::Jig::slow,40LL,{4LL,3LL,5LL},t)||!ratio(t.adjacent,160LL,5LL)||
 !ratio(t.opposite,120LL,5LL))return false;
 if(!M::triangle(M::Jig::fast,32LL,{4LL,3LL,5LL},t)||!ratio(t.opposite,96LL,4LL)||
 !ratio(t.hypotenuse,160LL,4LL))return false;
 if(M::triangle(M::Jig::fast,32LL,{0LL,5LL,5LL},t)||t.known!=32LL||
 !M::perspective(40LL,cube)||!ratio(cube.edge_squared,1600LL,2LL)||
 !ratio(cube.body_diagonal_squared,4800LL,2LL)||M::perspective(0LL,cube)||cube.face_diagonal!=40LL)return false;
 for(U i=1ULL;i<=3ULL;++i){
  if(!C::jig_layout(M::Jig(i),40LL,{3LL,4LL,5LL},1LL,l)||l.x!=W(i)-2LL||l.y!=l.x*l.x||
     l.shadow.source_quarts!=1LL)return false;
 }
 return !C::jig_layout(M::Jig(4ULL),40LL,{3LL,4LL,5LL},1LL,l)&&l.x==1LL;
}
constexpr bool cones() noexcept {
 M::Cone c{};M::Projection p{};
 const M::PTZ axis{{1LL,0LL,1LL},{0LL,1LL,1LL},{1LL,1LL},5LL};
 for(W x=-5LL;x<=5LL;++x)for(W y=-5LL;y<=5LL;++y)for(W z=-1LL;z<=6LL;++z){
  const W q=x*x+y*y-z*z;
  const bool f=z>0LL&&z<=5LL;
  if(!M::cone({x,y,z},{1LL,1LL},5LL,c)||c.quadratic!=q||c.quartic!=q*q||
     c.forward!=f||c.covered!=(f&&q<=0LL)||!ratio(c.volume_over_pi,125LL,3LL))return false;
  if(!M::project(axis,{x,y,z},p)||p.quadratic!=q||p.depth_n!=z||
     p.covered!=c.covered||p.forward!=f)return false;
 }
 const M::PTZ east{{1LL,0LL,1LL},{1LL,0LL,1LL},{1LL,2LL},10LL};
 if(!M::project(east,{10LL,5LL,0LL},p)||!p.covered||p.quadratic!=0LL||
    !M::project(east,{10LL,6LL,0LL},p)||p.covered)return false;
 const auto seed=p;auto invalid=east;invalid.pan={1LL,1LL,1LL};
 return !M::project(invalid,{1LL,0LL,0LL},p)&&p.quadratic==seed.quadratic&&
 !M::cone({101LL,0LL,0LL},{1LL,1LL},5LL,c)&&c.point.x==5LL;
}
constexpr bool reflections() noexcept {
 M::Reflection w{};
 for(W h=1LL;h<=8LL;++h)for(W r=1LL;r<=5LL;++r)
 for(W d=1LL;d<=5LL;++d)for(W n=1LL-d;n<d;++n){
  const W den=d*d-n*n,num=2LL*h*n*d,absolute=num<0LL?-num:num;
  if(!M::reflect(h,r,{n,d},w)||!ratio(w.offset,num,den)||
     !ratio(w.return_path,h*(d*d+n*n),den)||
     !ratio(w.roundtrip_seconds,2LL*h*d*d,den*M::VACUUM_C)||
     w.spatial_catch!=(absolute<=r*den))return false;
 }
 if(!M::reflect(12LL,9LL,{1LL,3LL},w)||w.jacket!=0LL||!w.spatial_catch||
 !M::reflect(12LL,8LL,{-1LL,3LL},w)||w.spatial_catch)return false;
 return !M::reflect(12LL,9LL,{3LL,3LL},w)&&w.aperture==8LL&&
 !M::reflect(12LL,9LL,{0LL,0LL},w)&&w.aperture==8LL;
}
constexpr C::Request example() noexcept {
 return {1ULL,1ULL,2ULL,{11ULL,12ULL,13ULL,14ULL},
 {{1LL,0LL,1LL},{0LL,1LL,1LL},{1LL,1LL},45LL},
 45LL,2LL,{0LL,1LL},300LL,301LL,true};
}
constexpr bool coordination() noexcept {
 auto in=example();C::Witness w{};
 if(!C::loopback(in,w)||!w.self_loop||!w.modeled_catch||!w.in_time||
 !ratio(w.shadow.roundtrip_seconds,90LL,M::VACUUM_C)||w.stages[2]!=C::Stage::shadow||
 w.teaching[2]!=C::Teaching::catch_stage)return false;
 in.listening=false;if(!C::loopback(in,w)||w.modeled_catch||!w.geometric_catch)return false;
 in.listening=true;in.listen_close_ns=300LL;
 if(!C::loopback(in,w)||w.in_time||w.modeled_catch)return false;
 in=example();in.mirror_slope={1LL,10LL};
 if(!C::loopback(in,w)||w.geometric_catch||w.modeled_catch)return false;
 in=example();in.cast.range=44LL;
 if(!C::loopback(in,w)||w.cast.covered||w.modeled_catch)return false;
 in=example();in.sources[3]=in.sources[0];
 if(C::loopback(in,w)||w.source.cast.range!=44LL)return false;
 in=example();in.catch_endpoint=3ULL;
 if(C::loopback(in,w)||w.source.cast.range!=44LL)return false;
 in=example();in.listen_close_ns=1000001LL;
 return !C::loopback(in,w)&&w.source.cast.range==44LL;
}
// Keep the larger exhaustive corpora in the runtime entry, not one large
// constexpr evaluation that might exceed the compiler's default step budget.
static_assert(geometry());
static_assert(coordination());
constexpr bool sample() noexcept {
 M::HalfAngle h{};M::Harmonics a{};M::Cone c{};M::Reflection r{};
 return M::half_angle(1LL,h)&&h.tangent.form==M::Form::root2_minus_one&&
 M::harmonics(1LL,a)&&a.cosine.root2_half==1LL&&
 M::cone({3LL,4LL,5LL},{1LL,1LL},5LL,c)&&c.quadratic==0LL&&
 M::reflect(12LL,9LL,{1LL,3LL},r)&&r.jacket==0LL&&r.spatial_catch;
}
static_assert(sample());
static_assert(!C::PHYSICAL_CAST&&!C::PHYSICAL_CATCH&&!C::PAYLOAD_AUTHORIZED&&C::RELEASE_HOLD);
}
int main() {
 volatile W run=1LL;
 return run==1LL&&angles()&&geometry()&&cones()&&reflections()&&coordination()?0:1;
}
