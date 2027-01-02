// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_LITERACY_CONCISE_UNICODE.hpp"
namespace L=GLONASS::LITERACY;
namespace C=L::CONCISE::UNICODE;
using L::STATUS;
constexpr bool FIXTURES() noexcept {
 L::TEXT emoji{{0xf0,0x9f,0x91,0xa9,0xe2,0x80,0x8d,0xf0,0x9f,0x92,0xbb},11};
 C::COUNTS c{};
 if(C::MEASURE(emoji,c)!=STATUS::READY||c.bytes!=11||c.utf16!=5||c.codepoints!=3)return false;
 if(C::CHECK(emoji,{C::POLICY::UTF8_BYTES,10}).excess!=1||
 C::CHECK(emoji,{C::POLICY::UTF16_UNITS,5}).status!=STATUS::READY||
 C::CHECK(emoji,{C::POLICY::CODEPOINTS,3}).status!=STATUS::READY||
 C::CHECK(emoji,{C::POLICY::UNKNOWN,1500}).status!=STATUS::HOLD||
 C::CHECK(emoji,{C::POLICY::GRAPHEMES,1}).status!=STATUS::HOLD)return false;
 C::GRAPHEME_WITNESS w{};w.source=emoji;w.count=2;w.boundary[1]=11;
 w.unicode_version=170000;w.protocol=1;w.receipt=1;
 if(C::CHECK(emoji,{C::POLICY::GRAPHEMES,1},&w).status!=STATUS::HOLD)return false;
 w.conformance=L::EVIDENCE::SUPPORTED;
 if(C::CHECK(emoji,{C::POLICY::GRAPHEMES,1},&w).status!=STATUS::READY)return false;
 w.count=3;w.boundary[1]=1;w.boundary[2]=11;
 if(C::RECONCILE(emoji,w,c)!=STATUS::REJECTED)return false;
 w.boundary[1]=4;w.source.bytes[0]=0;
 if(C::RECONCILE(emoji,w,c)!=STATUS::REJECTED)return false;
 const L::TEXT invalid[]={{{0xc0,0xaf},2},{{0xed,0xa0,0x80},3},{{0xf4,0x90,0x80,0x80},4},{{0xe2,0x82},2},{{0x80},1},{{0xe0,0x80,0x80},3},{{0xf0,0x80,0x80,0x80},4},{{0xc2,0x41},2}};
 for(const auto& t:invalid)if(C::MEASURE(t,c)!=STATUS::REJECTED)return false;
 L::TEXT empty{};if(C::MEASURE(empty,c)!=STATUS::READY||c.codepoints)return false;
 L::TEXT combining{{0x65,0xcc,0x81},3};
 if(C::MEASURE(combining,c)!=STATUS::READY||c.codepoints!=2||c.utf16!=2)return false;
 L::TEXT ascii{};ascii.size=1501;for(unsigned i=0;i<ascii.size;++i)ascii.bytes[i]=65;
 if(C::CHECK(ascii,{C::POLICY::UTF16_UNITS,1500}).status!=STATUS::OVER_BUDGET)return false;
 ascii.size=1500;if(C::CHECK(ascii,{C::POLICY::UTF16_UNITS,1500}).status!=STATUS::READY)return false;
 L::SILVERTONGUE::REVIEW r{};
 r.provenance.original={1,1,1,{}};r.provenance.successor={1,2,2,{}};
 r.provenance.editor=1;r.provenance.previous_receipt=1;
 if(L::SILVERTONGUE::QUALIFY(r)!=STATUS::HOLD)return false;
 r.dimensions.deadline=L::EVIDENCE::CONTRADICTED;
 if(L::SILVERTONGUE::QUALIFY(r)!=STATUS::REJECTED)return false;
 auto yes=L::EVIDENCE::SUPPORTED;
 r.dimensions={yes,yes,yes,yes,yes};r.meaning=yes;r.no_new_assertions=yes;
 r.budget=STATUS::READY;r.provenance.awaits_semantic_review=false;
 if(L::SILVERTONGUE::QUALIFY(r)!=STATUS::HOLD)return false;
 r.provenance.awaits_author_approval=false;
 if(L::SILVERTONGUE::QUALIFY(r)!=STATUS::READY)return false;
 r.meaning=L::EVIDENCE::CONTRADICTED;r.budget=STATUS::HOLD;
 return L::SILVERTONGUE::QUALIFY(r)==STATUS::REJECTED;
}
static_assert(FIXTURES());
int main(){return FIXTURES()?0:1;}
