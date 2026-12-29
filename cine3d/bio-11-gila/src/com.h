#pragma once
#include "nucleo.h"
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
static void barra(const Cam&c,float largo,float a){BARpx=largo/c.foco/c.tv*HT*.5f;BARa=a;}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
// celdas irregulares en 3D: distancia al centro más cercano e identidad (placas de la cabeza y de las patas)
struct Ce{vf d,id;}; NOI static Ce celdas(V3 p){vf X=vfloor(p.x),Y=vfloor(p.y),Z=vfloor(p.z);Ce o{F(9),F(0)};for(int i=0;i<27;i++){vf cx=X+(float)(i%3-1),cy=Y+(float)(i/3%3-1),cz=Z+(float)(i/9-1);vi h=hashi(toi(cx)*3+toi(cz)*131,toi(cy)*7+toi(cz)*57);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);vf x=p.x-cx-.5f-(a-.5f)*.62f,y=p.y-cy-.5f-(b-.5f)*.62f,z=p.z-cz-.5f-(c-.5f)*.62f;vf q=x*x+y*y+z*z;vi m=q<o.d;o.d=m?q:o.d;o.id=m?h2f(h*17+11):o.id;}o.d=vsqrt(o.d);return o;}
