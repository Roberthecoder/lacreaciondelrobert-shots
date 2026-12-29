#pragma once
#include <array>
#include "env.h"
#define NOI __attribute__((noinline)) // sin esto g++ va gastando la pila en los ciclos largos y el cálculo truena en GitHub (binario portátil)
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
struct Cd{vf d,id,x,y;}; static inline Cd cel2(vf px,vf py){vf X=vfloor(px-.5f),Y=vfloor(py-.5f);Cd o{F(9),F(0),F(0),F(0)};for(int i=0;i<4;i++){vf cx=X+(float)(i&1),cy=Y+(float)(i>>1);vi h=hashi(toi(cx)*3+5,toi(cy)*7+9);vf a=h2f(h),b=h2f(h*5+7);vf x=px-cx-.5f-(a-.5f)*.6f,y=py-cy-.5f-(b-.5f)*.6f;vf q=x*x+y*y;vi m=q<o.d;o.d=m?q:o.d;o.id=m?h2f(h*17+11):o.id;o.x=m?x:o.x;o.y=m?y:o.y;}o.d=vsqrt(o.d);return o;}
static inline vf gran(V3 p){return noise3(p)*.5f+noise3(p*2.3f)*.3f+noise3(p*5.1f)*.2f;}
static inline f3 bez(f3 a,f3 b,f3 c,float t){float u=1-t;return a*(u*u)+b*(2*u*t)+c*(t*t);}
// cámara por llaves: {segundo, posición, blanco, apertura, giro}
struct Ll{float t;f3 C,A;float fov,rol;};
static Ll llave(const std::vector<Ll>&k,float t){if(t<=k[0].t)return k[0];for(size_t i=0;i+1<k.size();i++)if(t<k[i+1].t){float s=lin(k[i].t,k[i+1].t,t);s=.35f*s+.65f*s*s*(3-2*s);return{t,mx(k[i].C,k[i+1].C,s),mx(k[i].A,k[i+1].A,s),mx(k[i].fov,k[i+1].fov,s),mx(k[i].rol,k[i+1].rol,s)};}return k.back();}
static void escala(const Cam&c,f3 p,float largo,float al){float z=dot(p-c.C,c.f);BARpx=largo/z/c.tv*HT*.5f;BARa=al;}
// agua: transparente, con orilla marcada, reflejo de ventana y brillo
static V3 agua_(V3 c,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp,float R){vf ab=vexp(-gr*(.10f/R));V3 a=c*v3(ab*.80f+.12f,ab*.90f+.10f,F(.98f));vf bo=sst(.42f,.0f,nv);a=mixc(a,rgb(.015f,.05f,.09f),bo*.55f);V3 r=rd-n*(2.f*dot(n,rd));vf ve=sst(.30f,.62f,r.y)*sst(-.75f,.05f,-vabs(r.x));vf ab2=sst(.10f,.75f,-n.y)*sst(.9f,.35f,nv);a=a+rgb(.55f,.80f,.95f)*(ve*(.10f+.9f*fr))+rgb(.10f,.30f,.42f)*ab2+rgb(.30f,.62f,.80f)*(fr*.55f)+rgb(1.f,1.f,1.f)*(sp*1.6f);return a;}
static inline void cual(vf&d,vf&id,vf e,float i){id=e<d?F(i):id;d=vmin(d,e);}
static inline vf rho(V3 q){return vsqrt(q.x*q.x+q.z*q.z);}
static inline vf borde(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);}
static inline vf disco(V3 q,float r,float h,float b){vf a=rho(q)-(r-b),y=vabs(q.y)-(h-b);return vsqrt(vmax(a,0.f)*vmax(a,0.f)+vmax(y,0.f)*vmax(y,0.f))+vmin(vmax(a,y),0.f)-b;}
static inline V3 madera(vf x,vf z,V3 c0,V3 c1){vf gx=x*1.9f+fbm(x*.45f,z*.10f,4)*7.f;vf ve=fbm(gx,z*.16f,4),fi=noise(x*17.f,z*.65f);return mix(c0,c1,ve*.85f+fi*.22f);}
