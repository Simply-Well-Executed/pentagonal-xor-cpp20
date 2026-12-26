#pragma once
// SPDX-License-Identifier: 0BSD
#include "../../include/JSTAR_Independent_SHA256.hpp"
namespace milletstoned::lot18 {
namespace H=JSTAR::IndependentSHA256;
using U=H::U64;using B=H::Byte;
inline constexpr unsigned BODY=200,SIZE=232;
struct Wire {B bytes[SIZE]{};};
struct Evidence {
 U sequence{},utc_seconds{},compiler{},target{},fp_control{},probe_mask{},test_mask{};
 B head[40]{};H::Digest previous{},build{},tests{};
};
constexpr void put(B* p,U v){for(unsigned i=0;i<8;++i)p[i]=B(v>>(8*i));}
constexpr U get(const B* p){U v=0;for(unsigned i=0;i<8;++i)v|=U(p[i])<<(8*i);return v;}
constexpr bool hash(const B* p,unsigned n,H::Digest& d){H::Stream s;return s.update(p,n)&&s.finish(d);}
constexpr bool nonzero(H::Digest d){for(auto b:d.bytes)if(b)return true;return false;}
constexpr bool valid(const Evidence& e){
 if(!e.sequence||!e.utc_seconds||!e.compiler||!e.target||e.probe_mask!=31||e.test_mask!=15||!nonzero(e.build)||!nonzero(e.tests))return false;
 for(auto b:e.head)if(!((b>='0'&&b<='9')||(b>='a'&&b<='f')))return false;
 return e.sequence==1?!nonzero(e.previous):nonzero(e.previous);
}
constexpr bool encode(const Evidence& e,Wire& out){
 if(!valid(e))return false;
 Wire w{};const U v[]={0x4d494c4c45540007ULL,e.sequence,e.utc_seconds,e.compiler,e.target,e.fp_control,e.probe_mask};
 for(unsigned i=0;i<7;++i)put(w.bytes+8*i,v[i]);
 put(w.bytes+56,e.test_mask);
 for(unsigned i=0;i<40;++i)w.bytes[64+i]=e.head[i];
 for(unsigned i=0;i<32;++i){w.bytes[104+i]=e.previous.bytes[i];w.bytes[136+i]=e.build.bytes[i];}
 for(unsigned i=0;i<32;++i)w.bytes[168+i]=e.tests.bytes[i];
 H::Digest d{};if(!hash(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];
 out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr bool decode(const Wire& w,Evidence& out){
 Evidence e{};e.sequence=get(w.bytes+8);e.utc_seconds=get(w.bytes+16);e.compiler=get(w.bytes+24);e.target=get(w.bytes+32);e.fp_control=get(w.bytes+40);e.probe_mask=get(w.bytes+48);e.test_mask=get(w.bytes+56);
 for(unsigned i=0;i<40;++i)e.head[i]=w.bytes[64+i];
 for(unsigned i=0;i<32;++i){e.previous.bytes[i]=w.bytes[104+i];e.build.bytes[i]=w.bytes[136+i];e.tests.bytes[i]=w.bytes[168+i];}
 Wire canonical{};if(!encode(e,canonical)||!same(w,canonical))return false;
 out=e;return true;
}
constexpr H::Digest seal(const Wire& w){H::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
inline constexpr bool RELEASE_HOLD=true;
}
