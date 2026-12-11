// SPDX-License-Identifier: 0BSD
#include "fixture.hpp"
// Expected compile failure ONLY for missing SELECTIVE::OPTIONAL.
int main(){return int(LOOK_OVER_THERE_LAB::SELECTIVE::OPTIONAL({1}).value);}
