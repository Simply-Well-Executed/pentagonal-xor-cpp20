// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::ZODIARA::HANZI {
using U=unsigned long long;
enum class KIND { END,NUMBER,WORD,OPEN,CLOSE,EQ,AND,OR,NOT,ALL,UNKNOWN,QUAERO,QUIS,NEXUS,VERITAS,TEMPUS,LOCUS };
struct TOKEN {KIND kind{};unsigned begin{},length{};U number{};bool negative=false;};
struct STREAM {TOKEN token[129]{};unsigned count{};};
constexpr bool space(char c) noexcept{return c==' '||c=='\t'||c=='\r'||c=='\n';}
constexpr bool letter(char c) noexcept{return c>='A'&&c<='Z';}
constexpr bool digit(char c) noexcept{return c>='0'&&c<='9';}
constexpr bool word(const char* s,unsigned n,const char* k) noexcept {
 unsigned i=0;while(i<n&&k[i]&&s[i]==k[i])++i;return i==n&&!k[i];
}
constexpr KIND keyword(const char* s,unsigned n) noexcept {
 if(word(s,n,"AND"))return KIND::AND;
 if(word(s,n,"OR"))return KIND::OR;
 if(word(s,n,"NOT"))return KIND::NOT;
 if(word(s,n,"ALL"))return KIND::ALL;
 if(word(s,n,"UNKNOWN"))return KIND::UNKNOWN;
 if(word(s,n,"QUAERO"))return KIND::QUAERO;
 if(word(s,n,"QUIS"))return KIND::QUIS;
 if(word(s,n,"NEXUS"))return KIND::NEXUS;
 if(word(s,n,"VERITAS"))return KIND::VERITAS;
 if(word(s,n,"TEMPUS"))return KIND::TEMPUS;
 if(word(s,n,"LOCUS"))return KIND::LOCUS;
 return KIND::WORD;
}
// ASCII protocol v1; explicit length; reject unsupported bytes, overflow,
// noncanonical negative zero and token exhaustion; no partial publication.
constexpr bool lex(const char* s,unsigned n,STREAM& out) noexcept {
 if(!s||!n||n>1024)return false;
 STREAM t{};unsigned i=0;
 while(i<n){
  if(space(s[i])){++i;continue;}
  if(t.count==128)return false;
  TOKEN v{};v.begin=i;char c=s[i];
  if(c=='('||c==')'||c=='='){
   v.kind=c=='('?KIND::OPEN:c==')'?KIND::CLOSE:KIND::EQ;++i;
  }else if(letter(c)){
   ++i;while(i<n&&(letter(s[i])||digit(s[i])||s[i]=='_'))++i;
   v.kind=keyword(s+v.begin,i-v.begin);
  }else if(digit(c)||c=='-'){
   v.kind=KIND::NUMBER;v.negative=c=='-';if(v.negative)++i;
   if(i==n||!digit(s[i]))return false;
   if(s[i]=='0'&&i+1<n&&digit(s[i+1]))return false;
   while(i<n&&digit(s[i])){
    unsigned d=unsigned(s[i]-'0');if(v.number>(~U{0}-d)/10)return false;
    v.number=v.number*10+d;++i;
   }
   if(v.negative&&!v.number)return false;
   if(i<n&&(letter(s[i])||s[i]=='_'))return false;
  }else return false;
  v.length=i-v.begin;t.token[t.count++]=v;
 }
 t.token[t.count++]={KIND::END,n,0,0,false};out=t;return true;
}
}
