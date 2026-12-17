/* SPDX-License-Identifier: 0BSD */
#ifndef GLONASS_BIOMIZZ_C7_H
#define GLONASS_BIOMIZZ_C7_H
/* C7 is a project label for seven scalar parity stations, not an ISO C
   edition. C11-compatible C ABI subset; no runtime or library dependency.
   Bounded integer witness, NOT full INFINITI_RATIONAL parity. */
typedef unsigned long long biomizz_u;
typedef struct { biomizz_u n,d; } biomizz_q;
enum biomizz_status { BIOMIZZ_HOLD, BIOMIZZ_REJECTED, BIOMIZZ_EXACT, BIOMIZZ_REVIEW };
static inline biomizz_u biomizz_gcd(biomizz_u a,biomizz_u b){
 while(b){biomizz_u r=a%b;a=b;b=r;}return a;
}
static inline int biomizz_make(biomizz_u n,biomizz_u d,biomizz_q* out){
 biomizz_u g;if(!d||!out)return BIOMIZZ_REJECTED;
 g=biomizz_gcd(n,d);out->n=n/g;out->d=d/g;return BIOMIZZ_EXACT;
}
static inline int biomizz_sigma(const biomizz_u* x,biomizz_u n,biomizz_u* out){
 biomizz_u i,s=0;if(!out||n>4096||(!x&&n))return BIOMIZZ_REJECTED;
 if(!n)return BIOMIZZ_HOLD;
 for(i=0;i<n;++i){if(x[i]>~(biomizz_u)0-s)return BIOMIZZ_HOLD;s+=x[i];}
 *out=s;return BIOMIZZ_EXACT;
}
static inline int biomizz_pi(const biomizz_u* x,biomizz_u n,biomizz_u* out){
 biomizz_u i,p=1;if(!out||n>4096||(!x&&n))return BIOMIZZ_REJECTED;
 if(!n)return BIOMIZZ_HOLD;
 for(i=0;i<n;++i){if(x[i]&&p>~(biomizz_u)0/x[i])return BIOMIZZ_HOLD;p*=x[i];}
 *out=p;return BIOMIZZ_EXACT;
}
static inline int biomizz_mean(const biomizz_u* x,biomizz_u n,biomizz_q* out){
 biomizz_u s=0;int r;if(!out)return BIOMIZZ_REJECTED;
 r=biomizz_sigma(x,n,&s);return r==BIOMIZZ_EXACT?biomizz_make(s,n,out):r;
}
static inline int biomizz_experience(biomizz_u a,biomizz_u e,biomizz_q* out){
 if(!out)return BIOMIZZ_REJECTED;
 return e?biomizz_make(a,e,out):BIOMIZZ_HOLD;
}
typedef struct {biomizz_u magnitude;unsigned negative;} biomizz_residual;
static inline int biomizz_pigma(biomizz_u expected,biomizz_u observed,biomizz_residual* out){
 biomizz_residual r;if(!out)return BIOMIZZ_REJECTED;
 r.negative=expected<observed;r.magnitude=r.negative?observed-expected:expected-observed;
 *out=r;return r.magnitude?BIOMIZZ_REVIEW:BIOMIZZ_EXACT;
}
static inline int biomizz_precision(biomizz_u loss,biomizz_u* out){
 if(!out||loss>100)return BIOMIZZ_REJECTED;*out=100-loss;return BIOMIZZ_EXACT;
}
static inline int biomizz_p_admit(biomizz_q p){return p.d&&p.n<=p.d?BIOMIZZ_EXACT:BIOMIZZ_REJECTED;}
#define BIOMIZZ_C7_RELEASE_HOLD 1
#endif
