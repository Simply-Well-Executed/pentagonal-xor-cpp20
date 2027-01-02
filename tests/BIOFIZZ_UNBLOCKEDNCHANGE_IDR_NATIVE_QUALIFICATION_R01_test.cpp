/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
    (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01;
#if defined(_M_IX86)
static_assert(sizeof(void*)==4);
#else
static_assert(sizeof(void*)==8);
#endif
// Runtime CLI only; no file, network or authentication authority. Lowercase hex.
bool equal(const char* a,const char* b) noexcept {
 while(*a&&*a==*b){++a;++b;}return *a==*b;
}
bool number(const char* s,U cap,U& out) noexcept {
 if(!*s)return false;
 U v=0ULL, digits=0ULL;
 for(;*s;++s){
  if(*s<'0'||*s>'9'||++digits>4ULL)return false;
  const U d=static_cast<U>(*s)-48ULL;
  if(d>cap||v>(cap-d)/10ULL)return false;
  v=10ULL*v+d;
 }
 out=v;return true;
}
bool nibble(char c,U& out) noexcept {
 if(c>='0'&&c<='9'){out=static_cast<U>(c)-48ULL;return true;}
 if(c>='a'&&c<='f'){out=static_cast<U>(c)-97ULL+10ULL;return true;}
 return false;
}
template<U N> bool decode(const char* s,B (&out)[N]) noexcept {
 for(U i=0ULL;i<N;++i){
  U a=0ULL,b=0ULL;
  if(!*s||!nibble(*s++,a)||!*s||!nibble(*s++,b))return false;
  out[i]=static_cast<B>(16ULL*a+b);
 }
 return *s==0;
}
int compare(const Digest& actual,const Digest& expected) noexcept {
 for(U i=0ULL;i<32ULL;++i)if(actual.byte[i]!=expected.byte[i])return static_cast<int>(64ULL+i);
 return 0;
}
Digest flip(Digest x) noexcept {x.byte[0]=static_cast<B>(static_cast<U>(x.byte[0])^1ULL);return x;}
template<U N> int message(const char* input,bool pattern,U seed,const Digest& expected) noexcept {
 B bytes[N]{};
 if(pattern){for(U j=0ULL;j<N;++j)bytes[j]=static_cast<B>((29ULL*j+seed)%256ULL);}
 else if(!decode(input,bytes))return 2;
 return compare(digest_message(bytes),expected);
}
int dispatch(U n,const char* input,bool pattern,U seed,const Digest& expected) noexcept {
 if(n==0ULL)return (!pattern&&!equal(input,"-"))?2:compare(empty_root(),expected);
 #define IDR_LEN(k) case k##ULL:return message<k##ULL>(input,pattern,seed,expected)
 switch(n){
 IDR_LEN(1);IDR_LEN(3);IDR_LEN(55);IDR_LEN(56);IDR_LEN(57);IDR_LEN(63);
 IDR_LEN(64);IDR_LEN(65);IDR_LEN(119);IDR_LEN(120);IDR_LEN(127);
 IDR_LEN(128);IDR_LEN(129);IDR_LEN(4095);IDR_LEN(4096);IDR_LEN(4097);
 default:return 2;
 }
 #undef IDR_LEN
}
Page original(U i,U seed) noexcept {
 Page p{};for(U j=0ULL;j<8ULL;++j)p.byte[j]=static_cast<B>((i>>(8ULL*j))&255ULL);
 for(U j=0ULL;j<4088ULL;++j)p.byte[8ULL+j]=static_cast<B>((31ULL*i+17ULL*j+seed)%256ULL);
 return p;
}
struct SmallIndex {
 Node nodes[26]{};U count{};
 bool read(U r,Node& out)const noexcept {if(r>=count)return false;out=nodes[r];return true;}
 bool append(Node x)noexcept{if(count>=26ULL)return false;nodes[count++]=x;return true;}
};
int tree(U seed,const Digest& r5,const Digest& r8,const Digest& r13) noexcept {
 SmallIndex index{};Node peaks[4]{};U used=0ULL;
 for(U i=0ULL;i<13ULL;++i){
  Node x{{i,1ULL},leaf(original(i,seed))};
  if(!index.append(x))return 20;
  while(used&&peaks[used-1ULL].range.width==x.range.width){
   const auto l=peaks[--used];x={{l.range.start,l.range.width+x.range.width},diplo(l.digest,x.digest)};
   if(!index.append(x))return 20;
  }
  if(used>=4ULL)return 20;peaks[used++]=x;
 }
 Digest actual{};
 if(root_from_index(index,5ULL,actual)!=Status::candidate_only||actual!=r5)return 21;
 if(root_from_index(index,8ULL,actual)!=Status::candidate_only||actual!=r8)return 22;
 if(root_from_index(index,13ULL,actual)!=Status::candidate_only||actual!=r13)return 23;
 for(U i=0ULL;i<13ULL;++i){
  Proof q{};auto page=original(i,seed);
  if(prove_inclusion(index,13ULL,i,q)!=Status::candidate_only||
     verify_inclusion(13ULL,i,page,q,r13)!=Status::candidate_only)return 24;
  page.byte[4095]=static_cast<B>(static_cast<U>(page.byte[4095])^1ULL);
  if(verify_inclusion(13ULL,i,page,q,r13)!=Status::reject_content)return 25;
 }
 Proof q{};
 if(prove_consistency(index,5ULL,13ULL,q)!=Status::candidate_only||
    verify_consistency(5ULL,13ULL,r5,r13,q)!=Status::candidate_only||
    verify_consistency(5ULL,13ULL,flip(r5),r13,q)!=Status::reject_content)return 26;
 if(prove_consistency(index,8ULL,13ULL,q)!=Status::candidate_only||
    verify_consistency(8ULL,13ULL,r8,r13,q)!=Status::candidate_only||
    verify_consistency(8ULL,13ULL,r8,flip(r13),q)!=Status::reject_content)return 27;
 return 0;
}
// Abstract uniform-leaf index for depth stress only. No large file or fabricated observations.
// Independently invert completion ordinal using binary search, not candidate locate().
struct DeepIndex {
 Digest level[51]{};
 static U records(U n) noexcept {
  U ones=0ULL;for(U v=n;v;v/=2ULL)ones+=v%2ULL;
  return 2ULL*n-ones;
 }
 bool read(U r,Node& out)const noexcept {
  if(r>=records(MAX_PAGES))return false;
  U lo=1ULL,hi=MAX_PAGES;
  while(lo<hi){const U mid=lo+(hi-lo)/2ULL;if(records(mid)>r)hi=mid;else lo=mid+1ULL;}
  const U h=r-records(lo-1ULL);
  if(h>=51ULL)return false;
  const U w=1ULL<<h;if(w>lo||lo%w!=0ULL)return false;
  out={{lo-w,w},level[h]};return true;
 }
};
int deep(U seed,const Digest& first,const Digest& old,const Digest& next) noexcept {
 Page p{};for(U i=0ULL;i<PAGE;++i)p.byte[i]=static_cast<B>(seed);
 DeepIndex index{};index.level[0]=leaf(p);
 if(index.level[0]!=first)return 30;
 for(U h=1ULL;h<51ULL;++h)index.level[h]=diplo(index.level[h-1ULL],index.level[h-1ULL]);
 constexpr U m=(1ULL<<50ULL)-1ULL;Digest got{};
 if(root_from_index(index,m,got)!=Status::candidate_only||got!=old||
    root_from_index(index,MAX_PAGES,got)!=Status::candidate_only||got!=next)return 31;
 const U positions[]={0ULL,m,MAX_PAGES-1ULL};
 for(U i:positions){
  Proof q{};
  if(prove_inclusion(index,MAX_PAGES,i,q)!=Status::candidate_only||
     verify_inclusion(MAX_PAGES,i,p,q,next)!=Status::candidate_only)return 32;
  if(verify_inclusion(MAX_PAGES,i,p,q,flip(next))!=Status::reject_content)return 33;
 }
 Proof q{};
 if(prove_consistency(index,m,MAX_PAGES,q)!=Status::candidate_only||
    verify_consistency(m,MAX_PAGES,old,next,q)!=Status::candidate_only||
    verify_consistency(m,MAX_PAGES,old,flip(next),q)!=Status::reject_content)return 34;
 if(prove_consistency(index,1ULL,MAX_PAGES,q)!=Status::candidate_only||
    verify_consistency(1ULL,MAX_PAGES,first,next,q)!=Status::candidate_only)return 35;
 return 0;
}
}
int main(int argc,char** argv){
 if(argc==5&&(equal(argv[1],"raw")||equal(argv[1],"pattern"))){
  U n=0ULL,seed=0ULL;Digest expected{};const bool pattern=equal(argv[1],"pattern");
  if(!number(argv[2],4097ULL,n)||!decode(argv[4],expected.byte)||
     (pattern&&!number(argv[3],255ULL,seed)))return 2;
  return dispatch(n,argv[3],pattern,seed,expected);
 }
 if(argc==6&&(equal(argv[1],"tree")||equal(argv[1],"deep"))){
  U seed=0ULL;Digest a{},b{},c{};
  if(!number(argv[2],255ULL,seed)||!decode(argv[3],a.byte)||!decode(argv[4],b.byte)||!decode(argv[5],c.byte))return 2;
  return equal(argv[1],"tree")?tree(seed,a,b,c):deep(seed,a,b,c);
 }
 return 2;
}
