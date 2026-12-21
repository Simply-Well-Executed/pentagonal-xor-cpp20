#pragma once
// SPDX-License-Identifier: 0BSD
#include "UZUMAKI_R11.hpp"
namespace milletstoned::lot22 {
// Exploratory normalized geometry, not a material constitutive law.
// Thermalbomb is a digital thermometer label ONLY; no explosive mechanism.
struct Axial {unsigned step{};unsigned height_n{},height_d{};};
constexpr bool twist(unsigned step,Axial& out){
 if(step>99)return false;out={step,100-step,100};return true;
}
constexpr bool untwist(const Axial& a,unsigned& step){
 if(a.step>99||a.height_d!=100||a.height_n!=100-a.step)return false;
 step=a.step;return true;
}
// Reverse measurement uses retained input and timing evidence. Quantized
// THETTA alone cannot reconstruct temperature or original analog input.
struct ThermalReading {long long normalized_millionths{};unsigned long long logical_as{};E::Thetta previous{},observed{};};
constexpr bool thermalbomb(const Model& m,const ThermalReading& r,long long& out){
 if(!qualified(m)||r.normalized_millionths< -1000000||r.normalized_millionths>1000000||
 thetta(m,r.normalized_millionths,r.logical_as,r.previous)!=r.observed)return false;
 out=r.normalized_millionths;return true;
}
}
