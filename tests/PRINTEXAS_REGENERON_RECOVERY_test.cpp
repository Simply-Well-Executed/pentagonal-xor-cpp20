// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_REGENERON_HIGH_WATER.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace R=G::REGENERON;namespace D=G::DURABLE;
namespace C=R::RECOVERY;namespace A=R::AUTHORITY;namespace F=PRINTEXAS::FART_RX;
namespace M=PRINTEXAS::MEMORY_ADMISSION;
struct FIXTURE {C::TRUST expected{};bool approval{};};
bool trust(G::U q,const C::TRUST& t,void* p) noexcept {
 const auto& f=*static_cast<FIXTURE*>(p);return q==23&&R::same_anchor(t.floor,f.expected.floor)&&R::same_anchor(t.current,f.expected.current);
}
bool approve(G::U q,const C::TRUST& t,void* p) noexcept{return trust(q,t,p)&&static_cast<FIXTURE*>(p)->approval;}
bool terminal(const D::EVENT&,const G::BLOB<D::PAYLOAD>&,void*) noexcept{return false;}
bool child(const wchar_t* root,const wchar_t* suffix,wchar_t (&out)[F::ID_CAP]) noexcept{
 unsigned n=0;for(;root[n];++n){if(n==F::ID_CAP-1)return false;out[n]=root[n];}
 for(unsigned i=0;suffix[i];++i){if(n==F::ID_CAP-1)return false;out[n++]=suffix[i];}out[n]=0;return true;
}
namespace H=R::HIGH_WATER;
struct LIVE_FIXTURE {H::ASSERTION assertion{};G::U receipt{};D::ANCHOR floor{};unsigned calls{};bool available{true};};
bool fetch_live(G::U q,H::ASSERTION& a,G::U& receipt,D::ANCHOR& floor,void* p) noexcept {
 auto& f=*static_cast<LIVE_FIXTURE*>(p);++f.calls;
 if(!f.available||q!=f.assertion.queue)return false;
 a=f.assertion;receipt=f.receipt;floor=f.floor;return true;
}
bool signed_floor(){
 R::WITNESS::KEY key{};key.bytes[0]=0x41;
 H::ASSERTION a{};a.queue=23;a.receipt=8;a.trust.floor.sequence=1;a.trust.floor.seal.value[0]=1;
 a.trust.current.sequence=2;a.trust.current.seal.value[0]=2;
 if(!H::tag(key,a,a.tag)||!H::verify(key,a,23,8,a.trust.floor,a.trust))return false;
 if(H::verify(key,a,23,9,a.trust.floor,a.trust)||H::verify(key,a,24,8,a.trust.floor,a.trust))return false;
 auto stale=a;stale.receipt=7;if(!H::tag(key,stale,stale.tag)||H::verify(key,stale,23,8,a.trust.floor,a.trust))return false;
 auto wrong=key;wrong.bytes[0]^=1;if(H::verify(wrong,a,23,8,a.trust.floor,a.trust))return false;
 auto floor=a.trust.current;if(H::verify(key,a,23,8,floor,a.trust))return false;
 auto changed=a;changed.trust.current.seal.value[1]=1;
 if(H::verify(key,changed,23,8,changed.trust.floor,changed.trust))return false;
 H::CONTEXT context{&key,&a,8,a.trust.floor};
 if(!H::verify_trust(23,a.trust,&context)||H::verify_trust(24,a.trust,&context))return false;
 LIVE_FIXTURE live{a,8,a.trust.floor};H::LIVE_CONTEXT fresh{&key,fetch_live,&live};
 if(!H::verify_live(23,a.trust,&fresh)||live.calls!=1)return false;
 live.receipt=9;
 if(H::verify_live(23,a.trust,&fresh)||live.calls!=2)return false;
 live.receipt=8;live.available=false;
 return !H::verify_live(23,a.trust,&fresh)&&live.calls==3;
}
struct REVOCATION {
 C::TRUST expected{};unsigned checks{},deny_at{};bool approved{};
};
bool changing_trust(G::U q,const C::TRUST& t,void* context) noexcept {
 auto& v=*static_cast<REVOCATION*>(context);++v.checks;
 return q==23&&v.checks<v.deny_at&&R::same_anchor(t.floor,v.expected.floor)&&R::same_anchor(t.current,v.expected.current);
}
bool changing_approval(G::U q,const C::TRUST& t,void* context) noexcept {
 auto& v=*static_cast<REVOCATION*>(context);
 v.approved=q==23&&R::same_anchor(t.current,v.expected.current);return v.approved;
}
// Hold scratch on the heap under the same admission policy as repair.
class REPLAY_FIXTURE {
 M::BUDGET::LEASE lease_{};
public:
 D::JOURNAL* replay{};
 explicit REPLAY_FIXTURE(M::BUDGET& b) noexcept {
  if(!b.reserve(sizeof(D::JOURNAL)+65536,lease_))return;
  try{replay=new D::JOURNAL;}catch(...){lease_.release();}
 }
 ~REPLAY_FIXTURE(){delete replay;}
 REPLAY_FIXTURE(const REPLAY_FIXTURE&)=delete;
 REPLAY_FIXTURE& operator=(const REPLAY_FIXTURE&)=delete;
};
bool quarantined(D::JOURNAL& j) noexcept {
 D::ANCHOR anchor{};anchor.sequence=99;
 G::BLOB<D::PAYLOAD> blob{};blob.address.serial=99;
 G::BLOB<D::PAYLOAD> input{};input.address.source=2;input.address.revision=3;
 input.address.kind=4;input.address.seal=5;input.address.length=1;input.bytes[0]=0x61;
 return !j.ready()&&!j.anchor(anchor)&&anchor.sequence==99&&
  j.peek(blob)==G::STATUS::HOLD&&blob.address.serial==99&&
  !j.append(input,anchor)&&anchor.sequence==99;
}
struct LATE_RECORD {
 C::TRUST expected{};const wchar_t* path{};unsigned calls{};bool created{};unsigned trigger{2};
};
bool late_record(G::U q,const C::TRUST& t,void* p) noexcept {
 auto& x=*static_cast<LATE_RECORD*>(p);
 if(q!=23||!R::same_anchor(t.current,x.expected.current)||!R::same_anchor(t.floor,x.expected.floor))return false;
 if(++x.calls==x.trigger){
  HANDLE h=CreateFileW(x.path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  x.created=CloseHandle(h)!=0;
  if(!x.created)return false;
 }
 return true;
}
bool approve_late(G::U q,const C::TRUST& t,void* p) noexcept {
 const auto& x=*static_cast<LATE_RECORD*>(p);
 return q==23&&R::same_anchor(t.current,x.expected.current)&&R::same_anchor(t.floor,x.expected.floor);
}
int main(){
 if(!signed_floor())return 20;
 wchar_t root[MAX_PATH]{},dir[F::ID_CAP]{},journal[F::ID_CAP]{},authority[F::ID_CAP]{},file[F::ID_CAP]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>MAX_PATH-100)return 1;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"regen-crash-";for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);G::U stamp=(G::U(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr)||!child(dir,L"\\journal",journal)||!child(dir,L"\\authority",authority)||
 !CreateDirectoryW(journal,nullptr)||!CreateDirectoryW(authority,nullptr))return 2;
 D::EVENT e{};e.queue=23;e.sequence=1;e.op=D::OP::append;
 e.blob.address.serial=1;e.blob.address.source=2;e.blob.address.revision=3;e.blob.address.kind=4;e.blob.address.length=1;e.blob.address.seal=5;e.blob.bytes[0]=0x61;
 D::WIRE w{};if(!D::encode(e,w)||!D::name(journal,23,1,file)||!D::publish(file,w))return 3;
 A::KEY key{};key.bytes[0]=0x81;FIXTURE f{};M::BUDGET memory;
 auto repair=[&](const C::TRUST& t){return C::repair_missing(journal,authority,23,key,t,8,memory,trust,terminal,approve,&f);};
 // Event ahead of authority must never promote itself.
 if(repair(f.expected)!=C::STATE::HOLD)return 4;
 f.expected.current={1,D::seal(w)};f.expected.floor=f.expected.current;
 if(!A::publish(authority,23,f.expected.current,key))return 5;
 // Direct inspection must never expose a ready queue with a missing
 // local checkpoint. Preserve the classification and its source files.
 {
  REPLAY_FIXTURE scratch(memory);
  if(!scratch.replay||C::inspect(journal,authority,23,key,f.expected,8,*scratch.replay,trust,terminal,&f)!=
     C::STATE::MISSING_LOCAL_CHECKPOINT||!quarantined(*scratch.replay))return 27;
 }
 if(memory.used())return 28;
 // Missing local checkpoint, but no operator approval.
 if(repair(f.expected)!=C::STATE::HOLD||R::observe(journal,23,f.expected.current))return 6;
 f.approval=true;auto rollback=f.expected;rollback.current={};
 if(repair(rollback)!=C::STATE::HOLD)return 7;
 if(repair(f.expected)!=C::STATE::REPAIRED||!R::observe(journal,23,f.expected.current)||memory.used())return 8;
 if(repair(f.expected)!=C::STATE::CONSISTENT)return 9;
 // A consistent local replay is not a current-authority receipt.
 // Revoke after the initial trust check; no repair approval or mutation.
 REVOCATION consistent_revoked{f.expected,0,2,false};
 if(C::repair_missing(journal,authority,23,key,f.expected,8,memory,changing_trust,terminal,changing_approval,&consistent_revoked)!=C::STATE::HOLD||
    consistent_revoked.checks!=2||consistent_revoked.approved||memory.used()||
    !R::observe(journal,23,f.expected.current))return 26;
 // The raw replay instance must also be unusable after post-replay
 // revocation, not merely accompanied by a HOLD status.
 {
  REPLAY_FIXTURE scratch(memory);REVOCATION revoke{f.expected,0,2,false};
  if(!scratch.replay||C::inspect(journal,authority,23,key,f.expected,8,*scratch.replay,changing_trust,terminal,&revoke)!=
     C::STATE::HOLD||revoke.checks!=2||!quarantined(*scratch.replay))return 29;
  if(scratch.replay->recover_verified(journal,23,f.expected.current,8,terminal,&f))return 30;
 }
 if(memory.used())return 31;
 // A previously recovered instance cannot remain ready after reuse
 // with invalid inputs. Historical records are unchanged.
 {
  REPLAY_FIXTURE scratch(memory);
  if(!scratch.replay||C::inspect(journal,authority,23,key,f.expected,8,*scratch.replay,trust,terminal,&f)!=
     C::STATE::CONSISTENT||!scratch.replay->ready())return 32;
  if(C::inspect(journal,authority,0,key,f.expected,8,*scratch.replay,trust,terminal,&f)!=
     C::STATE::HOLD||!quarantined(*scratch.replay))return 33;
 }
 if(memory.used())return 34;
 // A nonconsecutive record appears during the final trust callback.
 // Detect the changed inventory without overwriting or repairing it.
 if(!D::name(journal,23,3,file))return 10;
 {
  REPLAY_FIXTURE scratch(memory);LATE_RECORD late{f.expected,file};
  if(!scratch.replay||C::inspect(journal,authority,23,key,f.expected,8,*scratch.replay,late_record,terminal,&late)!=
     C::STATE::HOLD||late.calls!=2||!late.created||!quarantined(*scratch.replay))return 35;
 }
 if(memory.used())return 36;
 HANDLE h=CreateFileW(file,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 11;
 LARGE_INTEGER late_size{};const bool preserved=GetFileSizeEx(h,&late_size)&&late_size.QuadPart==0;
 if(!CloseHandle(h)||!preserved)return 37;
 if(repair(f.expected)!=C::STATE::HOLD||memory.used())return 12;
 if(C::distinct_directories(journal,journal)||!C::distinct_directories(journal,authority))return 13;
 // Separate crash fixture: existing torn local checkpoint is never repaired in place.
 wchar_t j2[F::ID_CAP]{},a2[F::ID_CAP]{};
 if(!child(dir,L"\\torn-journal",j2)||!child(dir,L"\\torn-authority",a2)||
 !CreateDirectoryW(j2,nullptr)||!CreateDirectoryW(a2,nullptr)||
 !D::name(j2,23,1,file)||!D::publish(file,w)||!A::publish(a2,23,f.expected.current,key)||
 !R::checkpoint_path(j2,23,1,file))return 14;
 h=CreateFileW(file,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 15;
 unsigned char marker=0x5a;DWORD wrote=0;bool ok=WriteFile(h,&marker,1,&wrote,nullptr)&&wrote==1&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;if(!ok)return 16;
 if(C::repair_missing(j2,a2,23,key,f.expected,8,memory,trust,terminal,approve,&f)!=C::STATE::HOLD)return 17;
 h=CreateFileW(file,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 18;
 LARGE_INTEGER length{};unsigned char back=0;DWORD got=0;
 ok=GetFileSizeEx(h,&length)&&length.QuadPart==1&&ReadFile(h,&back,1,&got,nullptr)&&got==1&&back==marker;
 if(!CloseHandle(h))ok=false;if(!ok||memory.used())return 19;
 // Three independent crash windows, each on fresh files. Trust may be
 // revoked after approval, immediately before CREATE_NEW or after creation.
 for(unsigned i=0;i<3;++i){
  wchar_t j[F::ID_CAP]{},a[F::ID_CAP]{};
  wchar_t js[]=L"\\revoke-j0",as[]=L"\\revoke-a0";
  js[9]=as[9]=wchar_t(L'0'+i);
  if(!child(dir,js,j)||!child(dir,as,a)||!CreateDirectoryW(j,nullptr)||!CreateDirectoryW(a,nullptr)||
   !D::name(j,23,1,file)||!D::publish(file,w)||!A::publish(a,23,f.expected.current,key))return 21;
  // Verify calls: initial inspect entry/exit, post-approval,
  // second inspect entry/exit, pre-publication, post-write inspect
  // entry/exit, final receipt.
  REVOCATION v{f.expected,0,i==0?3u:i==1?6u:7u,false};
  if(C::repair_missing(j,a,23,key,v.expected,8,memory,changing_trust,terminal,changing_approval,&v)!=C::STATE::HOLD||
   !v.approved||memory.used()||v.checks!=v.deny_at)return 22;
  if(!R::checkpoint_path(j,23,1,file))return 23;
  if(i<2){if(GetFileAttributesW(file)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 24;}
  else if(!R::observe(j,23,f.expected.current))return 25;
 }
 // Last trust callback returns true but leaves a newly arrived future
 // record. A successful callback is not evidence of unchanged stores.
 // Use separate fresh roots for journal and authority cases; preserve files.
 for(unsigned i=0;i<2;++i){
  wchar_t j[F::ID_CAP]{},a[F::ID_CAP]{},late_path[F::ID_CAP]{};
  const wchar_t* jl=i?L"\\late-final-j1":L"\\late-final-j0";
  const wchar_t* al=i?L"\\late-final-a1":L"\\late-final-a0";
  if(!child(dir,jl,j)||!child(dir,al,a)||!CreateDirectoryW(j,nullptr)||!CreateDirectoryW(a,nullptr)||
     !D::name(j,23,1,file)||!D::publish(file,w)||!A::publish(a,23,f.expected.current,key))return 38;
  if(i?!A::path(a,23,3,late_path):!D::name(j,23,3,late_path))return 39;
  LATE_RECORD late{f.expected,late_path,0,false,9};
  if(C::repair_missing(j,a,23,key,f.expected,8,memory,late_record,terminal,approve_late,&late)!=C::STATE::HOLD||
     late.calls!=9||!late.created||memory.used()||!R::observe(j,23,f.expected.current))return 40;
  HANDLE future=CreateFileW(late_path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(future==INVALID_HANDLE_VALUE)return 41;
  LARGE_INTEGER future_size{};const bool intact=GetFileSizeEx(future,&future_size)&&future_size.QuadPart==0;
  if(!CloseHandle(future)||!intact)return 42;
 }
 return 0;
}
