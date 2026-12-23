// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_REGENERON_RECOVERY.hpp"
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
int main(){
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
 // Missing local checkpoint, but no operator approval.
 if(repair(f.expected)!=C::STATE::HOLD||R::observe(journal,23,f.expected.current))return 6;
 f.approval=true;auto rollback=f.expected;rollback.current={};
 if(repair(rollback)!=C::STATE::HOLD)return 7;
 if(repair(f.expected)!=C::STATE::REPAIRED||!R::observe(journal,23,f.expected.current)||memory.used())return 8;
 if(repair(f.expected)!=C::STATE::CONSISTENT)return 9;
 // New nonconsecutive record: do not overwrite or repair around it.
 if(!D::name(journal,23,3,file))return 10;
 HANDLE h=CreateFileW(file,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE||!CloseHandle(h))return 11;
 if(repair(f.expected)!=C::STATE::HOLD||memory.used())return 12;
 return 0;
}
