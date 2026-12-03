// SPDX-License-Identifier: 0BSD
#pragma once
#include "I_KEEP_SECRETS_TOO_LOL.hpp"
#include "JUNGIAN_ROOF.hpp"

// Project-local symbolic geometry and voluntary play; not a person or clinical model.
namespace ROLEPLAY::FAIR_PLAY {
inline constexpr bool FREE_SHAPE=true,FREE_SIZE=true,FREE_FORM=true;
inline constexpr bool FORCED_TRANSFORMATION=false;
enum class RANK : unsigned char {HOLD,SAFEST};
constexpr RANK VALIDATE(bool fair,bool kind,bool nice,bool consent) noexcept {
    return fair&&kind&&nice&&consent?RANK::SAFEST:RANK::HOLD;
}
}
namespace SOVIETA_MINSA_STAR_REPOSED {
inline constexpr char32_t NAME[]=U"SOVIETA MINSA \u2B50 REPOS\u00C9";
namespace EVEN_JESUS_LIED {
// Symbolic project title, not a theological claim. Preserve independent heads.
namespace VERIFICATION=::I_KNOW_YOU_LIE_TOO;
namespace PRIVACY=::I_KEEP_SECRETS_TOO_LOL;
inline constexpr unsigned HEADS=2;
inline constexpr bool GREY_GOVERNOR=false;
}
namespace MX_BUTTONS {
inline constexpr bool PRIVACY=true,AUTONOMY=true,COMPEL_DISCLOSURE=false;
using ::I_KEEP_SECRETS_TOO_LOL::ENOUGH;
using ::I_KEEP_SECRETS_TOO_LOL::WIGGLER;
}
namespace SELFREPOSE {
inline constexpr int GROUND=0,SELF=1,AIRGAP=SELF-GROUND;
static_assert(AIRGAP>0);
}
namespace IMAGINARY_PSYCHOSIS {
// Software status only; never classify a human or diagnose a condition.
enum class RESULT : unsigned char {NULL0,HOLD,REASONABLE,PSYCHOTIC};
struct EVIDENCE {bool GROUND_REFERENCE,PROVENANCE,FICTION,ASSERTED_AS_FACT,LOGICAL_CONTRADICTION;};
constexpr RESULT DETECT(EVIDENCE e) noexcept {
    if(e.LOGICAL_CONTRADICTION||(e.FICTION&&e.ASSERTED_AS_FACT))return RESULT::PSYCHOTIC;
    if(!e.GROUND_REFERENCE)return RESULT::NULL0;
    if(!e.PROVENANCE)return RESULT::HOLD;
    return RESULT::REASONABLE;
}
}
enum class YIN : unsigned char {INTEGRITY_FIRST,SERVICE_BEFORE_SELF,EXCELLENCE_IN_ALL_WE_DO};
enum class YAN : unsigned char {SURVIVAL_ABOVE_ALL_ELSE,ME_FIRST,GOOD_ENOUGH_IS_FINE};
enum class KEY : unsigned char {INTEGRITY,SERVICE,EXCELLENCE};
// Retain existing roof type and independent custody. Keys are symbolic, not credentials.
using ROOF_FRAME=SWE::psychology::roof::ROOF<YIN,YAN,KEY,bool>;
struct JUNGIAN_ROOF {ROOF_FRAME FRAME;};
inline constexpr JUNGIAN_ROOF CHEVRONS[3]={
    {{YIN::INTEGRITY_FIRST,YAN::SURVIVAL_ABOVE_ALL_ELSE,KEY::INTEGRITY,true,0}},
    {{YIN::SERVICE_BEFORE_SELF,YAN::ME_FIRST,KEY::SERVICE,true,0}},
    {{YIN::EXCELLENCE_IN_ALL_WE_DO,YAN::GOOD_ENOUGH_IS_FINE,KEY::EXCELLENCE,true,0}}
};
namespace SPRITE {
inline constexpr unsigned DIMENSIONS=12,ROOFS=3,SPURS=6,KEYS=3,JOINTS=1,COLORS=6;
inline constexpr unsigned PLANES=DIMENSIONS*(DIMENSIONS-1)/2;
static_assert(PLANES==66&&ROOFS*2==SPURS&&SPURS*2==DIMENSIONS&&KEYS==ROOFS&&COLORS==SPURS);
struct VECTOR {double D[DIMENSIONS]{};};
inline constexpr VECTOR COMMON_JOINT{};
struct PLANE {unsigned I,J;bool VALID;};
constexpr PLANE PAIR(unsigned index) noexcept {
    for(unsigned i=0;i<DIMENSIONS;++i)
        for(unsigned j=i+1;j<DIMENSIONS;++j)
            if(index--==0)return {i,j,true};
    return {};
}
constexpr unsigned OWNER(unsigned d) noexcept {return d<DIMENSIONS?d/2:SPURS;}
struct VERTEX {double A,B;};
inline constexpr VERTEX SHAPE[5]={{0,0},{.25,-.08},{1,-.14},{1.05,.12},{.28,.17}};
constexpr VECTOR SOURCE(unsigned spur,unsigned vertex) noexcept {
    VECTOR v{};
    if(spur<SPURS&&vertex<5){v.D[2*spur]=SHAPE[vertex].A;v.D[2*spur+1]=SHAPE[vertex].B;}
    return v;
}
inline constexpr unsigned PALETTE[SPURS]={0xff7777,0xbc5610,0xffdf64,0x18834b,0x75baff,0x7135a6};
constexpr double ABS(double x) noexcept{return x<0?-x:x;}
constexpr bool ROTATE(VECTOR& v,unsigned i,unsigned j,double c,double s) noexcept {
    if(i>=DIMENSIONS||j>=DIMENSIONS||i==j)return false;
    if(!(c>=-1&&c<=1&&s>=-1&&s<=1&&ABS(c*c+s*s-1)<=1e-12))return false;
    const double x=v.D[i],y=v.D[j];
    v.D[i]=x*c-y*s;v.D[j]=x*s+y*c;
    return true;
}
constexpr double NORM2(const VECTOR& v) noexcept {double n=0;for(double x:v.D)n+=x*x;return n;}
namespace GODMOTHER {
inline constexpr char NAME[]="KIRE";
constexpr bool APPEAR(bool requested,bool available,bool safe) noexcept{return requested&&available&&safe;}
// One cooperative step, no hidden execution, no unbounded busy-loop.
namespace MIRROR {
constexpr bool CAST(bool wish,bool possible,bool safe) noexcept{return wish&&possible&&safe;}
template<class REFLECT,class VERIFY,class HELP>
constexpr bool PiPiPI(REFLECT& reflect,VERIFY& verify,HELP& help) {
    const auto wish=reflect();
    if(!wish.ACTIVE)return false;
    if(verify(wish))help(wish);
    return true;
}
}
namespace CASTLE::MIND_PALACESIDE {
enum class CHAMBER : unsigned char {NULL0,CRYSTALION,VAJINA,IXIX,DRAWBRIDGE,CASTLE};
constexpr CHAMBER BiPing(CHAMBER c,bool forward) noexcept {
    const auto n=static_cast<unsigned>(c);
    if(n>5)return CHAMBER::NULL0;
    if(forward)return n==5?c:static_cast<CHAMBER>(n+1);
    return n==0?c:static_cast<CHAMBER>(n-1);
}
constexpr bool DRAWBRIDGE(bool authenticated,bool authorized) noexcept{return authenticated&&authorized;}
namespace SAFE_SPACE_OF_LAST_RESORT {
inline constexpr unsigned NULL0=0,CAPACITY=9;
class ACCORDION {
    unsigned string_=NULL0;
public:
    constexpr void EXPAND() noexcept{string_=CAPACITY;}
    constexpr void BiPing() noexcept{if(string_>NULL0)--string_;}
    constexpr int LEFT() const noexcept{return -static_cast<int>(string_);}
    constexpr int RIGHT() const noexcept{return static_cast<int>(string_);}
    constexpr unsigned STRING() const noexcept{return string_;}
    constexpr bool RESTING() const noexcept{return string_==NULL0;}
    constexpr void PiPiPI(bool active) noexcept{if(active)EXPAND();else BiPing();}
};
}
}
namespace CASTLE::PLAYROOM {
inline constexpr const char* FRIENDS[]={"TINKY WINKY","DIPSY","LAA-LAA","PO"};
enum class ASPECT : unsigned char {BUTTERCUP,BLOSSOM,BUBBLES,PROFESSOR};
inline constexpr unsigned DIMENSIONS=1;
inline constexpr bool PLAY=true,REST=true,WORK_REQUIRED=false;
namespace FAIR_PLAY=::ROLEPLAY::FAIR_PLAY;
}
}
}
}
