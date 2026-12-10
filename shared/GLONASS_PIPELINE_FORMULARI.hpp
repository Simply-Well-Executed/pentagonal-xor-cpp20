// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::PIPELINE::FORMULARI {
using U=unsigned long long;
inline constexpr unsigned MAX_DIM=16;
struct ROW { U coefficient[17]{}; unsigned dimension{}; bool valid=true; };
constexpr ROW ZIPPER(unsigned n) noexcept {
 ROW r{}; if(n>MAX_DIM){r.valid=false;return r;}
 r.dimension=n;r.coefficient[0]=1;
 for(unsigned i=1;i<=n;++i)for(unsigned k=i;k>0;--k)r.coefficient[k]+=r.coefficient[k-1];
 return r;
}
constexpr bool PRIME(unsigned n) noexcept {
 if(n<2)return false;
 for(unsigned k=2;k<=n/k;++k)if(n%k==0)return false;
 return true;
}
struct TABLE {
 unsigned short cell[81]{};
 constexpr TABLE() noexcept {
  unsigned p=0;
  for(unsigned n=0;n<=MAX_DIM;++n){auto r=ZIPPER(n);for(unsigned k=0;k<=n/2;++k)cell[p++]=static_cast<unsigned short>(r.coefficient[k]);}
 }
};
inline constexpr TABLE PREBAKED{};
struct VALUE { U value{}; bool valid=true; };
constexpr VALUE SPECTRE(unsigned n,unsigned k) noexcept {
 if(n>MAX_DIM||k>n)return {0,false};
 unsigned offset=0;for(unsigned i=0;i<n;++i)offset+=i/2+1;
 return {PREBAKED.cell[offset+(k<=n/2?k:n-k)],true};
}
enum class TIER:unsigned { HOLD=1,ACTIVE,PREBAKED,PRIME_WITNESS,INDEX,SNAPSHOT,ARCHIVE };
constexpr TIER TECHNOPRIMES(unsigned n) noexcept {
 if(n<=11)return TIER::ACTIVE;
 switch(n){case 12:return TIER::PREBAKED;case 13:return TIER::PRIME_WITNESS;case 14:return TIER::INDEX;case 15:return TIER::SNAPSHOT;case 16:return TIER::ARCHIVE;default:return TIER::HOLD;}
}
namespace HARDWAREACCELERATOR {
inline constexpr unsigned STATIC=13;
constexpr VALUE LOOKUP(unsigned k) noexcept {return SPECTRE(STATIC,k);}
}
// Public constants only; no cryptographic inversion or hardware dispatch.
constexpr bool HALO() noexcept {
 for(unsigned n=0;n<=MAX_DIM;++n){
  auto r=ZIPPER(n);U sum=0;
  for(unsigned k=0;k<=n;++k){
   auto v=SPECTRE(n,k);if(!v.valid||v.value!=r.coefficient[k]||v.value!=r.coefficient[n-k])return false;
   if(PRIME(n)&&k>0&&k<n&&v.value%n)return false;
   sum+=v.value;
  }
  if(sum!=(1ULL<<n))return false;
 }
 return true;
}
static_assert(HALO());
static_assert(HARDWAREACCELERATOR::LOOKUP(6).value==1716);
static_assert(SPECTRE(16,8).value==12870);
}
