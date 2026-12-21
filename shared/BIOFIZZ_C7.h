/* SPDX-License-Identifier: 0BSD */
#ifndef BIOFIZZ_C7_H
#define BIOFIZZ_C7_H
/* Fiction-only C11 witness. C7 is seven stations, not a language edition. */
typedef unsigned long long bf_u;
typedef struct {bf_u subject,revision,tick,events;} bf_archive;
typedef struct {bf_u subject,revision,tick;unsigned magic,choice;} bf_event;
enum {BF_HOLD=0,BF_STORY=1,BF_REJECTED=2};
enum {BF_UP=0,BF_DOWN=1,BF_LTR=2,BF_RTL=3,BF_CENTREX=4};
#define BF_RELEASE_HOLD 1
#define BF_ASPIRATIONAL_YEARS 300
static inline unsigned bf_append(bf_archive a,bf_event e,unsigned present,unsigned values,bf_archive* out){
 if(!out||!a.subject||e.subject!=a.subject||a.revision==~(bf_u)0||
 a.events==~(bf_u)0||e.revision!=a.revision+1||e.tick<=a.tick||
 e.magic>=10||e.choice>3||present>31||values>31)return BF_REJECTED;
 if(e.choice!=1||present!=31||values!=31)return BF_HOLD;
 a.revision=e.revision;a.tick=e.tick;++a.events;*out=a;return BF_STORY;
}
/* Traversal only, never changes canonical ID. Centre-out starts at lower centre. */
static inline unsigned bf_route(unsigned mode,unsigned i){
 if(i>=10||mode>4)return 10;
 if(mode==BF_DOWN||mode==BF_RTL)return 9-i;
 if(mode==BF_CENTREX)return i%2?5+i/2:4-i/2;
 return i;
}
static inline unsigned bf_inverse(unsigned mode,unsigned id){
 unsigned i;for(i=0;i<10;++i)if(bf_route(mode,i)==id)return i;return 10;
}
#endif
