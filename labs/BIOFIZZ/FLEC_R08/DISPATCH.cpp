/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R08_RESOURCE.hpp"
namespace D=GLONASS::BIOFIZZ::FLEC_R08::DISPATCH;
namespace R=GLONASS::BIOFIZZ::FLEC_R08::RESOURCE;
namespace S=D::S;namespace M=D::M;
// Process-lifetime owner so a failed join never leaves dangling worker arguments.
static D::OWNER owner;
static bool line(const char* label,M::U value) noexcept {
 char b[128]{};unsigned i=0;while(label[i]&&i<80){b[i]=label[i];++i;}
 b[i++]='=';char rev[20]{};unsigned n=0;
 do{rev[n++]=static_cast<char>('0'+value%10);value/=10;}while(value);
 while(n)b[i++]=rev[--n];b[i++]='\r';b[i++]='\n';
 DWORD written=0;return WriteFile(GetStdHandle(STD_OUTPUT_HANDLE),b,i,&written,nullptr)!=FALSE&&written==i;
}
static bool sample() noexcept {
 R::SAMPLE s{};
 return R::sample(owner,s)&&R::within_sample(s)&&s.counter>=0&&
 line("reserved_pages",s.reserved_pages)&&line("private_commit",s.private_commit)&&
 line("working_set",s.working_set)&&line("peak_working_set",s.peak_working_set)&&
 line("peak_pagefile",s.peak_pagefile)&&line("sample_qpc",static_cast<M::U>(s.counter));
}
int main(){
 constexpr M::U base=268435456;constexpr unsigned jobs=5;
 if(!owner.open(base)||!line("qpc_frequency",static_cast<M::U>(owner.counter_frequency()))||!sample())return 1;
 static D::OWNER competing;
 if(competing.open(base))return 18;
 S::INPUT in{};in.base_bytes=base;in.count=jobs;in.worker_limit=3;
 for(unsigned i=0;i<jobs;++i)in.job[i]={{i+1,i+1},D::WORKSPACE,D::STACK,D::OUTPUT,D::OVERHEAD};
 S::PLAN g{},v{};
 if(!S::schedule(S::MODE::GOLDEN,in,g)||!S::schedule(S::MODE::VAMPIRE,in,v))return 2;
 D::WITNESS retained[2][jobs]{};unsigned measured_pairs=0,positive=0;
 for(unsigned mode=0;mode<2;++mode){
  const auto& plan=mode? v:g;
  for(unsigned wave=0;wave<plan.waves;++wave){
   D::JOB batch[M::CAP]{};unsigned count=0;
   for(unsigned i=0;i<jobs;++i)if(plan.dispatch[i].wave==wave){
    batch[count++]={{plan.dispatch[i].token.job,plan.dispatch[i].token.generation+mode*jobs},D::MAX_N-i};
   }
   if(!owner.start(batch,count)){
    owner.request_cancel();owner.drain(10000);return 3;
   }
   if(!sample()){owner.request_cancel();owner.drain(10000);return 4;}
   if(!owner.drain(10000)){owner.request_cancel();return 5;}
   // No unarchived wave may be overwritten.
   if(owner.start(batch,count))return 6;
   D::WITNESS w[M::CAP]{};unsigned got=0;
   if(!owner.archive(w,got)||got!=count||!sample())return 7;
   R::OVERLAP overlap{};
   if(!R::overlap(w,got,overlap))return 8;
   if(!mode){measured_pairs+=overlap.comparable_pairs;positive+=overlap.positive_pairs;}
   for(unsigned i=0;i<got;++i){
    if(w[i].phase!=D::PHASE::RELEASED||!w[i].result||w[i].cancelled||w[i].exit_code||
       !M::same(w[i].token,batch[i].token)||w[i].sum!=D::serial(batch[i].n)||
       w[i].begin<0||w[i].end<w[i].begin)return 9;
    const unsigned j=static_cast<unsigned>(w[i].token.job-1);if(j>=jobs)return 10;
    retained[mode][j]=w[i];
    if(!line("mode",mode)||!line("job",w[i].token.job)||!line("generation",w[i].token.generation)||
       !line("thread",w[i].thread)||!line("begin_qpc",static_cast<M::U>(w[i].begin))||
       !line("end_qpc",static_cast<M::U>(w[i].end))||!line("sum",w[i].sum))return 11;
   }
  }
 }
 for(unsigned i=0;i<jobs;++i)if(retained[0][i].sum!=retained[1][i].sum||!retained[0][i].result||!retained[1][i].result)return 12;
 // Deterministic pre-gate cancellation, not a simulated successful result.
 const D::JOB cancelled[]={{ {99,99}, D::MAX_N }};
 if(!owner.start(cancelled,1,true)){owner.request_cancel();owner.drain(10000);return 13;}
 if(!owner.drain(10000))return 14;
 D::WITNESS w[M::CAP]{};unsigned got=0;M::U reserved=0;
 if(!owner.archive(w,got)||got!=1||!w[0].cancelled||w[0].result||w[0].exit_code!=2||
 !owner.pages(reserved)||reserved!=base/M::PAGE||!sample())return 15;
 if(!line("golden_comparable_pairs",measured_pairs)||!line("golden_positive_interval_pairs",positive))return 16;
 // Zero overlap remains a concurrency HAZARD; structural test success is not acceptance.
 return D::RELEASE_HOLD&&!owner.poisoned()?0:17;
}
