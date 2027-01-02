/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R07_MEMORY.hpp"
namespace M=GLONASS::BIOFIZZ::FLEC_R07::MEMORY;
int main(){
 for(M::U n=0;n<=8192;++n){
  M::U p=99;const M::U expected=n==0?0:n<=4096?1:2;
  if(!M::pages(n,p)||p!=expected)return 1;
 }
 M::STATE state{};M::U n=0;
 if(!M::initialize(M::PAGE,state))return 2;
 for(unsigned i=0;i<M::CAP;++i){
  M::REQUEST r{{i+1,i+1},M::PAGE,M::PAGE,M::PAGE,M::PAGE};
  if(!M::admit(state,r)||!M::used(state,n)||n!=1+4*(i+1))return 3;
 }
 M::REQUEST extra{{99,99},0,M::PAGE,0,M::PAGE};
 if(M::admit(state,extra))return 4;
 for(unsigned mask=0;mask<8;++mask){
  auto copy=state;
  const M::TERMINAL t{{1,1},(mask&1u)!=0,(mask&2u)!=0,(mask&4u)!=0};
  if(M::release(copy,t)!=(mask==7)||!M::used(copy,n)||n!=(mask==7?29u:33u))return 5;
 }
 for(unsigned i=0;i<M::CAP;++i)if(!M::release(state,{{i+1,i+1},true,true,true}))return 6;
 if(!M::used(state,n)||n!=1||!M::admit(state,extra))return 7;
 if(M::initialize(M::CEILING-2*M::PAGE,state)||!M::used(state,n)||n!=3)return 8;
 M::STATE full{};
 if(!M::initialize(M::CEILING-2*M::PAGE,full)||!M::admit(full,extra)||!M::used(full,n)||n!=M::MAX_PAGES)return 8;
 M::U unchanged=17;
 if(M::pages(M::CEILING+1,unchanged)||unchanged!=17||M::add_pages(M::MAX_PAGES,1,unchanged))return 9;
 return M::fixture()&&M::RELEASE_HOLD?0:10;
}
