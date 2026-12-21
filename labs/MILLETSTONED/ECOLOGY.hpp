#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned {
// All quantities in the same declared mass unit. No treatment efficacy claim.
constexpr bool mass_balance(long long input,long long initial,long long water,
 long long solids,long long gas,long long final_storage) {
 constexpr long long cap=1000000000LL;
 if(input<0||initial<0||water<0||solids<0||gas<0||final_storage<0||
 input>cap||initial>cap||water>cap||solids>cap||gas>cap||final_storage>cap) return false;
 return input+initial==water+solids+gas+final_storage;
}
}
