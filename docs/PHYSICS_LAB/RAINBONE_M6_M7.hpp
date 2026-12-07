// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBONE.hpp"
namespace RAINBONE_M6_M7 {
using RAINBONE::U; using RAINBONE::I;
struct Key { U location, day_start, day_end, cutoff, protocol; };
constexpr bool valid(Key k) noexcept {return k.location&&k.protocol&&k.day_start<k.day_end&&k.cutoff<=k.day_start&&(k.day_end-k.day_start>=82800)&&(k.day_end-k.day_start<=90000);}
constexpr bool same(Key a,Key b) noexcept {return a.location==b.location&&a.day_start==b.day_start&&a.day_end==b.day_end&&a.cutoff==b.cutoff&&a.protocol==b.protocol;}
struct Extrema { I M6,M7; bool valid; };
struct Samples { Key key; U source,issued; I low,high; U next; unsigned count; bool failed; };
constexpr bool temperature(I x) noexcept {return x>=150000&&x<=350000;}
constexpr Samples begin(Key k,U source,U issue) noexcept {return {k,source,issue,0,0,k.day_start,0,!valid(k)||!source||!issue||issue>k.cutoff};}
// Hourly samples, half-open local-day UTC window. External timezone conversion required.
constexpr bool add(Samples& s,U timestamp,I mK) noexcept {
 if(s.failed||timestamp!=s.next||timestamp>=s.key.day_end||!temperature(mK)||s.key.day_end-timestamp<3600){s.failed=true;return false;}
 if(!s.count||mK<s.low)s.low=mK;
 if(!s.count||mK>s.high)s.high=mK;
 ++s.count;s.next+=3600;return true;
}
constexpr Extrema finish(const Samples& s) noexcept {return {s.low,s.high,!s.failed&&s.count&&s.next==s.key.day_end};}
struct Forecast { Key key; U source,issued,receipt; Extrema value; };
struct Observation { Key key; U source,receipt,available; Extrema value; };
constexpr bool good(Extrema e) noexcept {return e.valid&&temperature(e.M6)&&temperature(e.M7)&&e.M6<=e.M7;}
constexpr bool eligible(Forecast f,Key k) noexcept {return valid(k)&&same(f.key,k)&&f.source&&f.receipt&&f.issued&&f.issued<=k.cutoff&&good(f.value);}
constexpr U error(I a,I b) noexcept {return static_cast<U>(a>=b?a-b:b-a);}
struct Match { Key key; U rainbone_receipt,weatherbug_receipt,observed_receipt; U rainbone_low,rainbone_high,weatherbug_low,weatherbug_high; bool valid; };
constexpr Match compare(Forecast r,Forecast w,Observation o) noexcept {
 if(!eligible(r,o.key)||!eligible(w,o.key)||r.source==w.source||!o.source||o.source==r.source||o.source==w.source||!o.receipt||o.available<o.key.day_end||!good(o.value))return {};
 return {o.key,r.receipt,w.receipt,o.receipt,error(r.value.M6,o.value.M6),error(r.value.M7,o.value.M7),error(w.value.M6,o.value.M6),error(w.value.M7,o.value.M7),true};
}
struct Ledger { U count,rl,rh,wl,wh,last_day,location,protocol,lead; };
constexpr bool append(Ledger& l,Match m) noexcept {
 if(!m.valid||!valid(m.key)||!m.rainbone_receipt||!m.weatherbug_receipt||!m.observed_receipt||l.count>=1000000||m.key.day_start<=l.last_day||m.rainbone_low>200000||m.rainbone_high>200000||m.weatherbug_low>200000||m.weatherbug_high>200000)return false;
 U lead=m.key.day_start-m.key.cutoff;
 if(l.count&&(l.location!=m.key.location||l.protocol!=m.key.protocol||l.lead!=lead))return false;
 l.location=m.key.location;l.protocol=m.key.protocol;l.lead=lead;l.last_day=m.key.day_start;++l.count;
 l.rl+=m.rainbone_low;l.rh+=m.rainbone_high;l.wl+=m.weatherbug_low;l.wh+=m.weatherbug_high;return true;
}
constexpr bool fixtures() noexcept {
 Key k{1,86400,172800,43200,1};auto s=begin(k,1,40000);
 for(unsigned i=0;i<24;++i)if(!add(s,k.day_start+3600*i,280000+1000*i))return false;
 auto e=finish(s);if(!e.valid||e.M6!=280000||e.M7!=303000)return false;
 Forecast r{k,1,40000,1,e},w{k,2,41000,2,{281000,305000,true}};
 Observation o{k,3,3,172800,{279000,304000,true}};
 auto m=compare(r,w,o);Ledger l{};
 if(!m.valid||m.rainbone_low!=1000||m.weatherbug_low!=2000||!append(l,m)||append(l,m))return false;
 w.issued=50000;if(compare(r,w,o).valid)return false;
 auto g=begin(k,1,40000);return !add(g,k.day_start+3600,280000)&&!finish(g).valid;
}
static_assert(fixtures());
// M6/M7 sampled extrema, not continuous daily extrema. Receipts are supplied,
// not authenticated. Exact MAE is each accumulated error divided by count.
}
