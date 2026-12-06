/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_ADAPTIVE_GLONASS_HPP
#define SWE_OCEANSTREAM_ADAPTIVE_GLONASS_HPP
#include "OCEANSTREAM_CHIP_JEWEL.hpp"
#include "OCEANSTREAM_MOSS_DAG.hpp"
#include "OCEANSTREAM_GLONASS.hpp"
namespace OCEANSTREAM::ADAPTIVE_GLONASS {
using U64=unsigned long long;namespace C=CHIPS;namespace R=WIDE_RATIO;namespace W=R::W;
enum class STATE:unsigned char{HOLD,EXACT,INVALID,CYCLIC,ARITHMETIC_HOLD,CONTRADICTION};
struct NARROW{
 using VALUE=C::NUMBER;unsigned budget{16};
 constexpr VALUE zero()const noexcept{return C::LIFT(0);}
 constexpr bool valid(const VALUE& v)const noexcept{return budget&&budget<=16&&C::VALID(v)&&v.used<=budget;}
 constexpr int compare(const VALUE& a,const VALUE& b)const noexcept{return C::COMPARE(a,b);}
 constexpr bool add(const VALUE& a,const VALUE& b,VALUE& out)const noexcept{const auto r=C::ADD(a,b,budget);if(r.state!=C::STATE::EXACT)return false;out=r.value;return true;}
 constexpr bool subtract(const VALUE& a,const VALUE& b,VALUE& out)const noexcept{const auto r=C::SUBTRACT(a,b);if(r.state!=C::STATE::EXACT||!valid(r.value))return false;out=r.value;return true;}
};
struct WIDE{
 using VALUE=R::WORD;
 constexpr VALUE zero()const noexcept{return R::LIFT(0);}
 constexpr bool valid(const VALUE& v)const noexcept{return R::VALID(v);}
 constexpr int compare(const VALUE& a,const VALUE& b)const noexcept{return R::COMPARE(a,b);}
 constexpr bool add(const VALUE& a,const VALUE& b,VALUE& out)const noexcept{if(!valid(a)||!valid(b))return false;const auto r=W::add(a,b);if(r.status!=W::Result::PASS||r.carry_or_borrow||!valid(r.value))return false;out=r.value;return true;}
 constexpr bool subtract(const VALUE& a,const VALUE& b,VALUE& out)const noexcept{if(!valid(a)||!valid(b))return false;const auto r=W::subtract(a,b);if(r.status!=W::Result::PASS||r.carry_or_borrow||!valid(r.value))return false;out=r.value;return true;}
};
template<class V>struct ESTIMATE{U64 identity{},revision{},receipt{};V duration{};bool known{};};
template<class V>struct WINDOW{V ES{},EF{},LS{},LF{},FLOAT{};bool critical{};};
template<class V,unsigned N>struct REPORT{STATE state{STATE::HOLD};U64 revision{};U64 identity[N]{};V finish{};WINDOW<V> window[N]{};bool critical_edge[N][N]{};};
template<class A,unsigned N,unsigned E>constexpr auto CALCULATE(const MOSS::TOPOLOGY::GRAPH<N,E>& graph,const ESTIMATE<typename A::VALUE>(&input)[N],U64 revision,const A& a) noexcept{
 using V=typename A::VALUE;REPORT<V,N> out{};out.revision=revision;
 const auto reject=[revision](STATE s) constexpr {REPORT<V,N> r{};r.revision=revision;r.state=s;return r;};
 if(!revision)return reject(STATE::INVALID);
 const auto dag=MOSS::DAG::inspect(graph);if(!dag.valid)return reject(STATE::INVALID);
 for(unsigned i=0;i<dag.count;++i)if(dag.cyclic[i])return reject(STATE::CYCLIC);
 if(!dag.inventory_complete||dag.count!=N||dag.ordered!=N)return out;
 V duration[N]{};bool seen[N]{};
 for(const auto& e:input){if(!e.known||!e.receipt||e.revision!=revision)return out;if(!a.valid(e.duration))return reject(STATE::ARITHMETIC_HOLD);unsigned i=0;while(i<N&&dag.identity[i]!=e.identity)++i;if(i==N||seen[i])return reject(STATE::INVALID);seen[i]=true;duration[i]=e.duration;}
 out.finish=a.zero();for(unsigned i=0;i<N;++i)out.identity[i]=dag.identity[i];
 for(unsigned k=0;k<N;++k){const unsigned v=dag.order[k];auto& w=out.window[v];w.ES=a.zero();for(unsigned u=0;u<N;++u)if(dag.adjacency[u][v]&&a.compare(out.window[u].EF,w.ES)>0)w.ES=out.window[u].EF;if(!a.add(w.ES,duration[v],w.EF))return reject(STATE::ARITHMETIC_HOLD);if(a.compare(w.EF,out.finish)>0)out.finish=w.EF;}
 for(unsigned k=N;k;--k){const unsigned v=dag.order[k-1];auto& w=out.window[v];w.LF=out.finish;for(unsigned u=0;u<N;++u)if(dag.adjacency[v][u]&&a.compare(out.window[u].LS,w.LF)<0)w.LF=out.window[u].LS;if(!a.subtract(w.LF,duration[v],w.LS)||!a.subtract(w.LS,w.ES,w.FLOAT))return reject(STATE::ARITHMETIC_HOLD);w.critical=a.compare(w.FLOAT,a.zero())==0;}
 for(unsigned u=0;u<N;++u)for(unsigned v=0;v<N;++v)out.critical_edge[u][v]=dag.adjacency[u][v]&&out.window[u].critical&&out.window[v].critical&&a.compare(out.window[u].EF,out.window[v].ES)==0;
 out.state=STATE::EXACT;return out;
}
constexpr bool SAME(const C::NUMBER& c,const R::WORD& w) noexcept{const auto r=CHIP_JEWEL::GROW(c);return r.state==C::STATE::EXACT&&W::same(r.value,w);}
template<unsigned N>constexpr STATE COMPARE(const REPORT<C::NUMBER,N>& c,const REPORT<R::WORD,N>& w) noexcept{
 if(c.state!=STATE::EXACT||w.state!=STATE::EXACT)return STATE::HOLD;
 if(c.revision!=w.revision||!SAME(c.finish,w.finish))return STATE::CONTRADICTION;
 for(unsigned i=0;i<N;++i){const auto& x=c.window[i];const auto& y=w.window[i];if(c.identity[i]!=w.identity[i]||x.critical!=y.critical||!SAME(x.ES,y.ES)||!SAME(x.EF,y.EF)||!SAME(x.LS,y.LS)||!SAME(x.LF,y.LF)||!SAME(x.FLOAT,y.FLOAT))return STATE::CONTRADICTION;for(unsigned j=0;j<N;++j)if(c.critical_edge[i][j]!=w.critical_edge[i][j])return STATE::CONTRADICTION;}
 return STATE::EXACT;
}
// Pure dual calculation; caller owns actual concurrency and storage reservation.
template<unsigned N>struct DUAL{REPORT<C::NUMBER,N> narrow{};REPORT<R::WORD,N> wide{};STATE comparison{STATE::HOLD};unsigned chip_budget{};};
template<unsigned N,unsigned E>constexpr DUAL<N> OBSERVE(const MOSS::TOPOLOGY::GRAPH<N,E>& g,const GLONASS::ESTIMATE(&e)[N],U64 rev,unsigned budget,unsigned limit,bool wide_available) noexcept{
 DUAL<N> out{};if(!budget||budget>limit||limit>16)return out;
 ESTIMATE<C::NUMBER> c[N]{};ESTIMATE<R::WORD> w[N]{};
 for(unsigned i=0;i<N;++i){c[i]={e[i].identity,e[i].revision,e[i].receipt,C::LIFT(e[i].duration),e[i].known};w[i]={e[i].identity,e[i].revision,e[i].receipt,R::LIFT(e[i].duration),e[i].known};}
 for(unsigned b=budget;b<=limit;++b){out.chip_budget=b;out.narrow=CALCULATE(g,c,rev,NARROW{b});if(out.narrow.state!=STATE::ARITHMETIC_HOLD)break;}
 if(wide_available)out.wide=CALCULATE(g,w,rev,WIDE{});
 out.comparison=COMPARE(out.narrow,out.wide);return out;
}
}
#endif
