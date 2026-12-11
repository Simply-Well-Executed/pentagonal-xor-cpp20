// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_03.hpp"
#include "SILVERTHREAD_07.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_03::REVISION_02 {
struct SUMMARY { STATISTICS ticks; U protocol,unit,scale; bool valid; };
constexpr SUMMARY MEASURE(const LONGA& a) noexcept {
 const auto r=SILVERTHREAD_03::MEASURE(a);
 return {r,a.protocol,a.unit,a.scale,r.valid};
}
// Exact physical variance is ticks.numerator / (ticks.pop_den * scale^2).
// No scale multiplication, rounding, or participant inference.
template<unsigned N> constexpr bool EXPORT(const LONGA& a,
 SILVERTHREAD_07::ROW (&rows)[N]) noexcept {
 if(!VALID(a)||a.count!=N)return false;
 constexpr U MAX_I=9223372036854775807ULL;
 for(unsigned i=0;i<N;++i)
  if(a.records[i].datum>MAX_I||a.records[i].source>MAX_I)return false;
 for(unsigned i=0;i<N;++i)rows[i]={static_cast<I>(a.records[i].datum),
  a.records[i].value,static_cast<I>(a.records[i].source)};
 return true;
}
constexpr bool fixtures() noexcept {
 LONGA a{1,2,10,9,{},true};
 for(unsigned i=0;i<9;++i)a.records[i]={1,i+1ULL,1,static_cast<I>(i+1)};
 auto s=REVISION_02::MEASURE(a);SILVERTHREAD_07::ROW rows[9]{};
 if(!s.valid||s.scale!=10||!EXPORT(a,rows))return false;
 auto d=SILVERTHREAD_07::BUILD(rows);
 if(!d.valid||d.pop_variance.num!=s.ticks.numerator||d.pop_variance.den!=s.ticks.pop_den)return false;
 a.records[8].datum=~0ULL;
 return !EXPORT(a,rows)&&rows[8].datum_id==9;
}
static_assert(fixtures());
}
// Exported rows are a tick-coordinate view, not a replacement for LONGA custody.
// Revisions and physical scale remain in source LONGA/SUMMARY.
