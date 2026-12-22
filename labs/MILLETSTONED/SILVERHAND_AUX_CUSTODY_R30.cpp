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
 return A::observe(one,v)==M::Publication::conflict&&A::observe(one,w)==M::Publication::observed?0:18;
}
