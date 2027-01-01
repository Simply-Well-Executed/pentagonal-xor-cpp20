/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using U=M::U;
constexpr U MAX=~0ULL,CAP=640ULL;
static_assert(sizeof(U)==8&&'0'==48&&'A'==65&&'\n'==10);
enum class Choice:U { unreviewed,yes,pass,dissent,time };
enum class Action:U { inspect,record };
struct Review {U sequence{},event{};Choice choice{};};
struct Report {U cycle{},protocol{},scope{},subject{},model_source{},evidence_source{};
 Review prior{};Action action{};U event{};Choice requested{};};
struct Copy {char bytes[CAP]{};U length{};};
struct Witness {Report original{};Review current{};Copy copy{};
 bool event_recorded{},local_yes_event{},independent_approval{},release_authority{};};
constexpr bool eq36(Review a,Review b) noexcept {
 return a.sequence==b.sequence&&a.event==b.event&&a.choice==b.choice;
}
constexpr bool eq36(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.scope==b.scope&&a.subject==b.subject&&
 a.model_source==b.model_source&&a.evidence_source==b.evidence_source&&eq36(a.prior,b.prior)&&
 a.action==b.action&&a.event==b.event&&a.requested==b.requested;
}
constexpr bool eq36(const Witness& a,const Witness& b) noexcept {
 if(!eq36(a.original,b.original)||!eq36(a.current,b.current)||a.copy.length!=b.copy.length||
 a.event_recorded!=b.event_recorded||a.local_yes_event!=b.local_yes_event||
 a.independent_approval!=b.independent_approval||a.release_authority!=b.release_authority)return false;
 for(U i=0ULL;i<CAP;++i)if(a.copy.bytes[i]!=b.copy.bytes[i])return false;
 return true;
}
constexpr bool prior36(Review r) noexcept {
 return r.choice==Choice::unreviewed?(!r.sequence&&!r.event):
 static_cast<U>(r.choice)<=4ULL&&r.sequence&&r.event;
}
constexpr const char* choice36(Choice c) noexcept {
 switch(c){case Choice::yes:return "YES";case Choice::pass:return "PASS";
 case Choice::dissent:return "DISSENT";case Choice::time:return "TIME";
 default:return "UNREVIEWED";}
}
constexpr bool put36(Copy& c,char b) noexcept {
 if(c.length>=CAP-1ULL)return false;
 c.bytes[c.length++]=b;return true;
}
// Only fixed internal NUL-terminated literals supplied, never external strings.
constexpr bool literal36(Copy& c,const char* s) noexcept {
 for(U i=0ULL;i<CAP;++i){if(!s[i])return true;if(!put36(c,s[i]))return false;}
 return false;
}
constexpr bool hex36(Copy& c,U n) noexcept {
 constexpr char digits[]="0123456789ABCDEF";
 for(U i=16ULL;i>0ULL;--i)
  if(!put36(c,digits[(n>>((i-1ULL)*4ULL))&15ULL]))return false;
 return true;
}
constexpr bool field36(Copy& c,const char* label,U n) noexcept {
 return literal36(c,label)&&hex36(c,n)&&put36(c,'\n');
}
constexpr bool word36(Copy& c,const char* label,const char* word) noexcept {
 return literal36(c,label)&&literal36(c,word)&&put36(c,'\n');
}
constexpr bool serialize36(Witness& w) noexcept {
 const auto& r=w.original;auto& c=w.copy;
 return literal36(c,"QUAREM-R01 SYNTHETIC-TEST-ONLY\n")&&
 field36(c,"cycle=",r.cycle)&&field36(c,"protocol=",r.protocol)&&
 field36(c,"scope=",r.scope)&&field36(c,"subject=",r.subject)&&
 field36(c,"model_source=",r.model_source)&&field36(c,"evidence_source=",r.evidence_source)&&
 field36(c,"prior_sequence=",r.prior.sequence)&&field36(c,"prior_event=",r.prior.event)&&
 word36(c,"prior_choice=",choice36(r.prior.choice))&&
 word36(c,"action=",w.event_recorded?"RECORD":"INSPECT")&&field36(c,"event=",r.event)&&
 word36(c,"requested=",choice36(r.requested))&&field36(c,"current_sequence=",w.current.sequence)&&
 field36(c,"current_event=",w.current.event)&&word36(c,"current_choice=",choice36(w.current.choice))&&
 word36(c,"event_recorded=",w.event_recorded?"TRUE":"FALSE")&&
 word36(c,"local_yes_event=",w.local_yes_event?"TRUE":"FALSE")&&
 literal36(c,"independent_approval=FALSE\nrelease_authority=FALSE\nnative=NOT_TESTED\nrelease=HOLD\n");
}
// Pure test-local transition. No real participant, vote, identity or approval.
constexpr bool project36(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.scope||!r.subject||!r.model_source||!r.evidence_source||
 r.model_source==r.evidence_source||!prior36(r.prior))return false;
 Witness w{};w.original=r;w.current=r.prior;
 if(r.action==Action::inspect){
  if(r.event||r.requested!=Choice::unreviewed)return false;
 }else if(r.action==Action::record){
  if(!r.event||r.event==r.prior.event||r.prior.sequence==MAX||
   static_cast<U>(r.requested)<1ULL||static_cast<U>(r.requested)>4ULL)return false;
  w.current={r.prior.sequence+1ULL,r.event,r.requested};
  w.event_recorded=true;w.local_yes_event=r.requested==Choice::yes;
 }else return false;
 if(!serialize36(w))return false;
 out=w;return true;
}
// Independent readback: fixed grammar, exact 16 hex digits, no normalization.
constexpr bool take36(const Copy& c,U& pos,const char* s) noexcept {
 for(U i=0ULL;i<CAP;++i){
  if(!s[i])return true;
  if(pos>=c.length||c.bytes[pos++]!=s[i])return false;
 }
 return false;
}
constexpr bool read36(const Copy& c,U& pos,const char* label,U expected) noexcept {
 if(!take36(c,pos,label))return false;U n=0ULL;
 for(U i=0ULL;i<16ULL;++i){
  if(pos>=c.length)return false;const char ch=c.bytes[pos++];
  U digit=16ULL;
  constexpr char digits[]="0123456789ABCDEF";
  for(U j=0ULL;j<16ULL;++j)if(ch==digits[j]){digit=j;break;}
  if(digit>=16ULL)return false;n=(n<<4ULL)|digit;
 }
 return n==expected&&take36(c,pos,"\n");
}
constexpr bool word_read36(const Copy& c,U& p,const char* label,const char* value) noexcept {
 return take36(c,p,label)&&take36(c,p,value)&&take36(c,p,"\n");
}
constexpr bool verify36(const Witness& w) noexcept {
 const auto& c=w.copy;const auto& r=w.original;U p=0ULL;
 if(c.length>=CAP||!c.length)return false;
 constexpr const char* words[]={"UNREVIEWED","YES","PASS","DISSENT","TIME"};
 const U prior=static_cast<U>(r.prior.choice),req=static_cast<U>(r.requested),
 cur=static_cast<U>(w.current.choice);
 if(prior>4ULL||req>4ULL||cur>4ULL)return false;
 if(!take36(c,p,"QUAREM-R01 SYNTHETIC-TEST-ONLY\n")||
 !read36(c,p,"cycle=",r.cycle)||!read36(c,p,"protocol=",r.protocol)||
 !read36(c,p,"scope=",r.scope)||!read36(c,p,"subject=",r.subject)||
 !read36(c,p,"model_source=",r.model_source)||!read36(c,p,"evidence_source=",r.evidence_source)||
 !read36(c,p,"prior_sequence=",r.prior.sequence)||!read36(c,p,"prior_event=",r.prior.event)||
 !word_read36(c,p,"prior_choice=",words[prior])||
 !word_read36(c,p,"action=",w.event_recorded?"RECORD":"INSPECT")||!read36(c,p,"event=",r.event)||
 !word_read36(c,p,"requested=",words[req])||!read36(c,p,"current_sequence=",w.current.sequence)||
 !read36(c,p,"current_event=",w.current.event)||!word_read36(c,p,"current_choice=",words[cur])||
 !word_read36(c,p,"event_recorded=",w.event_recorded?"TRUE":"FALSE")||
 !word_read36(c,p,"local_yes_event=",w.local_yes_event?"TRUE":"FALSE")||
 !take36(c,p,"independent_approval=FALSE\nrelease_authority=FALSE\nnative=NOT_TESTED\nrelease=HOLD\n")||
 p!=c.length)return false;
 for(U i=p;i<CAP;++i)if(c.bytes[i])return false;
 return !w.independent_approval&&!w.release_authority;
}
struct Shape {U seq,event;bool empty,reviewed,can_append;};
constexpr Shape shapes[]={{0ULL,0ULL,true,false,true},{1ULL,19ULL,false,true,true},
 {0ULL,19ULL,false,false,false},{1ULL,0ULL,false,false,false},
 {MAX,19ULL,false,true,false},{MAX-1ULL,19ULL,false,true,true}};
constexpr U tags[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,MAX};
constexpr U actions[]={0ULL,1ULL,2ULL,MAX},events[]={0ULL,20ULL,19ULL,MAX};
constexpr Report base36(Review prior,U action,U req,U event,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,15ULL,16ULL,prior,static_cast<Action>(action),event,static_cast<Choice>(req)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.scope=MAX-2ULL;r.subject=MAX-3ULL;
  r.model_source=MAX-4ULL;r.evidence_source=MAX-5ULL;}
 else if(p==2ULL){r.cycle=r.scope;r.protocol=r.model_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.scope=0ULL;
 else if(p==6ULL)r.subject=0ULL;
 else if(p==7ULL)r.model_source=0ULL;
 else if(p==8ULL)r.evidence_source=0ULL;
 else if(p==9ULL)r.evidence_source=r.model_source;
 return r;
}
constexpr Witness seed36(U s) noexcept {
 Witness w{};
 if(s){w.original=base36({},1ULL,3ULL,20ULL,0ULL);w.current={1ULL,20ULL,Choice::dissent};
  w.event_recorded=true;serialize36(w);}
 if(s==2ULL){w.original.scope=0ULL;w.copy.bytes[0]='!';w.independent_approval=w.release_authority=true;}
 return w;
}
constexpr bool challenge36(const Report& r,U seed,bool ok) noexcept {
 const auto before=r;const auto old=seed36(seed);auto w=old;
 if(project36(r,w)!=ok||!eq36(r,before))return false;
 if(!ok)return eq36(w,old);
 const bool record=r.action==Action::record;
 const Review expected=record?Review{r.prior.sequence+1ULL,r.event,r.requested}:r.prior;
 return eq36(w.original,r)&&eq36(w.current,expected)&&w.event_recorded==record&&
 w.local_yes_event==(record&&r.requested==Choice::yes)&&verify36(w);
}
constexpr bool flags36() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags36());
static_assert(challenge36(base36({},0ULL,0ULL,0ULL,0ULL),2ULL,true));
static_assert(challenge36(base36({1ULL,19ULL,Choice::yes},0ULL,0ULL,0ULL,0ULL),2ULL,true));
static_assert(challenge36(base36({},1ULL,0ULL,20ULL,0ULL),2ULL,false));
bool matrix36() noexcept {
 U calls=0ULL,yes=0ULL,inspects=0ULL,records=0ULL,choices[5]{};
 for(U pr:tags)for(const auto sh:shapes)for(U a:actions)for(U req:tags)
 for(U event:events)for(U p=0ULL;p<10ULL;++p)for(U seed=0ULL;seed<3ULL;++seed){
  const bool valid_prior=pr==0ULL?sh.empty:pr<=4ULL&&sh.reviewed;
  const bool valid_action=a==0ULL?!req&&!event:
   a==1ULL&&req>=1ULL&&req<=4ULL&&event&&event!=sh.event&&sh.can_append;
  const auto r=base36({sh.seq,sh.event,static_cast<Choice>(pr)},a,req,event,p);
  const bool ok=valid_prior&&valid_action&&p<3ULL;
  if(!challenge36(r,seed,ok))return false;++calls;
  if(ok){++yes;if(!a)++inspects;else{++records;++choices[req];}}
 }
 return calls==141120ULL&&yes==801ULL&&inspects==117ULL&&records==684ULL&&
 choices[1]==171ULL&&choices[2]==171ULL&&choices[3]==171ULL&&choices[4]==171ULL;
}
bool transitions36() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U seed=0ULL;seed<3ULL;++seed){
  auto w=seed36(seed);const auto init=base36({},0ULL,0ULL,0ULL,p);
  if(!project36(init,w)||w.local_yes_event||!verify36(w))return false;++calls;
  constexpr U act[]={1ULL,0ULL,1ULL,1ULL,1ULL,1ULL,1ULL,1ULL};
  constexpr U req[]={3ULL,0ULL,0ULL,4ULL,2ULL,1ULL,1ULL,3ULL};
  constexpr U id[]={20ULL,0ULL,21ULL,21ULL,22ULL,23ULL,23ULL,24ULL};
  for(U i=0ULL;i<8ULL;++i){
   const auto previous=w;const auto r=base36(w.current,act[i],req[i],id[i],p);
   const bool ok=i!=2ULL&&i!=6ULL;
   if(project36(r,w)!=ok)return false;++calls;
   if(!ok){if(!eq36(w,previous))return false;continue;}
   const bool record=act[i]==1ULL;
   const Review expected=record?Review{previous.current.sequence+1ULL,id[i],static_cast<Choice>(req[i])}:previous.current;
   if(!eq36(w.original,r)||!eq36(w.current,expected)||!verify36(w)||
    w.local_yes_event!=(record&&req[i]==1ULL)||w.event_recorded!=record)return false;
  }
  if(w.current.choice!=Choice::dissent||w.current.sequence!=5ULL)return false;
 }
 return calls==81ULL;
}
bool limits36() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U seed=0ULL;seed<3ULL;++seed){
  auto w=seed36(seed);const auto r=base36({MAX-1ULL,19ULL,Choice::time},1ULL,2ULL,MAX,p);
  if(!project36(r,w)||w.current.sequence!=MAX||!verify36(w)||w.local_yes_event)return false;++calls;
  const auto old=w;const auto bad=base36(w.current,1ULL,1ULL,20ULL,p);
  if(project36(bad,w)||!eq36(w,old))return false;++calls;
 }
 return calls==18ULL;
}
// Exact independent byte anchor for inspection of an empty synthetic record.
constexpr char empty_record36[]=
"QUAREM-R01 SYNTHETIC-TEST-ONLY\n"
"cycle=000000000000000B\n"
"protocol=000000000000000C\n"
"scope=000000000000000D\n"
"subject=000000000000000E\n"
"model_source=000000000000000F\n"
"evidence_source=0000000000000010\n"
"prior_sequence=0000000000000000\n"
"prior_event=0000000000000000\n"
"prior_choice=UNREVIEWED\n"
"action=INSPECT\n"
"event=0000000000000000\n"
"requested=UNREVIEWED\n"
"current_sequence=0000000000000000\n"
"current_event=0000000000000000\n"
"current_choice=UNREVIEWED\n"
"event_recorded=FALSE\n"
"local_yes_event=FALSE\n"
"independent_approval=FALSE\n"
"release_authority=FALSE\n"
"native=NOT_TESTED\n"
"release=HOLD\n";
constexpr bool anchor36() noexcept {
 Witness w{};const auto r=base36({},0ULL,0ULL,0ULL,0ULL);
 if(!project36(r,w)||!verify36(w)||w.copy.length!=sizeof(empty_record36)-1ULL)return false;
 for(U i=0ULL;i<sizeof(empty_record36);++i)if(w.copy.bytes[i]!=empty_record36[i])return false;
 return true;
}
static_assert(anchor36());
// Deliberate single-byte replacement at every occupied position plus one
// bad terminator and two invalid lengths. Verify rejects rather than normalizes.
bool copy_controls36() noexcept {
 Witness w{};const auto r=base36({},0ULL,0ULL,0ULL,0ULL);
 if(!project36(r,w)||!verify36(w)||!anchor36())return false;
 U checks=0ULL;
 for(U i=0ULL;i<w.copy.length;++i){
  auto bad=w;bad.copy.bytes[i]=bad.copy.bytes[i]=='!'?'?':'!';
  if(verify36(bad))return false;++checks;
 }
 auto bad=w;bad.copy.bytes[w.copy.length]='!';
 if(verify36(bad))return false;++checks;
 bad=w;bad.copy.length=0ULL;if(verify36(bad))return false;++checks;
 bad=w;bad.copy.length=CAP;if(verify36(bad))return false;++checks;
 return checks==554ULL;
}
}
int main(){
 if(!flags36())return 1;
 if(!matrix36())return 2;
 if(!transitions36())return 3;
 if(!limits36())return 4;
 if(!copy_controls36())return 5;
 return flags36()?0:6;
}
