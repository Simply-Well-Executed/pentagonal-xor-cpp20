// SPDX-License-Identifier: 0BSD
#pragma once
// OCTADI-G-NATIVE-002. Historical algorithm: blob 3059a98cef677366a8719e88581b7de6e3d9a4ba.
// Exact unsigned byte-domain port; no interpreter, standard headers or allocation.
namespace SWE::OCTADI {
using U=unsigned;using B=unsigned char;
static_assert(sizeof(U)==4&&sizeof(B)==1&&static_cast<B>(255)==255);
enum class STRATEGY:U {TOP,BOTTOM,BRIDGE};
constexpr bool transform(STRATEGY s,int v,B& out) noexcept {
    if(v<0||v>255)return false;
    switch(s){
      case STRATEGY::TOP:out=static_cast<B>(0x96^(0x69^v));return true;
      case STRATEGY::BOTTOM:out=static_cast<B>(255-v);return true;
      case STRATEGY::BRIDGE:out=static_cast<B>(v^255);return true;
      default:return false;
    }
}
struct RECORD {const char* data{};U size{};};
struct RESULT {U folds[8]{};U total{};U transformations{};bool valid{};};
constexpr bool shape(RECORD r) noexcept {
    if(!r.data||!r.size||r.size>1024)return false;
    U field=0,start=0;
    for(U i=0;i<=r.size;++i){
        if(i<r.size&&static_cast<B>(r.data[i])>=128)return false;
        if(i<r.size&&r.data[i]!='|')continue;
        if(i==start||field>=8)return false;
        if(field==4){
            const char* p=r.data+start;U n=i-start;
            if(!((n==5&&p[0]=='S'&&p[1]=='H'&&p[2]=='O'&&p[3]=='R'&&p[4]=='T')||
                 (n==4&&p[0]=='L'&&p[1]=='O'&&p[2]=='N'&&p[3]=='G')))return false;
        }
        ++field;start=i+1;
    }
    return field==8;
}
constexpr bool parse(const char* data,U size,RECORD (&rows)[9]) noexcept {
    if(!data||!size||size>9216)return false;
    U count=0,start=0;
    for(U i=0;i<=size;++i){
        if(i<size&&data[i]!='\n')continue;
        if(i==size&&start==size)break;
        if(count==9)return false;
        U end=i;if(end>start&&data[end-1]=='\r')--end;
        RECORD r{data+start,end-start};if(!shape(r))return false;
        rows[count++]=r;start=i+1;
    }
    return count==9;
}
inline constexpr STRATEGY TOP=STRATEGY::TOP,BOTTOM=STRATEGY::BOTTOM,BRIDGE=STRATEGY::BRIDGE;
inline constexpr STRATEGY LAYOUT[8][3]={
    {TOP,BOTTOM,BRIDGE},{BOTTOM,TOP,BRIDGE},
    {TOP,BOTTOM,BRIDGE},{TOP,BRIDGE,BOTTOM},{BOTTOM,TOP,BRIDGE},
    {BOTTOM,BRIDGE,TOP},{BRIDGE,TOP,BOTTOM},{BRIDGE,BOTTOM,TOP}};
constexpr U mix(U a,U b) noexcept{return (a^b)*16777619u;}
constexpr bool canary() noexcept {
    B a{},b{};return transform(TOP,0xdb,a)&&transform(TOP,0xdf,b)&&a!=b&&(0x24|a)==(0x24|b);
}
constexpr RESULT inspect(const RECORD (&rows)[9]) noexcept {
    for(auto r:rows)if(!shape(r))return {};
    if(!canary())return {};
    RESULT out{};out.total=2166136261u;
    for(U i=0;i<8;++i){
        U fold=2166136261u;
        for(U lap=0;lap<255;++lap){
            auto r=rows[lap%9];
            for(U j=0;j<r.size;++j){
                B byte=static_cast<B>(r.data[j]);
                for(U k=0;k<(i<2?2u:3u);++k){
                    B b{};if(!transform(LAYOUT[i][k],byte,b)||b!=(255^byte)||
                        (0x69^(0x96^b))!=byte)return {};
                    fold=mix(fold,b);++out.transformations;
                }
            }
        }
        out.folds[i]=fold;out.total=mix(out.total,fold);
    }
    out.valid=true;return out;
}
static_assert(canary());
}
