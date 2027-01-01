/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_ARRI_XX_R33.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R33;namespace C=X::C;namespace M=X::M;namespace P=X::P;namespace R=X::R;using S=C::Status;
constexpr bool basic() noexcept {
 C::PiArrangement p{};C::JigArrangement j{};C::Ratio r{};C::Interval ln{};
 for(unsigned k=0;k<6;++k)for(unsigned mask=0;mask<8;++mask)
  if(C::pi_arrange(C::pi_seed,k,mask,p)!=S::PASS||p.evidence.passed!=5)return false;
 for(unsigned k=0;k<216;++k)if(C::jig_arrange(k,j)!=S::PASS)return false;
 if(C::natural_log({2,1},ln)!=S::PASS||ln.lo>693147180||ln.hi<693147181)return false;
 if(C::natural_log({1,2},ln)!=S::PASS||ln.lo>-693147181||ln.hi<-693147180)return false;
 if(C::fraction(2,2,r)!=S::PASS||!C::same(r,{2,1})||C::fraction(2,3,r)!=S::HOLD)return false;
 C::TrigWitness t{};
 if(C::trig(C::Family::FAST,C::Mode::VAMPIRE,false,{1,2},t)!=S::PASS||!C::same(t.value,{200,27}))return false;
 if(C::trig(C::Family::FAST,C::Mode::GOLDEN,false,{1,1},t)!=S::HOLD)return false;
 for(unsigned i=0;i<64;++i){C::Address a{};unsigned v=64;
  if(!C::decode(i,a)||!C::encode(a,v)||v!=i)return false;}
 return true;
}
static_assert(basic());
int main(){
 if(!basic())return 1;
 M::B::Map m{};if(!M::B::initialize(7,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(M::B::children(m,i,1,-1)!=X::Result::PASS)return 3;
 M::D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<M::I>(i)-31};
 X::Request req{{{31789,10000},{355,113},{22,7}},{{1,2},{1,3},{1,4}},5,7,215};
 X::Preview p{};P::Settings settings{};
 if(X::preview(m,s,q,{7,8,8},{7,10,20,{0,0,0}},false,false,settings,{1,7,3,4},req,p)!=X::Result::PASS||
 p.active!=63||p.retired!=1||p.custody!=64||p.publish_authorized)return 4;
 for(unsigned i=0;i<64;++i){unsigned index=64;C::Overlay a{},b{};C::Identity back{};
  const auto id=p.member[i].id;
  if(!C::encode(p.member[i].address,index)||index!=i||id.local!=i+1||id.retired!=(i==63)||
   !C::encapsulate(id,1,100,a)||!C::encapsulate(id,2,200,b)||
   C::decapsulate(a,2,100,back)||!C::decapsulate(b,2,200,back)||back.local!=id.local||back.source!=id.source)return 5;}
 return 0;
}
