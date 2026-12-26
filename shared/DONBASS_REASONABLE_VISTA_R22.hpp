/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_ZCLINE_REASONABLE_R20.hpp"
namespace SWE::DONBASS::BUF33::VISTA_R22 {
namespace J=::SWE::DONBASS::BUF33::REASONABLE_R20;
using U=unsigned long long;
enum class ROUTE:unsigned { FASTPI,LONGPI,THAGHTCHER,CALCI,CALCU };
enum class VIEW:unsigned { VISTA23=23,VISTA32=32,VISTA56=56,VISTA64=64,VISTA89=89 };
enum class STATUS:unsigned { UNKNOWN,FAIL,PASS };
enum class AXIS:unsigned { X,Y,Z,UNSPECIFIED };
inline constexpr VIEW VIEWS[5]={VIEW::VISTA23,VIEW::VISTA32,VIEW::VISTA56,VIEW::VISTA64,VIEW::VISTA89};
inline constexpr ROUTE ROUTES[5]={ROUTE::FASTPI,ROUTE::LONGPI,ROUTE::THAGHTCHER,ROUTE::CALCI,ROUTE::CALCU};
struct CLINE { AXIS associated_axis,displayed_cline; };
constexpr CLINE cline(ROUTE r) noexcept {
 if(r==ROUTE::FASTPI)return {AXIS::X,AXIS::Y};
 if(r==ROUTE::LONGPI)return {AXIS::Y,AXIS::X};
 if(r==ROUTE::THAGHTCHER)return {AXIS::Z,AXIS::Z}; // Z association candidate
 return {AXIS::UNSPECIFIED,AXIS::UNSPECIFIED};
}
// ZED established before CALCI / CALCU. IDs are caller-provided references,
// not authenticated observations or proof of a signed rotation.
struct ZED { U frame{},source{},revision{}; bool supine{}; int z_percent{}; };
constexpr bool valid(ZED z) noexcept {
 return z.frame&&z.source&&z.revision&&z.supine&&z.z_percent>=-100&&z.z_percent<=100;
}
constexpr bool same(ZED a,ZED b) noexcept {
 return a.frame==b.frame&&a.source==b.source&&a.revision==b.revision&&
 a.supine==b.supine&&a.z_percent==b.z_percent;
}
struct WITNESS {
 VIEW view{}; ROUTE route{}; ZED context{};
 STATUS state{STATUS::UNKNOWN}; U evidence{};
};
struct PENTAGON { WITNESS lane[5]{}; };
struct NESTED { ZED context{}; PENTAGON view[5]{}; };
struct PARITY { bool known{},value{},complete{}; };
constexpr bool summarize(const STATUS (&s)[5],PARITY& out) noexcept {
 PARITY v{true,false,true};
 for(auto x:s){
  if(x==STATUS::UNKNOWN){v.known=false;v.complete=false;}
  else if(x==STATUS::FAIL)v.complete=false;
  else if(x==STATUS::PASS)v.value=!v.value;
  else return false;
 }
 if(!v.known)v.value=false; // absent value, not an observed false
 out=v;return true;
}
struct REPORT {
 PARITY inner[5]{},outer{};
 bool all_25_pass{},reasonable_formed{};
};
constexpr bool evaluate(const NESTED& in,const J::JEWLA& reasonable,REPORT& out) noexcept {
 if(!valid(in.context))return false;
 REPORT r{};r.reasonable_formed=J::consistent(reasonable);
 STATUS all[5]{};
 for(unsigned i=0;i<5;++i){
  STATUS s[5]{};
  for(unsigned k=0;k<5;++k){
   const auto& w=in.view[i].lane[k];
   if(w.view!=VIEWS[i]||w.route!=ROUTES[k]||!same(w.context,in.context)||
      (w.state!=STATUS::UNKNOWN&&!w.evidence))return false;
   s[k]=w.state;
  }
  if(!summarize(s,r.inner[i]))return false;
  // Outer XOR uses resolved inner XOR outputs, not fabricated agreement.
  all[i]=!r.inner[i].known?STATUS::UNKNOWN:
    r.inner[i].value?STATUS::PASS:STATUS::FAIL;
 }
 if(!summarize(all,r.outer))return false;
 r.all_25_pass=r.reasonable_formed;
 for(auto a:r.inner)r.all_25_pass=r.all_25_pass&&a.complete;
 // Outer parity completeness alone is not 25-lane agreement.
 out=r;return true;
}
inline constexpr bool VISTA_TRANSFORMS_DEFINED=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
static_assert(cline(ROUTE::FASTPI).associated_axis==AXIS::X&&
 cline(ROUTE::FASTPI).displayed_cline==AXIS::Y&&
 cline(ROUTE::LONGPI).associated_axis==AXIS::Y&&
 cline(ROUTE::LONGPI).displayed_cline==AXIS::X);
}
