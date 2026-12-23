// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_DREAM_OUTPUT.hpp"
namespace O=PRINTEXAS::FART_DREAM_OUTPUT;
struct SINK {
 unsigned char observed[8193]{};unsigned count{},calls{};bool deny{};
 bool write(const unsigned char* p,unsigned n) noexcept {
  ++calls;if(deny||n>sizeof(observed)-count)return false;
  for(unsigned i=0;i<n;++i)observed[count++]=p[i];return true;
 }
};
unsigned char expected(unsigned i) noexcept{return static_cast<unsigned char>((i*37u+19u)%256u);}
int main(){
 SINK s{};O::BLOCK_BUFFER<SINK> b{};
 for(unsigned i=0;i<8193;++i)if(!b.accept(s,i,expected(i)))return 1;
 if(s.calls!=2||s.count!=8192||b.count!=8193||b.persisted!=8192||b.used!=1)return 2;
 if(b.accept(s,8192,0)||!b.flush(s)||!b.flush(s)||s.calls!=3||s.count!=8193||b.persisted!=8193)return 3;
 for(unsigned i=0;i<8193;++i)if(s.observed[i]!=expected(i))return 4;
 SINK rejected{};O::BLOCK_BUFFER<SINK> bad{};
 for(unsigned i=0;i<4096;++i)if(!bad.accept(rejected,i,expected(i)))return 5;
 rejected.deny=true;
 if(bad.accept(rejected,4096,0)||!bad.failed||bad.count!=4096||bad.persisted||rejected.calls!=1)return 6;
 rejected.deny=false;
 if(bad.flush(rejected)||bad.accept(rejected,4096,0)||rejected.calls!=1)return 7;
 return 0;
}
