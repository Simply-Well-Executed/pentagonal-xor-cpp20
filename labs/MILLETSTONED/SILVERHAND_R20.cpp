// SPDX-License-Identifier: 0BSD
#include "HYDRONOVA_CUSTODY_R20.hpp"
namespace L=milletstoned::lot31;
namespace F=milletstoned::lot22;
namespace M=milletstoned::lot18;
int main(){
 L::Child children[5]{};
 for(unsigned c=0;c<5;++c){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){
 const long long v=static_cast<long long>(c*10+i*2+1);
 p[i]={i+1,F::Polarity::p,true,v};q[i]={i+1,F::Polarity::q,true,v+1};
 }
 children[c].id=c+1;if(!F::fuse(p,q,children[c].model))return 1;
 }
 L::Model model{};if(!L::fuse(children,model))return 2;
 L::Child back[5]{};if(!L::unfuse(model,back))return 3;
 M::H::Digest d{};
 if(!L::digest(model,d))return 4;
 L::Model round{};M::H::Digest rd{};
 if(!L::fuse(back,round)||!L::digest(round,rd)||!M::H::equal(d,rd))return 5;
 for(unsigned c=1;c<=5;++c)for(unsigned i=1;i<=5;++i)for(unsigned k=0;k<2;++k){
 const auto polarity=k?F::Polarity::q:F::Polarity::p;
 F::Head h{};if(!L::leaf(model,{c,i,polarity},h)||h.id!=i||h.polarity!=polarity||!h.qualified||
 h.payload!=static_cast<long long>((c-1)*10+(i-1)*2+1+k))return 6;
 auto changed=model;
 auto& pair=changed.children[c-1].model.stars[i-1];
 ++(k?pair.q:pair.p).payload;
 if(!L::digest(changed,rd)||M::H::equal(d,rd))return 7;
 }
 L::Receipt e{};e.generation=1;e.model=d;e.tests.bytes[0]=1;
 M::B wire[144]{};if(!L::encode(e,wire)||!L::verify(model,e,wire,144))return 8;
 for(unsigned i=0;i<144;++i){
 if(L::verify(model,e,wire,i))return 9;
 wire[i]^=1;if(L::verify(model,e,wire,144))return 10;wire[i]^=1;
 }
 auto next=e;next.generation=2;
 for(unsigned i=0;i<32;++i)next.previous.bytes[i]=wire[112+i];
 if(!L::linked(e,next))return 11;
 auto bad=next;bad.previous.bytes[0]^=1;if(L::linked(e,bad))return 12;
 // Unique temporary directory; preserve all evidence, including reservation file.
 wchar_t temp[MAX_PATH]{},reservation[MAX_PATH]{},dir[MAX_PATH]{},first[MAX_PATH]{},second[MAX_PATH]{};
 const DWORD len=GetTempPathW(MAX_PATH,temp);
 if(!len||len>=MAX_PATH||!GetTempFileNameW(temp,L"HYD",0,reservation))return 13;
 if(lstrlenW(reservation)+20>=MAX_PATH)return 14;
 lstrcpyW(dir,reservation);lstrcatW(dir,L".custody");
 if(!CreateDirectoryW(dir,nullptr))return 15;
 lstrcpyW(first,dir);lstrcatW(first,L"\\one.wal");
 lstrcpyW(second,dir);lstrcatW(second,L"\\two.wal");
 if(L::persist(first,model,e,nullptr,nullptr,nullptr)!=M::Publication::observed)return 16;
 if(L::persist(first,model,e,nullptr,nullptr,nullptr)!=M::Publication::conflict)return 17;
 if(L::persist(second,model,bad,first,&model,&e)!=M::Publication::conflict)return 18;
 if(L::persist(second,model,next,first,&model,&e)!=M::Publication::observed)return 19;
 if(L::observe(first,model,e)!=M::Publication::observed||L::observe(second,model,next)!=M::Publication::observed)return 20;
 return 0;
}
