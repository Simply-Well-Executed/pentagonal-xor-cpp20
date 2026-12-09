// SPDX-License-Identifier: 0BSD
#pragma once
// Bounded x64 UNWIND_INFO v1 fixed-prologue accounting, no PE decoder.
// Reject chained info, handlers, machine frames, unknown operations and frame
// registers rather than guessing dynamic allocation or transitive call depth.
namespace BOOLEANSTAR::Unwind {
using U64=unsigned long long;
using Byte=unsigned char;
struct Frame {U64 allocation{},push_bytes{},fixed_delta{};};
constexpr unsigned word(const Byte* p) noexcept {return unsigned(p[0])|(unsigned(p[1])<<8);}
constexpr bool nonvolatile(unsigned r) noexcept {
    return r==3||r==5||r==6||r==7||r>=12;
}
constexpr bool parse(const Byte* p,U64 n,Frame& out) noexcept {
    if(!p||n<4||p[0]!=1||p[3]!=0)return false;
    const unsigned count=p[2],prologue=p[1];
    if(n<4+2*((count+1)&~1u))return false;
    Frame f{};unsigned previous=prologue;
    for(unsigned i=0;i<count;){
        const unsigned offset=p[4+2*i],op=p[5+2*i]&15u,info=p[5+2*i]>>4;
        if(offset>previous||offset==0)return false;
        previous=offset;++i;
        U64 amount=0;
        switch(op){
        case 0: if(!nonvolatile(info))return false;f.push_bytes+=8;break;
        case 1:
            if(info==0){if(i>=count)return false;amount=U64(word(p+4+2*i))*8;++i;}
            else if(info==1){if(count-i<2)return false;amount=U64(word(p+4+2*i))|(U64(word(p+6+2*i))<<16);i+=2;}
            else return false;
            if(!amount||amount%8)return false;f.allocation+=amount;break;
        case 2:f.allocation+=8+8*info;break;
        case 4:case 8:
            if(i>=count||(op==4&&!nonvolatile(info))||(op==8&&info<6))return false;++i;break;
        case 5:case 9:
            if(count-i<2||(op==5&&!nonvolatile(info))||(op==9&&info<6))return false;i+=2;break;
        default:return false;
        }
    }
    f.fixed_delta=f.allocation+f.push_bytes;out=f;return true;
}
}
