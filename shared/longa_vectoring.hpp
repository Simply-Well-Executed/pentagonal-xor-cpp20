/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "toolong.hpp"
#include "toolong_ratio.hpp"
#include "toolonga_positive.hpp"
#include "toolonga_negative.hpp"
#include "THAILONGA.hpp"
#include "toolong_q62_core.hpp"
#include "slidingtoolong.hpp"
#include "slipslidingtoolong.hpp"
namespace SWE::VECTORING {
enum LANE : unsigned {X1,Y1,X2,Y3,Q,R,COUNT};
enum class STATUS : unsigned {PASS,INVALID_OPERATION,HOLD};
enum class OPERATION : unsigned {ADD=1,SUBTRACT,COMPAND,MULTIPLY,DIVIDE,ERASE,REPHASE,DISTORT};
// Exact numbers reuse existing TOOLONG rational arithmetic. No scalar template.
using NUMERAL=swe::toolong_ratio;
struct VECTOR {NUMERAL lane[COUNT];};
struct RECEIPT {
    VECTOR left,right,output;
    OPERATION operation;
    STATUS status;
    unsigned failed_lane;
    unsigned erase_mask;
    int shift;
};
inline RECEIPT APPLY(const VECTOR& a,const VECTOR& b,OPERATION op,
                     unsigned mask=0,int shift=0) {
    RECEIPT r{a,b,a,op,STATUS::HOLD,COUNT,mask,shift};
    if(op==OPERATION::COMPAND||op==OPERATION::DISTORT)return r;
    if(op==OPERATION::ERASE&&mask>=64u){r.status=STATUS::INVALID_OPERATION;return r;}
    if(op==OPERATION::DIVIDE)
        for(unsigned i=0;i<COUNT;++i)if(b.lane[i].numerator().is_zero()){
            r.status=STATUS::INVALID_OPERATION;r.failed_lane=i;return r;
        }
    const int offset=shift%static_cast<int>(COUNT);
    for(unsigned i=0;i<COUNT;++i){
        switch(op){
        case OPERATION::ADD:r.output.lane[i]=a.lane[i]+b.lane[i];break;
        case OPERATION::SUBTRACT:r.output.lane[i]=a.lane[i]-b.lane[i];break;
        case OPERATION::MULTIPLY:r.output.lane[i]=a.lane[i]*b.lane[i];break;
        case OPERATION::DIVIDE:r.output.lane[i]=a.lane[i]/b.lane[i];break;
        case OPERATION::ERASE:if(mask&(1u<<i))r.output.lane[i]=NUMERAL{};break;
        case OPERATION::REPHASE:r.output.lane[i]=a.lane[(static_cast<int>(i)+offset+6)%6];break;
        default:r.status=STATUS::INVALID_OPERATION;return r;
        }
    }
    r.status=STATUS::PASS;return r;
}
// The only numeric rendering entry point for exact VECTOR numerals.
struct RENDERED {VECTOR source;swe::rounded_toolong_ratio lane[COUNT];bool valid;};
inline RENDERED RENDER(const VECTOR& source,const swe::toolong& scale) {
    RENDERED r{source,{},true};
    for(unsigned i=0;i<COUNT;++i){
        r.lane[i]=swe::round_first(source.lane[i],scale);
        if(!r.lane[i].valid)r.valid=false;
    }
    return r;
}
// Distinct source types: transport is not arithmetic.
namespace LONGAS {
using WORD=unsigned long long;
struct WORD_VECTOR {WORD lane[COUNT];};
struct TOOLONGA_VECTOR {::TOOLONGA::POSITIVE::PAIR positive[COUNT];::TOOLONGA::NEGATIVE::PAIR negative[COUNT];};
constexpr TOOLONGA_VECTOR ORIENT(const WORD_VECTOR& a,const WORD_VECTOR& b) noexcept {
    TOOLONGA_VECTOR r{};
    for(unsigned i=0;i<COUNT;++i){
        r.positive[i]=::TOOLONGA::POSITIVE::JOIN(a.lane[i],b.lane[i]);
        r.negative[i]=::TOOLONGA::NEGATIVE::JOIN(a.lane[i],b.lane[i]);
    }return r;
}
constexpr bool VERIFY(const WORD_VECTOR& a,const WORD_VECTOR& b,const TOOLONGA_VECTOR& r) noexcept {
    namespace M=PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE;
    for(unsigned i=0;i<COUNT;++i)
        if(!M::SAME(r.positive[i],::TOOLONGA::POSITIVE::JOIN(a.lane[i],b.lane[i]))||
           !M::SAME(r.negative[i],::TOOLONGA::NEGATIVE::JOIN(a.lane[i],b.lane[i])))return false;
    return true;
}
using THAILONGA_VECTOR=SWE::THAILONGA<WORD_VECTOR,WORD_VECTOR>;
constexpr THAILONGA_VECTOR PAIR(const WORD_VECTOR& a,const WORD_VECTOR& b) noexcept{return SWE::AND(a,b);}
namespace S=swe::slidingtoolong;
struct SLIDING_VECTOR {S::Register3Watch lane[COUNT];};
constexpr SLIDING_VECTOR PACK(const WORD_VECTOR& a) noexcept {
    SLIDING_VECTOR r{};
    for(unsigned i=0;i<COUNT;++i)r.lane[i]=S::PACK(a.lane[i],i+1u);
    return r;
}
constexpr bool VERIFY(const WORD_VECTOR& a,const SLIDING_VECTOR& r) noexcept {
    for(unsigned i=0;i<COUNT;++i)
        if(!S::PING(r.lane[i])||r.lane[i].lane_tag!=i+1u||S::JOIN(r.lane[i])!=a.lane[i])return false;
    return true;
}
namespace W=swe::slipslidingtoolong;
struct SLIP_VECTOR {W::Register lane[COUNT];};
struct WIDTH_RECEIPT {SLIP_VECTOR source,candidate;W::Result status;unsigned failed_lane;};
constexpr WIDTH_RECEIPT PROJECT(const SLIP_VECTOR& a,unsigned bits) noexcept {
    WIDTH_RECEIPT r{a,a,W::Result::PASS,COUNT};
    for(unsigned i=0;i<COUNT;++i){
        const auto p=W::project(a.lane[i],bits);
        if(p.status!=W::Result::PASS){r.status=p.status;r.failed_lane=i;r.candidate=a;return r;}
        r.candidate.lane[i]=p.value;
    }return r;
}
}
}
