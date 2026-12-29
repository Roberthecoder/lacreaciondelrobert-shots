#pragma once
#include "nucleo.h"
#include "ca.h" // carbonos alfa y sitio activo de la bromelina (los escribe proteina.py)
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf bor(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);} // brillo de orilla
static inline vf gran(V3 p,float f){vf a=noise3(p*f),b=noise3(p*(f*2.3f)),c=noise3(p*(f*4.7f));return sst(.22f,.80f,a*.34f+b*.38f+c*.28f);}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline f3 rot3(f3 p,f3 k,float a){float c=std::cos(a),s=std::sin(a);return p*c+cruz(k,p)*s+k*(dot(k,p)*(1-c));}
static inline void cual(vf&d,vf&id,vf x,float k){id=x<d?F(k):id;d=vmin(d,x);}
static inline vf disco(V3 q,float R,float h,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-(R-r),y=vabs(q.y)-(h-r);vf X=vmax(x,0.f),Y=vmax(y,0.f);return vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-r;} // cilindro vertical de orillas redondas
static inline vf aro(V3 q,float R,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-R;return vsqrt(x*x+q.y*q.y)-r;}
static Tex TE,TE2,TE3,TQ; // etiqueta de la lata · pantallas 40 y 80 °C · bromelina
// ---- madera de la mesa
static V3 madera(V3 p){vf tb=vfloor(p.x/1.15f+.5f);vf gx=p.x*9.f+fbm(p.x*2.2f+tb*7.f,p.z*.55f,4)*7.f;vf ve=fbm(gx,p.z*.9f+tb*3.f,4),fi=noise(p.x*90.f,p.z*3.5f);V3 c=mix(rgb(.105f,.050f,.024f),rgb(.27f,.145f,.070f),ve*.85f+fi*.22f);vf ju=vabs(p.x/1.15f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);return c*(.22f+.78f*sst(.003f,.014f,ju));}
// ---- bromelina real (PDB 6YCF), 1 unidad de local = 1 Å. El eje z del volumen se voltea porque la imagen es un espejo del sistema matemático.
struct Enz{f3 c{0,0,0};float s=.05f;float gy=0,gx=0,gz=0;}; // centro, tamaño por Å, giros
static V3 locE(V3 p,const Enz&e){V3 q=p-v(e.c);if(e.gz!=0)q=rz(q,-e.gz);if(e.gx!=0)q=rx(q,-e.gx);if(e.gy!=0)q=ry(q,-e.gy);return q*(1/e.s);}
static vf volE(V3 q){const float L=76,h=L/96;V3 g=v3((q.x+L/2)/h-.5f,(q.y+L/2)/h-.5f,(L/2-q.z)/h-.5f);V3 a=v3(clamp(g.x,0,94.99f),clamp(g.y,0,94.99f),clamp(g.z,0,94.99f));vf iz=vfloor(a.z),fz=a.z-iz;auto S=[&](vf k){vf ix=vfloor(a.x),iy=vfloor(a.y),fx=a.x-ix,fy=a.y-iy;vi i=(toi(k)*96+toi(iy))*96+toi(ix);auto G=[&](vi j){return recoge(TQ.d.data(),j);};return mix(mix(G(i),G(i+1),fx),mix(G(i+96),G(i+97),fx),fy);};
  vf d=mix(S(iz),S(iz+1.f),fz);V3 o=v3(vmax(vabs(q.x)-L/2+.5f,0.f),vmax(vabs(q.y)-L/2+.5f,0.f),vmax(vabs(q.z)-L/2+.5f,0.f));return d+len(o);}
static vf enz(V3 p,const Enz&e){V3 q=p-v(e.c);vf b=len(q)-44.f*e.s;if(!any(b<2.f*e.s))return b;V3 l=locE(p,e);vf w=len(l)-44.f;return (w>2.f?w:volE(l)*.86f)*e.s;}
static vf enzS(V3 p,const Enz&e){return volE(locE(p,e))*(.86f*e.s);} // sin esfera de aproximación: para sombras limpias
static Mat matE(V3 p,V3 n,V3 rd,const Enz&e,float sitio){V3 q=locE(p,e);vf nv=sat(-dot(n,rd));vf lob=sst(-5.f,5.f,q.x+(noise3(q*.13f)-.5f)*8.f);V3 c=mix(rgb(.86f,.47f,.030f),rgb(.70f,.60f,.050f),lob);c=c*(.72f+.56f*noise3(q*.22f));Mat m=mate(c,.34f,.05f,.45f);m.emi=bor(nv,2.4f)*.55f;m.ce=mix(rgb(1.0f,.70f,.22f),rgb(.95f,.92f,.30f),lob);
  vf ds=len(q-v3(CATX,CATY,CATZ));vf g=vexp(-ds*ds*(1/22.f))*sitio;m.a=mixc(m.a,rgb(.10f,.80f,.75f),g*1.3f);m.emi=m.emi+g*.8f;m.ce=mix(m.ce,rgb(.25f,1.1f,1.0f),sat(g*2.2f));return m;}
static V3 suero(V3 r){vf n=fbm(r.x*3.f+T*.04f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.08f)*(r.y-.08f)*1.4f));return mix(rgb(.004f,.010f,.030f),rgb(.030f,.075f,.170f),sat(c*.9f+n*.4f-.12f));}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
static void barra(const Cam&c,float largo,float a){BARpx=largo/c.foco/c.tv*HT*.5f;BARa=a;}
