// SPDX-License-Identifier: 0BSD
#include "TRANSACTION_R09.hpp"
#include "BINARY64_ATTEST_R06.hpp"
namespace L=milletstoned::lot20;
namespace M=milletstoned::lot18;
constexpr L::Request request(double theta=0){
 return {5,3,theta,{2401,25},90,180,milletstoned::Allocation::medium,milletstoned::Aquaphore::big};
}
inline bool receipt(const L::Request& r,const L::Published& prior,M::Evidence& e){
 L::Published p=prior;if(!L::leronz_equadox::application(r,p))return false;
 e.sequence=p.revision;e.utc_seconds=p.revision;e.compiler=1;e.target=1;e.probe_mask=31;e.test_mask=15;
 for(auto& b:e.head)b='a';e.build.bytes[0]=1;
 return L::candidate_digest(r,p,e.tests);
}
int main(){
 if(!milletstoned::lot17::probes_ok(milletstoned::lot17::binary64_probe())||!L::drapes_witness())return 1;
 L::Published p{};
 for(int i=-31;i<=31;++i)if(!L::leronz_equadox::application(request(i/10.0),p))return 2;
 auto bad=request();bad.a=0;const auto rev=p.revision;
 if(L::leronz_equadox::application(bad,p)||p.revision!=rev)return 3;
 p={};M::Evidence first{},second{};
 if(!receipt(request(),p,first))return 4;
 wchar_t root[MAX_PATH+1]{},name[MAX_PATH+1]{};
 auto n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||!GetTempFileNameW(root,L"mlt",0,name))return 5;
 M::Path dir{};if(!M::append(dir,name)||!M::append(dir,L".r09")||!CreateDirectoryW(dir.text,nullptr))return 6;
 if(!L::publish_transaction(dir.text,request(),nullptr,first,p)||p.revision!=1)return 7;
 if(!receipt(request(0.5),p,second))return 8;
 M::Wire w{};if(!M::encode(first,w))return 9;second.previous=M::seal(w);
 M::Journal j{};if(!M::journal(second,j))return 10;
 for(unsigned k=0;k<M::WAL_SIZE;++k){
 auto candidate=p;if(L::recover_candidate(j.bytes,k,request(0.5),first,second,candidate)||candidate.revision!=1)return 11;
 }
 auto recovered=p;
 if(!L::recover_candidate(j.bytes,M::WAL_SIZE,request(0.5),first,second,recovered)||recovered.revision!=2)return 12;
 if(L::recover_candidate(j.bytes,M::WAL_SIZE,request(0.6),first,second,recovered))return 13;
 // Actual interrupted generation; publication must not replace or advance.
 M::Path path{};if(!M::path(path,dir.text,2))return 14;
 HANDLE h=CreateFileW(path.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 15;
 DWORD written=0;bool ok=WriteFile(h,j.bytes,M::SIZE,&written,nullptr)&&written==M::SIZE&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;
 if(!ok||L::publish_transaction(dir.text,request(0.5),&first,second,p)||p.revision!=1)return 16;
 return M::observe(dir.text,first)==M::Publication::observed?0:17;
}
