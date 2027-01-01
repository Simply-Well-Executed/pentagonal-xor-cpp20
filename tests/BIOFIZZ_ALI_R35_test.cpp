/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_ARRI_XX_R35.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R35;namespace A=X::A;namespace C=X::C;namespace M=X::M;
constexpr bool basic() noexcept {
 A::Request q{{{0,12,1},{4,12,1},{8,12,1}},12};
 A::ALI f{},r{};if(A::evaluate(7,q,3,A::View::ALI,f)!=C::Status::PASS||!f.common_rate||!f.third_spacing)return false;
 q.lane[1].advance=2;
 if(A::evaluate(7,q,3,A::View::CHAOSSEUM,f)!=C::Status::PASS||f.common_rate||f.third_spacing||f.bitt.source!=7)return false;
 if(A::evaluate(7,q,9,A::View::ANTI_UZUMAKI,r)!=C::Status::PASS)return false;
 for(unsigned i=0;i<3;++i)if(f.lane[i].numerator!=r.lane[2-i].numerator||
 f.lane[i].role!=r.lane[2-i].role||r.lane[2-i].source_tick!=3)return false;
 A::Integral a{},b{};if(A::integrate({0,1},{1,2},a)!=C::Status::PASS||
 !C::same(a.cosine,{4,5})||!C::same(a.sine,{2,5})||!C::same(a.tan_second,{16,9})||
 !C::same(a.cos_second,{-4,5})||!C::same(a.sin_second,{-2,5})||
 A::integrate({1,2},{0,1},b)!=C::Status::PASS||b.tangent.lo!=-a.tangent.hi||b.tangent.hi!=-a.tangent.lo||
 A::integrate({0,1},{1,1},b)!=C::Status::REJECTED)return false;
 const A::Arena arena{7,8,9,4096},moved{7,8,10,8192};
 for(unsigned i=1;i<=64;++i){A::Location x{},y{};C::Identity id{7,i,i==64},back{};
  if(!A::locate(arena,id,x)||!A::locate(moved,id,y)||x.vec.offset!=y.vec.offset||
   x.address+4096!=y.address||!A::recover(arena,x.address,back)||back.local!=i||
   A::recover(arena,x.address+1,back))return false;}
 return !A::valid({7,8,9,A::G::BANK-4096})&&!A::valid({7,8,9,1});
}
static_assert(basic());
int main(){
 if(!basic())return 1;
 M::B::Map m{};if(!M::B::initialize(7,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(M::B::children(m,i,1,-1)!=X::Result::PASS)return 3;
 M::D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<M::I>(i)-31};
 X::X::X::Request base{{{31789,10000},{355,113},{22,7}},{{1,2},{1,3},{1,4}},5,7,215};
 X::Request req{};req.clocks={{{0,12,1},{4,12,2},{8,12,-1}},12};req.step=3;
 req.view=A::View::CHAOSSEUM;req.arena={7,8,9,4096};req.from={0,1};req.to={1,2};
 X::P::Settings settings{};X::Preview p{};
 if(X::preview(m,s,q,{7,8,8},{7,10,20,{0,0,0}},false,false,settings,{1,7,3,4},base,{0,1,12,12},3,req,p)!=X::Result::PASS||
 p.count!=64||p.ali.common_rate||p.location[63].vec.local!=64||!p.location[63].retired||
 p.location[0].address!=4096||p.native_accepted||p.publish_authorized)return 4;
 return 0;
}
