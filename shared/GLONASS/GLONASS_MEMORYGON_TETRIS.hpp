// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_SEAL_CUSTODY.hpp"
namespace GLONASS::MEMORYGON_TETRIS {
namespace S=MEMORYGON_SEAL_CUSTODY;
using U=S::U;
inline constexpr unsigned VERSION=1;
inline constexpr bool NATIVE_QUALIFIED=false,RELOCATION_ADMITTED=false,RELEASE_HOLD=true;
// NORP candidate: ZED bounded coordinates, CALCI transformation, CALCU evaluation.
// YCOMBO is one logical dispatch, not a measured machine instruction.
enum class OP:unsigned {STAGGER,UNSTAGGER};
struct NORP {unsigned version{},alpha{},row{},operand{};OP op{};};
constexpr bool ycombo(NORP n,unsigned& out) noexcept {
 if(n.version!=VERSION||n.alpha>=256||n.row>=256||n.operand>=256||
 static_cast<unsigned>(n.op)>1)return false;
 const unsigned offset=(n.alpha*n.row)%256;
 out=n.op==OP::STAGGER?(n.operand+offset)%256:(n.operand+256-offset)%256;
 return true;
}
// TYPEPERFECTLY candidate: exact UTF-16 code units, no normalization.
// Example delimiter record only; not a general VISTA expression grammar.
inline constexpr char16_t HALF_SPACE=0x2009;
constexpr bool typeperfectly(const char16_t* p,unsigned count) noexcept {
 return p&&count==3&&p[0]==u'1'&&p[1]==HALF_SPACE&&p[2]==u'2';
}
// Occupancy is independent of payload. Fixed one-row candidate only.
// No actual data relocation, no allocation or concurrent access.
class ROW {
 unsigned char occupied_[256]{};
 unsigned alpha_{},row_{};
 bool ready_{};
public:
 constexpr bool initialize(unsigned a,unsigned r) noexcept {
  if(ready_||a>=256||r>=256)return false;
  alpha_=a;row_=r;ready_=true;return true;
 }
 constexpr bool place(unsigned sector,unsigned& slot) noexcept {
  unsigned s{};if(!ready_||!ycombo({VERSION,alpha_,row_,sector,OP::STAGGER},s)||occupied_[s])return false;
  occupied_[s]=1;slot=s;return true;
 }
 constexpr bool occupied(unsigned sector) const noexcept {
  unsigned s{};return ready_&&ycombo({VERSION,alpha_,row_,sector,OP::STAGGER},s)&&occupied_[s]!=0;
 }
 constexpr bool release(unsigned sector) noexcept {
  unsigned s{};if(!ready_||!ycombo({VERSION,alpha_,row_,sector,OP::STAGGER},s)||!occupied_[s])return false;
  occupied_[s]=0;return true;
 }
};
constexpr bool regression() noexcept {
 unsigned a=99,b=99;
 if(ycombo({2,1,1,1,OP::STAGGER},a)||a!=99||
 ycombo({1,256,0,0,OP::STAGGER},a)||ycombo({1,1,256,0,OP::STAGGER},a)||
 ycombo({1,1,0,256,OP::STAGGER},a)||ycombo({1,1,0,0,static_cast<OP>(2)},a))return false;
 if(!ycombo({1,1,255,1,OP::STAGGER},a)||a||
 !ycombo({1,1,255,a,OP::UNSTAGGER},b)||b!=1)return false;
 const char16_t exact[]={u'1',0x2009,u'2'},wrong[]={u'1',0x0020,u'2'};
 if(!typeperfectly(exact,3)||typeperfectly(wrong,3)||typeperfectly(exact,2))return false;
 ROW r;if(!r.initialize(1,255)||r.initialize(0,0)||!r.place(1,a)||a||
 !r.occupied(1)||r.place(1,b)||!r.release(1)||r.release(1)||r.occupied(1))return false;
 return true;
}
static_assert(regression());
// Runtime candidate exhaustive comparison against independent incremental oracle.
inline bool exhaustive() noexcept {
 const unsigned coefficients[]={0,1,2,255};
 for(unsigned alpha:coefficients)for(unsigned row=0;row<256;++row){
  unsigned char seen[256]{};unsigned expected=0;
  for(unsigned i=0;i<row;++i)for(unsigned j=0;j<alpha;++j)
   if(++expected==256)expected=0;
  for(unsigned sector=0;sector<256;++sector){
   unsigned s{},back{};
   if(!ycombo({1,alpha,row,sector,OP::STAGGER},s)||s!=expected||seen[s]||
    !ycombo({1,alpha,row,s,OP::UNSTAGGER},back)||back!=sector)return false;
   seen[s]=1;if(++expected==256)expected=0;
  }
 }
 return true;
}
}
