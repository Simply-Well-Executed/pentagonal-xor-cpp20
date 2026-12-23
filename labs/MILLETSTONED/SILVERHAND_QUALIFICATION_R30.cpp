// SPDX-License-Identifier: 0BSD
#include "GAS_QUALIFICATION_R30.hpp"
namespace G=milletstoned::lot41;namespace Q=G::qualification;namespace P=G::custody;
bool accept_fixture_only(const Q::Run&,const Q::Digest& digest,void* context) noexcept {
 return context&&Q::M::H::equal(digest,*static_cast<Q::Digest*>(context));
}
bool reject(const Q::Run&,const Q::Digest&,void*) noexcept{return false;}
int main(){
 // Deliberately synthetic labels. Never export these as native receipts.
 Q::Run run{};run.head.bytes[0]=1;run.msvc_version=1940;run.cmake_major=3;run.cmake_minor=30;
 run.native_windows_msvc=true;run.clean_source=true;
 run.source_manifest.bytes[0]=2;run.toolchain.bytes[0]=3;run.build_log.bytes[0]=4;run.ctest_log.bytes[0]=5;
 for(unsigned i=0;i<4;++i){auto& t=run.tests[i];t.id=static_cast<Q::Test>(i+1);t.executed=true;t.executable.bytes[0]=6+i;t.log.bytes[0]=10+i;}
 Q::Digest d{};if(!Q::manifest(run,d))return 1;
 P::Record record{};record.generation=1;record.tests=d;record.room.volume_m3={90,1};
 record.before.mass_mg[0]={100,1};record.before.reservoir_mg={20,1};
 record.request={{10,1},{1,4},{1,8},false,1};
 P::Wire w{};if(!G::step(record.room,record.before,record.request,record.witness)||!P::encode(record,w))return 2;
 if(!Q::bound(run,run.head,d,w,accept_fixture_only,&d)||Q::bound(run,run.head,d,w,reject,nullptr)||
 Q::bound(run,run.head,d,w,nullptr,nullptr))return 3;
 auto bad=run;bad.tests[3].executed=false;if(Q::manifest(bad,d))return 4;
 bad=run;bad.tests[2].exit_code=1;if(Q::manifest(bad,d))return 5;
 bad=run;bad.tests[2].id=Q::Test::custody;if(Q::manifest(bad,d))return 6;
 bad=run;bad.cmake_patch=1;if(Q::manifest(bad,d))return 7;
 bad=run;bad.native_windows_msvc=false;if(Q::manifest(bad,d))return 8;
 bad=run;bad.clean_source=false;if(Q::manifest(bad,d))return 9;
 bad=run;bad.tests[0].log.bytes[1]=1;
 if(Q::bound(bad,run.head,d,w,accept_fixture_only,&d))return 10;
 auto wrong=run.head;wrong.bytes[1]=1;
 if(Q::bound(run,wrong,d,w,accept_fixture_only,&d))return 11;
 auto mismatch=record;mismatch.tests.bytes[0]^=1;
 if(!P::encode(mismatch,w)||Q::bound(run,run.head,d,w,accept_fixture_only,&d))return 12;
 return Q::LOT42_AUTHORIZED?13:0;
}
