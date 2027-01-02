// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_OCTAFOLD.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::SHORTCODE {
// Logical instructions, not native CPU/GPU opcodes.
enum class OP:unsigned char {
 POINTERS=1,PENTIBIT=2,HANZI=3,ZIPPER=4,HEXADI=5,PAINTER=6,
 MEMORYGON=7,ENTROPY=8,TINTIN=9
};
constexpr bool valid_op(OP op) noexcept {
 unsigned n=static_cast<unsigned>(op);return n>=1&&n<=9;
}
constexpr bool valid_width(unsigned n) noexcept {return n==8||n==16||n==32||n==64;}
struct REQUEST {
 OP op{};unsigned bus{},partition{};U sequence{},generation{};
};
// Version 1, opcode, bus, partition, little-endian sequence and generation.
// No native structure padding or host-endian dependence.
struct WIRE {unsigned char data[20]{};};
constexpr bool valid_request(const REQUEST& r) noexcept {
 return valid_op(r.op)&&r.bus<64&&r.partition<2&&r.sequence&&r.generation;
}
constexpr bool serialize(const REQUEST& r,WIRE& out) noexcept {
 if(!valid_request(r))return false;
 WIRE w{};w.data[0]=1;w.data[1]=static_cast<unsigned char>(r.op);
 w.data[2]=static_cast<unsigned char>(r.bus);w.data[3]=static_cast<unsigned char>(r.partition);
 for(unsigned i=0;i<8;++i){
  w.data[4+i]=static_cast<unsigned char>(r.sequence>>(8*i));
  w.data[12+i]=static_cast<unsigned char>(r.generation>>(8*i));
 }
 out=w;return true;
}
constexpr bool deserialize(const unsigned char* bytes,unsigned size,REQUEST& out) noexcept {
 if(!bytes||size!=20||bytes[0]!=1)return false;
 REQUEST r{static_cast<OP>(bytes[1]),bytes[2],bytes[3],0,0};
 for(unsigned i=0;i<8;++i){
  r.sequence|=U(bytes[4+i])<<(8*i);r.generation|=U(bytes[12+i])<<(8*i);
 }
 if(!valid_request(r))return false;
 out=r;return true;
}
enum class ENGINE:unsigned char {CPU=1,GPU=2};
struct CAPABILITY {bool cpu{},gpu_painter{};};
struct ROUTE {REQUEST request{};ENGINE engine{};TICKET custody{};};
// CALCULATOR: deterministic baseline. Only PAINTER may prefer GPU.
// Partition custody is orthogonal to engine choice.
constexpr bool calculate(const REQUEST& r,unsigned width,const CAPABILITY& cap,
 const CUSTODY& custody,PATH path,ROUTE& out) noexcept {
 if(!valid_request(r)||!valid_width(width)||r.bus>=width)return false;
 TICKET t{};if(!custody.issue(r.partition,path,t)||t.generation!=r.generation)return false;
 ENGINE engine{};
 if(r.op==OP::PAINTER&&r.bus!=0&&cap.gpu_painter)engine=ENGINE::GPU;
 else if(cap.cpu)engine=ENGINE::CPU;
 else return false;
 out={r,engine,t};return true;
}
// BRIDGE: re-evaluate the route and reject nonmonotonic bus sequences.
// External serialization required. No physical bus, DMA or execution here.
class BRIDGE {
 U last_[64]{};
public:
 constexpr bool admit(const ROUTE& route,unsigned width,const CAPABILITY& cap,
 const CUSTODY& custody) noexcept {
  ROUTE expected{};
  if(!calculate(route.request,width,cap,custody,route.custody.path,expected)||
     expected.engine!=route.engine||
     expected.custody.partition!=route.custody.partition||
     expected.custody.generation!=route.custody.generation||
     !custody.permits(route.custody))return false;
  unsigned bus=route.request.bus;
  if(route.request.sequence<=last_[bus])return false;
  last_[bus]=route.request.sequence;return true;
 }
 constexpr U last(unsigned bus) const noexcept {return bus<64?last_[bus]:0;}
};
constexpr bool regression() noexcept {
 CUSTODY custody;BRIDGE bridge;CAPABILITY cap{true,true};
 REQUEST r{OP::PAINTER,7,1,0x0102030405060708ULL,1},decoded{};
 WIRE w{};if(!serialize(r,w)||w.data[4]!=8||w.data[11]!=1||
 !deserialize(w.data,20,decoded)||decoded.sequence!=r.sequence||
 decoded.op!=r.op||decoded.bus!=7||decoded.partition!=1||decoded.generation!=1)return false;
 if(deserialize(w.data,19,decoded)||decoded.sequence!=r.sequence)return false;
 w.data[0]=2;if(deserialize(w.data,20,decoded))return false;
 ROUTE route{};if(!calculate(r,8,cap,custody,PATH::SOUTH,route)||
 route.engine!=ENGINE::GPU||calculate(r,4,cap,custody,PATH::SOUTH,route)||
 calculate(r,8,cap,custody,PATH::NORTH,route))return false;
 auto forged=route;forged.engine=ENGINE::CPU;
 if(bridge.admit(forged,8,cap,custody)||bridge.last(7)!=0||
 !bridge.admit(route,8,cap,custody)||bridge.admit(route,8,cap,custody))return false;
 r.bus=0;r.sequence=1;
 if(!calculate(r,8,cap,custody,PATH::SOUTH,route)||route.engine!=ENGINE::CPU||
 !bridge.admit(route,8,cap,custody))return false;
 if(!custody.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true})||
 bridge.admit(route,8,cap,custody))return false;
 r.generation=2;r.sequence=2;r.bus=63;r.op=OP::TINTIN;
 if(!calculate(r,64,cap,custody,PATH::NORTH,route)||route.engine!=ENGINE::CPU||
 !bridge.admit(route,64,cap,custody)||bridge.last(63)!=2)return false;
 return !calculate(r,64,{false,true},custody,PATH::NORTH,route);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,TRANSPORT_QUALIFIED=false,RELEASE_HOLD=true;
}
