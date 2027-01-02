/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated mathematical candidate. No file I/O, signature, replay, or transport authority.
namespace SWE::BIOFIZZ::UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01 {
using U=unsigned long long;using B=unsigned char;
static_assert(sizeof(U)==8&&~U{0}==0xFFFFFFFFFFFFFFFFULL&&static_cast<B>(255ULL)==255ULL&&static_cast<B>(256ULL)==0ULL);
inline constexpr U PAGE=4096ULL,RECORD=64ULL,MAX_FILE=0x7FFFFFFFFFFFFFFFULL,MAX_PAGES=MAX_FILE/PAGE;
inline constexpr U MAX_FRONTIER=51ULL,MAX_PROOF=52ULL;
enum class Status {candidate_only,frontier,short_missing,reject_range,reject_binding,reject_content};
struct Digest { B byte[32]{};constexpr bool operator==(const Digest&)const noexcept=default; };
struct Page {B byte[4096]{};};
struct Range {U start{},width{};constexpr bool operator==(const Range&)const noexcept=default;};
struct Address {U record{},offset{};constexpr bool operator==(const Address&)const noexcept=default;};
struct Journey {Range parent{};U branch{};constexpr bool operator==(const Journey&)const noexcept=default;};
struct Frontier {U count{};Range member[MAX_FRONTIER]{};constexpr bool operator==(const Frontier&)const noexcept=default;};
struct Node {Range range{};Digest digest{};};
struct Proof {U count{};Digest sibling[MAX_PROOF]{};constexpr bool operator==(const Proof&)const noexcept=default;};
namespace detail {
// SHA-256 first-party bounded implementation of the mathematical algorithm in FIPS 180-4.
// Words represented in U64, explicitly reduced modulo 2^32. All shifts fixed or bounded.
// Internal helpers are not arbitrary-input APIs.
inline constexpr U MASK=0xFFFFFFFFULL;
inline constexpr U K[64]={
 0x428a2f98ULL,0x71374491ULL,0xb5c0fbcfULL,0xe9b5dba5ULL,0x3956c25bULL,0x59f111f1ULL,0x923f82a4ULL,0xab1c5ed5ULL,
 0xd807aa98ULL,0x12835b01ULL,0x243185beULL,0x550c7dc3ULL,0x72be5d74ULL,0x80deb1feULL,0x9bdc06a7ULL,0xc19bf174ULL,
 0xe49b69c1ULL,0xefbe4786ULL,0x0fc19dc6ULL,0x240ca1ccULL,0x2de92c6fULL,0x4a7484aaULL,0x5cb0a9dcULL,0x76f988daULL,
 0x983e5152ULL,0xa831c66dULL,0xb00327c8ULL,0xbf597fc7ULL,0xc6e00bf3ULL,0xd5a79147ULL,0x06ca6351ULL,0x14292967ULL,
 0x27b70a85ULL,0x2e1b2138ULL,0x4d2c6dfcULL,0x53380d13ULL,0x650a7354ULL,0x766a0abbULL,0x81c2c92eULL,0x92722c85ULL,
 0xa2bfe8a1ULL,0xa81a664bULL,0xc24b8b70ULL,0xc76c51a3ULL,0xd192e819ULL,0xd6990624ULL,0xf40e3585ULL,0x106aa070ULL,
 0x19a4c116ULL,0x1e376c08ULL,0x2748774cULL,0x34b0bcb5ULL,0x391c0cb3ULL,0x4ed8aa4aULL,0x5b9cca4fULL,0x682e6ff3ULL,
 0x748f82eeULL,0x78a5636fULL,0x84c87814ULL,0x8cc70208ULL,0x90befffaULL,0xa4506cebULL,0xbef9a3f7ULL,0xc67178f2ULL};
constexpr U rr(U x,U n) noexcept {return ((x>>n)|(x<<(32ULL-n)))&MASK;}
constexpr Digest hash_bytes(const B* data,U size) noexcept {
 // Callers provide exactly size readable bytes; size<=4097, null only for empty.
 U H[8]={0x6a09e667ULL,0xbb67ae85ULL,0x3c6ef372ULL,0xa54ff53aULL,0x510e527fULL,0x9b05688cULL,0x1f83d9abULL,0x5be0cd19ULL};
 const U total=((size+72ULL)/64ULL)*64ULL,bits=size*8ULL;
 for(U off=0ULL;off<total;off+=64ULL){
  U w[64]{};
  for(U j=0ULL;j<64ULL;++j){
   const U pos=off+j;U octet=0ULL;
   if(pos<size)octet=static_cast<U>(data[pos]);
   else if(pos==size)octet=128ULL;
   else if(pos>=total-8ULL)octet=(bits>>(8ULL*(total-1ULL-pos)))&255ULL;
   w[j/4ULL]=(w[j/4ULL]<<8ULL)|octet;
  }
  for(U j=16ULL;j<64ULL;++j){
   const U x=w[j-15ULL],y=w[j-2ULL];
   w[j]=(w[j-16ULL]+(rr(x,7ULL)^rr(x,18ULL)^(x>>3ULL))+w[j-7ULL]+(rr(y,17ULL)^rr(y,19ULL)^(y>>10ULL)))&MASK;
  }
  U a=H[0],b=H[1],c=H[2],d=H[3],e=H[4],f=H[5],g=H[6],h=H[7];
  for(U j=0ULL;j<64ULL;++j){
   const U t1=(h+(rr(e,6ULL)^rr(e,11ULL)^rr(e,25ULL))+((e&f)^((~e)&g))+K[j]+w[j])&MASK;
   const U t2=((rr(a,2ULL)^rr(a,13ULL)^rr(a,22ULL))+((a&b)^(a&c)^(b&c)))&MASK;
   h=g;g=f;f=e;e=(d+t1)&MASK;d=c;c=b;b=a;a=(t1+t2)&MASK;
  }
  const U work[8]={a,b,c,d,e,f,g,h};
  for(U j=0ULL;j<8ULL;++j)H[j]=(H[j]+work[j])&MASK;
 }
 Digest out{};
 for(U j=0ULL;j<32ULL;++j)out.byte[j]=static_cast<B>((H[j/4ULL]>>(8ULL*(3ULL-j%4ULL)))&255ULL);
 return out;
}
constexpr bool power(U x) noexcept{return x!=0ULL&&(x&(x-1ULL))==0ULL;}
constexpr U split(U n) noexcept {U k=1ULL;while(k<=(n-1ULL)/2ULL)k*=2ULL;return k;} // n>1
constexpr U pop(U x) noexcept {U c=0ULL;while(x){c+=x&1ULL;x>>=1ULL;}return c;}
}
constexpr Digest empty_root() noexcept{return detail::hash_bytes(nullptr,0ULL);}
template<U N> constexpr Digest digest_message(const B (&bytes)[N]) noexcept {
 static_assert(N>0ULL&&N<=4097ULL);return detail::hash_bytes(bytes,N);
}
constexpr Digest leaf(const Page& p) noexcept {
 B bytes[4097]{};for(U i=0ULL;i<PAGE;++i)bytes[i+1ULL]=p.byte[i];
 return digest_message(bytes);
}
constexpr Digest diplo(const Digest& left,const Digest& right) noexcept {
 B bytes[65]{};bytes[0]=1;
 for(U i=0ULL;i<32ULL;++i){bytes[1ULL+i]=left.byte[i];bytes[33ULL+i]=right.byte[i];}
 return digest_message(bytes);
}
constexpr bool complete(Range a,U n) noexcept {
 return n<=MAX_PAGES&&detail::power(a.width)&&a.start<n&&a.width<=n-a.start&&a.start%a.width==0ULL;
}
constexpr Status locate(Range a,U n,Address& out) noexcept {
 if(!complete(a,n))return Status::reject_range;
 const U last=a.start+a.width-1ULL;U h=0ULL;
 for(U v=a.width;v>1ULL;v>>=1ULL)++h;
 const U r=2ULL*last-detail::pop(last)+h;
 if(r>(MAX_FILE-63ULL)/RECORD)return Status::reject_range;
 out={r,r*RECORD};return Status::candidate_only;
}
constexpr Status alpine(Range p,U branch,U n,Range& out) noexcept {
 if(!complete(p,n)||p.width==1ULL||branch>1ULL)return Status::reject_range;
 const U half=p.width/2ULL;out={p.start+branch*half,half};return Status::candidate_only;
}
constexpr Status supine(Range a,U n,Journey& out) noexcept {
 if(!complete(a,n))return Status::reject_range;
 const U b=(a.start/a.width)%2ULL;
 if(a.width>MAX_PAGES/2ULL)return Status::frontier;
 const Range p{a.start-b*a.width,2ULL*a.width};
 if(!complete(p,n))return Status::frontier;
 out={p,b};return Status::candidate_only;
}
constexpr Status decompose(U n,Frontier& out) noexcept {
 if(n>MAX_PAGES)return Status::reject_range;
 Frontier f{};U s=0ULL;
 for(U h=MAX_FRONTIER;h!=0ULL;--h){
  const U w=1ULL<<(h-1ULL);
  if((n&w)!=0ULL){f.member[f.count++]={s,w};s+=w;}
 }
 out=f;return Status::candidate_only;
}
namespace detail {
// Reader::read(record, Node&) const -> bool. Stable, pinned, read-only caller contract.
// Validate coordinates; digest authenticity is established only by external-root verification.
template<class Reader> constexpr Status fetch(const Reader& reader,Range a,U extent,Digest& out) noexcept {
 Address addr{};const auto st=locate(a,extent,addr);if(st!=Status::candidate_only)return st;
 Node n{};if(!reader.read(addr.record,n))return Status::short_missing;
 if(n.range!=a)return Status::reject_binding;
 out=n.digest;return Status::candidate_only;
}
// All recursion inputs originate from checked extents and canonical splits; depth <=51.
template<class Reader> constexpr Status range_root(const Reader& reader,U s,U n,U extent,Digest& out) noexcept {
 if(power(n))return fetch(reader,{s,n},extent,out);
 const U k=split(n);Digest a{},b{};
 auto st=fetch(reader,{s,k},extent,a);if(st!=Status::candidate_only)return st;
 st=range_root(reader,s+k,n-k,extent,b);if(st!=Status::candidate_only)return st;
 out=diplo(a,b);return Status::candidate_only;
}
constexpr Status push(Proof& p,const Digest& d) noexcept {
 if(p.count>=MAX_PROOF)return Status::reject_range;
 p.sibling[p.count++]=d;return Status::candidate_only;
}
template<class Reader> constexpr Status inc_build(const Reader& r,U s,U n,U i,U extent,Proof& p) noexcept {
 if(n==1ULL)return Status::candidate_only;
 const U k=split(n);Digest d{};Status st{};
 if(i<k){st=inc_build(r,s,k,i,extent,p);if(st!=Status::candidate_only)return st;st=range_root(r,s+k,n-k,extent,d);}
 else{st=inc_build(r,s+k,n-k,i-k,extent,p);if(st!=Status::candidate_only)return st;st=fetch(r,{s,k},extent,d);}
 return st==Status::candidate_only?push(p,d):st;
}
template<class Reader> constexpr Status con_build(const Reader& r,U s,U m,U n,U extent,bool known,Proof& p) noexcept {
 Digest d{};Status st{};
 if(m==n){if(known)return Status::candidate_only;st=range_root(r,s,n,extent,d);}
 else{
  const U k=split(n);
  if(m<=k){st=con_build(r,s,m,k,extent,known,p);if(st!=Status::candidate_only)return st;st=range_root(r,s+k,n-k,extent,d);}
  else{st=con_build(r,s+k,m-k,n-k,extent,false,p);if(st!=Status::candidate_only)return st;st=fetch(r,{s,k},extent,d);}
 }
 return st==Status::candidate_only?push(p,d):st;
}
constexpr bool take(const Proof& p,U& used,Digest& d) noexcept {
 if(used>=p.count)return false;
 d=p.sibling[used++];return true;
}
constexpr bool inc_check(U n,U i,const Digest& l,const Proof& p,U& used,Digest& out) noexcept {
 if(n==1ULL){out=l;return true;}
 const U k=split(n);Digest a{},b{};
 if(i<k){if(!inc_check(k,i,l,p,used,a)||!take(p,used,b))return false;}
 else{if(!inc_check(n-k,i-k,l,p,used,b)||!take(p,used,a))return false;}
 out=diplo(a,b);return true;
}
struct Pair {Digest old_root{},new_root{};};
constexpr bool con_check(U m,U n,bool known,const Digest& old,const Proof& p,U& used,Pair& out) noexcept {
 if(m==n){Digest d=old;if(!known&&!take(p,used,d))return false;out={d,d};return true;}
 const U k=split(n);Pair child{};Digest sibling{};
 if(m<=k){
  if(!con_check(m,k,known,old,p,used,child)||!take(p,used,sibling))return false;
  out={child.old_root,diplo(child.new_root,sibling)};
 }else{
  if(!con_check(m-k,n-k,false,old,p,used,child)||!take(p,used,sibling))return false;
  out={diplo(sibling,child.old_root),diplo(sibling,child.new_root)};
 }
 return true;
}
}
template<class Reader> constexpr Status root_from_index(const Reader& r,U n,Digest& out) noexcept {
 if(n>MAX_PAGES)return Status::reject_range;
 if(n==0ULL){out=empty_root();return Status::candidate_only;}
 Frontier f{};if(decompose(n,f)!=Status::candidate_only)return Status::reject_range;
 Digest root{};U j=f.count;
 auto st=detail::fetch(r,f.member[--j],n,root);if(st!=Status::candidate_only)return st;
 while(j){Digest l{};st=detail::fetch(r,f.member[--j],n,l);if(st!=Status::candidate_only)return st;root=diplo(l,root);}
 out=root;return Status::candidate_only;
}
template<class Reader> constexpr Status prove_inclusion(const Reader& r,U n,U i,Proof& out) noexcept {
 if(n>MAX_PAGES||i>=n)return Status::reject_range;
 Proof p{};const auto st=detail::inc_build(r,0ULL,n,i,n,p);if(st!=Status::candidate_only)return st;
 out=p;return Status::candidate_only;
}
template<class Reader> constexpr Status prove_consistency(const Reader& r,U m,U n,Proof& out) noexcept {
 if(n>MAX_PAGES||m>n)return Status::reject_range;
 Proof p{};if(m!=0ULL){const auto st=detail::con_build(r,0ULL,m,n,n,true,p);if(st!=Status::candidate_only)return st;}
 out=p;return Status::candidate_only;
}
// Mathematical proof checks ONLY. Root/size/source authorization belongs to external custody.
constexpr Status verify_inclusion(U n,U i,const Page& page,const Proof& p,const Digest& root) noexcept {
 if(n>MAX_PAGES||i>=n||p.count>MAX_PROOF)return Status::reject_range;
 U used=0ULL;Digest got{};
 return detail::inc_check(n,i,leaf(page),p,used,got)&&used==p.count&&got==root?Status::candidate_only:Status::reject_content;
}
constexpr Status verify_consistency(U m,U n,const Digest& old,const Digest& next,const Proof& p) noexcept {
 if(n>MAX_PAGES||m>n||p.count>MAX_PROOF)return Status::reject_range;
 // Empty prefix is vacuous; next root for nonempty tree still needs independent authorization.
 if(m==0ULL)return p.count==0ULL&&old==empty_root()&&(n!=0ULL||old==next)?Status::candidate_only:Status::reject_content;
 U used=0ULL;detail::Pair pair{};
 return detail::con_check(m,n,true,old,p,used,pair)&&used==p.count&&pair.old_root==old&&pair.new_root==next?Status::candidate_only:Status::reject_content;
}
constexpr bool requires_grounding(Status s) noexcept{return s==Status::short_missing;}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
