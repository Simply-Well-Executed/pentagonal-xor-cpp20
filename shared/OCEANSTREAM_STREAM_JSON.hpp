/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_STREAM_JSON_HPP
#define SWE_OCEANSTREAM_STREAM_JSON_HPP
#include "OCEANSTREAM_STREAM_COUNTER.hpp"
namespace OCEANSTREAM::STREAM_JSON {
using U64=unsigned long long;namespace C=STREAM_COUNTER;
struct COUNT_SINK{C::COUNTER count{};constexpr bool PUT(char) noexcept{return count.INCREMENT();}};
template<class SINK>struct WRITER{
 SINK& sink;bool valid{true};
 constexpr void PUT(char c) noexcept{if(valid&&!sink.PUT(c))valid=false;}
 constexpr void RAW(const char* s) noexcept{if(!s){valid=false;return;}while(*s&&valid)PUT(*s++);}
 constexpr void NUMBER(U64 v) noexcept{char r[20]{};unsigned n=0;do{r[n++]=static_cast<char>('0'+v%10);v/=10;}while(v);while(n&&valid)PUT(r[--n]);}
 constexpr void BOOLEAN(bool v) noexcept{RAW(v?"true":"false");}
 // Input is a bounded UTF-8 byte span; validate before emitting any string bytes.
 constexpr void STRING(const char* s,unsigned n) noexcept{
 if(!s){valid=false;return;}
 for(unsigned i=0;i<n;){const unsigned c=static_cast<unsigned char>(s[i++]);if(c<128)continue;
 unsigned k=0,cp=0,min=0;
 if(c>=0xc2&&c<=0xdf){k=1;cp=c&31;min=0x80;}
 else if(c>=0xe0&&c<=0xef){k=2;cp=c&15;min=0x800;}
 else if(c>=0xf0&&c<=0xf4){k=3;cp=c&7;min=0x10000;}
 else{valid=false;return;}
 if(k>n-i){valid=false;return;}
 while(k--){const unsigned b=static_cast<unsigned char>(s[i++]);if((b&0xc0)!=0x80){valid=false;return;}cp=(cp<<6)|(b&63);}
 if(cp<min||cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff)){valid=false;return;}}
 constexpr char hex[]="0123456789abcdef";PUT('"');
 for(unsigned i=0;i<n&&valid;++i){const unsigned c=static_cast<unsigned char>(s[i]);switch(c){
 case '"':RAW("\\\"");break;case '\\':RAW("\\\\");break;case '\b':RAW("\\b");break;case '\f':RAW("\\f");break;case '\n':RAW("\\n");break;case '\r':RAW("\\r");break;case '\t':RAW("\\t");break;
 default:if(c<32){RAW("\\u00");PUT(hex[c>>4]);PUT(hex[c&15]);}else PUT(s[i]);}}
 PUT('"');
 }
 constexpr void STRING(const char* s) noexcept{if(!s){valid=false;return;}unsigned n=0;while(s[n]){if(n==~0u){valid=false;return;}++n;}STRING(s,n);}
};
}
#endif
