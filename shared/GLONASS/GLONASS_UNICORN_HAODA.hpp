// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::HAODA {
using U=unsigned long long;
static_assert(sizeof(U)==8);
inline constexpr unsigned WORDS=512,FACE=5;
struct PAGE {U word[WORDS]{};};
static_assert(sizeof(PAGE)==4096);
struct ID {U route{},revision{};};
struct DIFF {ID base{},next{};U changed[8]{};U delta[WORDS]{};
 U parity[(WORDS+FACE-1)/FACE]{};unsigned count{};};
constexpr U pentagonalXOR(U a,U b,U c,U d,U e) noexcept {return a^b^c^d^e;}
constexpr bool same(ID a,ID b) noexcept {return a.route==b.route&&a.revision==b.revision;}
constexpr bool valid(ID a,ID b) noexcept {
 return a.route&&a.route==b.route&&a.revision&&b.revision>a.revision;
}
constexpr U parity(const DIFF& d,unsigned group) noexcept {
 U w[FACE]{};
 for(unsigned j=0;j<FACE;++j){unsigned i=group*FACE+j;if(i<WORDS)w[j]=d.delta[i];}
 return pentagonalXOR(w[0],w[1],w[2],w[3],w[4]);
}
constexpr bool compare(ID base,ID next,const PAGE& old,const PAGE& target,DIFF& out) noexcept {
 if(!valid(base,next))return false;
 DIFF d{};d.base=base;d.next=next;
 for(unsigned i=0;i<WORDS;++i){
  U x=old.word[i]^target.word[i];d.delta[i]=x;
  if(x){d.changed[i/64]|=U{1}<<(i%64);++d.count;}
 }
 for(unsigned i=0;i<(WORDS+FACE-1)/FACE;++i)d.parity[i]=parity(d,i);
 out=d;return true;
}
constexpr bool inflate(ID actual,ID expected,const PAGE& baseline,const DIFF& d,PAGE& out) noexcept {
 if(!valid(d.base,d.next)||!same(actual,d.base)||!same(expected,d.next))return false;
 unsigned count=0;
 for(unsigned i=0;i<WORDS;++i){
  bool marked=((d.changed[i/64]>>(i%64))&1)!=0;
  if(marked!=(d.delta[i]!=0))return false;
  if(marked)++count;
 }
 if(count!=d.count)return false;
 for(unsigned i=0;i<(WORDS+FACE-1)/FACE;++i)if(d.parity[i]!=parity(d,i))return false;
 PAGE p{};
 for(unsigned i=0;i<WORDS;++i)p.word[i]=baseline.word[i]^d.delta[i];
 out=p;return true;
}
constexpr bool equal(const PAGE& a,const PAGE& b) noexcept {
 for(unsigned i=0;i<WORDS;++i)if(a.word[i]!=b.word[i])return false;
 return true;
}
// Five-word parity is a witness, not encryption or authentication.
// Two compensating errors can evade it. Independently verify payload
// and baseline custody before release. This is a dense staging record,
// not yet a compressed wire format. Final group has two words + three zeros.
constexpr bool regression() noexcept {
 PAGE a{},b{},o{};a.word[0]=7;b=a;b.word[0]=3;b.word[511]=~U{0};
 DIFF d{};ID x{1,1},y{1,2};
 if(!compare(x,y,a,b,d)||d.count!=2||!inflate(x,y,a,d,o)||!equal(o,b))return false;
 if(inflate({2,1},y,a,d,o)||!equal(o,b))return false;
 d.delta[511]^=1;
 if(inflate(x,y,a,d,o)||!equal(o,b))return false;
 return compare(x,y,a,a,d)&&d.count==0&&inflate(x,y,a,d,o)&&equal(o,a);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,WIRE_QUALIFIED=false,RELEASE_HOLD=true;
}
