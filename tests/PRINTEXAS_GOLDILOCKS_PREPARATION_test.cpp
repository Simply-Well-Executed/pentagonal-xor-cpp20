// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_GOLDILOCKS_PREPARATION.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace H=G::HOPSCOTCH;namespace P=G::PREPARATION;
constexpr bool same(const P::TICKET& a,const P::TICKET& b) noexcept {
 return a.key.queue==b.key.queue&&a.key.first_serial==b.key.first_serial&&a.serial==b.serial&&
 a.route.cell==b.route.cell&&a.route.partition==b.route.partition&&a.route.offset==b.route.offset&&a.route.source==b.route.source;
}
// Independent literal source partition -> owner mapping; no HOPSCOTCH
// function used to manufacture expected tickets.
constexpr P::TICKET expected(P::KEY key,unsigned source) noexcept {
 const unsigned owner[]={0,3,2,1,0,3,2,1};
 return {key,key.first_serial+source,{static_cast<H::CELL>(owner[source/16]),source/16,source%16,source}};
}
constexpr bool boundaries(){
 P::WINDOW w;P::TICKET sentinel{{99,99},99,{H::CELL::G,7,15,127}},out=sentinel;
 if(w.peek(out)!=G::STATUS::HOLD||!same(out,sentinel)||w.ticket(0,out)||!same(out,sentinel)||
    w.mark(sentinel)!=G::STATUS::HOLD||w.take(sentinel)!=G::STATUS::HOLD)return false;
 if(w.bind({0,1})||w.bind({1,0})||w.bind({1,~G::U{0}-126})||!w.bind({23,100})||
    w.bind({23,228})||!w.conserved())return false;
 const P::KEY key{23,100};
 auto zero=expected(key,0),one=expected(key,1);
 if(w.take(zero)!=G::STATUS::HOLD||w.mark(one)!=G::STATUS::ACCEPTED||
    w.peek(out)!=G::STATUS::HOLD||!same(out,sentinel)||w.take(one)!=G::STATUS::CONTRADICTED)return false;
 auto bad=zero;bad.key.queue=24;if(w.mark(bad)!=G::STATUS::CONTRADICTED)return false;
 bad=zero;bad.key.first_serial=101;if(w.mark(bad)!=G::STATUS::CONTRADICTED)return false;
 bad=zero;++bad.serial;if(w.mark(bad)!=G::STATUS::CONTRADICTED)return false;
 bad=zero;bad.route.cell=H::CELL::E;if(w.mark(bad)!=G::STATUS::CONTRADICTED)return false;
 bad=zero;bad.route.source=128;if(w.mark(bad)!=G::STATUS::CONTRADICTED)return false;
 if(w.pending()!=1||w.handed_off()||!w.conserved()||w.mark(zero)!=G::STATUS::ACCEPTED||
    w.mark(zero)!=G::STATUS::CONTRADICTED||w.peek(out)!=G::STATUS::ACCEPTED||!same(out,zero))return false;
 bad=zero;++bad.serial;
 if(w.take(bad)!=G::STATUS::CONTRADICTED||w.pending()!=2||w.handed_off()||
    w.take(zero)!=G::STATUS::ACCEPTED||w.mark(zero)!=G::STATUS::CONTRADICTED||
    w.take(zero)!=G::STATUS::CONTRADICTED||w.peek(out)!=G::STATUS::ACCEPTED||!same(out,one)||
    w.take(one)!=G::STATUS::ACCEPTED||w.pending()||w.handed_off()!=2||!w.conserved())return false;
 return w.peek(out)==G::STATUS::HOLD&&same(out,one);
}
static_assert(boundaries());
bool full_window(P::KEY key) noexcept {
 P::WINDOW w;if(!w.bind(key))return false;
 const unsigned order[]={0,3,6,1,4,7,2,5};
 // Reverse preparation order: intentionally create a canonical gap.
 for(unsigned i=128;i>0;--i){
  const unsigned k=i-1,source=order[k/16]*16+k%16;
  P::TICKET t{};
  if(!w.ticket(k,t)||!same(t,expected(key,source))||
     w.mark(t)!=G::STATUS::ACCEPTED||w.pending()!=129-i||!w.conserved())return false;
  if(i>1){
   P::TICKET sentinel{{99,99},99,{H::CELL::G,7,15,127}},out=sentinel;
   if(w.peek(out)!=G::STATUS::HOLD||!same(out,sentinel))return false;
  }
 }
 for(unsigned source=0;source<128;++source){
  const auto t=expected(key,source);P::TICKET back{};
  if(w.peek(back)!=G::STATUS::ACCEPTED||!same(back,t)||w.take(t)!=G::STATUS::ACCEPTED||
     w.pending()!=127-source||w.handed_off()!=source+1||!w.conserved()||
     w.mark(t)!=G::STATUS::CONTRADICTED)return false;
 }
 auto sentinel=expected(key,127),out=sentinel;
 return w.peek(out)==G::STATUS::EMPTY&&same(out,sentinel)&&
  w.take(sentinel)==G::STATUS::EMPTY&&!w.bind(key)&&!w.pending()&&w.handed_off()==128;
}
int main(){
 if(!boundaries())return 1;
 if(!full_window({23,100}))return 2;
 if(!full_window({24,~G::U{0}-127}))return 3;
 return 0;
}
