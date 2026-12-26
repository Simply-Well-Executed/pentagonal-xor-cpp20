// SPDX-License-Identifier: 0BSD
#include "GAS_QUALIFICATION_R30.hpp"
#include "GAS_QUALIFICATION_R30_V02.hpp"
namespace G=milletstoned::lot41;namespace Q=G::qualification;namespace P=G::custody;
bool accept_fixture_only(const Q::Run&,const Q::Digest& digest,void* context) noexcept {
 return context&&Q::M::H::equal(digest,*static_cast<Q::Digest*>(context));
}
bool reject(const Q::Run&,const Q::Digest&,void*) noexcept{return false;}
namespace V=Q::v02;
bool accept_v02_fixture(const V::Evidence&,const Q::Digest& d,void* ctx) noexcept {
 return ctx&&Q::M::H::equal(d,*static_cast<Q::Digest*>(ctx));
}
bool reject_v02(const V::Evidence&,const Q::Digest&,void*) noexcept{return false;}
// Independent explicit byte-layout oracle: use literal offsets and
// individual byte shifts, not V02's cursor or word writer.
// V02 explicitly specifies big-endian 64-bit words.
bool v02_checks(const Q::Run& run,const Q::Digest& parent,const P::Record& record,const P::Wire& old_wire){
 V::Evidence e{};e.original=run;e.ps_major=7;e.ps_minor=7;
 e.sdk_manifest.bytes[0]=21;e.powershell_binary.bytes[0]=22;e.configure_log.bytes[0]=23;
 e.configure={1000,2000};e.build={2000,3000};
 for(unsigned i=0;i<4;++i){e.tests[i]={{3000+100*i,3100+100*i},1,1,{}};e.tests[i].junit.bytes[0]=24+i;}
 Q::Digest digest{},oracle{};
 if(!V::manifest(e,digest)||Q::M::H::equal(digest,parent))return false;
 Q::M::B raw[464]{};
 const Q::M::B tag[]={0x47,0x41,0x53,0x51,0x55,0x41,0x30,0x32};
 for(unsigned i=0;i<8;++i)raw[i]=tag[i];
 for(unsigned i=0;i<32;++i)raw[8+i]=parent.bytes[i];
 auto put=[&](unsigned off,G::U n){for(unsigned i=0;i<8;++i)raw[off+i]=static_cast<Q::M::B>(n>>(56-8*i));};
 put(40,7);put(48,7);raw[64]=21;raw[96]=22;raw[128]=23;
 put(176,1000);put(184,2000);put(192,2000);put(200,3000);
 for(unsigned i=0;i<4;++i){unsigned o=208+64*i;put(o,3000+100*i);put(o+8,3100+100*i);put(o+16,1);put(o+24,1);raw[o+32]=24+i;}
 if(!Q::C::dual(raw,464,oracle)||!Q::M::H::equal(oracle,digest))return false;
 if(V::bound(e,run.head,digest,old_wire,accept_v02_fixture,&digest))return false;
 auto newer=record;newer.tests=digest;P::Wire w{};auto parent_context=parent;
 if(!P::encode(newer,w)||!V::bound(e,run.head,digest,w,accept_v02_fixture,&digest)||
    V::bound(e,run.head,digest,w,reject_v02,nullptr)||
    V::bound(e,run.head,digest,w,nullptr,nullptr)||
    Q::bound(run,run.head,parent,w,accept_fixture_only,&parent_context))return false;
 auto invalid=[&](const V::Evidence& bad){auto keep=digest;return !V::manifest(bad,keep)&&Q::M::H::equal(keep,digest);};
 auto bad=e;bad.ps_patch=1;if(!invalid(bad))return false;
 bad=e;bad.sdk_manifest={};if(!invalid(bad))return false;
 bad=e;bad.powershell_binary={};if(!invalid(bad))return false;
 bad=e;bad.configure_log={};if(!invalid(bad))return false;
 bad=e;bad.configure_exit=1;if(!invalid(bad))return false;
 bad=e;bad.build_exit=1;if(!invalid(bad))return false;
 bad=e;bad.configure.start=0;if(!invalid(bad))return false;
 bad=e;bad.build.start=1999;if(!invalid(bad))return false;
 bad=e;bad.tests[0].time.start=2999;if(!invalid(bad))return false;
 bad=e;bad.tests[1].time.start=3099;if(!invalid(bad))return false;
 bad=e;bad.tests[3].time.end=253402300800000ULL;if(!invalid(bad))return false;
 bad=e;bad.tests[3].time.end=1;if(!invalid(bad))return false;
 bad=e;bad.tests[0].selected=0;if(!invalid(bad))return false;
 bad=e;bad.tests[0].selected=2;if(!invalid(bad))return false;
 bad=e;bad.tests[0].passed=0;if(!invalid(bad))return false;
 bad=e;bad.tests[0].junit={};if(!invalid(bad))return false;
 bad=e;bad.tests[0].junit.bytes[1]=1;
 if(V::bound(bad,run.head,digest,w,accept_v02_fixture,&digest))return false;
 auto wrong=run.head;wrong.bytes[1]=1;
 return !V::bound(e,wrong,digest,w,accept_v02_fixture,&digest)&&!V::LOT42_AUTHORIZED&&V::RELEASE_HOLD;
}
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
 // Preserve original V01 evidence; V02 uses a separate synthetic record.
 P::Wire original{};if(!P::encode(record,original)||!v02_checks(run,d,record,original))return 14;
 return Q::LOT42_AUTHORIZED?13:0;
}
