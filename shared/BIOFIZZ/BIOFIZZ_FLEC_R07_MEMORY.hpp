/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// P4: serialized admission authority for a bounded set of worker reservations.
// Accounting model only; not an allocator, atomic lock or native process meter.
namespace GLONASS::BIOFIZZ::FLEC_R07::MEMORY {
using U=unsigned long long;
inline constexpr U PAGE=4096,CEILING=4294967296ULL,MAX_PAGES=CEILING/PAGE;
inline constexpr unsigned CAP=8;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
struct TOKEN {U job{},generation{};};
constexpr bool same(TOKEN a,TOKEN b) noexcept {return a.job==b.job&&a.generation==b.generation;}
struct REQUEST {TOKEN token{};U workspace{},stack{},output{},overhead{};};
struct SLOT {TOKEN token{};U pages{};};
struct STATE {U base_pages{},last_generation{};SLOT slot[CAP]{};};
constexpr bool pages(U bytes,U& out) noexcept {
 if(bytes>CEILING)return false;
 out=bytes/PAGE+U(bytes%PAGE!=0);return true;
}
constexpr bool add_pages(U a,U b,U& out) noexcept {
 if(a>MAX_PAGES||b>MAX_PAGES-a)return false;
 out=a+b;return true;
}
constexpr bool charge(const REQUEST& r,U& out) noexcept {
 U w=0,s=0,o=0,h=0,n=0;
 if(!r.token.job||!r.token.generation||!r.stack||!r.overhead||
 !pages(r.workspace,w)||!pages(r.stack,s)||!pages(r.output,o)||!pages(r.overhead,h)||
 !add_pages(w,s,n)||!add_pages(n,o,n)||!add_pages(n,h,n))return false;
 out=n;return true;
}
constexpr bool used(const STATE& s,U& out) noexcept {
 U n=s.base_pages;if(!n||n>MAX_PAGES)return false;
 for(unsigned i=0;i<CAP;++i){
  const SLOT& a=s.slot[i];
  if(!a.pages){if(a.token.job||a.token.generation)return false;continue;}
  if(!a.token.job||!a.token.generation||a.token.generation>s.last_generation||!add_pages(n,a.pages,n))return false;
  for(unsigned j=0;j<i;++j)if(s.slot[j].pages&&(s.slot[j].token.job==a.token.job||s.slot[j].token.generation==a.token.generation))return false;
 }
 out=n;return true;
}
constexpr bool initialize(U base,STATE& out) noexcept {
 // Initialization is only for a pristine authority; never erase live reservations
 // or generation high-water state by reinitializing an existing authority.
 if(out.base_pages||out.last_generation)return false;
 for(const auto& s:out.slot)if(s.pages||s.token.job||s.token.generation)return false;
 STATE t{};if(!base||!pages(base,t.base_pages))return false;out=t;return true;
}
constexpr bool admit(STATE& s,const REQUEST& r) noexcept {
 U current=0,need=0,total=0;
 if(!used(s,current)||!charge(r,need)||r.token.generation<=s.last_generation||!add_pages(current,need,total))return false;
 unsigned free=CAP;
 for(unsigned i=0;i<CAP;++i){if(s.slot[i].pages&&s.slot[i].token.job==r.token.job)return false;if(!s.slot[i].pages&&free==CAP)free=i;}
 if(free==CAP)return false;
 s.slot[free]={r.token,need};s.last_generation=r.token.generation;return true;
}
struct TERMINAL {TOKEN token{};bool worker_joined{},workspace_reclaimed{},output_custody_transferred{};};
constexpr bool release(STATE& s,TERMINAL t) noexcept {
 U n=0;if(!used(s,n)||!t.token.job||!t.token.generation||!t.worker_joined||!t.workspace_reclaimed||!t.output_custody_transferred)return false;
 for(unsigned i=0;i<CAP;++i)if(s.slot[i].pages&&same(s.slot[i].token,t.token)){s.slot[i]={};return true;}
 return false;
}
constexpr bool fixture() noexcept {
 STATE s{};U n=0;REQUEST r{{1,1},1,PAGE,1,PAGE};
 if(!initialize(PAGE,s)||!admit(s,r)||!used(s,n)||n!=5||admit(s,r))return false;
 if(release(s,{{1,1},true,false,true})||!used(s,n)||n!=5)return false;
 if(!release(s,{{1,1},true,true,true})||admit(s,r))return false;
 r.token.generation=2;
 if(!admit(s,r)||release(s,{{1,1},true,true,true}))return false;
 STATE full{};return initialize(CEILING-2*PAGE,full)&&!admit(full,r)&&used(full,n)&&n==MAX_PAGES-2;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R07::MEMORY
