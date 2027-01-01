// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_RX.hpp"
namespace PRINTEXAS::FART_RX {
enum class STATE:unsigned { UNKNOWN, IDLE, BUSY, STOPPED };
enum class FORMAT:unsigned { UNKNOWN, BMP, JPEG, PDF };
struct CAPABILITIES {
 bool observed{}; STATE state{}; unsigned xdpi{},ydpi{},width{},height{};
 long native_error{};
};
struct REQUEST {
 DEVICE device{}; U64 acquisition{}; bool authorized{};
};
constexpr bool admit(const INVENTORY& v,const REQUEST& r) noexcept {
 unsigned index{};
 return r.authorized&&r.acquisition&&select(v,r.device.id,index);
}
enum class TRANSFER:unsigned { HOLD, COMPLETE, FAILED, CANCELLED, UNCERTAIN };
struct RECEIPT { U64 acquisition{},bytes{}; TRANSFER state{}; long native_error{}; };
// In-memory one-shot admission only; not crash durable.
class ATTEMPT {
 bool used_{};
public:
 ATTEMPT()=default;
 ATTEMPT(const ATTEMPT&)=delete;
 ATTEMPT& operator=(const ATTEMPT&)=delete;
 constexpr bool claim(const INVENTORY& v,const REQUEST& r) noexcept {
  if(used_||!admit(v,r))return false;
  used_=true;return true;
 }
};
constexpr bool complete(const REQUEST& r,const RECEIPT& receipt) noexcept {
 return r.authorized&&r.acquisition&&receipt.acquisition==r.acquisition&&
 receipt.bytes&&receipt.state==TRANSFER::COMPLETE;
}
}
