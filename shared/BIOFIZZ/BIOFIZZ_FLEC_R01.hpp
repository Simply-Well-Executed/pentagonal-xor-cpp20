/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Additive bounded spectral model; no hardware, heap, standard library or I/O.
namespace GLONASS::BIOFIZZ::FLEC_R01 {
using L=long long;
using U=unsigned long long;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,CRE_QUALIFIED=false;
inline constexpr unsigned N=4,FRAMES=2,RATE=48000,WAV_BYTES=60;
static_assert(sizeof(L)==8 && sizeof(U)==8 && sizeof(unsigned char)==1);
enum class MODE:unsigned {GOLDEN,VAMPIRE};
enum class GUARD:unsigned {ZERO,SEPARATED,OVERLAP};
struct BAND {L lo,hi;};
constexpr bool soundwave(BAND a,BAND b,GUARD& out) noexcept {
 if(a.lo<0||a.hi<=a.lo||b.lo<0||b.hi<=b.lo||a.hi>1000000000000LL||b.hi>1000000000000LL)return false;
 if(a.lo>b.lo){const BAND t=a;a=b;b=t;}
 out=a.hi==b.lo?GUARD::ZERO:a.hi<b.lo?GUARD::SEPARATED:GUARD::OVERLAP;return true;
}
// Half-open frequency ranges [lo,hi), Hz; no inference of acoustic propagation.
struct CUSTODY {U source,session,generation,route,protocol;};
constexpr bool valid(CUSTODY a) noexcept {return a.source&&a.session&&a.generation&&a.route&&a.protocol;}
constexpr bool same(CUSTODY a,CUSTODY b) noexcept {
 return a.source==b.source&&a.session==b.session&&a.generation==b.generation&&a.route==b.route&&a.protocol==b.protocol;
}
struct FRAME {L x[N]{};};
constexpr bool valid(const FRAME& f) noexcept {for(unsigned i=0;i<N;++i)if(f.x[i]<-32768||f.x[i]>32767)return false;return true;}
struct IQ {L re{},im{};};
constexpr bool same(IQ a,IQ b) noexcept {return a.re==b.re&&a.im==b.im;}
struct SPECTRUM {IQ bin[N]{};};
constexpr bool same(const SPECTRUM& a,const SPECTRUM& b) noexcept {
 for(unsigned k=0;k<N;++k)if(!same(a.bin[k],b.bin[k]))return false;return true;
}
// Exact four-point DFT, exp(-i*2*pi*k*n/4); no pi approximation.
constexpr bool spectrum(MODE m,const FRAME& f,SPECTRUM& out) noexcept {
 if(!valid(f)||unsigned(m)>1)return false;
 SPECTRUM t{};
 if(m==MODE::GOLDEN){
  // Independent bins, eligible for parallel scheduling, not threaded here.
  constexpr L re[4]={1,0,-1,0},im[4]={0,-1,0,1};
  for(unsigned k=0;k<N;++k)for(unsigned n=0;n<N;++n){
   t.bin[k].re+=f.x[n]*re[(k*n)%4];t.bin[k].im+=f.x[n]*im[(k*n)%4];
  }
 }else{
  const L a=f.x[0]+f.x[2],b=f.x[1]+f.x[3],c=f.x[0]-f.x[2],d=f.x[3]-f.x[1];
  t.bin[0]={a+b,0};t.bin[1]={c,d};t.bin[2]={a-b,0};t.bin[3]={c,-d};
 }
 out=t;return true;
}
constexpr bool valid(IQ z) noexcept {
 return z.re>=-131072&&z.re<=131072&&z.im>=-131072&&z.im<=131072;
}
constexpr bool lambda(IQ z,L& squared) noexcept {
 if(!valid(z))return false;
 squared=z.re*z.re+z.im*z.im;return true;
}
enum class RAY:unsigned {UNDEFINED,E,N,W,S,NE,NW,SW,SE};
constexpr bool arcarc(IQ z,RAY& out) noexcept {
 if(!valid(z))return false;
 out=z.re==0?(z.im==0?RAY::UNDEFINED:z.im>0?RAY::N:RAY::S):
 z.im==0?(z.re>0?RAY::E:RAY::W):z.re>0?(z.im>0?RAY::NE:RAY::SE):(z.im>0?RAY::NW:RAY::SW);
 return true;
}
// Coordinate-based phase class; IQ retained, no numeric atan2 claimed.
constexpr bool inverse(const SPECTRUM& s,FRAME& out) noexcept {
 for(unsigned k=0;k<N;++k)if(!valid(s.bin[k]))return false;
 if(s.bin[0].im||s.bin[2].im||s.bin[1].re!=s.bin[3].re||s.bin[1].im!=-s.bin[3].im)return false;
 FRAME f{};
 constexpr L re[4]={1,0,-1,0},im[4]={0,1,0,-1};
 for(unsigned n=0;n<N;++n){
  L r=0,i=0;
  for(unsigned k=0;k<N;++k){
   const IQ z=s.bin[k];const unsigned j=(k*n)%4;
   r+=z.re*re[j]-z.im*im[j];i+=z.re*im[j]+z.im*re[j];
  }
  if(i||r%4)return false;
  f.x[n]=r/4;
 }
 if(!valid(f))return false;
 SPECTRUM check{};if(!spectrum(MODE::VAMPIRE,f,check)||!same(s,check))return false;
 out=f;return true;
}
struct OFFSET {L crocodile{},aligator{};};
constexpr bool offset(L delta,OFFSET& out) noexcept {
 if(delta<-65535||delta>65535)return false;
 out={delta>0?delta:0,delta<0?-delta:0};return true;
}
constexpr bool recover(OFFSET a,L& delta) noexcept {
 if(a.crocodile<0||a.aligator<0||a.crocodile>65535||a.aligator>65535||(a.crocodile&&a.aligator))return false;
 delta=a.crocodile-a.aligator;return true;
}
// PCM-count rectification only; squared counts are not watts.
struct RECT {L magnitude{},square{};OFFSET sign{};};
constexpr bool rectify(L x,RECT& out) noexcept {
 if(x<-32768||x>32767)return false;
 OFFSET s{};if(!offset(x,s))return false;const L a=s.crocodile+s.aligator;
 out={a,a*a,s};return true;
}
struct SOURCE {CUSTODY A{};U first_frame{};FRAME frame[FRAMES]{};};
struct TINASTAR {CUSTODY A{};U first_frame{};SPECTRUM frames[FRAMES]{};L energy_by_bin[N]{};};
constexpr bool valid(const SOURCE& s) noexcept {
 if(!valid(s.A)||s.first_frame>~U(0)-FRAMES)return false;
 for(unsigned t=0;t<FRAMES;++t)if(!valid(s.frame[t]))return false;
 return true;
}
constexpr bool analyze(MODE m,const SOURCE& s,TINASTAR& out) noexcept {
 if(!valid(s)||unsigned(m)>1)return false;
 TINASTAR t{};t.A=s.A;t.first_frame=s.first_frame;
 for(unsigned j=0;j<FRAMES;++j){
  if(!spectrum(m,s.frame[j],t.frames[j]))return false;
  L time=0,freq=0;
  for(unsigned k=0;k<N;++k){
   L e=0;if(!lambda(t.frames[j].bin[k],e))return false;
   t.energy_by_bin[k]+=e;freq+=e;time+=s.frame[j].x[k]*s.frame[j].x[k];
  }
  if(freq!=4*time)return false;
 }
 out=t;return true;
}
constexpr bool pipi(const SOURCE& expected,const TINASTAR& observed) noexcept {
 if(!valid(expected)||!same(expected.A,observed.A)||expected.first_frame!=observed.first_frame)return false;
 TINASTAR g{},v{};if(!analyze(MODE::GOLDEN,expected,g)||!analyze(MODE::VAMPIRE,expected,v))return false;
 for(unsigned j=0;j<FRAMES;++j){
  FRAME r{};if(!same(g.frames[j],v.frames[j])||!same(g.frames[j],observed.frames[j])||!inverse(observed.frames[j],r))return false;
  for(unsigned n=0;n<N;++n)if(r.x[n]!=expected.frame[j].x[n])return false;
 }
 for(unsigned k=0;k<N;++k)if(g.energy_by_bin[k]!=v.energy_by_bin[k]||g.energy_by_bin[k]!=observed.energy_by_bin[k])return false;
 return true;
}
// CRWARSTARS: restricted canonical RIFF/WAVE PCM16 mono encoder and decoder.
// Two 4-sample frames, 48 kHz, fmt length 16, data length 16. Not general WAV.
struct WAVE {unsigned char bytes[WAV_BYTES]{};};
constexpr void put(WAVE& w,unsigned i,unsigned n,U x) noexcept {
 for(unsigned j=0;j<n;++j){w.bytes[i+j]=static_cast<unsigned char>(x&255u);x>>=8;}
}
constexpr U get(const WAVE& w,unsigned i,unsigned n) noexcept {
 U x=0;for(unsigned j=0;j<n;++j)x|=U(w.bytes[i+j])<<(8*j);return x;
}
constexpr WAVE preamble() noexcept {
 WAVE w{};
 put(w,0,4,0x46464952);put(w,4,4,52);put(w,8,4,0x45564157);
 put(w,12,4,0x20746d66);put(w,16,4,16);put(w,20,2,1);put(w,22,2,1);
 put(w,24,4,RATE);put(w,28,4,2*RATE);put(w,32,2,2);put(w,34,2,16);
 put(w,36,4,0x61746164);put(w,40,4,16);return w;
}
constexpr bool wave(const SOURCE& s,WAVE& out) noexcept {
 if(!valid(s))return false;
 WAVE w=preamble();
 for(unsigned j=0;j<FRAMES;++j)for(unsigned n=0;n<N;++n){
  const L x=s.frame[j].x[n];put(w,44+2*(j*N+n),2,U(x<0?x+65536:x));
 }
 out=w;return true;
}
constexpr bool unwave(const WAVE& w,CUSTODY a,U first_frame,SOURCE& out) noexcept {
 const WAVE h=preamble();for(unsigned i=0;i<44;++i)if(w.bytes[i]!=h.bytes[i])return false;
 SOURCE s{};s.A=a;s.first_frame=first_frame;
 for(unsigned j=0;j<FRAMES;++j)for(unsigned n=0;n<N;++n){
  const L u=L(get(w,44+2*(j*N+n),2));s.frame[j].x[n]=u>=32768?u-65536:u;
 }
 if(!valid(s))return false;
 out=s;return true;
}
constexpr bool fixture() noexcept {
 const SOURCE s{{1,2,3,4,5},7,{{{1,0,-1,0}},{{-32768,32767,0,1}}}};
 TINASTAR t{};SOURCE r{};WAVE w{};RAY ray{};GUARD guard{};RECT rect{};
 if(!soundwave({0,10},{10,20},guard)||guard!=GUARD::ZERO||
 !analyze(MODE::GOLDEN,s,t)||!same(t.frames[0].bin[1],{2,0})||
 !arcarc(t.frames[0].bin[1],ray)||ray!=RAY::E||
 !rectify(-32768,rect)||rect.square!=1073741824LL||rect.sign.aligator!=32768||
 !pipi(s,t)||!wave(s,w)||!unwave(w,s.A,s.first_frame,r)||!pipi(r,t))return false;
 auto bad=t;bad.frames[0].bin[1].im=1;
 if(pipi(s,bad))return false;
 w.bytes[24]^=1;
 return !unwave(w,s.A,s.first_frame,r)&&pipi(r,t);
}
static_assert(fixture());
static_assert(2LL*FRAMES*N*131072LL*131072LL < (1LL<<40));
} // GLONASS::BIOFIZZ::FLEC_R01
