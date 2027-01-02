/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R02.hpp"
namespace F=GLONASS::BIOFIZZ::FLEC_R02;
namespace B=F::B;
constexpr bool boundary() noexcept {
 F::SOURCE s{};s.A={1,2,3,4,5};s.profile={192000,F::DOMAIN::RF_COORDINATE,96000};s.count=F::CAP;
 s.first_sample=~F::U(0)-F::N*F::CAP;
 for(unsigned j=0;j<F::CAP;++j)for(unsigned n=0;n<F::N;++n)s.frame[j].x[n]=-32768;
 F::LEDGER t{};F::CALCULUS c{};F::Z_CL_INE z{};
 if(!F::analyze(F::MODE::GOLDEN,s,t)||!F::pipi(s,t)||!F::calculus(s,c)||
 t.time_square!=68719476736LL||t.freq_square!=274877906944LL||
 !F::same(c.square_integral,{68719476736LL,192000})||
 !F::same(c.mean_square,{68719476736LL,64})||
 !F::zcline(s.profile,3,z)||z.mapped_num!=192000||
 t.frame[15].sample_index!=s.first_sample+60)return false;
 auto bad=s;bad.first_sample++;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.profile.carrier_Hz=95999;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.profile.carrier_Hz=F::MAX_HZ;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.count=0;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.count=F::CAP+1;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.count=1;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 auto tamper=t;tamper.frame[0].bin[3].z.absolute_num++;
 if(F::pipi(s,tamper))return false;
 tamper=t;tamper.frame[15].sample_index--;
 if(F::pipi(s,tamper))return false;
 tamper=t;tamper.by_bin[0]--;
 if(F::pipi(s,tamper))return false;
 tamper=t;tamper.A.route++;
 if(F::pipi(s,tamper))return false;
 F::GUARD_RECORD g{};
 if(!F::guard({0,40},{41,80},g)||g.kind!=F::GUARD::SEPARATED||g.signed_gap_num!=1)return false;
 if(!F::guard({20,30},{0,40},g)||g.kind!=F::GUARD::OVERLAP||g.signed_gap_num!=-20)return false;
 if(F::guard({0,0},{0,40},g)||g.signed_gap_num!=-20)return false;
 F::RATIO r{7,9};const F::L y[F::CAP]={50,35,25};
 if(F::riemann_right(y,2,2,1,r)||!F::same(r,{7,9})||
 F::polynomial_right(0,r)||!F::same(r,{7,9}))return false;
 return F::polynomial_right(1000000,r)&&F::same(r,{15000027000009LL,1000000000000LL});
}
static_assert(boundary());
int main(){
 unsigned count=0;
 constexpr unsigned rates[]={1,44100,48001,192000};
 for(unsigned rate:rates)for(unsigned n=1;n<=F::CAP;++n){
  F::SOURCE s{};s.A={1,2,3,4,5};s.profile={rate,F::DOMAIN::BASEBAND,0};s.count=n;s.first_sample=5;
  for(unsigned j=0;j<n;++j)s.frame[j]={{F::L(j),2,-F::L(j),-2}};
  F::LEDGER t{};F::CALCULUS c{};
  if(!F::analyze(F::MODE::GOLDEN,s,t)||!F::pipi(s,t)||!F::calculus(s,c))return 1;
  F::L sum=0;for(unsigned j=0;j<n;++j)sum+=2*F::L(j)*j+8;
  if(t.time_square!=sum||t.freq_square!=4*sum||!F::same(c.square_integral,{sum,F::L(rate)}))return 2;
  if(n<F::CAP){auto bad=t;bad.frame[n].bin[0].magnitude_sq=1;if(F::pipi(s,bad))return 3;}
  ++count;
 }
 return count==64&&boundary()&&F::fixture()&&F::RELEASE_HOLD?0:4;
}
