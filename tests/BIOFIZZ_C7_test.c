/* SPDX-License-Identifier: 0BSD */
#include "../shared/BIOFIZZ_C7.h"
int main(void){
 bf_archive a={1,0,0,0},b={9,7,6,5};
 bf_event e={1,1,1,0,1};unsigned m,i,seen,id;
 if(bf_append(a,e,0,31,&b)!=BF_HOLD||b.subject!=9)return 1;
 for(i=0;i<4;++i){e.choice=i;if(i!=1&&(bf_append(a,e,31,31,&b)!=BF_HOLD||b.subject!=9))return 2;}
 e.choice=1;if(bf_append(a,e,31,31,&b)!=BF_STORY||b.events!=1)return 3;
 if(bf_append(b,e,31,31,&b)!=BF_REJECTED||b.events!=1)return 4;
 for(m=0;m<5;++m){seen=0;for(i=0;i<10;++i){id=bf_route(m,i);if(id>=10||(seen&(1u<<id))||bf_inverse(m,id)!=i)return 5;seen|=1u<<id;}if(seen!=1023)return 6;}
 if(bf_route(5,0)!=10||bf_route(0,10)!=10||bf_inverse(0,10)!=10)return 7;
 return BF_RELEASE_HOLD?0:8;
}
