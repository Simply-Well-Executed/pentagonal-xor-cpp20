// SPDX-License-Identifier: 0BSD
#include "GAS_AUX_CUSTODY_R30.hpp"
#include "GAS_PERSISTENCE_R30.hpp"
#include "GAS_AUX_PERSISTENCE_R30.hpp"
namespace A=milletstoned::lot41::aux_custody;
namespace G=milletstoned::lot41;
namespace R=milletstoned::lot32::custody;
namespace P=milletstoned::lot41::custody;
namespace M=milletstoned::lot18;
int main(){
 A::Record a{},b{};A::Wire w{},v{};a.identity=1;a.source.bytes[0]=1;
 a.kind=A::Kind::sigmoid;a.fields[0]={1,4};a.fields[1]={5,32};
 for(unsigned i=2;i<5;++i)a.fields[i]={0,1};
 if(!A::encode(a,w)||!A::decode(w,b)||!A::encode(b,v)||!A::same(w,v))return 1;
 for(unsigned i=0;i<A::SIZE;++i){
  b.identity=99;
  if(A::recover(w,w.bytes,i,b)!=R::Recovery::partial||b.identity!=99)return 2;
  auto bad=w;bad.bytes[i]^=1;
  if(A::decode(bad,b)||b.identity!=99)return 3;
 }
 if(A::recover(w,w.bytes,A::SIZE,b)!=R::Recovery::verified)return 4;
 auto bad=a;bad.fields[1]={1,2};if(A::encode(bad,v))return 5;
 bad=a;bad.fields[0]={5,4};if(A::encode(bad,v))return 6;
 bad=a;bad.fields[2]={1,1};if(A::encode(bad,v))return 7;
 a.kind=A::Kind::inflation;a.identity=2;
 a.fields[0]={1,1};a.fields[1]={2,1};a.fields[2]={10,1};a.fields[3]={5,1};a.fields[4]={15,1};
 if(!A::encode(a,v)||!A::decode(v,b)||b.kind!=A::Kind::inflation||A::same(w,v))return 8;
 bad=a;bad.fields[4]={16,1};if(A::encode(bad,v))return 9;
 bad=a;bad.fields[1]={1,2};if(A::encode(bad,v))return 10;
 // Native auxiliary persistence, separate files; preserve all observations.
 wchar_t root[MAX_PATH]{},dir[MAX_PATH]{},one[MAX_PATH]{},two[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||n>MAX_PATH-45)return 11;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"millet-aux-r30-";for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);G::U stamp=(G::U(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr))return 12;
 auto name=[&](wchar_t* dst,const wchar_t* leaf){unsigned i=0;for(;dir[i];++i){if(i>=MAX_PATH-1)return false;dst[i]=dir[i];}if(i>=MAX_PATH-1)return false;dst[i++]=L'\\';for(unsigned j=0;leaf[j];++j){if(i>=MAX_PATH-1)return false;dst[i++]=leaf[j];}dst[i]=0;return true;};
 if(!name(one,L"sigmoid.bin")||!name(two,L"inflation.bin"))return 13;
 auto wrong=a.source;wrong.bytes[0]^=1;
 if(A::persist(one,w,wrong)!=M::Publication::invalid)return 14;
 if(A::persist(one,w,a.source)!=M::Publication::observed||A::observe(one,w)!=M::Publication::observed)return 15;
 if(A::persist(one,w,a.source)!=M::Publication::conflict)return 16;
 if(A::persist(two,v,a.source)!=M::Publication::observed||A::observe(two,v)!=M::Publication::observed)return 17;
 if(A::observe(one,v)!=M::Publication::conflict||A::observe(one,w)!=M::Publication::observed)return 18;
 // Independently construct and persist a real gas source wire, rather
 // than treating the synthetic digest labels above as source evidence.
 wchar_t gas_path[MAX_PATH]{},bound[MAX_PATH]{},missing[MAX_PATH]{},rejected[MAX_PATH]{};
 if(!name(gas_path,L"gas.bin")||!name(bound,L"bound.bin")||
    !name(missing,L"missing.bin")||!name(rejected,L"reject.bin"))return 19;
 P::Record gas{};P::Wire gas_wire{};
 gas.generation=1;gas.tests.bytes[0]=1;gas.room.volume_m3={90,1};
 gas.before.mass_mg[0]={100,1};gas.before.reservoir_mg={20,1};
 gas.request={{10,1},{1,4},{1,8},false,1};
 if(!G::step(gas.room,gas.before,gas.request,gas.witness)||!P::encode(gas,gas_wire)||
    P::persist(gas_path,gas_wire,nullptr,nullptr,nullptr)!=M::Publication::observed)return 20;
 const auto trusted=P::seal(gas_wire);
 A::Record linked_aux{};linked_aux.kind=A::Kind::sigmoid;linked_aux.identity=3;
 linked_aux.source=trusted;linked_aux.fields[0]={1,2};linked_aux.fields[1]={1,2};
 for(unsigned i=2;i<5;++i)linked_aux.fields[i]={0,1};
 A::Wire linked_wire{};
 if(!A::encode(linked_aux,linked_wire))return 21;
 auto tampered=gas_wire;tampered.bytes[0]^=1;
 auto wrong_seal=trusted;wrong_seal.bytes[0]^=1;
 if(A::persist_gas_bound(rejected,linked_wire,gas_path,gas_wire,wrong_seal)!=M::Publication::invalid||
    A::persist_gas_bound(rejected,linked_wire,gas_path,tampered,trusted)!=M::Publication::invalid||
    A::persist_gas_bound(rejected,w,gas_path,gas_wire,trusted)!=M::Publication::invalid||
    A::persist_gas_bound(rejected,linked_wire,missing,gas_wire,trusted)!=M::Publication::conflict)return 22;
 if(GetFileAttributesW(rejected)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 23;
 // An already-open writer prevents source admission; no output created.
 HANDLE writer=CreateFileW(gas_path,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(writer==INVALID_HANDLE_VALUE)return 24;
 const auto blocked=A::persist_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted);
 if(!CloseHandle(writer)||blocked!=M::Publication::conflict)return 25;
 if(GetFileAttributesW(bound)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 26;
 if(A::persist_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted)!=M::Publication::observed||
    A::observe_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted)!=M::Publication::observed||
    A::persist_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted)!=M::Publication::conflict)return 27;
 if(A::observe_gas_bound(bound,linked_wire,missing,gas_wire,trusted)!=M::Publication::conflict||
    A::observe_gas_bound(bound,linked_wire,gas_path,tampered,trusted)!=M::Publication::invalid||
    P::observe(gas_path,gas_wire)!=M::Publication::observed)return 28;
 // Independent ordinary Win32 share-mode probes on both retained handles.
 // Request access only: do not write, rename, delete or truncate evidence.
 auto denied=[](const wchar_t* path,DWORD access){
  HANDLE h=CreateFileW(path,access,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(h!=INVALID_HANDLE_VALUE){CloseHandle(h);return false;}
  return GetLastError()==ERROR_SHARING_VIOLATION;
 };
 auto opened=[](const wchar_t* path,DWORD access){
  HANDLE h=CreateFileW(path,access,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  return h!=INVALID_HANDLE_VALUE&&CloseHandle(h)!=0;
 };
 auto other=linked_aux;other.identity=4;A::Wire other_wire{};
 if(!A::encode(other,other_wire))return 29;
 {
  A::AuxiliaryGuard mismatch;
  if(mismatch.hold(bound,other_wire)!=M::Publication::conflict||
     mismatch.verify(linked_wire)!=M::Publication::io_uncertain||
     mismatch.hold(bound,linked_wire)!=M::Publication::observed)return 30;
 }
 {
  P::PredecessorGuard source;
  A::AuxiliaryGuard aux;
  if(!source.hold(gas_path,gas_wire)||aux.hold(bound,linked_wire)!=M::Publication::observed||
     aux.hold(bound,linked_wire)!=M::Publication::invalid)return 31;
  if(!denied(gas_path,GENERIC_WRITE)||!denied(gas_path,DELETE)||
     !denied(bound,GENERIC_WRITE)||!denied(bound,DELETE))return 32;
  if(!opened(gas_path,GENERIC_READ)||!opened(bound,GENERIC_READ)||
     !source.matches(gas_wire)||aux.verify(other_wire)!=M::Publication::conflict||
     aux.verify(linked_wire)!=M::Publication::observed)return 33;
  // Shared readback can coexist with both already-retained readers.
  if(A::observe_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted)!=M::Publication::observed||
     A::observe_gas_bound(bound,other_wire,gas_path,gas_wire,trusted)!=M::Publication::conflict)return 34;
 }
 // Release of the scoped handles permits access again, not permanent sealing.
 if(!opened(gas_path,GENERIC_WRITE|DELETE)||!opened(bound,GENERIC_WRITE|DELETE))return 35;
 HANDLE aux_writer=CreateFileW(bound,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(aux_writer==INVALID_HANDLE_VALUE)return 36;
 const auto uncertain=A::observe_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted);
 if(!CloseHandle(aux_writer)||uncertain!=M::Publication::io_uncertain)return 37;
 if(A::observe_gas_bound(bound,linked_wire,gas_path,gas_wire,trusted)!=M::Publication::observed||
    A::observe(bound,linked_wire)!=M::Publication::observed||
    P::observe(gas_path,gas_wire)!=M::Publication::observed)return 38;
 // Independent bridge scenario: retain ordinary delete exclusion across
 // writer close, then acquire the final write-excluding read guard.
 // Distinct files with identical bytes are not the same live identity.
 wchar_t bridge_path[MAX_PATH]{},copy_path[MAX_PATH]{};
 if(!name(bridge_path,L"bridge.bin")||!name(copy_path,L"copy.bin"))return 39;
 if(A::persist(copy_path,linked_wire,trusted)!=M::Publication::observed)return 40;
 HANDLE original=CreateFileW(bridge_path,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,
  nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(original==INVALID_HANDLE_VALUE)return 41;
 DWORD written=0;A::PublicationBridge bridge;
 const bool created=WriteFile(original,linked_wire.bytes,A::SIZE,&written,nullptr)&&
  written==A::SIZE&&FlushFileBuffers(original)&&bridge.hold(bridge_path,original);
 if(!created){CloseHandle(original);return 42;}
 if(!bridge.matches(original)||!denied(bridge_path,DELETE)||!denied(bridge_path,GENERIC_WRITE)){
  CloseHandle(original);return 43;
 }
 if(!CloseHandle(original)||!denied(bridge_path,DELETE))return 44;
 // The bridge does not promise write exclusion during the transition.
 if(!opened(bridge_path,GENERIC_WRITE))return 45;
 {
  A::AuxiliaryGuard final_guard,copy_guard;
  if(final_guard.hold(bridge_path,linked_wire)!=M::Publication::observed||
     copy_guard.hold(copy_path,linked_wire)!=M::Publication::observed||
     !final_guard.matches_bridge(bridge)||copy_guard.matches_bridge(bridge)||
     !denied(bridge_path,GENERIC_WRITE)||!denied(bridge_path,DELETE)||
     final_guard.verify(linked_wire)!=M::Publication::observed)return 46;
 }
 // Both canonical byte copies remain preserved; the bridge still pins
 // ordinary deletion of the original until scope exit.
 if(!denied(bridge_path,DELETE)||A::observe(copy_path,linked_wire)!=M::Publication::observed)return 47;
 // Direct helper calls must not bypass the outer gas-bound admission.
 // All negative publication probes target a fresh, absent path.
 wchar_t direct_path[MAX_PATH]{};
 if(!name(direct_path,L"direct.bin"))return 48;
 auto absent=[&](){return GetFileAttributesW(direct_path)==INVALID_FILE_ATTRIBUTES&&
  GetLastError()==ERROR_FILE_NOT_FOUND;};
 P::PredecessorGuard empty_source;
 if(A::publish_paired(empty_source,gas_wire,direct_path,linked_wire)!=M::Publication::conflict||
    !absent()||A::paired_observation(empty_source,gas_wire,bound,linked_wire)!=M::Publication::conflict)return 49;
 P::PredecessorGuard held_source;
 if(!held_source.hold(gas_path,gas_wire))return 50;
 if(A::publish_paired(held_source,gas_wire,direct_path,w)!=M::Publication::invalid||
    !absent()||A::paired_observation(held_source,gas_wire,bound,w)!=M::Publication::invalid)return 51;
 if(A::publish_paired(held_source,tampered,direct_path,linked_wire)!=M::Publication::invalid||
    !absent()||A::paired_observation(held_source,tampered,bound,linked_wire)!=M::Publication::invalid)return 52;
 // Valid alternative gas wire and correctly linked auxiliary, but
 // the retained source handle still points to the original wire.
 auto alternate=gas;alternate.tests.bytes[1]=7;P::Wire alternate_wire{};
 if(!P::encode(alternate,alternate_wire)||P::same(gas_wire,alternate_wire))return 53;
 auto alternate_aux=linked_aux;alternate_aux.source=P::seal(alternate_wire);
 A::Wire alternate_aux_wire{};
 if(!A::encode(alternate_aux,alternate_aux_wire))return 54;
 if(A::publish_paired(held_source,alternate_wire,direct_path,alternate_aux_wire)!=M::Publication::conflict||
    !absent()||A::paired_observation(held_source,alternate_wire,bound,alternate_aux_wire)!=M::Publication::conflict)return 55;
 if(A::publish_paired(held_source,gas_wire,direct_path,linked_wire)!=M::Publication::observed||
    A::paired_observation(held_source,gas_wire,direct_path,linked_wire)!=M::Publication::observed||
    A::publish_paired(held_source,gas_wire,direct_path,linked_wire)!=M::Publication::conflict||
    A::observe(direct_path,linked_wire)!=M::Publication::observed||
    !held_source.matches(gas_wire))return 56;
 return 0;
}
