#pragma once
// SPDX-License-Identifier: 0BSD
#include "APPLICATION_R09.hpp"
#include "NATIVE_CUSTODY_R07.hpp"
#include "CHAIN_R08.hpp"
#include <string.h>
namespace milletstoned::lot20 {
namespace M=lot18;
// Canonical request/result digest, binary64 bit representation on native MSVC.
// Receipt test digest in this fixture binds candidate, not actual CTest logs.
inline bool candidate_digest(const Request& r,const Published& p,M::H::Digest& out){
 static_assert(sizeof(double)==8);
 M::B bytes[176]{};
 const double values[]={r.a,r.b,r.theta,p.calculus.distance.lo,p.calculus.distance.hi,p.calculus.first.lo,p.calculus.first.hi,p.calculus.second.lo,p.calculus.second.hi};
 for(unsigned i=0;i<9;++i){M::U bits=0;memcpy(&bits,&values[i],8);M::put(bytes+8*i,bits);}
 const M::U words[]={p.revision,static_cast<M::U>(r.squared.n),static_cast<M::U>(r.squared.d),static_cast<M::U>(r.economic),static_cast<M::U>(r.water),static_cast<M::U>(r.yin),static_cast<M::U>(r.yang),static_cast<M::U>(p.yin.n),static_cast<M::U>(p.yin.d),static_cast<M::U>(p.yang.n),static_cast<M::U>(p.yang.d),32,0x4d4c543039ULL};
 for(unsigned i=0;i<13;++i)M::put(bytes+72+8*i,words[i]);
 return M::hash(bytes,176,out);
}
inline bool prepare(const Request& r,const Published& prior,const M::Evidence& expected,Published& out){
 Published next=prior;M::H::Digest d{};
 if(!leronz_equadox::application(r,next)||next.revision!=expected.sequence||!M::valid(expected)||!candidate_digest(r,next,d)||!M::H::equal(d,expected.tests))return false;
 out=next;return true;
}
inline bool publish_transaction(const wchar_t* dir,const Request& r,const M::Evidence* previous,const M::Evidence& expected,Published& out){
 Published next{};if(!prepare(r,out,expected,next))return false;
 if((previous&&previous->sequence!=out.revision)||(!previous&&out.revision!=0))return false;
 if(M::publish(dir,previous,expected)!=M::Publication::observed)return false;
 out=next;return true;
}
// Read-only recovery of a candidate, never a previous flush acknowledgement.
inline bool recover_candidate(const M::B* bytes,unsigned length,const Request& r,const M::Evidence& previous,const M::Evidence& expected,Published& out){
 if(previous.sequence!=out.revision||!M::linked(previous,expected)||M::scan(bytes,length,expected)!=M::Recovery::verified)return false;
 Published next{};if(!prepare(r,out,expected,next))return false;
 out=next;return true;
}
}
