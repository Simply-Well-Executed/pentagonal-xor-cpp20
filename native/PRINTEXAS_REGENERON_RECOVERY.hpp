// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_REGENERON_AUTHORITY.hpp"
#include "PRINTEXAS_MEMORY_ADMISSION.hpp"
namespace PRINTEXAS::GOLDILOCKS::REGENERON::RECOVERY {
namespace A=AUTHORITY;namespace M=PRINTEXAS::MEMORY_ADMISSION;
// Only the independently authenticated current anchor is eligible.
// FLOOR is an externally retained anti-rollback checkpoint, not derived
// from either local store. A newer floor cannot be silently discarded.
struct TRUST {ANCHOR floor{},current{};};
using VERIFY_TRUST=bool (*)(U,const TRUST&,void*) noexcept;
using AUTHORIZE_REPAIR=bool (*)(U,const TRUST&,void*) noexcept;
enum class STATE {HOLD,CONSISTENT,MISSING_LOCAL_CHECKPOINT,REPAIRED};
inline bool valid(const TRUST& t) noexcept {
 return t.floor.sequence<=t.current.sequence&&
 (t.floor.sequence?D::nonzero(t.floor.seal):!D::nonzero(t.floor.seal))&&
 (t.current.sequence?D::nonzero(t.current.seal):!D::nonzero(t.current.seal))&&
 (t.floor.sequence!=t.current.sequence||same_anchor(t.floor,t.current));
}
inline bool directory_identity(const wchar_t* path,BY_HANDLE_FILE_INFORMATION& out) noexcept {
 if(!F::local_path(path))return false;
 HANDLE h=CreateFileW(path,FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,
 FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 BY_HANDLE_FILE_INFORMATION info{};
 bool ok=GetFileType(h)==FILE_TYPE_DISK&&GetFileInformationByHandle(h,&info)&&
 (info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)&&!(info.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT);
 if(!CloseHandle(h))ok=false;
 if(!ok)return false;out=info;return true;
}
inline bool distinct_directories(const wchar_t* a,const wchar_t* b) noexcept {
 BY_HANDLE_FILE_INFORMATION x{},y{};
 return directory_identity(a,x)&&directory_identity(b,y)&&
 (x.dwVolumeSerialNumber!=y.dwVolumeSerialNumber||x.nFileIndexHigh!=y.nFileIndexHigh||x.nFileIndexLow!=y.nFileIndexLow);
}
// Bounded disk-only reconciliation after external callbacks. No trust,
// approval or terminal callback in this function; do not expose a newly
// ready queue or repair receipt based on a pre-callback inventory.
inline bool reconcile_chain(const wchar_t* journal,const wchar_t* authority,U queue,
 const A::KEY& key,const TRUST& trust,U budget,bool missing) noexcept {
 const U n=trust.current.sequence;
 if(!valid(trust)||!queue||!F::local_path(journal)||!F::local_path(authority)||
    n>budget||(missing&&!n))return false;
 const U anchors=missing?n-1:n;
 auto counts=[&]() noexcept {
  if(!A::inventory(authority,queue,n,budget)||!inventory_counts(journal,queue,n,anchors,budget))return false;
  if(missing){
   wchar_t path[F::ID_CAP]{};
   if(!checkpoint_path(journal,queue,n,path)||GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES||
      GetLastError()!=ERROR_FILE_NOT_FOUND)return false;
  }
  return true;
 };
 if(!counts())return false;
 ANCHOR prior{};
 for(U i=1;i&&i<=n;++i){
  wchar_t name[F::ID_CAP]{};D::WIRE wire{};D::EVENT e{};ANCHOR remote{};
  if(!D::name(journal,queue,i,name)||!D::read(name,wire)||!D::decode(wire,e)||
   e.queue!=queue||e.sequence!=i||!F::equal_digest(e.previous,prior.seal)||
   !A::read(authority,queue,i,key,remote)||!same_anchor(remote,{i,D::seal(wire)}))return false;
  if((!missing||i<n)&&!observe(journal,queue,remote))return false;
  if(i==trust.floor.sequence&&!same_anchor(remote,trust.floor))return false;
  prior=remote;
 }

 return same_anchor(prior,trust.current)&&counts();
}
// Replay scratch is externally admitted; never allocate a second full
// FIFO on the stack. No repair of a torn existing file or ahead event.
inline STATE inspect(const wchar_t* journal,const wchar_t* authority,U queue,
 const A::KEY& key,const TRUST& trust,U budget,D::JOURNAL& replay,
 VERIFY_TRUST verify,D::VERIFY_TERMINAL terminal,void* context) noexcept {
 // A previously recovered scratch object is not reusable evidence for
 // another inspection, even when the new inputs fail preflight.
 if(replay.ready()){replay.quarantine();return STATE::HOLD;}
 if(!verify||!terminal||!valid(trust)||!queue||!F::local_path(journal)||!F::local_path(authority)||
 !distinct_directories(journal,authority)||
 trust.current.sequence>budget||!verify(queue,trust,context))return STATE::HOLD;
 A::STORE store;
 if(!store.recover(authority,queue,key,trust.current,budget))return STATE::HOLD;
 const U n=trust.current.sequence;
 const bool full=inventory(journal,queue,n,budget);
 bool missing=false;
 if(!full){
  if(!n||!inventory_counts(journal,queue,n,n-1,budget))return STATE::HOLD;
  wchar_t name[F::ID_CAP]{};
  if(!checkpoint_path(journal,queue,n,name)||GetFileAttributesW(name)!=INVALID_FILE_ATTRIBUTES||
     GetLastError()!=ERROR_FILE_NOT_FOUND)return STATE::HOLD;
  missing=true;
 }
 if(!reconcile_chain(journal,authority,queue,key,trust,budget,missing)||
    !replay.recover_verified(journal,queue,trust.current,budget,terminal,context))return STATE::HOLD;
 // A replay or terminal witness check may have taken time. Revalidate
 // external trust and then recheck both bounded inventories and the
 // current authority record. This is not an atomic cross-store snapshot;
 // the caller must serialize all store access.
 if(!verify(queue,trust,context)||
    !store.verify_current(queue,trust.current)||
    !reconcile_chain(journal,authority,queue,key,trust,budget,missing)){
  replay.quarantine();return STATE::HOLD;
 }
 // A missing checkpoint is a repair classification, never a ready
 // journal. Even a consistent observation is not dispatch authority.
 if(missing)replay.quarantine();
 return missing?STATE::MISSING_LOCAL_CHECKPOINT:STATE::CONSISTENT;
}
struct REPAIR_AUTHORIZATION {U queue;TRUST trust;VERIFY_TRUST verify;void* context;};
inline bool already_authorized(U q,const ANCHOR& a,void* p) noexcept {
 const auto* expected=static_cast<const REPAIR_AUTHORIZATION*>(p);
 return expected&&q==expected->queue&&same_anchor(a,expected->trust.current)&&
 expected->verify&&expected->verify(q,expected->trust,expected->context);
}
// Explicit review only. The remote authority must already contain the
// complete authenticated event; no authority advancement, retry or dispatch.
// CREATE_NEW preserves any concurrent or torn evidence. Fresh restart needed.
inline STATE repair_missing(const wchar_t* journal,const wchar_t* authority,U queue,
 const A::KEY& key,const TRUST& trust,U budget,M::BUDGET& memory,
 VERIFY_TRUST verify,D::VERIFY_TERMINAL terminal,AUTHORIZE_REPAIR approve,void* context) noexcept {
 if(!approve)return STATE::HOLD;
 M::BUDGET::LEASE lease;
 if(!memory.reserve(sizeof(D::JOURNAL)+65536,lease))return STATE::HOLD;
 D::JOURNAL* replay=nullptr;try{replay=new D::JOURNAL;}catch(...){return STATE::HOLD;}
 STATE state=inspect(journal,authority,queue,key,trust,budget,*replay,verify,terminal,context);
 delete replay;replay=nullptr;
 if(state!=STATE::MISSING_LOCAL_CHECKPOINT)return state;
 if(!approve(queue,trust,context)||!verify(queue,trust,context))return STATE::HOLD;
 // Approval may take time: replay the same authenticated state again after it.
 try{replay=new D::JOURNAL;}catch(...){return STATE::HOLD;}
 state=inspect(journal,authority,queue,key,trust,budget,*replay,verify,terminal,context);
 delete replay;
 if(state!=STATE::MISSING_LOCAL_CHECKPOINT)return STATE::HOLD;
 REPAIR_AUTHORIZATION copy{queue,trust,verify,context};
 if(!persist(journal,queue,trust.current,already_authorized,&copy)||!inventory(journal,queue,trust.current.sequence,budget))return STATE::HOLD;
 // No repaired receipt until fresh authority and complete post-write replay agree.
 replay=nullptr;try{replay=new D::JOURNAL;}catch(...){return STATE::HOLD;}
 state=inspect(journal,authority,queue,key,trust,budget,*replay,verify,terminal,context);
 delete replay;
 if(state!=STATE::CONSISTENT||!verify(queue,trust,context))return STATE::HOLD;
 // The final live authority callback is itself a check/use boundary.
 // Reconcile both complete chains and inventories after it, with no
 // further external callback before reporting REPAIRED.
 return reconcile_chain(journal,authority,queue,key,trust,budget,false)?
  STATE::REPAIRED:STATE::HOLD;
}
inline constexpr bool RELEASE_HOLD=true;
}
