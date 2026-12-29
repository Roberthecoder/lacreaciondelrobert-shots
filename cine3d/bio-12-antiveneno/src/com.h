#pragma once
#include "nucleo.h"
#include "env.h"
#include "moles.h" // coordenadas reales (las escribe proteina.py)
#define NOI __attribute__((noinline))
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf bor(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);}
static inline vf gran(V3 p){return noise3(p)*.5f+noise3(p*2.3f)*.3f+noise3(p*5.1f)*.2f;}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline void cual(vf&d,vf&id,vf x,float k){id=x<d?F(k):id;d=vmin(d,x);}
static inline vf disco(V3 q,float R,float h,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-(R-r),y=vabs(q.y)-(h-r);vf X=vmax(x,0.f),Y=vmax(y,0.f);return vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-r;}
static inline float lg(f3 a){return std::sqrt(dot(a,a));}
static inline f3 gy(f3 p,float a){float c=std::cos(a),s=std::sin(a);return{p.x*c-p.z*s,p.y,p.z*c+p.x*s};} static inline f3 gx(f3 p,float a){float c=std::cos(a),s=std::sin(a);return{p.x,p.y*c-p.z*s,p.z*c+p.y*s};} static inline f3 gz(f3 p,float a){float c=std::cos(a),s=std::sin(a);return{p.x*c-p.y*s,p.y*c+p.x*s,p.z};}
struct Ll{float t;f3 C,A;float fov;};
static Ll llave(const std::vector<Ll>&k,float t){if(t<=k[0].t)return k[0];for(size_t i=0;i+1<k.size();i++)if(t<k[i+1].t){float s=lin(k[i].t,k[i+1].t,t);s=.35f*s+.65f*s*s*(3-2*s);return{t,mx(k[i].C,k[i+1].C,s),mx(k[i].A,k[i+1].A,s),mx(k[i].fov,k[i+1].fov,s)};}return k.back();}
static float via(float t,std::initializer_list<std::pair<float,float>> p){float a=p.begin()->first,v0=p.begin()->second;for(auto&k:p){if(t<k.first)return mx(v0,k.second,ss(a,k.first,t));a=k.first;v0=k.second;}return v0;}
static float pul(float t,float a,float s,float b){return ss(a,a+s,t)*(1-ss(b-s,b,t));}
static void barra(const Cam&c,float largo,float a){BARpx=largo/c.foco/c.tv*HT*.5f;BARa=a;}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
static V3 madera(V3 p){vf gx=p.y*7.f+p.z*7.f+fbm(p.x*.6f,p.y*3.f+p.z*3.f,3)*3.f;vf ve=noise(p.x*.9f,gx*2.2f)*.55f+noise(p.x*2.5f,gx*6.f)*.45f,gr=sst(.62f,.74f,noise(p.x*1.1f+9.f,gx*4.5f));V3 c=mix(rgb(.115f,.092f,.072f),rgb(.31f,.255f,.20f),ve);return c*(1.f-.72f*gr);} // madera de corral, gris por el sol
