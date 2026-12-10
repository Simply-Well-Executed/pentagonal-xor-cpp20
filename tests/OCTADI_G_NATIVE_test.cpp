// SPDX-License-Identifier: 0BSD
#include "../octadi/G_SHARP.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
namespace G=SWE::OCTADI::G_SHARP;
int wmain(int argc,wchar_t** argv){
    if(argc!=2)return 1;
    HANDLE file=CreateFileW(argv[1],GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return 2;
    char bytes[9217]{};DWORD n=0;
    BOOL ok=ReadFile(file,bytes,sizeof(bytes),&n,nullptr);
    CloseHandle(file);
    if(!ok||n>9216)return 3;
    G::RECORD rows[9]{};
    if(!G::parse(bytes,n,rows))return 4;
    for(unsigned v=0;v<256;++v)for(unsigned s=0;s<3;++s){
        G::B out=0,back=0;
        if(!G::transform(static_cast<G::STRATEGY>(s),int(v),out)||
           out!=255-v||!G::transform(static_cast<G::STRATEGY>(s),out,back)||back!=v)return 5;
    }
    G::B sentinel=42;
    for(unsigned s=0;s<3;++s)
        if(G::transform(static_cast<G::STRATEGY>(s),-1,sentinel)||
           G::transform(static_cast<G::STRATEGY>(s),256,sentinel)||sentinel!=42)return 6;
    if(G::transform(static_cast<G::STRATEGY>(3),0,sentinel))return 7;
    auto r=G::inspect(rows);
    if(!r.valid||r.total!=0xa8007a69u||r.transformations!=170126u)return 8;
    for(unsigned i=0;i<8;++i){
        if(r.folds[i]!=(i<2?0x05d468fdu:0x9b6abf5fu))return 9;
        unsigned mask=0;
        for(unsigned j=0;j<(i<2?2u:3u);++j)mask|=1u<<unsigned(G::LAYOUT[i][j]);
        if(mask!=(i<2?3u:7u))return 10;
        for(unsigned k=(i<2?0u:2u);k<i;++k){
            bool equal=true;
            for(unsigned j=0;j<(i<2?2u:3u);++j)if(G::LAYOUT[i][j]!=G::LAYOUT[k][j])equal=false;
            if(equal)return 11;
        }
    }
    if(!G::canary())return 12;
    constexpr char broken[]="MALFORMED|TRAP";
    auto old=rows[0];rows[0]={broken,sizeof(broken)-1};
    if(G::inspect(rows).valid)return 13;
    rows[0]=old;
    constexpr char wrong[]="1|7|10|LOOP7|WRONG|2|1000|1070";
    if(G::shape({wrong,sizeof(wrong)-1}))return 14;
    constexpr char empty[]="1|7||LOOP7|SHORT|2|1000|1070";
    if(G::shape({empty,sizeof(empty)-1}))return 15;
    constexpr char nonascii[]="1|7|10|\x80|SHORT|2|1000|1070";
    if(G::shape({nonascii,sizeof(nonascii)-1}))return 16;
    if(G::parse(broken,sizeof(broken)-1,rows))return 17;
    return 0;
}
