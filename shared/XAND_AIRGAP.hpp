/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "XAND.hpp"
namespace SWE::XAND::AIRGAP {
enum class KIND:unsigned char {MISSING,NOP,OBSERVED,SAMPLE,INVALID};
struct INPUT {KIND kind;bool value;U receipt;};
enum class STATE:unsigned char {HOLD,READY,INVALID};
struct RESULT {STATE state;bool value;};
constexpr RESULT RESOLVE(INPUT x,RESULT prior) noexcept {
 switch(x.kind){
 case KIND::MISSING:return {STATE::HOLD,false};
 case KIND::NOP:return prior;
 case KIND::OBSERVED:return x.receipt?RESULT{STATE::READY,x.value}:RESULT{STATE::HOLD,false};
 case KIND::SAMPLE:return {STATE::HOLD,false};
 default:return {STATE::INVALID,false};
 }
}
struct REPORT {RESULT left,right;TAILS tails;STATE state;};
constexpr REPORT REVIEW(bool gate,INPUT a,INPUT b,RESULT prior_a,RESULT prior_b) noexcept {
 const auto x=RESOLVE(a,prior_a),y=RESOLVE(b,prior_b);
 if(x.state==STATE::INVALID||y.state==STATE::INVALID)return {x,y,{},STATE::INVALID};
 if(x.state!=STATE::READY||y.state!=STATE::READY)return {x,y,{},STATE::HOLD};
 return {x,y,ANDORANDXOR(gate,x.value,y.value),STATE::READY};
}
inline constexpr bool TPM_HARDWARE_IO_IMPLEMENTED=false;
inline constexpr bool RANDOM_SAMPLE_EQUALS_EVIDENCE=false;
static_assert(RESOLVE({}, {STATE::READY,true}).state==STATE::HOLD);
static_assert(RESOLVE({KIND::NOP,false,0},{STATE::READY,true}).value);
static_assert(RESOLVE({KIND::NOP,true,0},{}).state==STATE::HOLD);
static_assert(RESOLVE({KIND::SAMPLE,true,7},{}).state==STATE::HOLD);
static_assert(RESOLVE({KIND::OBSERVED,false,7},{}).state==STATE::READY);
static_assert(REVIEW(true,{KIND::OBSERVED,true,1},{KIND::OBSERVED,false,2},{},{}).tails.andxor);
static_assert(REVIEW(true,{KIND::NOP,false,0},{KIND::MISSING,false,0},{STATE::READY,true},{}).state==STATE::HOLD);
}
