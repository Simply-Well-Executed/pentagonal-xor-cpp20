// SPDX-License-Identifier: 0BSD
#include "LEGACY_ADAPTER_R08.hpp"
#include "GENERATION_R08.hpp"
#include "CHAIN_R08.hpp"
namespace L=milletstoned::lot19;
namespace M=milletstoned::lot18;
constexpr M::Evidence fixture(){
 M::Evidence e{};e.sequence=1;e.utc_seconds=1;e.compiler=1;e.target=1;e.probe_mask=31;e.test_mask=15;
 for(auto& b:e.head)b='a';e.build.bytes[0]=1;e.tests.bytes[0]=2;return e;
}
int main(){
 M::Evidence e[2]{fixture(),fixture()};M::Wire w[2]{};M::Journal logs[2]{};
 if(!M::encode(e[0],w[0]))return 1;
 e[1].sequence=2;e[1].utc_seconds=2;e[1].previous=M::seal(w[0]);
 if(!M::encode(e[1],w[1])||!M::journal(e[0],logs[0])||!M::journal(e[1],logs[1]))return 2;
 if(!L::verify_chain(logs,w,2).complete)return 3;
 for(unsigned i=0;i<M::WAL_SIZE;++i){
 logs[1].bytes[i]^=1;const auto q=L::verify_chain(logs,w,2);logs[1].bytes[i]^=1;
 if(q.complete||q.verified!=1)return 4;
 }
 L::Intent intent{};intent.transaction=1;intent.tail=3;intent.target=2;
 intent.context.bytes[0]=1;intent.prefix=M::seal(w[0]);
 L::IntentWire iw{};if(!L::encode_intent(intent,iw))return 5;
 for(unsigned i=0;i<128;++i)if(L::verify_intent(iw.bytes,i,intent))return 6;
 if(!L::verify_intent(iw.bytes,128,intent))return 7;
 for(unsigned i=0;i<128;++i){iw.bytes[i]^=1;const bool valid=L::verify_intent(iw.bytes,128,intent);iw.bytes[i]^=1;if(valid)return 8;}
 if(L::generation(L"milletstoned-01.wal")||L::generation(L"milletstoned-18446744073709551616.wal")||L::generation(L"milletstoned-2.wal")!=2)return 9;
 wchar_t root[MAX_PATH+1]{},name[MAX_PATH+1]{};
 const auto n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||!GetTempFileNameW(root,L"mlt",0,name))return 10;
 M::Path dir{};if(!M::append(dir,name)||!M::append(dir,L".r08")||!CreateDirectoryW(dir.text,nullptr))return 11;
 if(M::publish(dir.text,nullptr,e[0])!=M::Publication::observed)return 12;
 if(L::discover(dir.text,e,2).status!=L::DiscoveryStatus::hold)return 13;
 M::Path ip{};if(!M::append(ip,dir.text)||!M::append(ip,L"\\rollback.intent"))return 14;
 if(L::persist_intent(ip.text,intent)!=M::Publication::observed||L::persist_intent(ip.text,intent)!=M::Publication::conflict)return 15;
 // Fixture: interrupted second generation; preserve the first.
 M::Path torn{};if(!M::path(torn,dir.text,2))return 16;
 HANDLE h=CreateFileW(torn.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 17;
 DWORD written=0;bool ok=WriteFile(h,logs[1].bytes,M::SIZE,&written,nullptr)&&written==M::SIZE&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;
 if(!ok||L::discover(dir.text,e,2).status!=L::DiscoveryStatus::hold||M::publish(dir.text,&e[0],e[1])!=M::Publication::conflict)return 18;
 return M::observe(dir.text,e[0])==M::Publication::observed?0:19;
}
