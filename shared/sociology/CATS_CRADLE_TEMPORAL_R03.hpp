// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATS_CRADLE_R02.hpp"
#include "../CONCERTO_TEMPORAL.hpp"
#include "../SLACKLINE.hpp"
namespace SWE::sociology::CRADLE_R03 {
namespace C=CRADLE_R02;
namespace X=::GLONASS::CONCERTO::TEMPORAL;
namespace L=::GLONASS::SLACKLINE;
namespace T=::GLONASS::CONCERTO::T;
using U=C::U;
using I=C::I;
// Logical observation adapter only, not a physical oscillator or propulsion law.
// Identity/basis retained in caller records. No UTC or hardware-clock inference.
enum class Status { hold,rejected,incomparable,exact };
inline constexpr U fs_per_ms=1000000000000ULL;
static_assert(T::FS_PER_SECOND==1000*fs_per_ms);
constexpr Status interval(const X::RECORD& a,const X::RECORD& b,int& out) noexcept {
 int order=0;const auto s=X::compare(a,b,order);
 if(s==X::STATUS::HOLD)return Status::hold;
 if(s==X::STATUS::INCOMPARABLE)return Status::incomparable;
 if(s!=X::STATUS::EXACT)return Status::rejected;
 // Same logical object and role, revisions may differ. No identity substitution.
 if(a.identity.source!=b.identity.source||
    a.identity.key.catalog!=b.identity.key.catalog||
    a.identity.key.object!=b.identity.key.object||
    a.identity.key.datum!=b.identity.key.datum)return Status::incomparable;
 const auto lo=order>0?b.elapsed:a.elapsed;
 const auto hi=order>0?a.elapsed:b.elapsed;
 const U seconds=hi.seconds-lo.seconds;
 if(seconds>1)return Status::hold;
 const I fs=I(seconds)*I(T::FS_PER_SECOND)+I(hi.femtoseconds)-I(lo.femtoseconds);
 if(fs<0||fs%I(fs_per_ms))return Status::rejected;
 const I ms=fs/I(fs_per_ms);
 if(ms>1000)return Status::hold;
 out=order>0?-int(ms):int(ms);return Status::exact;
}
constexpr Status advance(C::State old,const X::RECORD& a,const X::RECORD& b,C::State& out) noexcept {
 if(!C::valid(old))return Status::rejected;
 int ms=0;const auto s=interval(a,b,ms);if(s!=Status::exact)return s;
 const auto step=C::tick(old,ms);if(!step.valid)return Status::hold;
 out=step.state;return Status::exact;
}
// SLACKLINE is a distinct contractual duration; never a BPM or ARGON input.
constexpr bool contractual_duration(L::PERIOD p,T::CLOCK& out) noexcept {
 return L::elapsed(p,out);
}
// R02 page schema unchanged. Canonical text witness: 512 words x 16 lowercase
// hex digits, most significant nibble first, no delimiters. Not byte wire format.
inline constexpr unsigned text_size=C::H::WORDS*16;
constexpr char digit(unsigned n) noexcept {return "0123456789abcdef"[n&15u];}
constexpr bool hex_page(const C::H::PAGE& p,char (&out)[text_size+1]) noexcept {
 C::State s{};if(!C::unpack(p,s))return false;
 for(unsigned i=0;i<C::H::WORDS;++i)
  for(unsigned j=0;j<16;++j)out[i*16+j]=digit(unsigned(p.word[i]>>(60-4*j)));
 out[text_size]=0;return true;
}
constexpr bool unhex_page(const char (&in)[text_size+1],C::H::PAGE& out) noexcept {
 if(in[text_size])return false;
 C::H::PAGE p{};
 for(unsigned i=0;i<C::H::WORDS;++i)for(unsigned j=0;j<16;++j){
  const char c=in[i*16+j];unsigned n=0;
  if(c>='0'&&c<='9')n=unsigned(c-'0');
  else if(c>='a'&&c<='f')n=unsigned(c-'a')+10;
  else return false;
  p.word[i]=(p.word[i]<<4)|n;
 }
 C::State s{};if(!C::unpack(p,s))return false;out=p;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,BROWSER_QUALIFIED=false,RELEASE_HOLD=true;
}
