// Matemática vectorial AVX-512: 16 pixeles por paquete.
#pragma once
#include <immintrin.h>
#include <cmath>
#include <algorithm>
#ifndef __AVX512F__
// Versión portátil (AVX2 + FMA): mismas operaciones, cada paquete de 16 partido en dos de 8. Sirve en cualquier máquina de GitHub Actions.
typedef float vf __attribute__((vector_size(64))); typedef int vi __attribute__((vector_size(64)));
union Pf{vf v;__m256 h[2];}; union Pi{vi v;__m256i h[2];};
#define P2(OP) Pf r;r.h[0]=OP(0);r.h[1]=OP(1);return r.v;
static inline vf F(float a){vf r;for(int i=0;i<16;i++)r[i]=a;return r;}
static inline vf vmin(vf a,vf b){return a<b?a:b;} static inline vf vmax(vf a,vf b){return a>b?a:b;}
static inline vf vmin(vf a,float b){return vmin(a,F(b));} static inline vf vmax(vf a,float b){return vmax(a,F(b));}
static inline vf vsqrt(vf a){Pf x,r;x.v=vmax(a,0.f);r.h[0]=_mm256_sqrt_ps(x.h[0]);r.h[1]=_mm256_sqrt_ps(x.h[1]);return r.v;}
static inline vf vabs(vf a){return (vf)((vi)a&0x7fffffff);}
static inline vf vfloor(vf a){Pf x,r;x.v=a;r.h[0]=_mm256_floor_ps(x.h[0]);r.h[1]=_mm256_floor_ps(x.h[1]);return r.v;}
static inline vf vround(vf a){Pf x,r;x.v=a;r.h[0]=_mm256_round_ps(x.h[0],_MM_FROUND_TO_NEAREST_INT|_MM_FROUND_NO_EXC);r.h[1]=_mm256_round_ps(x.h[1],_MM_FROUND_TO_NEAREST_INT|_MM_FROUND_NO_EXC);return r.v;}
static inline vi toi(vf a){Pf x;Pi r;x.v=a;r.h[0]=_mm256_cvtps_epi32(x.h[0]);r.h[1]=_mm256_cvtps_epi32(x.h[1]);return r.v;}
static inline vf tof(vi a){return __builtin_convertvector(a,vf);}
static inline vi srl(vi a,int n){Pi x,r;x.v=a;r.h[0]=_mm256_srli_epi32(x.h[0],n);r.h[1]=_mm256_srli_epi32(x.h[1],n);return r.v;}
static inline bool any(vi m){Pi x;x.v=m;__m256i o=_mm256_or_si256(x.h[0],x.h[1]);return !_mm256_testz_si256(o,o);}
static inline vf escala2(vf p,vf k){vi e=toi(vmin(vmax(k,-126.f),127.f))+127;return p*(vf)(e<<23);}
static inline vf expo2(vf x){return tof((srl((vi)x,23)&255)-127);} static inline vf mant(vf x){return (vf)(((vi)x&0x7fffff)|0x3f800000);}
static inline vf recoge(const float*d,vi i){Pi x;Pf r;x.v=i;r.h[0]=_mm256_i32gather_ps(d,x.h[0],4);r.h[1]=_mm256_i32gather_ps(d,x.h[1],4);return r.v;}
static inline vf carga(const float*p){Pf r;r.h[0]=_mm256_load_ps(p);r.h[1]=_mm256_load_ps(p+8);return r.v;} static inline void guarda16(float*p,vf a){Pf x;x.v=a;_mm256_store_ps(p,x.h[0]);_mm256_store_ps(p+8,x.h[1]);}
#undef P2
#else
typedef float vf __attribute__((vector_size(64))); typedef int vi __attribute__((vector_size(64)));
static inline vf F(float a){return (vf)_mm512_set1_ps(a);} 
static inline vf vmin(vf a,vf b){return (vf)_mm512_min_ps((__m512)a,(__m512)b);} static inline vf vmax(vf a,vf b){return (vf)_mm512_max_ps((__m512)a,(__m512)b);}
static inline vf vmin(vf a,float b){return vmin(a,F(b));} static inline vf vmax(vf a,float b){return vmax(a,F(b));}
static inline vf vsqrt(vf a){return (vf)_mm512_sqrt_ps((__m512)vmax(a,0.f));} static inline vf vabs(vf a){return (vf)_mm512_abs_ps((__m512)a);}
static inline vf vfloor(vf a){return (vf)_mm512_roundscale_ps((__m512)a,_MM_FROUND_TO_NEG_INF|_MM_FROUND_NO_EXC);} static inline vf vround(vf a){return (vf)_mm512_roundscale_ps((__m512)a,_MM_FROUND_TO_NEAREST_INT|_MM_FROUND_NO_EXC);}
static inline vi toi(vf a){return (vi)_mm512_cvtps_epi32((__m512)a);} static inline vf tof(vi a){return (vf)_mm512_cvtepi32_ps((__m512i)a);} static inline vi srl(vi a,int n){return (vi)_mm512_srli_epi32((__m512i)a,n);}
static inline bool any(vi m){return _mm512_test_epi32_mask((__m512i)m,(__m512i)m)!=0;}
static inline vf escala2(vf p,vf k){return (vf)_mm512_scalef_ps((__m512)p,(__m512)k);} static inline vf expo2(vf x){return (vf)_mm512_getexp_ps((__m512)x);} static inline vf mant(vf x){return (vf)_mm512_getmant_ps((__m512)x,_MM_MANT_NORM_1_2,_MM_MANT_SIGN_src);}
static inline vf recoge(const float*d,vi i){return (vf)_mm512_i32gather_ps((__m512i)i,d,4);} static inline vf carga(const float*p){return (vf)_mm512_load_ps(p);} static inline void guarda16(float*p,vf a){_mm512_store_ps(p,(__m512)a);}
#endif
static inline vf clamp(vf a,float l,float h){return vmin(vmax(a,l),h);} static inline vf sat(vf a){return clamp(a,0,1);} static inline vf mix(vf a,vf b,vf t){return a+(b-a)*t;}
static inline vf sst(float a,float b,vf x){vf t=sat((x-a)/(b-a));return t*t*(3.f-2.f*t);} static inline vf fract(vf a){return a-vfloor(a);}
static inline vf vexp(vf x);static inline vf F(vf a){return a;}
static inline vf vexp(vf x){x=clamp(x,-80.f,80.f);vf k=vround(x*1.44269504f);vf r=x-k*0.693145752f-k*1.42860677e-6f;vf p=1.f+r*(1.f+r*(0.5f+r*(0.166666667f+r*(0.0416666667f+r*0.00833333f))));
  return escala2(p,k);} 
static inline vf vlog(vf x){vf e=expo2(x),m=mant(x);vf t=(m-1.f)/(m+1.f),q=t*t;return e*0.69314718f+2.f*t*(1.f+q*(0.33333333f+q*(0.2f+q*(0.142857f+q*0.11f))));}
static inline vf vpow(vf a,float b){return vexp(vlog(vmax(a,1e-12f))*b);} 
static inline vf vsin(vf x){vf k=vround(x*0.318309886f);vf r=x-k*3.14159265f;vf q=r*r;vf s=r*(1.f+q*(-0.166666667f+q*(0.00833333f+q*(-0.000198413f+q*2.6e-6f))));vf odd=k-2.f*vfloor(k*0.5f);return s*(1.f-2.f*odd);} static inline vf vcos(vf x){return vsin(x+1.57079633f);} 
struct V3{vf x,y,z;}; static inline V3 v3(vf x,vf y,vf z){return {x,y,z};} static inline V3 v3(float x,float y,float z){return {F(x),F(y),F(z)};}
static inline V3 operator+(V3 a,V3 b){return{a.x+b.x,a.y+b.y,a.z+b.z};} static inline V3 operator-(V3 a,V3 b){return{a.x-b.x,a.y-b.y,a.z-b.z};} static inline V3 operator*(V3 a,vf s){return{a.x*s,a.y*s,a.z*s};} static inline V3 operator*(V3 a,V3 b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline V3 operator*(V3 a,float s){return a*F(s);}
static inline vf dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;} static inline vf len(V3 a){return vsqrt(dot(a,a));} static inline V3 norm(V3 a){return a*(1.f/vmax(len(a),1e-9f));} static inline V3 mix(V3 a,V3 b,vf t){return a+(b-a)*t;}
static inline V3 sel(vi m,V3 a,V3 b){return{m?a.x:b.x,m?a.y:b.y,m?a.z:b.z};}
// ruido
static inline vi hashi(vi a,vi b){vi h=a*374761393+b*668265263;h=(h^srl(h,13))*1274126177;return h^srl(h,16);} static inline vf h2f(vi h){return tof(h&0xffffff)*(1.f/16777216.f);} 
static inline vf noise(vf x,vf y){vf ix=vfloor(x),iy=vfloor(y),fx=x-ix,fy=y-iy;fx=fx*fx*fx*(fx*(fx*6.f-15.f)+10.f);fy=fy*fy*fy*(fy*(fy*6.f-15.f)+10.f);vi a=toi(ix),b=toi(iy);return mix(mix(h2f(hashi(a,b)),h2f(hashi(a+1,b)),fx),mix(h2f(hashi(a,b+1)),h2f(hashi(a+1,b+1)),fx),fy);} 
static inline vf noise3(V3 p){vf iz=vfloor(p.z),fz=p.z-iz;fz=fz*fz*(3.f-2.f*fz);return mix(noise(p.x+iz*37.13f,p.y+iz*17.71f),noise(p.x+(iz+1.f)*37.13f,p.y+(iz+1.f)*17.71f),fz);} 
static inline vf fbm(vf x,vf y,int o){vf s=F(0),a=F(.5f);for(int i=0;i<o;i++){s+=a*noise(x,y);vf nx=x*1.6f+y*1.2f+7.3f;y=y*1.6f-x*1.2f+3.1f;x=nx;a*=.5f;}return s;}
static inline float ss(float a,float b,float x){float t=std::min(1.f,std::max(0.f,(x-a)/(b-a)));return t*t*(3-2*t);} static inline float lin(float a,float b,float x){return std::min(1.f,std::max(0.f,(x-a)/(b-a)));} static inline float mx(float a,float b,float t){return a+(b-a)*t;}
static inline vf vatan2(vf y,vf x){vf ax=vabs(x),ay=vabs(y);vf a=vmin(ax,ay)/vmax(vmax(ax,ay),1e-9f);vf s=a*a;vf r=((-.0464964749f*s+.15931422f)*s-.327622764f)*s*a+a;r=ay>ax?1.57079637f-r:r;r=x<0.f?3.14159274f-r:r;return y<0.f?-r:r;}
