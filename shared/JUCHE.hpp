// SPDX-License-Identifier: 0BSD
#pragma once
// PRINTEXAS/JUCHE v1: deterministic single-page ASCII PDF, caller-owned buffers.
// No allocation, includes, external services, filesystem or runtime dependencies.
namespace juche {
struct sink {
    char* data;
    unsigned long cap, size;
    bool ok;
    constexpr void byte(char c) {
        if (!ok || size >= cap) { ok = false; return; }
        data[size++] = c;
    }
    constexpr void put(const char* s) { while (*s && ok) byte(*s++); }
    constexpr void number(unsigned long n) {
        char d[10]{}; unsigned long i = 0;
        do { d[i++] = char('0' + n % 10); n /= 10; } while(n);
        while(i) byte(d[--i]);
    }
    constexpr void offset(unsigned long n) {
        unsigned long div = 1000000000UL;
        while(div) { byte(char('0' + n/div%10)); div/=10; }
    }
};
struct point { unsigned long x, y; }; // exact integer points (rational denominator 1)
constexpr bool mirror(point p, unsigned long width, point& out) {
    if(p.x > width) return false;
    out = {width-p.x,p.y}; return true;
}
struct line { const char* text; unsigned long x,y; };
constexpr bool render(sink& s, const line* lines, unsigned long count) {
    for(unsigned long i=0;i<count && s.ok;++i) {
        const auto& l=lines[i];
        if(!l.text || l.x>612 || l.y>792) return false;
        s.put("BT /F1 10 Tf 1 0 0 1 "); s.number(l.x); s.byte(' ');
        s.number(l.y); s.put(" Tm (");
        for(const char* p=l.text; *p && s.ok; ++p) {
            const auto c=static_cast<unsigned char>(*p);
            if(c<32 || c>126) return false;
            if(c=='(' || c==')' || c=='\\') s.byte('\\');
            s.byte(*p);
        }
        s.put(") Tj ET\n");
    }
    return s.ok;
}
// Output is unpublished until true; caller must preserve source separately.
// Scratch and destination must be disjoint, as must input storage.
// PDF visual finalization is NOT a cryptographic signature or write protection.
constexpr bool seal(const line* lines,unsigned long count,char* scratch,
                    unsigned long scratch_cap,char* output,unsigned long output_cap,
                    unsigned long& written) {
    written=0;
    if(!scratch || !output || (!lines && count) || scratch==output) return false;
    sink stream{scratch,scratch_cap,0,true};
    if(!render(stream,lines,count)) return false;
    sink s{output,output_cap,0,true}; unsigned long offsets[6]{};
    s.put("%PDF-1.4\n");
    offsets[1]=s.size; s.put("1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n");
    offsets[2]=s.size; s.put("2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n");
    offsets[3]=s.size; s.put("3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F1 4 0 R >> >> /Contents 5 0 R >>\nendobj\n");
    offsets[4]=s.size; s.put("4 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>\nendobj\n");
    offsets[5]=s.size; s.put("5 0 obj\n<< /Length "); s.number(stream.size);
    s.put(" >>\nstream\n");
    for(unsigned long i=0;i<stream.size && s.ok;++i) s.byte(scratch[i]);
    s.put("endstream\nendobj\n");
    const auto xref=s.size;
    s.put("xref\n0 6\n0000000000 65535 f \n");
    for(unsigned long i=1;i<=5;++i) { s.offset(offsets[i]); s.put(" 00000 n \n"); }
    s.put("trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n");
    s.number(xref); s.put("\n%%EOF\n");
    if(!s.ok) return false;
    written=s.size; return true;
}
}
