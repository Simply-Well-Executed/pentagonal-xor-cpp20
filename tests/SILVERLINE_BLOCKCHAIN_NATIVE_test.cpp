// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_BLOCKCHAIN_NATIVE.hpp"
namespace B=GLONASS::SILVERLINE::BLOCKCHAIN;
namespace N=B::NATIVE;
int main(){
 B::ENVELOPE::FRAME f{};
 B::C::H::Digest digest{};digest.bytes[0]=1;
 if(N::publish(nullptr,f,digest)!=N::IO::INVALID)return 1;
 if(N::publish(L"unused",f,digest)!=N::IO::INVALID)return 2;
 f.bytes[0]=42;
 if(N::retrieve(nullptr,digest,f)!=N::IO::INVALID||f.bytes[0]!=42)return 3;
 return N::DURABILITY_QUALIFIED||!N::RELEASE_HOLD?4:0;
}
