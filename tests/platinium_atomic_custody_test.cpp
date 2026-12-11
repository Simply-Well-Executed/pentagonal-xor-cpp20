// SPDX-License-Identifier: 0BSD
#include "../shared/PLATINIUM_NATIVE_CUSTODY.hpp"
namespace {
using namespace GLONASS::PLATINIUM::ATOMIC_CUSTODY;
constexpr char empty[]="4b825dc642cb6eb9a060e54bf8d69288fbee4904";
constexpr RECORD record() noexcept {
 RECORD r{};r.lineage=1;r.transaction=2;r.revision=3;
 for(unsigned i=0;i<4;++i){for(unsigned j=0;j<41;++j){r.commits[i][j]=empty[j];r.roots[i][j]=empty[j];}r.commits[i][0]=static_cast<char>('a'+i);}
 return r;
}
struct EVIDENCE {
 constexpr bool verify(const GLONASS::PLATINIUM::TREE::ENTRY&)const noexcept{return false;}
 constexpr bool commit_tree(const char*,const char*)const noexcept{return true;}
 constexpr bool ancestry(const char(&)[4][41])const noexcept{return true;}
};
struct MOCK {
 WIRE intent{},state{};bool i=false,s=false,locked=false;unsigned step=0,fail=0;
 bool begin(U64,U64)noexcept{if(locked)return false;locked=true;return true;}
 bool end()noexcept{locked=false;return true;}
 bool write_intent(const WIRE&w)noexcept{if(++step==fail||i)return false;intent=w;i=true;return true;}
 bool read_intent(WIRE&w)noexcept{if(++step==fail||!i)return false;w=intent;return true;}
 bool write_state(const WIRE&w)noexcept{if(++step==fail||!i||s)return false;state=w;s=true;return true;}
 bool read_state(WIRE&w)noexcept{if(++step==fail||!s)return false;w=state;return true;}
};
constexpr bool codec()noexcept{
 auto r=record();WIRE w{},back{};RECORD d{};
 if(!encode(r,w)||!decode(w,d)||!encode(d,back)||!same(w,back))return false;
 if(MEMORYGON_PREFIX(w.bytes,SIZE-1,w)!=STATUS::HOLD||MEMORYGON_PREFIX(w.bytes,SIZE,w)!=STATUS::VERIFIED)return false;
 back.bytes[0]^=1;return MEMORYGON_PREFIX(back.bytes,SIZE,w)==STATUS::REJECTED;
}
static_assert(codec());
}
int main(){
 using namespace GLONASS::PLATINIUM;
 const TREE::SNAPSHOT s[4]{{empty,nullptr,0},{empty,nullptr,0},{empty,nullptr,0},{empty,nullptr,0}};
 U64 work[1]{};auto r=record();
 for(unsigned f=1;f<=4;++f){MOCK m{};m.fail=f;if(COMMIT(r,s,work,EVIDENCE{},m)!=STATUS::HOLD)return 1;m.fail=0;
 auto recovered=RECOVER(r,m);if(recovered!=(f==4?STATUS::RECOVERABLE:STATUS::HOLD))return 2;}
 MOCK m{};if(COMMIT(r,s,work,EVIDENCE{},m)!=STATUS::ACKNOWLEDGED)return 3;
 if(RECOVER(r,m)!=STATUS::RECOVERABLE||COMMIT(r,s,work,EVIDENCE{},m)!=STATUS::HOLD)return 4;
 m.state.bytes[0]^=1;if(RECOVER(r,m)!=STATUS::REJECTED)return 5;
 // Native adapter is compiled here; filesystem execution is separately required.
 ATOMIC_CUSTODY::NATIVE::STORE native(nullptr);
 if(native.begin(1,2))return 6;
 return 0;
}
