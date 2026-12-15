// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PRECISION_EVIDENCE.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::WIRE {
inline constexpr U SCHEMA=0x4243505245430001ULL,BODY=208,SIZE=240;
struct FRAME {H::Byte bytes[SIZE]{};};
constexpr void put(H::Byte* p,U x) noexcept {
 for(unsigned j=0;j<8;++j)p[j]=H::Byte(x>>(8*j));
}
constexpr U get(const H::Byte* p) noexcept {
 U x=0;for(unsigned j=0;j<8;++j)x|=U(p[j])<<(8*j);return x;
}
constexpr bool encode(const RECEIPT& r,FRAME& out) noexcept {
 if(assess(r.context,r.slot,&r)==RESULT::INVALID)return false;
 FRAME f{};put(f.bytes,SCHEMA);
 for(unsigned j=0;j<20;++j){
  f.bytes[8+j]=r.context.commit.bytes[j];
  f.bytes[28+j]=r.context.tree.bytes[j];
 }
 for(unsigned j=0;j<32;++j){
  f.bytes[48+j]=r.context.configuration.bytes[j];
  f.bytes[80+j]=r.context.protocol.bytes[j];
  f.bytes[128+j]=r.slot.executable.bytes[j];
  f.bytes[160+j]=r.log.bytes[j];
 }
 put(f.bytes+112,r.slot.target);put(f.bytes+120,r.slot.pass);
 put(f.bytes+192,U(r.executed));put(f.bytes+200,r.exit_code);
 H::Stream h;H::Digest d{};
 if(!h.update(f.bytes,BODY)||!h.finish(d))return false;
 for(unsigned j=0;j<32;++j)f.bytes[BODY+j]=d.bytes[j];
 out=f;return true;
}
constexpr bool decode(const FRAME& f,RECEIPT& out) noexcept {
 H::Stream h;H::Digest d{},seal{};
 for(unsigned j=0;j<32;++j)seal.bytes[j]=f.bytes[BODY+j];
 if(get(f.bytes)!=SCHEMA||!h.update(f.bytes,BODY)||!h.finish(d)||
 !H::equal(d,seal)||get(f.bytes+192)>1)return false;
 RECEIPT r{};
 for(unsigned j=0;j<20;++j){
  r.context.commit.bytes[j]=f.bytes[8+j];
  r.context.tree.bytes[j]=f.bytes[28+j];
 }
 for(unsigned j=0;j<32;++j){
  r.context.configuration.bytes[j]=f.bytes[48+j];
  r.context.protocol.bytes[j]=f.bytes[80+j];
  r.slot.executable.bytes[j]=f.bytes[128+j];
  r.log.bytes[j]=f.bytes[160+j];
 }
 r.slot.target=get(f.bytes+112);r.slot.pass=get(f.bytes+120);
 r.executed=get(f.bytes+192)!=0;r.exit_code=get(f.bytes+200);
 if(assess(r.context,r.slot,&r)==RESULT::INVALID)return false;
 out=r;return true;
}
}
