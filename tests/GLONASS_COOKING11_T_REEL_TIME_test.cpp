/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_REEL_TIME.hpp"
namespace T=GLONASS::COOKING11::T;
namespace R=T::REEL_TIME;
using R::RESULT;
bool FIXTURES() noexcept {
 constexpr T::K::BINDING b{23,1,7,9};
 T::J::RECORD r{};r.custody={23,1,7};r.integer.value=83;
 const T::ESSENCE e(r);constexpr T::G::CLOCK start{2,80,true};
 R::JOURNAL<128> j(e,b,start,17,1000);
 if(j.BEGIN()!=RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<56;++i)if(j.STEP()!=RESULT::ACCEPTED)return false;
 if(j.SAVEPOINT()!=RESULT::ACCEPTED)return false;
 R::RECORD save{};if(!j.READ(57,save)||save.lsn!=1058)return false;
 for(unsigned i=0;i<3;++i)if(j.STEP()!=RESULT::ACCEPTED)return false;
 R::RECORD prior{};if(!j.READ(60,prior)||prior.after!=59)return false;
 if(j.ROLLBACK(save.lsn)!=RESULT::ACCEPTED||j.STATE().seam!=56)return false;
 R::RECORD compensation{},unchanged{};
 if(!j.READ(61,compensation)||compensation.lsn!=1062||compensation.previous!=1061||
 compensation.target!=1058||compensation.before!=59||compensation.after!=56||
 compensation.op!=R::OP::COMPENSATE||!j.READ(60,unchanged)||!R::SAME(prior,unchanged))return false;
 if(j.ROLLBACK(save.lsn)!=RESULT::REJECTED||j.COMMIT()!=RESULT::REJECTED||j.SIZE()!=62)return false;
 if(j.STATE().clock.tick!=3||j.STATE().clock.tock!=36)return false;
 for(unsigned i=56;i<113;++i)if(j.STEP()!=RESULT::ACCEPTED)return false;
 if(j.COMMIT()!=RESULT::ACCEPTED||j.ACTIVE()||j.SIZE()!=120||j.STEP()!=RESULT::REJECTED)return false;
 R::JOURNAL<128> replay(e,b,start,17,1000);
 for(unsigned i=0;i<j.SIZE();++i){
  R::RECORD rec{};if(!j.READ(i,rec)||rec.lsn!=1001+i)return false;
  if(i==61){
   auto bad=rec;bad.target++;if(replay.REPLAY(bad)!=RESULT::REJECTED||replay.SIZE()!=i)return false;
   bad=rec;bad.previous--;if(replay.REPLAY(bad)!=RESULT::REJECTED||replay.SIZE()!=i)return false;
   bad=rec;bad.after++;if(replay.REPLAY(bad)!=RESULT::REJECTED||replay.SIZE()!=i)return false;
  }
  if(replay.REPLAY(rec)!=RESULT::ACCEPTED)return false;
 }
 if(replay.ACTIVE()||replay.STATE().seam!=113||!T::VERIFY(replay.STATE(),r,b))return false;
 R::JOURNAL<2> tiny(e,b,start,18);
 if(tiny.BEGIN()!=RESULT::ACCEPTED||tiny.STEP()!=RESULT::ACCEPTED||
 tiny.STEP()!=RESULT::HOLD||tiny.SIZE()!=2||tiny.STATE().seam!=1)return false;
 R::JOURNAL<2> edge(e,b,start,19,~R::U{0}-1);
 if(edge.BEGIN()!=RESULT::ACCEPTED||edge.STEP()!=RESULT::HOLD||edge.SIZE()!=1)return false;
 R::JOURNAL<4> abort(e,b,start,20);
 if(abort.BEGIN()!=RESULT::ACCEPTED||abort.STEP()!=RESULT::ACCEPTED||
 abort.ABORT()!=RESULT::ACCEPTED||abort.ACTIVE()||abort.STATE().seam!=0)return false;
 return T::VERIFY(abort.STATE(),r,b)&&T::J::SAME(e.COREAO(),r);
}
int main(){return FIXTURES()?0:1;}
