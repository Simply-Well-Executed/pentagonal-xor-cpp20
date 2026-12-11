// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR {
inline constexpr char HUMAN_GENOME_X[]="9999999999999999999999";
inline constexpr char HUMAN_GENOME_Y[]="836917025";
inline constexpr char HUMAN_GENOME_Z[]="925791203562";
constexpr unsigned VERSION=1, SEGMENT=16, SEGMENTS=16;
// Exact categorical packing; raw evidence remains in external source custody.
struct AXIS { U protocol,source,lineage,generation; };
constexpr bool valid_axis(AXIS a) noexcept {
 return a.protocol&&a.source&&a.lineage&&a.generation;
}
constexpr bool same_axis(AXIS a,AXIS b) noexcept {
 return a.protocol==b.protocol&&a.source==b.source&&
 a.lineage==b.lineage&&a.generation==b.generation;
}
// Local candidate variant: reversible ternary translation, not an established
// GLONASS equation. Orientation is derived from absolute sequence.
constexpr bool PENTAZIP_FLOPFLIP(const CELL& c,U sequence,unsigned char& out) noexcept {
 unsigned index=0;if(!encode(c,index))return false;
 const unsigned shift=static_cast<unsigned>(sequence%3);
 const unsigned orientation=static_cast<unsigned>(sequence%4);
 unsigned n=0,w=1;
 for(unsigned i=0;i<5;++i){
  unsigned d=static_cast<unsigned>(c.axis[(orientation&1)?4-i:i]);
  d=(d+shift)%3;
  if(orientation&2)d=2-d;
  n+=d*w;w*=3;
 }
 out=static_cast<unsigned char>(n);return true;
}
constexpr bool UNZIP(unsigned char packed,U sequence,CELL& out) noexcept {
 if(packed>=TOTAL)return false;
 CELL c{};unsigned n=packed;
 const unsigned shift=static_cast<unsigned>(sequence%3);
 const unsigned orientation=static_cast<unsigned>(sequence%4);
 for(unsigned i=0;i<5;++i){
  unsigned d=n%3;n/=3;
  if(orientation&2)d=2-d;
  d=(d+3-shift)%3;
  c.axis[(orientation&1)?4-i:i]=static_cast<CONDITION>(d);
 }
 unsigned w=1;
 for(unsigned i=0;i<5;++i){c.index+=static_cast<unsigned>(c.axis[i])*w;w*=3;}
 out=c;return true;
}
struct CHROMOSOME { unsigned count; unsigned char packed[SEGMENT]; };
struct GENOME {
 AXIS axis; U first; unsigned version,count;
 CHROMOSOME chromosome[SEGMENTS];
};
constexpr bool valid(const GENOME& g) noexcept {
 if(!valid_axis(g.axis)||g.version!=VERSION||g.count>SEGMENT*SEGMENTS||
    g.first>~U{0}-g.count)return false;
 for(unsigned i=0;i<SEGMENTS;++i){
  const unsigned base=i*SEGMENT;
  const unsigned expected=g.count<=base?0:
   (g.count-base>SEGMENT?SEGMENT:g.count-base);
  if(g.chromosome[i].count!=expected)return false;
  for(unsigned j=0;j<expected;++j)
   if(g.chromosome[i].packed[j]>=TOTAL)return false;
 }
 return true;
}
constexpr bool append(GENOME& g,AXIS a,U sequence,const CELL& c) noexcept {
 if(!valid(g)||!same_axis(a,g.axis)||g.count==SEGMENT*SEGMENTS||
    g.first+g.count==~U{0}||sequence!=g.first+g.count)return false;
 unsigned char b=0;if(!PENTAZIP_FLOPFLIP(c,sequence,b))return false;
 auto& s=g.chromosome[g.count/SEGMENT];
 s.packed[g.count%SEGMENT]=b;++s.count;++g.count;return true;
}
// Bounded segment read; validate all metadata before publishing output.
// No claim of authenticity: compare recovered coordinates to source evidence.
constexpr bool recover(const GENOME& g,AXIS a,U sequence,CELL& out) noexcept {
 if(!valid(g)||!same_axis(a,g.axis)||sequence<g.first||
    sequence-g.first>=g.count)return false;
 const unsigned i=static_cast<unsigned>(sequence-g.first);
 return UNZIP(g.chromosome[i/SEGMENT].packed[i%SEGMENT],sequence,out);
}
constexpr bool fixtures() noexcept {
 for(unsigned i=0;i<TOTAL;++i){
  CELL c{},r{};if(!decode(i,c))return false;
  for(U s=0;s<12;++s){
   unsigned char b=0;
   if(!PENTAZIP_FLOPFLIP(c,s,b)||!UNZIP(b,s,r)||r.index!=i)return false;
   for(unsigned j=0;j<5;++j)if(c.axis[j]!=r.axis[j])return false;
  }
 }
 CELL c{};for(unsigned b=243;b<256;++b)
  if(UNZIP(static_cast<unsigned char>(b),0,c))return false;
 GENOME g{{1,2,3,4},10,VERSION,0,{}};
 for(unsigned i=0;i<256;++i){
  if(!decode(i%TOTAL,c)||!append(g,g.axis,10+i,c))return false;
 }
 if(append(g,g.axis,266,c))return false;
 for(unsigned i=0;i<256;++i)
  if(!recover(g,g.axis,10+i,c)||c.index!=i%TOTAL)return false;
 if(recover(g,{1,2,3,5},10,c)||recover(g,g.axis,9,c)||
    recover(g,g.axis,266,c))return false;
 g.chromosome[1].packed[0]=255;
 if(recover(g,g.axis,26,c))return false;
 GENOME edge{{1,2,3,4},~U{0},VERSION,0,{}};
 return !append(edge,edge.axis,~U{0},c);
}
static_assert(fixtures());
}
