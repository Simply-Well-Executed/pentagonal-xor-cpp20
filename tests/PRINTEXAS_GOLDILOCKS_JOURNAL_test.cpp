// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_GOLDILOCKS_JOURNAL.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;
namespace D=G::DURABLE;
namespace F=PRINTEXAS::FART_RX;
// Avoid aggregate large stack allocations; keep evidence files after fixture.
// No scanner/printer invocation or delivery replay.
static D::JOURNAL initial,restarted,stale,wrong,budget,torn,strict,strict_replay;
bool verify_strict(const D::EVENT& e,const G::BLOB<D::PAYLOAD>& b,void*) noexcept {
 return e.queue==2&&e.sequence==2&&e.terminal.value[0]==0x73&&b.address.serial==1&&b.bytes[0]==0x61;
}
int main(){
 wchar_t dir[F::ID_CAP]{},root[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||n>MAX_PATH-80)return 1;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"gold-journal-";for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);G::U stamp=(G::U(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr))return 2;
 D::ANCHOR genesis{},head{},first{},sentinel{};
 if(!initial.recover(dir,1,genesis,0)||!initial.ready())return 3;
 G::BLOB<D::PAYLOAD> in{},out{};in.address.source=1;in.address.revision=2;in.address.length=1;in.address.kind=3;in.address.seal=4;
 in.bytes[0]=0x61;if(!initial.append(in,first)||first.sequence!=1)return 4;
 head=first;
 for(unsigned i=1;i<128;++i){in.bytes[0]=static_cast<unsigned char>(i);if(!initial.append(in,head))return 5;}
 if(head.sequence!=128||initial.append(in,sentinel)||sentinel.sequence)return 6;
 D::DIGEST witness{};witness.value[0]=1;
 D::DIGEST zero{};
 if(initial.retire(2,1,2,4,witness,sentinel)||initial.retire(1,1,2,4,zero,sentinel)||sentinel.sequence)return 7;
 if(initial.peek(out)!=G::STATUS::ACCEPTED||out.address.serial!=1||out.bytes[0]!=0x61)return 8;
 if(!initial.retire(1,1,2,4,witness,head)||head.sequence!=129)return 9;
 in.bytes[0]=0x7f;if(!initial.append(in,head)||head.sequence!=130)return 10;
 if(!restarted.recover(dir,1,head,130)||restarted.peek(out)!=G::STATUS::ACCEPTED||out.address.serial!=2||out.bytes[0]!=1)return 11;
 if(stale.recover(dir,1,first,130)||stale.peek(out)!=G::STATUS::HOLD)return 12;
 auto bad=head;bad.seal.value[0]^=1;
 if(wrong.recover(dir,1,bad,130)||wrong.peek(out)!=G::STATUS::HOLD)return 13;
 if(budget.recover(dir,1,head,129)||budget.peek(out)!=G::STATUS::HOLD)return 14;
 wchar_t name[F::ID_CAP]{};D::WIRE wire{};D::EVENT event{};
 if(!D::name(dir,1,1,name)||!D::read(name,wire)||!D::decode(wire,event)||event.sequence!=1||event.blob.bytes[0]!=0x61)return 15;
 for(unsigned i=0;i<D::SIZE;++i){auto changed=wire;changed.bytes[i]^=1;if(D::decode(changed,event))return 16;}
 // Torn successor is never interpreted as absence or automatically retried.
 if(!D::name(dir,1,131,name))return 17;
 HANDLE h=CreateFileW(name,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 18;
 DWORD wrote=0;bool ok=WriteFile(h,wire.bytes,8,&wrote,nullptr)&&wrote==8&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;if(!ok)return 19;
 if(torn.recover(dir,1,head,130)||torn.peek(out)!=G::STATUS::HOLD)return 20;
 if(restarted.retire(2,1,2,4,witness,sentinel)||restarted.ready()||restarted.peek(out)!=G::STATUS::HOLD)return 21;
 // Strict recovery must not fall back to the legacy retirement method.
 D::ANCHOR verified{};in.bytes[0]=0x61;
 if(!strict.recover_verified(dir,2,genesis,2,verify_strict,nullptr)||!strict.append(in,verified))return 22;
 witness.value[0]=0x73;
 if(strict.retire(1,1,2,4,witness,sentinel)||sentinel.sequence||strict.peek(out)!=G::STATUS::ACCEPTED)return 23;
 if(!strict.retire_verified(1,1,2,4,witness,verified,verify_strict,nullptr)||verified.sequence!=2)return 24;
 if(!strict_replay.recover_verified(dir,2,verified,2,verify_strict,nullptr)||strict_replay.peek(out)!=G::STATUS::EMPTY)return 25;
 return 0;
}
