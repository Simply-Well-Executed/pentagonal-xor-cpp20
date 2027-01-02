/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_DISPATCH.hpp"
namespace D=GLONASS::BIOFIZZ::FLEC_R09::DISPATCH;namespace M=D::M;
static D::OWNER owner;
static bool line(const char* label,M::U value) noexcept {
 char b[128]{};unsigned i=0;
 while(i<80&&label[i]){b[i]=label[i];++i;}b[i++]='=';
 char rev[20]{};unsigned n=0;
 do{rev[n++]=static_cast<char>('0'+value%10);value/=10;}while(value);
 while(n)b[i++]=rev[--n];b[i++]='\r';b[i++]='\n';
 DWORD written=0;return WriteFile(GetStdHandle(STD_OUTPUT_HANDLE),b,i,&written,nullptr)!=FALSE&&written==i;
}
static bool faults() noexcept {
 if(!line("fault_count",owner.fault_count())||!line("fault_overflow",owner.fault_overflow()))return false;
 for(unsigned i=0;i<owner.fault_count();++i){
  D::FAULT_RECORD f{};
  if(!owner.read_fault(i,f)||!line("fault_kind",static_cast<unsigned>(f.kind))||
 !line("fault_error",f.error)||!line("fault_observation",f.observation)||!line("fault_slot",f.slot))return false;
 }
 return true;
}
static bool run(const D::JOB* jobs,unsigned n,bool cancel,D::WITNESS (&out)[M::CAP]) noexcept {
 const bool launched=owner.start(jobs,n,cancel);
 if(!launched)owner.request_cancel();
 const bool drained=owner.drain(20000);
 unsigned got=0;const bool archived=drained&&owner.archive(out,got);
 const bool logged=faults();
 return launched&&drained&&archived&&got==n&&logged&&!owner.poisoned();
}
int main(){
 constexpr M::U base=268435456;
 if(!owner.open(base)||!line("qpc_frequency",static_cast<M::U>(owner.counter_frequency())))return 1;
 const D::JOB pair[]={{{1,1},D::MAX_N},{{2,2},D::MAX_N-1}};
 D::WITNESS w[M::CAP]{};
 if(!run(pair,2,false,w))return 2;
 for(unsigned i=0;i<2;++i){
  if(!M::same(pair[i].token,w[i].token)||w[i].phase!=D::PHASE::RELEASED||!w[i].result||
   w[i].cancelled||w[i].exit_code||w[i].start_wait!=WAIT_OBJECT_0+1||
   w[i].sum!=D::serial(pair[i].n)||w[i].begin<0||w[i].end<w[i].begin)return 3;
  if(!line("job",w[i].token.job)||!line("thread",w[i].thread)||
    !line("begin_qpc",static_cast<M::U>(w[i].begin))||!line("end_qpc",static_cast<M::U>(w[i].end)))return 4;
 }
 const LONGLONG lo=w[0].begin>w[1].begin?w[0].begin:w[1].begin;
 const LONGLONG hi=w[0].end<w[1].end?w[0].end:w[1].end;
 // Zero interval overlap is an evidence HAZARD, not proof of parallel execution.
 if(!line("positive_interval_overlap",hi>lo))return 5;
 const D::JOB cancelled[]={{{3,3},D::MAX_N}};
 if(!run(cancelled,1,true,w)||!w[0].cancelled||w[0].result||w[0].exit_code!=2||
   w[0].start_wait!=WAIT_OBJECT_0||w[0].begin||w[0].end)return 6;
 const D::JOB stale[]={{{4,3},1}};M::U pages=0;
 if(owner.start(stale,1)||!owner.pages(pages)||pages!=base/M::PAGE||owner.fault_count())return 7;
 return D::RELEASE_HOLD?0:8;
}
