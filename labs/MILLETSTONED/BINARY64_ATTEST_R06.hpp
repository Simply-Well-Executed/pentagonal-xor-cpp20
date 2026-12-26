#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned::lot17 {
// Runtime probes, not a signed platform attestation or exhaustive FP proof.
struct Binary64Evidence {bool width,nearest_samples,subnormal,gradual,precision;};
inline Binary64Evidence binary64_probe(){
 volatile double one=1.0,half=0x1p-53,ulp=0x1p-52;
 volatile double odd=one+ulp;
 volatile double a=one+half,b=odd+half;
 volatile double tiny=0x1p-1074,two=2.0,normal=0x1p-1022;
 volatile double twice=tiny*two,below=normal/two;
 volatile double step=one+ulp;
 return {sizeof(double)==8&&sizeof(unsigned long long)==8,
 a==1.0&&b==1.0+0x1p-51,tiny>0&&twice==0x1p-1073,
 below==0x1p-1023,step>one&&step-one==ulp};
}
constexpr bool probes_ok(Binary64Evidence e){return e.width&&e.nearest_samples&&e.subnormal&&e.gradual&&e.precision;}
}
