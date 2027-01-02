// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_DURABLE_PREFIX.hpp"
#include "GLONASS_EVIDENCE_QUALIFICATION.hpp"
namespace GLONASS::PUBLICATION_QUALIFICATION {
namespace W=UNICORN::DURABLE_PREFIX;
namespace F=W::F;
namespace E=EVIDENCE_QUALIFICATION;
namespace D=E::D;
using U=W::U;
inline constexpr bool NATIVE_QUALIFIED=false,AUTHENTICATED=false,DURABLE_ATOMIC=false,RELEASE_HOLD=true;
// Model-only bridge: no signature verification or native write authorization.
// Exact successor sequence, same source/session/route, current evidence.
inline W::RESULT append(W::STORE& store,W::CUSTODY custody,const W::STATE& baseline,
 W::STATE& live,F::ID id,U transaction,const F::FRAME& frame,
 const D::CLAIM (&claims)[5],W::CUT cut) noexcept {
 if(id.source!=custody.writer||id.session!=custody.generation||id.route!=custody.route||
 !E::eligible(id,transaction,claims))return W::RESULT::REJECTED;
 F::H::PAGE staged{};
 if(!F::decode(frame.data,frame.size,id,live.page,staged))return W::RESULT::REJECTED;
 return W::append(store,custody,baseline,live,
 {id.source,id.session,id.route,id.base,id.next,id.sequence,transaction},staged,cut);
}
// Independent arithmetic oracle for header and raw page bytes only.
constexpr unsigned char byte_at(U v,unsigned i) noexcept {
 for(unsigned j=0;j<i;++j)v/=256;
 return static_cast<unsigned char>(v%256);
}
constexpr bool raw_oracle(F::ID id,const F::H::PAGE& page,const F::FRAME& f) noexcept {
 if(f.size!=4152||f.data[0]!=1||f.data[1]!=2||f.data[2]||f.data[3])return false;
 const U fields[]={id.source,id.session,id.route,id.base,id.next,id.sequence};
 for(unsigned i=0;i<4;++i)if(f.data[4+i]!=byte_at(4096,i))return false;
 for(unsigned i=0;i<6;++i)for(unsigned j=0;j<8;++j)
  if(f.data[8+8*i+j]!=byte_at(fields[i],j))return false;
 for(unsigned i=0;i<512;++i)for(unsigned j=0;j<8;++j)
  if(f.data[56+8*i+j]!=byte_at(page.word[i],j))return false;
 return true;
}
inline bool regression() noexcept {
 W::CUSTODY c{1,2,9};W::STATE base{1,0,0,{}};
 F::ID id{1,2,9,1,2,1};F::H::PAGE target{};
 for(unsigned i=0;i<512;++i)target.word[i]=~U{0}-i;
 F::FRAME f{};if(!F::encode(id,base.page,target,f)||!raw_oracle(id,target,f))return false;
 D::CLAIM claims[5]{};
 for(unsigned i=0;i<5;++i)claims[i]={static_cast<D::GATE>(i),id,7,i+1,D::STATE::ACCEPTED};
 for(unsigned cut=0;cut<4;++cut){
  W::STORE store;auto live=base;W::REPORT r{};
  if(append(store,c,base,live,id,8,f,claims,W::CUT::NONE)!=W::RESULT::REJECTED||store.count())return false;
  const auto status=append(store,c,base,live,id,7,f,claims,static_cast<W::CUT>(cut));
  if(status!=(cut?W::RESULT::RECOVERY_REQUIRED:W::RESULT::ACKNOWLEDGED)||
   !W::recover(store,c,base,r)||r.invalid_tail||r.prefix!=(cut==1?0:1))return false;
  if(cut==1){if(live.revision!=1||r.state.revision!=1)return false;continue;}
  if(r.state.revision!=2||r.state.sequence!=1||r.state.transaction!=7||
   !F::H::equal(r.state.page,target)||live.revision!=(cut?1:2))return false;
  live=r.state;
  if(append(store,c,base,live,id,7,f,claims,W::CUT::NONE)!=W::RESULT::REJECTED||store.count()!=1)return false;
  if(!store.tear(0,W::HEADER)||!W::recover(store,c,base,r)||!r.invalid_tail||r.prefix||r.state.revision!=1)return false;
 }
 return true;
}
}
