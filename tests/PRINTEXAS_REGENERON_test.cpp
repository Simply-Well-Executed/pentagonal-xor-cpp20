// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_MEMORY_ADMISSION.hpp"
#include "../native/PRINTEXAS_REGENERON_WITNESS.hpp"
#include "../native/PRINTEXAS_MEMORY_JOB.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace R=G::REGENERON;
namespace D=G::DURABLE;namespace F=PRINTEXAS::FART_RX;namespace M=PRINTEXAS::MEMORY_ADMISSION;
// Synthetic independent authority for fixtures only; not an authenticated service.
struct AUTH {D::ANCHOR current{};};
bool current(G::U q,const D::ANCHOR& a,void* c) noexcept {
 return q==9&&R::same_anchor(a,static_cast<AUTH*>(c)->current);
}
bool advance(G::U q,const D::ANCHOR& a,void* c) noexcept {
 auto& s=static_cast<AUTH*>(c)->current;
 if(q!=9||a.sequence!=s.sequence+1||!D::nonzero(a.seal))return false;
 s=a;return true;
}
bool terminal(const D::EVENT& e,const G::BLOB<D::PAYLOAD>& b,void*) noexcept {
 D::DIGEST expected{};expected.value[0]=0x73;
 return e.queue==9&&e.sequence==2&&e.blob.address.serial==1&&
 b.address.serial==1&&b.address.source==11&&b.address.revision==12&&
 b.address.kind==13&&b.address.length==1&&b.address.seal==14&&b.bytes[0]==0x61&&
 F::equal_digest(e.terminal,expected);
}
bool reject_terminal(const D::EVENT&,const G::BLOB<D::PAYLOAD>&,void*) noexcept{return false;}
static R::JOURNAL live,replay,stale,rejected,gap;
namespace W=R::WITNESS;
// Synthetic keys only. Independent field-change and rejection cases.
bool binding(){
 W::KEY key{};key.bytes[0]=0x42;
 D::EVENT e{};e.queue=9;e.sequence=2;e.op=D::OP::retire;e.previous.value[0]=0x37;
 e.blob.address.serial=1;e.blob.address.source=11;e.blob.address.revision=12;e.blob.address.seal=14;
 G::BLOB<D::PAYLOAD> b{};b.address=e.blob.address;b.address.kind=13;b.address.length=1;b.bytes[0]=0x61;
 if(!W::tag(key,e,b,e.terminal)||!W::verify(e,b,&key))return false;
 auto wrong=key;wrong.bytes[0]^=1;if(W::verify(e,b,&wrong)||W::verify(e,b,nullptr))return false;
 auto changed=e;changed.queue++;if(W::verify(changed,b,&key))return false;
 changed=e;changed.sequence++;if(W::verify(changed,b,&key))return false;
 changed=e;changed.previous.value[0]^=1;if(W::verify(changed,b,&key))return false;
 changed=e;changed.terminal.value[0]^=1;if(W::verify(changed,b,&key))return false;
 auto payload=b;payload.bytes[0]^=1;if(W::verify(e,payload,&key))return false;
 payload=b;payload.address.kind++;if(W::verify(e,payload,&key))return false;
 payload=b;payload.address.revision++;if(W::verify(e,payload,&key))return false;
 payload=b;payload.bytes[1]=1;if(W::verify(e,payload,&key))return false;
 return true;
}
int main(){
 if(!binding())return 20;
 // Empty job only: inspect limits without assigning or launching a process.
 {M::JOB_LIMIT job;if(job.configured()||!job.create()||!job.configured()||job.create())return 21;}
 M::BUDGET budget;M::BUDGET::LEASE a,b;
 if(!budget.reserve(M::LIMIT-1,a)||a.charged()!=M::LIMIT||budget.reserve(1,b))return 1;
 a.release();if(budget.used()||!budget.reserve(4097,b)||b.charged()!=8192)return 2;
 b.release();if(budget.used())return 3;
 {M::ADMITTED_JOURNAL j;if(!j.create(budget,4096)||!j.get()||budget.used()<sizeof(R::JOURNAL)+4096)return 4;}
 if(budget.used())return 5;
 wchar_t dir[F::ID_CAP]{},root[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||n>MAX_PATH-80)return 6;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"regen-test-";for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);G::U stamp=(G::U(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr))return 7;
 AUTH auth{};D::ANCHOR first{},head{},sentinel{};G::BLOB<D::PAYLOAD> in{},out{};
 if(!live.recover(dir,9,auth.current,8,current,terminal,&auth))return 8;
 in.address.source=11;in.address.revision=12;in.address.kind=13;in.address.seal=14;in.address.length=1;in.bytes[0]=0x61;
 if(!live.append(in,first,advance,&auth)||!R::observe(dir,9,first))return 9;
 D::DIGEST evidence{};evidence.value[0]=0x73;
 if(live.retire(1,11,12,14,evidence,sentinel,advance,reject_terminal,&auth)||sentinel.sequence||!live.ready())return 10;
 if(!live.retire(1,11,12,14,evidence,head,advance,terminal,&auth)||head.sequence!=2)return 11;
 if(!replay.recover(dir,9,head,8,current,terminal,&auth)||replay.peek(out)!=G::STATUS::EMPTY)return 12;
 if(rejected.recover(dir,9,head,8,current,reject_terminal,&auth)||rejected.ready())return 13;
 if(stale.recover(dir,9,first,8,current,terminal,&auth)||stale.ready())return 14;
 // Nonconsecutive future record: immediate successor (3) is absent.
 wchar_t path[F::ID_CAP]{};if(!D::name(dir,9,4,path))return 15;
 HANDLE h=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 16;
 if(!CloseHandle(h))return 17;
 if(R::inventory(dir,9,2,8)||gap.recover(dir,9,head,8,current,terminal,&auth)||gap.ready())return 18;
 // Live writer must also refuse a gap introduced after successful recovery.
 if(live.append(in,sentinel,advance,&auth)||live.ready()||sentinel.sequence||auth.current.sequence!=2)return 19;
 return 0;
}
