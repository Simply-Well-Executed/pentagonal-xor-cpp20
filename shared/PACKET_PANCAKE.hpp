// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::ORTICULA {
class PacketPancake {
public:
 using B=unsigned char;using U=unsigned int;using W=unsigned long long;
 enum Mode {Passthrough,InflateStream,CipherInflate,CipherBzip2,TaggedStream};
 static constexpr U k_resting_limit=4096,k_block_limit=4096,k_step_bits=9,k_wide_shift=42;
 struct FlyingSettings {
  B* packet_data=nullptr;U packet_len=0;W packet_cap=k_resting_limit;
  Mode mode=Passthrough;B key=0;bool is_client=false;
 };
 using Codec=bool(*)(B*,U,B*,U*,void*) noexcept;
 using Cipher=void(*)(B*,U,B,void*) noexcept;
 using Lookup=bool(*)(const B*,U,B*,U*,void*) noexcept;
private:
 FlyingSettings m_flying{};
 void* m_ctx=nullptr;
 Codec m_inflate=nullptr,m_unbzip2=nullptr;
 Cipher m_cipher=nullptr;Lookup m_digest_lookup=nullptr;
 B work[k_block_limit]{},scratch[k_block_limit]{};
 static constexpr void copy(B* dst,const B* src,U n) noexcept {
  for(U i=0;i<n;++i)dst[i]=src[i];
 }
 bool valid(W max_out) const noexcept {
  return m_flying.packet_cap<=k_block_limit&&m_flying.packet_len<=m_flying.packet_cap&&
   max_out<=m_flying.packet_cap&&(!m_flying.packet_len||m_flying.packet_data)&&
   unsigned(m_flying.mode)<=unsigned(TaggedStream);
 }
 bool codec(Codec fn,U& n,U cap) noexcept {
  if(!fn)return false;
  U size=cap;
  if(!fn(work,n,scratch,&size,m_ctx)||size>cap)return false;
  copy(work,scratch,size);n=size;return true;
 }
 bool cipher(U n) noexcept {
  if(!m_cipher)return false;
  m_cipher(work,n,m_flying.key,m_ctx);return true;
 }
 void commit(U n) noexcept {
  copy(m_flying.packet_data,work,n);m_flying.packet_len=n;
 }
public:
 PacketPancake() noexcept=default;
 PacketPancake(const PacketPancake&)=delete;
 PacketPancake& operator=(const PacketPancake&)=delete;
 void attach(Codec inflate_fn,Codec unbzip2_fn,Cipher cipher_fn,
  Lookup digest_lookup_fn=nullptr,void* ctx=nullptr) noexcept {
  m_inflate=inflate_fn;m_unbzip2=unbzip2_fn;m_cipher=cipher_fn;
  m_digest_lookup=digest_lookup_fn;m_ctx=ctx;
 }
 bool set_flying_settings(FlyingSettings s) noexcept {
  if(s.packet_cap>k_block_limit||s.packet_len>s.packet_cap||
     (!s.packet_data&&s.packet_cap)||unsigned(s.mode)>unsigned(TaggedStream))return false;
  m_flying=s;return true;
 }
 FlyingSettings flying_settings() const noexcept{return m_flying;}
 bool set_packet(B* data,W len,W cap=k_resting_limit) noexcept {
  if(len>cap||cap>k_block_limit||(!data&&cap))return false;
  auto s=m_flying;s.packet_data=data;s.packet_len=U(len);s.packet_cap=cap;
  return set_flying_settings(s);
 }
 bool set_mode(Mode m) noexcept {
  if(unsigned(m)>unsigned(TaggedStream))return false;m_flying.mode=m;return true;
 }
 Mode mode() const noexcept{return m_flying.mode;}
 void set_key(B k) noexcept{m_flying.key=k;}
 B key() const noexcept{return m_flying.key;}
 void set_client(bool b) noexcept{m_flying.is_client=b;}
 bool is_client() const noexcept{return m_flying.is_client;}
 // Original logical AND semantics: a boolean predicate, not a cipher.
 static constexpr bool shift_and_42(B sym) noexcept {
  return (W(sym)<<k_step_bits)!=0&&(W(sym)<<k_wide_shift)!=0;
 }
 // Non-overlapping buffers required. Nine bits per byte, MSB first,
 // ninth bit and terminal padding must be zero on canonical decode.
 static constexpr W pack_9bit(const B* src,W len,B* out,W cap) noexcept {
  if(!src||!out||!len||len>k_block_limit)return 0;
  const W needed=(len*9+7)/8;
  if(needed>cap)return 0;
  for(W i=0;i<needed;++i)out[i]=0;
  W pos=0;
  for(W i=0;i<len;++i)for(unsigned j=0;j<9;++j,++pos)
   if((unsigned(src[i])>>(8-j))&1u)out[pos/8]|=B(1u<<(7-pos%8));
  return needed;
 }
 static constexpr W unpack_9bit(const B* src,W size,W count,B* out,W cap) noexcept {
  if(!src||!out||!count||count>k_block_limit||count>cap||size!=(count*9+7)/8)return 0;
  for(W i=0;i<count;++i){const W pos=i*9;if((src[pos/8]>>(7-pos%8))&1u)return 0;}
  for(W pos=count*9;pos<size*8;++pos)if((src[pos/8]>>(7-pos%8))&1u)return 0;
  W pos=0;
  for(W i=0;i<count;++i){
   unsigned sym=0;for(unsigned j=0;j<9;++j,++pos)sym=(sym<<1)|((src[pos/8]>>(7-pos%8))&1u);
   out[i]=B(sym);
  }
  return count;
 }
 // Callbacks are trusted local, bounded, synchronous implementations.
 // No external codec is bundled or implicitly loaded. Callback context
 // side effects cannot be rolled back; packet bytes and length can.
 bool reverse(W max_out=k_resting_limit) noexcept {
  if(!valid(max_out))return false;
  U n=m_flying.packet_len,cap=U(max_out);
  if(!n)return true;
  copy(work,m_flying.packet_data,n);
  if(!codec(m_unbzip2,n,cap))return false;
  if(m_digest_lookup){
   U size=cap;
   if(!m_digest_lookup(work,n,scratch,&size,m_ctx)||size>cap)return false;
   copy(work,scratch,size);n=size;
  }
  if(!codec(m_inflate,n,cap))return false;
  commit(n);return true;
 }
 bool unpack_frame(W max_out=k_resting_limit) noexcept {
  if(!valid(max_out))return false;
  U n=m_flying.packet_len,cap=U(max_out);
  if(!n)return true;
  copy(work,m_flying.packet_data,n);
  switch(m_flying.mode){
   case Passthrough:if(n>cap)return false;break;
   case InflateStream:if(!codec(m_inflate,n,cap))return false;break;
   case CipherInflate:if(!cipher(n)||!codec(m_inflate,n,cap))return false;break;
   case CipherBzip2:if(!cipher(n)||!codec(m_unbzip2,n,cap))return false;break;
   case TaggedStream:{
    const B tag=work[0];if(tag>2)return false;
    --n;for(U i=0;i<n;++i)work[i]=work[i+1];
    if(m_cipher&&!cipher(n))return false;
    if(tag==1){if(!codec(m_inflate,n,cap))return false;}
    else if(tag==2){if(!codec(m_unbzip2,n,cap))return false;}
    else if(n>cap)return false;
    break;
   }
   default:return false;
  }
  commit(n);return true;
 }
 // Explicit legacy client pre-cipher operation. Do not combine with
 // CipherInflate unpack_frame on the same ciphertext (double transform).
 bool unpack_packet(B* pkt,W len) noexcept {
  if(len>k_block_limit||(!pkt&&len))return false;
  if(m_flying.mode!=CipherInflate||!m_flying.is_client||!len)return true;
  if(!m_cipher)return false;
  m_cipher(pkt,U(len),m_flying.key,m_ctx);return true;
 }
 static constexpr bool RELEASE_HOLD=true;
};
}
