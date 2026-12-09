// SPDX-License-Identifier: 0BSD
#include "../include/SCHEDULE_INTEGRITY_TASKMASTER.hpp"
namespace T=BOOLEANSTAR::ENGINE::SCHEDULE_INTEGRITY_TASKMASTER;
using T::STATE;using T::FRAME;
int main(){
    static T::TASKMASTER m;
    T::REF refs[4095]{};
    T::TICKET slots[128]{},extra{};
    const T::SPEC key{FRAME::I_FRAME,{},{},100};
    if(m.submit(0,key,refs[0])!=STATE::INVALID||
       m.submit(4095,key,refs[0])!=STATE::INVALID)return 1;
    for(unsigned id=1;id<=4094;++id)
        if(m.submit(id,key,refs[id])!=STATE::EXACT)return 2;
    if(m.submit(1,key,refs[0])!=STATE::HOLD)return 3;
    for(unsigned first=1;first<=4094;first+=128){
        unsigned count=4095-first<128?4095-first:128;
        for(unsigned i=0;i<count;++i)
            if(m.admit(refs[first+i],slots[i])!=STATE::EXACT||m.alive()!=i+1)return 4;
        if(count==128&&first+count<=4094&&m.admit(refs[first+count],extra)!=STATE::FULL)return 5;
        if(!m.audit())return 6;
        for(unsigned i=count;i!=0;--i){
            auto ticket=slots[i-1];
            if(m.complete(ticket,true)!=STATE::EXACT||m.alive()!=i-1||
               m.committed_generation(first+i-1)!=refs[first+i-1].generation||
               m.complete(ticket,true)!=STATE::STALE)return 7;
        }
        if(!m.audit())return 8;
    }
    // Self P-frame references previous committed generation.
    T::REF p{},b{},i{};
    if(m.submit(1,{FRAME::P_FRAME,refs[1],{},100},p)!=STATE::EXACT)return 9;
    if(m.submit(2,key,i)!=STATE::EXACT||
       m.submit(3,{FRAME::B_FRAME,p,i,100},b)!=STATE::EXACT)return 10;
    if(m.admit(b,extra)!=STATE::HOLD||m.cancel(p)!=STATE::HOLD)return 11;
    if(m.admit(p,slots[0])!=STATE::EXACT||m.complete(slots[0],true)!=STATE::EXACT)return 12;
    if(m.admit(b,extra)!=STATE::HOLD)return 13;
    if(m.admit(i,slots[1])!=STATE::EXACT||m.complete(slots[1],true)!=STATE::EXACT)return 14;
    if(m.admit(b,extra)!=STATE::EXACT)return 15;
    if(m.complete(extra,false)!=STATE::HOLD||m.alive()!=0||!m.audit())return 16;
    auto old=extra;
    if(m.admit(b,extra)!=STATE::EXACT||extra.lease==old.lease||
       m.retry(old)!=STATE::STALE||m.complete(extra,true)!=STATE::EXACT)return 17;
    // Pin protects old committed source from replacement.
    T::REF reader{},replacement{};
    if(m.submit(4,{FRAME::P_FRAME,p,{},100},reader)!=STATE::EXACT||
       m.submit(1,key,replacement)!=STATE::EXACT||
       m.admit(replacement,extra)!=STATE::HOLD)return 18;
    if(m.admit(reader,extra)!=STATE::EXACT||m.complete(extra,true)!=STATE::EXACT||
       m.admit(replacement,extra)!=STATE::EXACT)return 19;
    if(m.retry(extra)!=STATE::EXACT||m.cancel(replacement)!=STATE::EXACT||
       m.committed_generation(1)!=p.generation)return 20;
    // Invalid references, malformed B frame and explicit deadlines.
    if(m.submit(5,{FRAME::P_FRAME,{1,9999999}, {},100},reader)!=STATE::INVALID||
       m.submit(5,{FRAME::B_FRAME,p,p,100},reader)!=STATE::INVALID)return 21;
    if(m.submit(5,{FRAME::I_FRAME,{},{},10},reader)!=STATE::EXACT||
       m.admit(reader,extra)!=STATE::EXACT||m.advance(10)!=STATE::EXACT||
       m.complete(extra,true)!=STATE::HOLD||m.alive()!=0||
       m.admit(reader,extra)!=STATE::HOLD||m.advance(9)!=STATE::INVALID||
       m.cancel(reader)!=STATE::EXACT||!m.audit())return 22;
    return 0;
}
