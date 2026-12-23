// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_TRANSFER_AUTHORIZED.hpp"
namespace F=PRINTEXAS::FART_RX;
// Force linker references to each translation unit in the WIA static
// library. The volatile pointer accesses are deliberate; never call any
// acquisition, enumeration, hashing or provider function in this fixture.
int main(){
 auto volatile enumeration=&F::enumerate;
 auto volatile inspection=&F::inspect_item;
 auto volatile legacy=&F::acquire_bmp;
 auto volatile authorized_bmp=&F::acquire_bmp_authorized;
 auto volatile authorized=&F::acquire_authorized;
 auto volatile hash=&F::hash_file;
 auto volatile bounded_hash=&F::hash_file_bounded;
 return enumeration&&inspection&&legacy&&authorized_bmp&&authorized&&hash&&bounded_hash?0:1;
}
