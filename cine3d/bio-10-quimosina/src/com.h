#pragma once
#include "nucleo.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf bor(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);} // brillo de orilla
static inline vf gran(V3 p,float f){vf a=noise3(p*f),b=noise3(p*(f*2.3f)),c=noise3(p*(f*4.7f));return sst(.22f,.80f,a*.34f+b*.38f+c*.28f);}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline f3 rot3(f3 p,f3 k,float a){float c=std::cos(a),s=std::sin(a);return p*c+cruz(k,p)*s+k*(dot(k,p)*(1-c));}
static inline void cual(vf&d,vf&id,vf x,float k){id=x<d?F(k):id;d=vmin(d,x);}
static inline vf disco(V3 q,float R,float h,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-(R-r),y=vabs(q.y)-(h-r);vf X=vmax(x,0.f),Y=vmax(y,0.f);return vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-r;} // cilindro vertical de orillas redondas
static inline vf aro(V3 q,float R,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-R;return vsqrt(x*x+q.y*q.y)-r;}
static Tex TE,TE2,TQ; // etiqueta del frasco · quimosina
// colores que significan lo mismo en todo el shot
static inline V3 cQUI(){return rgb(.035f,.46f,.50f);} static inline V3 cKAP(){return rgb(.86f,.25f,.07f);} static inline V3 cGEN(){return rgb(.95f,.55f,.08f);} static inline V3 cCAS(){return rgb(.74f,.62f,.44f);}
// ---- madera de la mesa
static V3 madera(V3 p){vf tb=vfloor(p.x/1.15f+.5f);vf gx=p.x*9.f+fbm(p.x*2.2f+tb*7.f,p.z*.55f,4)*7.f;vf ve=fbm(gx,p.z*.9f+tb*3.f,4),fi=noise(p.x*90.f,p.z*3.5f);V3 c=mix(rgb(.105f,.050f,.024f),rgb(.27f,.145f,.070f),ve*.85f+fi*.22f);vf ju=vabs(p.x/1.15f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);return c*(.22f+.78f*sst(.003f,.014f,ju));}
// ---- quimosina real (PDB 4AA8), 1 unidad de local = 1 Å. El eje z del volumen se voltea porque la imagen es un espejo del sistema matemático.
struct Enz{f3 c{0,0,0};float s=.05f;float gy=0,gx=0,gz=0;}; // centro, tamaño por Å, giros
static V3 locE(V3 p,const Enz&e){V3 q=p-v(e.c);if(e.gz!=0)q=rz(q,-e.gz);if(e.gx!=0)q=rx(q,-e.gx);if(e.gy!=0)q=ry(q,-e.gy);return q*(1/e.s);}
static vf volE(V3 q){const float L=76,h=L/96;V3 g=v3((q.x+L/2)/h-.5f,(q.y+L/2)/h-.5f,(L/2-q.z)/h-.5f);V3 a=v3(clamp(g.x,0,94.99f),clamp(g.y,0,94.99f),clamp(g.z,0,94.99f));vf iz=vfloor(a.z),fz=a.z-iz;auto S=[&](vf k){vf ix=vfloor(a.x),iy=vfloor(a.y),fx=a.x-ix,fy=a.y-iy;vi i=(toi(k)*96+toi(iy))*96+toi(ix);auto G=[&](vi j){return recoge(TQ.d.data(),j);};return mix(mix(G(i),G(i+1),fx),mix(G(i+96),G(i+97),fx),fy);};
  vf d=mix(S(iz),S(iz+1.f),fz);V3 o=v3(vmax(vabs(q.x)-L/2+.5f,0.f),vmax(vabs(q.y)-L/2+.5f,0.f),vmax(vabs(q.z)-L/2+.5f,0.f));return d+len(o);}
static vf enz(V3 p,const Enz&e){V3 q=p-v(e.c);vf b=len(q)-44.f*e.s;if(!any(b<2.f*e.s))return b;V3 l=locE(p,e);vf w=len(l)-44.f;return (w>2.f?w:volE(l)*.86f)*e.s;}
static vf enzS(V3 p,const Enz&e){return volE(locE(p,e))*(.86f*e.s);} // sin esfera de aproximación: para sombras limpias
static Mat matE(V3 p,V3 n,V3 rd,const Enz&e,float sitio){V3 q=locE(p,e);vf nv=sat(-dot(n,rd));vf lob=sst(-5.f,5.f,q.x+(noise3(q*.13f)-.5f)*8.f);V3 c=mix(rgb(.030f,.42f,.44f),rgb(.045f,.25f,.52f),lob);c=c*(.72f+.56f*noise3(q*.22f));Mat m=mate(c,.34f,.05f,.45f);m.emi=bor(nv,2.4f)*.55f;m.ce=mix(rgb(.35f,.95f,.90f),rgb(.40f,.70f,1.0f),lob);
  vf ds=len(q-v3(-.1f,-3.f,-3.65f));vf g=vexp(-ds*ds*(1/22.f))*sitio;m.a=mixc(m.a,rgb(.95f,.62f,.12f),g*1.3f);m.emi=m.emi+g*.8f;m.ce=mix(m.ce,rgb(1.1f,.70f,.18f),sat(g*2.2f));return m;}
// quimosina chiquita: dos lóbulos con hendidura
static vf mini(V3 p,f3 c,float s,float a){V3 q=rz(p-v(c),a)*(1/s);vf w=len(q)-1.4f;vf d=smin(elip(q-v3(-.42f,0,0),.55f,.72f,.62f),elip(q-v3(.44f,.03f,0),.52f,.68f,.6f),.12f);return (w>.5f?w:d*.9f)*s;}
// ---- pelitos sobre una esfera: rejilla en las seis caras de un cubo. R radio, h largo, N pelitos por lado; k(dir, azar) = largo relativo
template<class K> static vf pelos(V3 q,float R,float h,float N,float gr,K&&k){vf r=len(q);V3 n=q*(1.f/vmax(r,1e-5f));vf ax=vabs(n.x),ay=vabs(n.y),az=vabs(n.z);vi mx_=(ax>=ay)&(ax>=az),my=(~mx_)&(ay>=az);vf m=mx_?ax:my?ay:az,u=mx_?n.y:n.x,w=mx_?n.z:my?n.z:n.y;vf sg=mx_?n.x:my?n.y:n.z;u=vatan2(u,m)*(4.f/PI);w=vatan2(w,m)*(4.f/PI);vf ca=(mx_?F(0):my?F(2):F(4))+(sg>0.f?F(1):F(0));
  vf U=(u*.5f+.5f)*N,W=(w*.5f+.5f)*N;vf iu=clamp(vfloor(U),0,N-1),iw=clamp(vfloor(W),0,N-1);vi H=hashi(toi(iu)+toi(ca)*131+7,toi(iw)+17);vf a=h2f(H),b=h2f(H*7+3),c=h2f(H*13+5);vf s=(r-R)*(1.f/h);vf cu=sat(s);vf du=.5f+(a-.5f)*.34f+vsin(cu*5.f+a*6.28f+T*1.7f)*.13f*cu,dw=.5f+(b-.5f)*.34f+vsin(cu*4.2f+b*6.28f+T*1.4f)*.13f*cu;float pa=R*PI*.5f/N;vf x=(U-iu-du)*pa*(r*(1.f/R)),y=(W-iw-dw)*pa*(r*(1.f/R));vf la=(.72f+.45f*c)*k(n,c);
  vf z=vmax(r-R-la*h,0.f);vf d=vsqrt(x*x+y*y+z*z)-gr*(1.f-.35f*cu);d=la<.04f?F(9):d;vf e=vmin(vmin(U-iu,1.f-(U-iu)),vmin(W-iw,1.f-(W-iw)))*pa;return vmax(vmin(d*.72f,vmax(e,0.f)+pa*.22f),r-R-h*1.22f);}
// ---- cuerpo de una micela: bola rugosa hecha de grumos (MEB: PMC9656179, fig. 1)
static vf micela(V3 q,float R,float sem){vf r=len(q);if(!any(r-R<.35f*R))return r-R*1.08f;V3 g=q*(1.f/R);vf b=noise3(v3(g.x*3.3f+sem,g.y*3.3f+sem*2,g.z*3.3f)),c=noise3(v3(g.x*7.5f+sem,g.y*7.5f,g.z*7.5f+sem));vf g1=1.f-vabs(b*2.f-1.f);return (r-R*(.90f+.10f*b+.055f*c+.02f*g1))*.86f;}
static Mat matMic(V3 p,V3 q,V3 n,V3 rd){vf nv=sat(-dot(n,rd));vf g=noise3(q*6.f),h=noise3(q*19.f);V3 c=mix(rgb(.52f,.36f,.20f),rgb(.92f,.80f,.60f),sst(.2f,.8f,g*.6f+h*.4f));Mat m=mate(c,.55f,.045f,.55f);m.emi=bor(nv,2.6f)*.35f;m.ce=rgb(.95f,.82f,.62f);(void)p;return m;}
static Mat matPelo(vf r,V3 n,V3 rd){vf nv=sat(-dot(n,rd));Mat m=mate(mix(cKAP()*.75f,rgb(1.0f,.42f,.12f),r),.45f,.05f,.6f);m.emi=bor(nv,1.8f)*.55f+r*.12f;m.ce=rgb(1.0f,.48f,.18f);return m;}
static V3 suero(V3 r){vf n=fbm(r.x*3.f+T*.04f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.08f)*(r.y-.08f)*1.4f));return mix(rgb(.004f,.010f,.030f),rgb(.030f,.075f,.170f),sat(c*.9f+n*.4f-.12f));}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
static void barra(const Cam&c,float largo,float a){BARpx=largo/c.foco/c.tv*HT*.5f;BARa=a;}
