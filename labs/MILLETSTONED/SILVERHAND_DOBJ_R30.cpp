// SPDX-License-Identifier: 0BSD
#include "GAS_DOBJ_R30.hpp"
namespace G=milletstoned::lot41;namespace P=G::custody;namespace D=G::dobj;
namespace A=G::aux_custody;namespace M=milletstoned::lot18;namespace O=milletstoned::lot26;
int main(){
 // One independent synthetic scenario, not actual test execution evidence.
 P::Record gas{};gas.generation=1;gas.tests.bytes[0]=1;gas.room.volume_m3={90,1};
 gas.before.mass_mg[0]={100,1};gas.before.reservoir_mg={20,1};
 gas.request={{10,1},{1,4},{1,8},false,1};
 P::Wire state{};
 if(!G::step(gas.room,gas.before,gas.request,gas.witness)||
    !O::equal(gas.witness.next.mass_mg[0],{145,2})||
    !O::equal(gas.witness.next.mass_mg[1],{75,2})||
    !O::equal(gas.witness.next.reservoir_mg,{10,1})||!P::encode(gas,state))return 1;
 wchar_t root[MAX_PATH]{},dir[MAX_PATH]{},names[7][MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>MAX_PATH-48)return 2;
 for(DWORD i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"r30-dobj-";unsigned at=n;
 for(unsigned i=0;prefix[i];++i)dir[at++]=prefix[i];
 FILETIME t{};GetSystemTimeAsFileTime(&t);
 const auto stamp=(static_cast<unsigned long long>(t.dwHighDateTime)<<32)|t.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[at++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 dir[at]=0;
 if(!D::A::fixed_path(dir)||!CreateDirectoryW(dir,nullptr))return 3;
 for(unsigned i=0;i<7;++i){
  unsigned off=0;for(;dir[off];++off)names[i][off]=dir[off];
  names[i][off++]=L'\\';names[i][off++]=L'd';names[i][off++]=wchar_t(L'0'+i);names[i][off]=0;
 }
 D::Paths paths{{names[0],names[1],names[2],names[3]}};
 D::Ledger l{};const G::U run=42;
 // ZZZigagizag 1: copy actual calculated model state.
 if(D::publish_next(l,paths,run,D::Station::custody,state)!=M::Publication::invalid||l.count)return 4;
 if(GetFileAttributesW(names[0])!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 5;
 if(D::publish_next(l,paths,run,D::Station::model,state)!=M::Publication::observed||l.count!=1)return 6;
 // ZZZigagizag 2: independent canonical custody round trip and native source.
 P::Record decoded{};P::Wire custody{};
 if(!P::decode(state,decoded)||!P::encode(decoded,custody)||!P::same(state,custody)||
    P::persist(names[4],custody,nullptr,nullptr,nullptr)!=M::Publication::observed)return 7;
 auto alternate=decoded;alternate.tests.bytes[1]=2;P::Wire different{};
 if(!P::encode(alternate,different))return 8;
 if(D::publish_next(l,paths,run,D::Station::custody,different)!=M::Publication::invalid||
    D::publish_next(l,paths,run+1,D::Station::custody,custody)!=M::Publication::invalid||l.count!=1)return 9;
 auto missing=paths;missing.copies[0]=names[6];
 if(D::publish_next(l,missing,run,D::Station::custody,custody)!=M::Publication::conflict||l.count!=1)return 10;
 if(GetFileAttributesW(names[1])!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 11;
 if(D::publish_next(l,paths,run,D::Station::custody,custody)!=M::Publication::observed||l.count!=2)return 12;
 // ZZZigagizag 3: actual gas-bound auxiliary operation, not a new gas state.
 A::Record aux{};aux.identity=3;aux.kind=A::Kind::sigmoid;aux.source=P::seal(custody);
 aux.fields[0]={1,2};aux.fields[1]={1,2};for(unsigned i=2;i<5;++i)aux.fields[i]={0,1};
 A::Wire aw{};
 if(!A::encode(aux,aw)||A::persist_gas_bound(names[5],aw,names[4],custody,aux.source)!=M::Publication::observed||
    A::observe_gas_bound(names[5],aw,names[4],custody,aux.source)!=M::Publication::observed)return 13;
 if(D::publish_next(l,paths,run,D::Station::auxiliary,custody)!=M::Publication::observed||l.count!=3)return 14;
 // ZZZigagizag 4: independent native readback of the original state.
 P::PredecessorGuard fs;
 if(!fs.hold(names[4],state)||!fs.matches(state)||
    D::publish_next(l,paths,run,D::Station::filesystem,state)!=M::Publication::observed||
    !D::verify(l,paths))return 15;
 // Literal offsets, station and previous-seal oracle; recover full state.
 for(unsigned i=0;i<4;++i){
  const auto& w=l.copies[i];D::Record r{};
  if(w.bytes[0]!=0x44||w.bytes[1]!=0x4f||w.bytes[15]!=42||w.bytes[23]!=i+1||
     !D::decode(w,r)||r.run!=42||!P::same(r.state,state))return 16;
  for(unsigned j=0;j<792;++j)if(w.bytes[56+j]!=state.bytes[j])return 17;
  for(unsigned j=0;j<32;++j)if(w.bytes[24+j]!=(i?l.copies[i-1].bytes[848+j]:0))return 18;
  auto corrupt=w;corrupt.bytes[56+i]^=1;r.run=99;
  if(D::decode(corrupt,r)||r.run!=99)return 19;
 }
 auto swapped=l;swapped.copies[1]=l.copies[2];swapped.copies[2]=l.copies[1];
 if(D::prefix(swapped)||D::verify(swapped,paths))return 20;
 auto incomplete=l;incomplete.count=3;if(D::verify(incomplete,paths))return 21;
 auto alias=paths;alias.copies[3]=paths.copies[0];if(D::verify(l,alias))return 22;
 auto repeat=l;repeat.count=3;
 if(D::publish_next(repeat,paths,run,D::Station::filesystem,state)!=M::Publication::conflict||
    repeat.count!=3||!D::verify(l,paths))return 23;
 if(D::append(l,run,D::Station::filesystem,state)||l.count!=4||D::LOT42_AUTHORIZED||!D::RELEASE_HOLD)return 24;
 return 0;
}
