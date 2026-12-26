// SPDX-License-Identifier: 0BSD
#include "BIOFIZZ_KITCHEN_PHY_R01.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error BIOFIZZ KITCHEN PHY requires native AMD64 MSVC
#endif
namespace K=GLONASS::BIOFIZZ::KITCHEN_PHY;
extern "C" K::U nutmeg_kitchen_symbol(const K::B* frame,K::Z n,K::Z i,K::B* dst) noexcept {
    if(!dst)return static_cast<K::U>(K::Status::REJECTED);
    return static_cast<K::U>(K::symbol(frame,n,i,*dst));
}
extern "C" K::U nutmeg_kitchen_receive(const K::B* input,K::Z n,K::B* dst,K::Z cap) noexcept {
    return static_cast<K::U>(K::receive(input,n,dst,cap));
}
// Native typed recipe interface only, not a serialized or cross-compiler ABI.
// Stable readable recipe and exclusive output are caller obligations.
extern "C" K::U nutmeg_kitchen_inspect(const K::K::RECIPE* recipe) noexcept {
    if(!recipe)return static_cast<K::U>(K::Status::REJECTED);
    return static_cast<K::U>(K::inspect_recipe(*recipe).status);
}
