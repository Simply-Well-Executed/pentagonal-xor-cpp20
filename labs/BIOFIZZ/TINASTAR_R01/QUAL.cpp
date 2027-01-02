/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_TINASTAR_R01.hpp"
namespace T=GLONASS::BIOFIZZ::TINASTAR_R01;
namespace B=T::B;
namespace P=T::P;
constexpr bool negative(){
 T::SOURCE a{{1,2,3,4,5},T::FORM::TAN,T::SLOT::Y,270};
 P::FRAME f{},g{},raw{};T::VALUE v{};
 T::L q=99;
 if(!T::forward(B::MODE::GOLDEN,a,v)||!T::emit(B::MODE::GOLDEN,a,f)||
    T::inverse(v,q)!=T::STATUS::POLE||q!=99)return false;
 auto bad=v;bad.branch=B::BRANCH::NONE;
 if(T::recover_angle(bad,q)!=T::STATUS::HOLD||q!=99)return false;
 bad=v;bad.v.n=1;
 if(T::recover_angle(bad,q)!=T::STATUS::HOLD||q!=99)return false;
 bad=v;bad.winding=5;
 if(T::recover_angle(bad,q)!=T::STATUS::HOLD||q!=99)return false;
 auto other=a;other.q=90;
 if(T::ping(other,f,q)!=T::STATUS::CONTRADICTED||q!=99)return false;
 other=a;other.A.session++;
 if(T::ping(other,f,q)!=T::STATUS::CONTRADICTED||q!=99)return false;
 g=f;g.data[0]^=1;
 if(T::ping(a,g,q)!=T::STATUS::CONTRADICTED||q!=99)return false;
 if(!P::transform(f,raw)||T::ping(a,raw,q)!=T::STATUS::CONTRADICTED)return false;
 T::put(raw,0,1); // historical incompatible payload format
 if(T::unpack(raw,bad))return false;
 g=f;other=a;other.q=1441;
 if(T::emit(B::MODE::GOLDEN,other,g)||!P::same(f,g))return false;
 other=a;other.q=-1441;
 if(T::emit(B::MODE::GOLDEN,other,g)||!P::same(f,g))return false;
 if(T::emit(static_cast<B::MODE>(2),a,g)||!P::same(f,g))return false;
 a.form=T::FORM::SQUARE;a.q=48;
 if(!T::forward(B::MODE::GOLDEN,a,v))return false;
 v.branch=B::BRANCH::NONE;
 if(T::inverse(v,q)!=T::STATUS::HOLD||q!=99)return false;
 a.form=T::FORM::FGH;
 if(!T::emit(B::MODE::GOLDEN,a,f))return false;
 a.slot=T::SLOT::Z;
 return T::ping(a,f,q)==T::STATUS::CONTRADICTED&&q==99;
}
int main(){
 unsigned rational=0,finite=0,poles=0,sub=0;
 for(unsigned form=0;form<12;++form)for(unsigned slot=0;slot<(form==10||form==11?2u:1u);++slot)
 for(T::L q=-256;q<=256;++q){
  const T::SOURCE a{{1,2,3,4,5},static_cast<T::FORM>(form),static_cast<T::SLOT>(slot),q};
  P::FRAME g{},v{};T::L recovered=9999;
  if(!T::emit(B::MODE::GOLDEN,a,g)||!T::emit(B::MODE::VAMPIRE,a,v)||!P::same(g,v)||
     T::ping(a,v,recovered)!=T::STATUS::PASS||recovered!=q)return 1;
  ++rational;
 }
 for(T::L q=-1440;q<=1440;++q){
  const T::SOURCE a{{1,2,3,4,5},T::FORM::TAN,T::SLOT::Y,q};
  P::FRAME g{},v{};T::VALUE f{};T::L recovered=9999;
  if(!T::emit(B::MODE::GOLDEN,a,g)||!T::emit(B::MODE::VAMPIRE,a,v)||!P::same(g,v)||
     !T::forward(B::MODE::GOLDEN,a,f))return 2;
  const auto status=T::ping(a,v,recovered);
  if(recovered!=q)return 3;
  if((q-90)%180==0){
   recovered=9999;
   if(status!=T::STATUS::ANGLE_ONLY||T::inverse(f,recovered)!=T::STATUS::POLE||
      recovered!=9999)return 4;
   ++poles;
  }else{
   if(status!=T::STATUS::PASS||T::inverse(f,recovered)!=T::STATUS::PASS||recovered!=q)return 5;
   ++finite;
  }
 }
 for(T::L q=-256;q<=256;++q){
  const T::SOURCE a{{1,2,3,4,5},T::FORM::FGH,T::SLOT::Y,q};
  T::SUBSTITUTION g{},v{};
  if(!T::substitute(B::MODE::GOLDEN,a,g)||!T::substitute(B::MODE::VAMPIRE,a,v)||
     !T::same(g,v)||g.derivative_y!=g.derivative_z||
     g.primitive_y-g.primitive_z!=9*256*256)return 6;
  ++sub;
 }
 return rational==7182&&finite==2865&&poles==16&&sub==513&&negative()&&
        T::fixture()&&T::RELEASE_HOLD?0:7;
}
