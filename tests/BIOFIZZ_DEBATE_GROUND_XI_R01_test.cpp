/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
// Standalone author-side LAB fixture. No production API or durable custody.
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
    (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
namespace SWE::GROUND_XI_R01 {
using U=unsigned long long;
static_assert(sizeof(U)==8 && ~U{0}==0xFFFFFFFFFFFFFFFFULL);
enum class Result {candidate, malformed, binding, replay, missing, time, reserved, content};
struct Token {bool present; U radix,length; char bytes[4];};
constexpr Result decode(const Token& t,U& out) noexcept {
 if(!t.present)return Result::missing;
 if((t.radix!=2ULL&&t.radix!=10ULL)||!t.length||
    t.length>(t.radix==2ULL?4ULL:1ULL))return Result::malformed;
 U v=0;
 for(U i=0;i<t.length;++i){
  const char c=t.bytes[i];
  if(c<'0'||c>'9')return Result::malformed;
  const U d=static_cast<U>(c)-static_cast<U>('0');
  if(d>=t.radix)return Result::malformed;
  v=v*t.radix+d; // <=15 for BIN; <=9 for DEC
 }
 if(v>9ULL)return Result::malformed;
 out=v;return Result::candidate;
}
struct Words {U x,q,s; constexpr bool operator==(const Words&)const noexcept=default;};
constexpr U carry5(U u,U v) noexcept { // private fixture domain: u+v<=27
 U c=0,k=0;
 for(U i=0;i<5ULL;++i){
  const U a=(u>>i)&1ULL,b=(v>>i)&1ULL;
  k^=c<<i;c=(a&b)^((a^b)&c);
 }
 return k;
}
constexpr Words cell(U a,U b) noexcept { // private: digits already admitted
 const U x=(3ULL*a)^(3ULL*b);
 const U q=((a^b)<<1ULL)^carry5(a,2ULL*a)^carry5(b,2ULL*b)^carry5(a,b);
 return {x,q,x^q};
}
constexpr Words row(U a) noexcept {
 Words w{};
 for(U b=0;b<10ULL;++b){
  const auto c=cell(a,b);const U shift=5ULL*b;
  w.x^=c.x<<shift;w.q^=c.q<<shift;w.s^=c.s<<shift;
 }
 return w;
}
// Independently formulated, NOT independently authored oracle.
namespace reference {
constexpr U parity_xor(U a,U b) noexcept {
 U p=1,z=0;
 // private: inputs <=31, so five positions suffice
 for(U i=0;i<5ULL;++i){z+=((a%2ULL+b%2ULL)%2ULL)*p;a/=2ULL;b/=2ULL;p*=2ULL;}
 return z;
}
constexpr U carry(U a,U b) noexcept {
 return parity_xor(parity_xor(a,b),a+b);
}
constexpr Words row(U a) noexcept {
 Words w{};U radix=1;
 for(U b=0;b<10ULL;++b){
  const U x=parity_xor(3ULL*a,3ULL*b),s=a+b,q=parity_xor(x,s);
  w.x+=x*radix;w.q+=q*radix;w.s+=s*radix;radix*=32ULL;
 }
 return w;
}
}
struct Ticket {
 U protocol,tree,source,corpus,cohort,generation,run,sequence,row,radix,lane,lo,hi;
 constexpr bool operator==(const Ticket&)const noexcept=default;
};
struct Identity {U run,sequence;};
struct Observation {bool has_ticket,has_content;Ticket ticket;U tick;Words words;};
constexpr bool shape(const Ticket& t) noexcept {
 return t.protocol&&t.tree&&t.source&&t.corpus&&t.cohort&&t.generation&&t.run&&t.sequence
 &&t.row<10ULL&&(t.radix==2ULL||t.radix==10ULL)&&t.lane==5ULL&&t.lo<t.hi;
}
constexpr bool reserved(const Words& w) noexcept {return (w.x>>50ULL)||(w.q>>50ULL)||(w.s>>50ULL);}
// Trusted expected ticket/words and history are external inputs, not self-authenticating.
// Fixed two-entry synthetic history only. Pure classifier; no consumption or publication.
constexpr Result classify(const Ticket& expected,const Words& words,
 const Observation& o,U now,const Identity (&seen)[2]) noexcept {
 if(!o.has_ticket)return Result::missing;
 if(!shape(expected)||!shape(o.ticket))return Result::malformed;
 if(!(expected==o.ticket))return Result::binding;
 for(U i=0;i<2ULL;++i)
  if(seen[i].run==expected.run&&seen[i].sequence==expected.sequence)return Result::replay;
 if(!o.has_content)return Result::missing;
 if(now<expected.lo||now>=expected.hi||o.tick<expected.lo||o.tick>=expected.hi||o.tick>now)
  return Result::time;
 if(reserved(o.words))return Result::reserved;
 return o.words==words?Result::candidate:Result::content;
}
constexpr bool token_cases() noexcept {
 struct Case {Token t;Result r;U v;};
 constexpr Case cases[]={
  {{true,2,1,{'0'}},Result::candidate,0},{{true,2,1,{'1'}},Result::candidate,1},
  {{true,2,2,{'1','0'}},Result::candidate,2},{{true,2,2,{'1','1'}},Result::candidate,3},
  {{true,2,4,{'1','0','0','0'}},Result::candidate,8},{{true,2,4,{'1','0','0','1'}},Result::candidate,9},
  {{true,2,4,{'0','0','1','0'}},Result::candidate,2},{{true,10,1,{'8'}},Result::candidate,8},
  {{true,10,1,{'9'}},Result::candidate,9},{{true,10,2,{'1','0'}},Result::malformed,0},
  {{true,2,4,{'1','0','1','0'}},Result::malformed,0},{{true,2,4,{'1','1','1','1'}},Result::malformed,0},
  {{true,2,1,{'2'}},Result::malformed,0},{{true,2,0,{}},Result::malformed,0},
  {{true,2,5,{'1','0','0','0'}},Result::malformed,0},{{true,0,2,{'1','0'}},Result::malformed,0},
  {{true,10,1,{'-'}},Result::malformed,0},{{false,2,0,{}},Result::missing,0}};
 for(const auto& c:cases){U v=99;if(decode(c.t,v)!=c.r||v!=(c.r==Result::candidate?c.v:99ULL))return false;}
 return true;
}
constexpr bool receipts() noexcept {
 constexpr Ticket t{1,2,3,4,41,18,72,9,2,10,5,100,120};
 constexpr Words w{0x3be9d12a780a6ULL,0x2d4d71cc510c4ULL,0x16a4a0e629062ULL};
 constexpr Identity seen[2]={{71,8},{70,7}};
 constexpr Observation good{true,true,t,110,w};
 U count=0;
 const auto check=[&](Ticket e,Observation o,U now,Result r)constexpr noexcept {
  ++count;return classify(e,w,o,now,seen)==r;
 };
 if(!check(t,good,110,Result::candidate))return false;
 auto o=good;o.tick=100;if(!check(t,o,100,Result::candidate))return false;
 o=good;o.tick=119;if(!check(t,o,119,Result::candidate))return false;
 o=good;o.tick=105;if(!check(t,o,110,Result::candidate))return false;
 constexpr U Ticket::*fields[]={&Ticket::protocol,&Ticket::tree,&Ticket::source,&Ticket::corpus,
  &Ticket::cohort,&Ticket::generation,&Ticket::run,&Ticket::sequence,&Ticket::row,&Ticket::lo,&Ticket::hi};
 for(auto field:fields){o=good;++(o.ticket.*field);if(!check(t,o,110,Result::binding))return false;}
 o=good;o.ticket.radix=2;if(!check(t,o,110,Result::binding))return false;
 o=good;o.ticket.lane=6;if(!check(t,o,110,Result::malformed))return false;
 o=good;o.ticket.run=0;if(!check(t,o,110,Result::malformed))return false;
 o=good;o.ticket.lo=120;if(!check(t,o,110,Result::malformed))return false;
 o=good;o.has_ticket=false;if(!check(t,o,110,Result::missing))return false;
 o=good;o.has_content=false;if(!check(t,o,110,Result::missing))return false;
 for(const auto& id:seen){auto e=t;e.run=id.run;e.sequence=id.sequence;o=good;o.ticket=e;
  if(!check(e,o,110,Result::replay))return false;}
 if(!check(t,good,120,Result::time)||!check(t,good,99,Result::time))return false;
 o=good;o.tick=111;if(!check(t,o,110,Result::time))return false;
 o=good;o.tick=99;if(!check(t,o,110,Result::time))return false;
 o=good;o.tick=120;if(!check(t,o,119,Result::time))return false;
 o=good;o.words.x^=3ULL;o.words.q^=3ULL;if(!check(t,o,110,Result::content))return false;
 o=good;o.words.x^=1ULL;o.words.q^=2ULL;o.words.s^=3ULL;if(!check(t,o,110,Result::content))return false;
 o=good;o.words.x^=1ULL<<63ULL;o.words.q^=1ULL<<63ULL;if(!check(t,o,110,Result::reserved))return false;
 o=good;++o.ticket.generation;o.has_content=false;if(!check(t,o,110,Result::binding))return false;
 auto e=t;e.run=70;e.sequence=7;o=good;o.ticket=e;o.has_content=false;if(!check(e,o,110,Result::replay))return false;
 return count==33ULL;
}
constexpr bool ground_positions() noexcept {
 U count=0;
 for(U i=0;i<10ULL;++i){
  for(U j=0;j<4ULL;++j){const U g=(1ULL<<j)<<(4ULL*i);
   if(g!=(1ULL<<(4ULL*i+j))||g>>50ULL)return false;++count;}
  const U m=1ULL<<(40ULL+i);if(m>>50ULL||((m>>(40ULL+i))&1ULL)!=1ULL)return false;++count;
 }
 return count==50ULL;
}
constexpr bool arithmetic() noexcept {
 U pairs=0,carries=0,rows=0,old_matches=0,raw_matches=0;
 for(U a=0;a<10ULL;++a){
  const auto r=row(a),e=reference::row(a);
  if(!(r==e)||reserved(r)||(r.x^r.q)!=r.s)return false;
  ++rows;
  for(U b=0;b<10ULL;++b){
   const auto c=cell(a,b);const U x=reference::parity_xor(3ULL*a,3ULL*b);
   if(c.x!=x||c.q!=reference::parity_xor(x,a+b)||c.s!=a+b)return false;
   if(((r.x>>(5ULL*b))&31ULL)!=c.x||((r.q>>(5ULL*b))&31ULL)!=c.q||((r.s>>(5ULL*b))&31ULL)!=c.s)return false;
   if(carry5(a,2ULL*a)!=reference::carry(a,2ULL*a)||carry5(b,2ULL*b)!=reference::carry(b,2ULL*b)||carry5(a,b)!=reference::carry(a,b))return false;
   carries+=3ULL;++pairs;
   if(c.x==a+b)++raw_matches;
   if((c.x^(2ULL*(a|b)))==a+b)++old_matches;
  }
 }
 return pairs==100ULL&&carries==300ULL&&rows==10ULL&&old_matches==56ULL&&raw_matches==1ULL;
}
bool corruption() noexcept {
 U counts[4]{};
 for(U a=0;a<10ULL;++a){
  const auto r=row(a),expected=reference::row(a);
  const auto challenge=[&](U x,U q,U s,U kind)noexcept{
   ++counts[kind];const Words observed{r.x^x,r.q^q,r.s^s};
   return (observed.x^observed.q)==observed.s&&!(observed==expected)
    &&(reserved(observed)==(kind==2ULL));
  };
  for(U i=0;i<3ULL;++i)for(U j=i+1ULL;j<3ULL;++j)for(U b=0;b<64ULL;++b){
   U e[3]{};e[i]=e[j]=1ULL<<b;
   if(!challenge(e[0],e[1],e[2],b<50ULL?0ULL:2ULL))return false;
   if(b<50ULL)for(U d=b+1ULL;d<50ULL;++d){
    e[i]=e[j]=(1ULL<<b)^(1ULL<<d);
    if(!challenge(e[0],e[1],e[2],1ULL))return false;
   }
  }
  for(U b=0;b<50ULL;++b)for(U d=0;d<50ULL;++d)if(b!=d){
   const U x=1ULL<<b,q=1ULL<<d;
   if(!challenge(x,q,x^q,3ULL))return false;
  }
 }
 return counts[0]==1500ULL&&counts[1]==36750ULL&&counts[2]==420ULL&&counts[3]==24500ULL;
}
static_assert(token_cases()&&receipts()&&ground_positions()&&arithmetic());
}
int main(){
 using namespace SWE::GROUND_XI_R01;
 return token_cases()&&receipts()&&ground_positions()&&arithmetic()&&corruption()?0:1;
}
