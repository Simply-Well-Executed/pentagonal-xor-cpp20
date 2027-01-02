/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_WINDOWS_STORAGE_CONTRACT.hpp"
namespace N=GLONASS::COOKING11::T::FUDGEMEAL::WAL::NATIVE_CONTRACT;
constexpr bool FIXTURES() noexcept {
 N::W::J::U8 expected[269]{},observed[269]{};
 for(unsigned i=0;i<269;++i)expected[i]=observed[i]=static_cast<N::W::J::U8>(i);
 N::EVENT events[9]{};
 for(unsigned i=0;i<9;++i)events[i]={static_cast<N::STAGE>(i),true,
 (i==1||i==5||i==6||i==7)?269ULL:0ULL,0};
 for(unsigned n=0;n<=9;++n){
  const auto r=N::REVIEW(events,n,expected,observed);
  if(r.accepted!=n||r.durable||r.status!=(n==9?N::STATUS::SEQUENCE_COMPLETE:N::STATUS::HOLD))return false;
 }
 for(unsigned i=0;i<9;++i){
  const auto old=events[i];events[i].success=false;events[i].error=5;
  if(N::REVIEW(events,i+1,expected,observed).status!=N::STATUS::HOLD)return false;
  if(i<8&&N::REVIEW(events,i+2,expected,observed).status!=N::STATUS::REJECTED)return false;
  events[i]=old;events[i].stage=static_cast<N::STAGE>((i+1)%9);
  if(N::REVIEW(events,9,expected,observed).status!=N::STATUS::REJECTED)return false;
  events[i]=old;
 }
 for(unsigned i=0;i<269;++i){
  observed[i]^=1;
  if(N::REVIEW(events,9,expected,observed).status!=N::STATUS::REJECTED)return false;
  observed[i]^=1;
 }
 for(unsigned i=0;i<9;++i){
  const auto old=events[i];++events[i].count;
  if(N::REVIEW(events,9,expected,observed).status!=N::STATUS::REJECTED)return false;
  events[i]=old;
 }
 return !N::NATIVE_WRITE_ENABLED&&N::NATIVE_PERSISTENCE==
 N::W::D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
static_assert(FIXTURES());
int main(){return FIXTURES()?0:1;}
