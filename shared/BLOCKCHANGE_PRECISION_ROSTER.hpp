// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PRECISION_EVIDENCE.hpp"
#include "BLOCKCHANGE_roster_generated.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::ROSTER {
inline constexpr unsigned automatic_count=sizeof(automatic_names)/sizeof(automatic_names[0]);
inline constexpr U manual_id=0xffffULL;
constexpr const char* name(U id) noexcept {
 return id==manual_id?manual_name:id&&id<=automatic_count?automatic_names[id-1]:nullptr;
}
constexpr bool equal(const char* a,const char* b) noexcept {
 if(!a||!b)return false;
 while(*a&&*a==*b){++a;++b;}
 return *a==*b;
}
constexpr bool match(U id,U pass,const char* label) noexcept {
 const char* base=name(id);
 if(!base||!label||(pass!=1&&pass!=2))return false;
 while(*base){if(*label++!=*base++)return false;}
 return equal(label,pass==1?"_pass01":"_pass02");
}
constexpr bool identify(const char* label,U& id,U& pass) noexcept {
 for(U j=1;j<=automatic_count;++j)
  for(U p=1;p<=2;++p)if(match(j,p,label)){id=j;pass=p;return true;}
 for(U p=1;p<=2;++p)if(match(manual_id,p,label)){id=manual_id;pass=p;return true;}
 return false;
}
constexpr bool unique() noexcept {
 for(unsigned j=0;j<automatic_count;++j){
  if(!automatic_names[j]||!*automatic_names[j]||equal(automatic_names[j],manual_name))return false;
  for(unsigned k=0;k<j;++k)if(equal(automatic_names[j],automatic_names[k]))return false;
 }
 return automatic_count>0&&automatic_count<manual_id;
}
static_assert(unique());
// Commit to ordered exact names and execution policy, including manual
// coordinates. This supplements, not replaces, the full protocol digest.
inline bool digest(H::Digest& out) noexcept {
 H::Stream h;
 const H::Byte domain[]={0x42,0x43,0x52,0x01};
 if(!h.update(domain,4))return false;
 for(U j=1;j<=automatic_count+1;++j){
  const U id=j<=automatic_count?j:manual_id;
  H::Byte header[9]{};
  for(unsigned k=0;k<8;++k)header[k]=H::Byte(id>>(8*k));
  header[8]=id==manual_id?1:0;
  if(!h.update(header,9))return false;
  const char* s=name(id);
  for(;;){const H::Byte b=static_cast<H::Byte>(*s++);if(!h.update(&b,1))return false;if(!b)break;}
 }
 return h.finish(out);
}
}
