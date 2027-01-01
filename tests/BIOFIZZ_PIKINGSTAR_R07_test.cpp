// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_R07.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PIKINGSTAR_R07;namespace D=P::D;using S=P::Status;using O=D::Op;
int main(){
 P::A::Scope scope{7,8,9,3};P::P::Journal j(scope);
 D::Context c{7,8,9,D::Kind::SCALAR,D::Policy::AUTO};D::Ratio out{};P::P::Observation o{};
 P::Digest source{},build{},none{};source.bytes[0]=1;build.bytes[0]=2;
 if(j.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=S::PASS)return 1;
 P::Manifest a{},b{};P::Wire w{};P::Digest root{},next{};
 if(P::prepare(j,scope,1,1800000000,source,build,nullptr,none,a)!=S::PASS||!P::encode(a,w,root))return 2;
 for(unsigned i=0;i<P::wire_size;++i)if(P::scan(w.byte,i,a,root)!=P::Scan::PARTIAL)return 3;
 P::Resume r{};
 if(P::resume(j,a,w.byte,P::wire_size,root,r)!=S::PASS||r.next_ticket!=10||r.remaining!=2)return 4;
 auto bad=w;bad.byte[12]^=1;
 if(P::scan(bad.byte,P::wire_size,a,root)!=P::Scan::REJECTED)return 5;
 ++c.ticket;c.policy=D::Policy::INDUCE_JIE;o.mode=P::P::Mode::SIMULATED;o.present=1;
 if(j.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=S::HOLD)return 6;
 if(P::prepare(j,scope,2,1800000001,source,build,&a,none,b)!=S::REJECTED||
 P::prepare(j,scope,2,1799999999,source,build,&a,root,b)!=S::REJECTED||
 P::prepare(j,scope,2,1800000001,source,build,&a,root,b)!=S::PASS||!P::encode(b,w,next))return 7;
 if(P::resume(j,b,w.byte,P::wire_size,root,r)!=S::REJECTED||
 P::resume(j,b,w.byte,P::wire_size,next,r)!=S::PASS||r.next_ticket!=11||r.remaining!=1)return 8;
 P::P::Journal changed(scope);c.ticket=9;c.policy=D::Policy::AUTO;o={};
 if(changed.execute(c,O::ADD,{1,1},{1,1},o,out).decision!=S::PASS)return 9;
 ++c.ticket;if(changed.execute(c,O::ADD,{1,1},{1,1},o,out).decision!=S::PASS)return 10;
 return P::prepare(changed,scope,2,1800000001,source,build,&a,root,b)==S::REJECTED?0:11;
}
