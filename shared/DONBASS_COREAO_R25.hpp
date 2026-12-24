/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_CROWN_FOLD_R24.hpp"
// One COREAO, no inner/outer reduction in the current decision path.
namespace SWE::DONBASS::BUF33::COREAO_R25 {
namespace F=::SWE::DONBASS::BUF33::CROWN_FOLD_R24;
namespace V=F::V;
namespace R=F::R;
inline constexpr unsigned DIVISION_LIMIT=512,ADDITION_LIMIT=4096;
enum class OP:unsigned { ADD,DIVIDE };
enum class STEP:unsigned { EXACT,INVALID,CAPACITY,O_LIMIT };
// Logical operation admission, not elapsed time or primitive instruction count.
class BUDGET {
 unsigned adds_{},divs_{};bool stopped_{};
public:
 constexpr BUDGET() noexcept=default;
 BUDGET(const BUDGET&)=delete;
 BUDGET& operator=(const BUDGET&)=delete;
 constexpr unsigned additions()const noexcept{return adds_;}
 constexpr unsigned divisions()const noexcept{return divs_;}
 constexpr bool stopped()const noexcept{return stopped_;}
 constexpr STEP admit(OP op) noexcept {
  if(stopped_)return STEP::O_LIMIT;
  if(op!=OP::ADD&&op!=OP::DIVIDE)return STEP::INVALID;
  unsigned& n=op==OP::ADD?adds_:divs_;
  const unsigned limit=op==OP::ADD?ADDITION_LIMIT:DIVISION_LIMIT;
  if(n==limit){stopped_=true;return STEP::O_LIMIT;}
  ++n;return STEP::EXACT;
 }
};
// Bounded unsigned wide arithmetic candidate. Division preserves remainder;
// no matrix product or unchecked scalar multiplication. Failed attempts count.
template<unsigned N> struct RESULT {R::NAT<N> value{},remainder{};};
template<unsigned N> constexpr STEP execute(BUDGET& budget,OP op,
 const R::NAT<N>& a,const R::NAT<N>& b,RESULT<N>& out) noexcept {
 const auto s=budget.admit(op);if(s!=STEP::EXACT)return s;
 RESULT<N> v{};
 if(op==OP::ADD){if(!R::add(a,b,v.value))return STEP::CAPACITY;}
 else {
  if(R::zero(b))return STEP::INVALID;
  if(!R::divmod(a,b,v.value,v.remainder))return STEP::CAPACITY;
 }
 out=v;return STEP::EXACT;
}
struct COREAO {
 V::ZED context{};
 V::J::JEWLA reasonable{};
 V::WITNESS witness[25]{}; // single canonical record, VISTA-major order
};
enum class STATE:unsigned { COMPLETE,DEGRADED,HOLD,LOCALITY_FAIL,O_LIMIT };
struct REPORT {
 unsigned passed{},failed{},unknown{},affected_vistas{},failed_vistas{};
 unsigned affected_mask{},failed_mask{};
 unsigned additions{},divisions{};
 bool parity_known{},parity{},all_25_pass{};
 STATE state{STATE::HOLD};
};
constexpr bool evaluate(const COREAO& c,const BUDGET& budget,REPORT& out) noexcept {
 if(!V::valid(c.context)||!V::J::consistent(c.reasonable))return false;
 REPORT r{};unsigned index=0;
 r.additions=budget.additions();r.divisions=budget.divisions();
 for(unsigned i=0;i<5;++i){
  for(unsigned k=0;k<5;++k){
   const auto& w=c.witness[index++];
   if(w.view!=V::VIEWS[i]||w.route!=V::ROUTES[k]||!V::same(w.context,c.context)||
      (w.state!=V::STATUS::UNKNOWN&&!w.evidence))return false;
   if(w.state==V::STATUS::PASS){++r.passed;continue;}
   if(w.state==V::STATUS::UNKNOWN)++r.unknown;
   else if(w.state==V::STATUS::FAIL){++r.failed;r.failed_mask|=1u<<i;}
   else return false;
   r.affected_mask|=1u<<i;
  }
 }
 for(unsigned i=0;i<5;++i){
  if(r.affected_mask&(1u<<i))++r.affected_vistas;
  if(r.failed_mask&(1u<<i))++r.failed_vistas;
 }
 r.parity_known=r.unknown==0;
 r.parity=r.parity_known&&(r.passed&1u);
 r.all_25_pass=r.passed==25;
 const unsigned losses=r.failed+r.unknown;
 if(budget.stopped())r.state=STATE::O_LIMIT;
 else if(r.affected_vistas>2)r.state=STATE::LOCALITY_FAIL;
 else if(!losses)r.state=STATE::COMPLETE;
 else if(losses<=2)r.state=STATE::DEGRADED;
 else r.state=STATE::HOLD; // >2 losses within <=2 VISTAs unresolved
 out=r;return true;
}
// Historical R22/R23 are source compatibility only; no nested verdict used.
constexpr bool import_crown(const F::C::CROWN& old,COREAO& out) noexcept {
 COREAO c{};c.context=old.vistas.context;c.reasonable=old.reasonable;
 unsigned index=0;
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<5;++k)c.witness[index++]=old.vistas.view[i].lane[k];
 BUDGET b{};REPORT r{};if(!evaluate(c,b,r))return false;
 out=c;return true;
}
inline constexpr bool RECOVERY_PROVEN=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
