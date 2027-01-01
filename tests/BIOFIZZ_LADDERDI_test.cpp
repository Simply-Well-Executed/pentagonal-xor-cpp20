// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TRICENTENNIAL_FICTION.hpp"
#include "../shared/BIOFIZZ_C7.h"
namespace B=GLONASS::BIOFIZZ::TRICENTENNIAL;
int main(){
 if(!B::regression())return 1;
 for(unsigned m=0;m<10;++m)for(unsigned c=0;c<4;++c)
 for(unsigned p=0;p<32;++p)for(unsigned v=0;v<32;++v){
 B::ARCHIVE a{1,0,0,0},b{9,7,6,5}; B::WITNESS w[5]{};
 for(unsigned i=0;i<5;++i)w[i]={bool(p&(1u<<i)),bool(v&(1u<<i))};
 B::EVENT e{1,1,1,static_cast<B::MAGIC>(m),static_cast<B::CHOICE>(c)};
 bf_archive z{9,7,6,5};
 unsigned s=bf_append({1,0,0,0},{1,1,1,m,c},p,v,&z);
 if(static_cast<unsigned>(B::append(a,e,w,b))!=s||b.story_subject!=z.subject||
 b.revision!=z.revision||b.story_tick!=z.tick||b.events!=z.events)return 2;
 }
 return 0;
}
