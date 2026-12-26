/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_TERMINAL.hpp"
namespace PRINTEXAS::FART_RX {
// One invocation, one newly created canonical intent. No replay or device access
// in this type. Ordinary write/delete exclusion begins after guarded readback;
// publication-to-guard gap, trusted directory ancestry and power-loss remain.
class DISPATCH_GUARD {
 INTENT_GUARD guard_{};
 INTENT_WIRE expected_{};
 bool used_{},ready_{};
 static bool distinct(const wchar_t* a,const wchar_t* b) noexcept {
  const int result=CompareStringOrdinal(a,-1,b,-1,TRUE);
  return result==CSTR_LESS_THAN||result==CSTR_GREATER_THAN;
 }
public:
 DISPATCH_GUARD()=default;
 DISPATCH_GUARD(const DISPATCH_GUARD&)=delete;
 DISPATCH_GUARD& operator=(const DISPATCH_GUARD&)=delete;
 INTENT_STATUS begin(ATTEMPT& attempt,const INVENTORY& v,const REQUEST& r,
  const wchar_t* item,const wchar_t* directory,const wchar_t* output,U64 cap,
  CAPTURE_MODE mode) noexcept {
  if(used_)return INTENT_STATUS::invalid;
  used_=true;
  wchar_t intent[ID_CAP]{},terminal[ID_CAP]{};
  if(!make_intent(v,r,item,output,cap,expected_,mode)||
     !intent_name(directory,r.acquisition,intent)||
     !terminal_name(directory,r.acquisition,terminal)||
     !distinct(intent,output)||!distinct(terminal,output)||
     !attempt.claim(v,r))return INTENT_STATUS::invalid;
  const auto result=publish_intent(directory,v,r,item,output,cap,mode);
  if(result!=INTENT_STATUS::observed)return result;
  // An existing intent is never enough: only a fresh observed publication
  // from this invocation may reach this read-sharing handle acquisition.
  if(guard_.hold(intent,expected_)!=INTENT_STATUS::observed)
   return INTENT_STATUS::uncertain;
  ready_=true;
  return INTENT_STATUS::observed;
 }
 INTENT_STATUS check(const INVENTORY& v,const REQUEST& r,const wchar_t* item,
  const wchar_t* output,U64 cap,CAPTURE_MODE mode) noexcept {
  if(!ready_)return INTENT_STATUS::uncertain;
  INTENT_WIRE current{};
  if(!make_intent(v,r,item,output,cap,current,mode)||!intent_same(current,expected_)){
   ready_=false;return INTENT_STATUS::conflict;
  }
  const auto state=guard_.check(expected_);
  if(state!=INTENT_STATUS::observed)ready_=false;
  return state;
 }
};
}
