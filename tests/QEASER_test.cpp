// SPDX-License-Identifier: 0BSD
#include "../shared/QEASER.hpp"
namespace C=SUNGMICALIFORNIA;
namespace J=C::J;
bool at(const char* b,unsigned long n,unsigned long pos,const char* s) {
    while(*s) { if(pos>=n || b[pos++]!=*s++) return false; }
    return true;
}
unsigned long find(const char* b,unsigned long n,const char* s) {
    for(unsigned long i=0;i<n;++i) if(at(b,n,i,s)) return i;
    return n;
}
bool decimal(const char* b,unsigned long n,unsigned long& p,unsigned long& value) {
    value=0; unsigned digits=0;
    while(p<n && b[p]>='0' && b[p]<='9') {
        if(value>429496729UL || (value==429496729UL && b[p]>'5')) return false;
        value=value*10+unsigned(b[p++]-'0'); ++digits;
    }
    return digits!=0;
}
// Independent restricted-format reader: no repair or tolerance for bad offsets.
bool pdf_check(const char* b,unsigned long n) {
    if(!at(b,n,0,"%PDF-1.4\n") || n<7 || !at(b,n,n-6,"%%EOF\n")) return false;
    auto p=find(b,n,"startxref\n"); if(p==n) return false; p+=10;
    unsigned long x=0; if(!decimal(b,n,p,x)||!at(b,n,x,"xref\n0 6\n")) return false;
    p=x+9;
    if(!at(b,n,p,"0000000000 65535 f \n")) return false;
    p+=20;
    for(unsigned i=1;i<=5;++i) {
        unsigned long off=0; auto end=p;
        if(!decimal(b,n,end,off)||end-p!=10||!at(b,n,end," 00000 n \n")||off>=x) return false;
        const char obj[]={char('0'+i),' ','0',' ','o','b','j','\n',0};
        if(!at(b,n,off,obj)) return false;
        p=end+10;
    }
    if(!at(b,n,p,"trailer\n<< /Size 6 /Root 1 0 R >>\n")) return false;
    p=find(b,n,"/Length "); if(p==n) return false; p+=8;
    unsigned long len=0; if(!decimal(b,n,p,len)||!at(b,n,p," >>\nstream\n")) return false;
    p+=11; if(p>n||len>n-p||!at(b,n,p+len,"endstream\nendobj\n")) return false;
    return true;
}
int main() {
    J::RECORD a{}; a.string.bytes[0]=49; a.string.length=1;
    a.charset.scalar=0x31; a.integer.value=-9223372036854775807LL-1;
    a.floating.binary64=0x8000000000000000ULL; a.custody={23,1,1};
    auto b=a; b.string.bytes[0]=50; b.boolean.value=false; b.charset.scalar=0x1F409;
    b.integer.value=7; b.floating.binary64=0x3FF0000000000000ULL; b.custody.revision=2;
    auto c=b; c.custody.revision=3;
    J::EVIDENCE all{{J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,
        J::WITNESS::VERIFIED,J::WITNESS::VERIFIED}};
    C::MPEGc composite{};
    if(C::COREAO(a,c,b,composite)!=J::STATUS::PASS) return 1;
    char scratch[4096]{},pdf[8192]{},repeat[8192]{};
    const auto run=[&](const C::MPEGc& m,const J::RECORD* l,const J::RECORD* r,
        const J::EVIDENCE& e,unsigned axis,char* out,unsigned long cap) {
        return qeaser::QEASER(m,b,l,r,e,{axis},scratch,4096,out,cap);
    };
    const auto result=run(composite,&a,&c,all,0,pdf,8192);
    if(result.status!=J::STATUS::PASS||result.completed!=5||!result.bytes) return 2;
    if(!pdf_check(pdf,result.bytes)) return 3;
    for(unsigned axis=0;axis<5;++axis) {
        auto r=run(composite,&a,&c,all,axis,repeat,8192);
        if(r.status!=J::STATUS::PASS||r.bytes!=result.bytes) return 4;
        for(unsigned long i=0;i<r.bytes;++i) if(repeat[i]!=pdf[i]) return 5;
    }
    auto r=run(composite,&a,nullptr,all,0,repeat,8192);
    if(r.status!=J::STATUS::HOLD||r.bytes) return 6;
    auto missing=all; missing.lane[0]=J::WITNESS::MISSING;
    r=run(composite,&a,&c,missing,0,repeat,8192);
    if(r.status!=J::STATUS::HOLD||r.bytes) return 7;
    auto bad=composite; bad.duplicate.bytes[82]^=1;
    r=run(bad,&a,&c,all,0,repeat,8192);
    if(r.status!=J::STATUS::REJECTED||r.bytes) return 8;
    r=run(composite,&a,&c,all,5,repeat,8192);
    if(r.status!=J::STATUS::REJECTED||r.bytes) return 9;
    r=run(composite,&a,&c,all,0,repeat,1);
    if(r.status!=J::STATUS::REJECTED||r.bytes||r.completed!=5) return 10;
    // Independent expected hex stream from canonical encoder, read back from PDF.
    const auto raw=J::ENCODE(b);
    constexpr char hex[]="0123456789ABCDEF";
    unsigned long p=find(pdf,result.bytes,"Hexadecimal bytes in canonical order");
    if(p==result.bytes) return 11;
    for(unsigned row=0;row<(C::M::N+15)/16;++row) {
        while(p<result.bytes&&!at(pdf,result.bytes,p," Tm (")) ++p;
        if(p==result.bytes) return 12; p+=5;
        for(unsigned i=row*16;i<C::M::N&&i<(row+1)*16;++i) {
            char expected[]={hex[raw.bytes.data[i]>>4],hex[raw.bytes.data[i]&15],' ',0};
            if(!at(pdf,result.bytes,p,expected)) return 13; p+=3;
        }
        if(!at(pdf,result.bytes,p,") Tj ET\n")) return 14;
    }
    return 0;
}
