// SPDX-License-Identifier: 0BSD
#include "../shared/PLATINIUM_TREE.hpp"
namespace {
using namespace GLONASS::PLATINIUM;
using namespace GLONASS::PLATINIUM::TREE;
constexpr char A[]="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
constexpr char B[]="bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";
constexpr char C[]="cccccccccccccccccccccccccccccccccccccccc";
constexpr char D[]="dddddddddddddddddddddddddddddddddddddddd";
constexpr ENTRY z[]={{"a",MODE::FILE,TYPE::BLOB,A},{"stable",MODE::FILE,TYPE::BLOB,A}};
constexpr ENTRY h[]={{"a",MODE::FILE,TYPE::BLOB,B},{"stable",MODE::FILE,TYPE::BLOB,A}};
constexpr ENTRY b[]={{"a",MODE::FILE,TYPE::BLOB,A},{"stable",MODE::FILE,TYPE::BLOB,A},{"new",MODE::FILE,TYPE::BLOB,C}};
constexpr ENTRY u[]={{"a",MODE::FILE,TYPE::BLOB,B},{"stable",MODE::FILE,TYPE::BLOB,A},{"new",MODE::FILE,TYPE::BLOB,C}};
constexpr SNAPSHOT Z{A,z,2},H{B,h,2},BASE{C,b,3},U{D,u,3};
constexpr bool mutation(MODE m,TYPE t,const char* id) noexcept {
 ENTRY x[]{u[0],u[1],u[2]};x[0]={"a",m,t,id};
 return !forward(Z,H,BASE,{D,x,3});
}
// Synthetic verifier only: confirms fixture identity, not cryptographic hashes.
struct FIXTURE_VERIFIER {
 constexpr bool verify(SNAPSHOT s)const noexcept {
 return equal(s,Z)||equal(s,H)||equal(s,BASE)||equal(s,U);
 }
};
constexpr bool fixture(unsigned id) noexcept {
 switch(id){
 case 9:return forward(Z,H,BASE,U)&&corroborate(Z,H,BASE,U,FIXTURE_VERIFIER{});
 case 10:return mutation(MODE::EXEC,TYPE::BLOB,B);
 case 11:return mutation(MODE::LINK,TYPE::BLOB,B);
 case 12:return mutation(MODE::SUBMODULE,TYPE::COMMIT,C);
 case 13:{ENTRY x[]{u[0],{"stable",MODE::FILE,TYPE::BLOB,D},u[2]};return !forward(Z,H,BASE,{D,x,3});}
 case 14:return !corroborate(Z,H,BASE,{A,u,3},FIXTURE_VERIFIER{});
 case 15:return reverse(Z,H,BASE,U);
 case 16:return reverse(Z,BASE,H,U);
 case 17:return reverse(Z,H,BASE,U)&&reverse(Z,BASE,H,U)&&forward(Z,H,BASE,U);
 case 18:{OBSERVER14 o;return o.admit(BOND::ANCESTRY,true)&&!o.admit(BOND::ANCESTRY,false)&&o.qualify()==STATE::FAIL;}
 case 19:{OBSERVER14 o;for(unsigned i=0;i<13;++i)if(!o.admit(static_cast<BOND>(i),true))return false;return o.qualify()==STATE::HOLD&&!o.freeze();}
 case 20:{OBSERVER14 o;for(unsigned i=0;i<14;++i)if(!o.admit(static_cast<BOND>(i),true))return false;return o.freeze()&&!o.admit(BOND::ANCESTRY,false)&&o.qualify()==STATE::PASS;}
 case 21:return corroborate(Z,H,BASE,U,FIXTURE_VERIFIER{})&&!corroborate(Z,H,BASE,{A,u,3},FIXTURE_VERIFIER{});
 }return false;
}
constexpr bool all()noexcept{for(unsigned i=9;i<=21;++i)if(!fixture(i))return false;return true;}
static_assert(all());
}
int main(int argc,char**argv){
 if(argc!=2||!argv[1]||!*argv[1])return 2;
 unsigned n=0;for(const char*p=argv[1];*p;++p){if(*p<'0'||*p>'9'||n>21)return 2;n=n*10u+static_cast<unsigned>(*p-'0');}
 return fixture(n)?0:1;
}
