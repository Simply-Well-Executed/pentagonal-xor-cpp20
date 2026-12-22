#pragma once
// SPDX-License-Identifier: 0BSD
#include "GAS_PROPAGATION_CUSTODY_R30.hpp"
namespace milletstoned::lot41::aux_custody {
namespace P=lot41::custody;namespace C=lot32::custody;namespace M=lot18;
using P::Cursor;using P::Reader;
// Separate typed evidence, never an alteration of the R30 gas wire or room.
// Two distinct tags, fixed 128-byte body plus digest; unused ratios zero/one.
enum class Kind:U { sigmoid=0x5349470000000030ULL,inflation=0x494e460000000030ULL };
inline constexpr unsigned BODY=128,SIZE=160;
struct Wire{M::B bytes[SIZE]{};};
struct Record{Kind kind{};U identity{};C::Digest source{};Ratio fields[5]{};};
constexpr bool valid(const Record& r){
 if(!r.identity||!M::nonzero(r.source))return false;
 if(r.kind==Kind::sigmoid){
  Ratio y{};if(!sigmoid(r.fields[0],y)||!sigmoid_witness(r.fields[0],r.fields[1])||!O::equal(y,r.fields[1]))return false;
  for(unsigned i=2;i<5;++i)if(!O::equal(r.fields[i],{0,1}))return false;
  return true;
 }
 if(r.kind==Kind::inflation)return inflation_witness({r.fields[0],r.fields[1],r.fields[2],r.fields[3],r.fields[4]});
 return false;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr bool encode(const Record& r,Wire& out){
 if(!valid(r))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};
 if(!c.word(static_cast<U>(r.kind))||!c.word(r.identity))return false;
 for(unsigned i=0;i<32;++i)w.bytes[16+i]=r.source.bytes[i];
 c.off=48;for(auto v:r.fields)if(!c.ratio(v))return false;
 C::Digest d{};if(c.off!=BODY||!C::dual(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];
 out=w;return true;
}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{},stored{};for(unsigned i=0;i<32;++i)stored.bytes[i]=w.bytes[BODY+i];
 if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,stored))return false;
 Reader c{w.bytes,0,BODY};Record r{};U tag{};
 if(!c.word(tag)||!c.word(r.identity))return false;
 r.kind=static_cast<Kind>(tag);
 for(unsigned i=0;i<32;++i)r.source.bytes[i]=w.bytes[16+i];
 c.off=48;for(auto& v:r.fields)if(!c.ratio(v))return false;
 Wire canonical{};if(c.off!=BODY||!encode(r,canonical)||!same(w,canonical))return false;
 out=r;return true;
}
constexpr C::Recovery recover(const Wire& expected,const M::B* p,unsigned n,Record& out){
 Record z{};if(n>SIZE||(!p&&n)||!decode(expected,z))return C::Recovery::invalid;
 for(unsigned i=0;i<n;++i)if(p[i]!=expected.bytes[i])return C::Recovery::invalid;
 if(n!=SIZE)return C::Recovery::partial;out=z;return C::Recovery::verified;
}
// Source digest must be authenticated externally; this is integrity, not identity proof.
inline constexpr bool RELEASE_HOLD=true;
}
