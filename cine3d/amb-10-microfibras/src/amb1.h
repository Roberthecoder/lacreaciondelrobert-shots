#pragma once
#include "comun.h"
// ================= 1. TAMBOR: el suéter da vueltas y suelta hilitos (ref. fotos de tambor de carga frontal y suéter tejido)
struct Tambor:Base{ f3 c{0,0,0};float rot=0,gi=0,fas=0,tam=1.12f,niv=-.62f,gasto=0,puerta=1,apl=0;float girT=0;
  Tambor(){luz.L={-.35f,.55f,-1.05f};luz.c={2.5f,2.45f,2.3f};luz.cielo={.36f,.42f,.46f};luz.suelo={.10f,.12f,.14f};luz.cL={.6f,.5f,.6f};luz.contra={.5f,.55f,.6f};luz.lsom=2.0f;luz.pen=7;luz.grosor=.10f;cerca=.15f;lejos=14;eps=.0016f;paso=.86f;pasos=170;psom=56;hayVidrio=true;}
  static constexpr float R=1.62f,ZB=1.05f;
  V3 loc(V3 p)const{V3 q=p-v(c);q=rz(q,rot);q=ry(q,gi);q=rx(q,.18f*std::sin(fas*.9f));return q*(1/tam);}
  vf acero(V3 p)const{V3 g=rz(p,girT);vf r=vsqrt(g.x*g.x+g.y*g.y);vf cil=R-r;vf an=vatan2(g.y,g.x);float s=6.2831853f/3;vf k=vround(an/s);vf aa=an-k*s;V3 l=v3(r*vcos(aa)-R,r*vsin(aa),g.z-.1f);vf as=caja(l,.26f,.13f+.0f,1.1f,.09f);vf fon=ZB-g.z;vf es=caja(v3(r*vcos(aa)-.8f,r*vsin(aa),g.z-ZB),.85f,.10f,.05f,.04f);vf cu=vsqrt(r*r+(g.z-ZB-.12f)*(g.z-ZB-.12f))-.34f;return vmin(vmin(smin(cil,as,.08f),smin(fon,es,.05f)),cu);}
  vf aro(V3 p)const{vf r=vsqrt(p.x*p.x+p.y*p.y);vf go=vsqrt((r-1.50f)*(r-1.50f)+(p.z+1.10f)*(p.z+1.10f))-.17f;vf pl=caja(v3(r-2.02f,p.z+1.42f,F(0)),.36f,.17f,1.f,.15f);return puerta>0?vmin(go,pl):F(9);}
  vf hoyos(V3 p,float e)const{V3 g=rz(p,girT);vf an=vatan2(g.y,g.x);vf r=vsqrt(g.x*g.x+g.y*g.y);vf U1=an*(R/.115f),V1=g.z/.10f;vi fo=(ZB-g.z)<(R-r);U1=fo?g.x/.115f:U1;V1=fo?g.y/.10f:V1;vf iy=vround(V1);vf x=U1+(iy-2.f*vfloor(iy*.5f))*.5f;vf dx=(x-vround(x))*1.15f,dy=V1-iy;return sst(.31f+e,.25f-e,vsqrt(dx*dx+dy*dy));}
  vf d(V3 p)const{vf a=vmin(acero(p),aro(p));vf bo=len(p-v(c))-1.35f*tam;if(!any(bo<.2f))return vmin(a,vmax(bo,.15f));Tela s=sueter(loc(p),fas,1,apl);return vmin(a,s.d*tam);}
  vf df(V3 p)const{vf a=acero(p),b=aro(p);Tela s=sueter(loc(p),fas,1,apl);vf ds=s.d*tam;vf m=vmin(a,b);return ds<m?ds-relieve(s)*.016f*(1.f-.4f*gasto):(a<b?a+hoyos(p,.03f)*.006f:b);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf a=acero(p),b=aro(p);Tela s=sueter(loc(p),fas,1,apl);vf ds=s.d*tam;vf nv=sat(-dot(n,rd));vf r=vsqrt(p.x*p.x+p.y*p.y);
    V3 ca=rgb(.30f,.32f,.34f)*(.85f+.25f*noise(p.z*60.f,vatan2(p.y,p.x)*3.f));ca=mixc(ca,rgb(.010f,.012f,.015f),hoyos(p,.03f)*(a<.02f?F(1):F(1)));Mat A=mate(ca,.26f,.45f);
    Mat G=mate(rgb(.12f,.13f,.14f),.5f,.05f),W=mate(rgb(.74f,.76f,.77f),.30f,.05f,.1f);Mat m=elige(b<a,elige(r<1.70f,G,W),A);return elige(ds<vmin(a,b),matTela(s,loc(p)*1.f,nv,gasto),m);}
  vf supe(V3 p)const{return .045f*vsin(p.x*4.2f+T*5.f)+.035f*vsin(p.x*7.1f-T*6.3f+p.z*3.f)+.03f*vsin(p.z*6.f+T*4.f)+F(niv)+.10f*p.x*std::sin(T*2.1f);}
  vf vidrio(V3 p)const{vf r=vsqrt(p.x*p.x+p.y*p.y);return vmax(vmax((p.y-supe(p))*.55f,r-1.70f),-(p.z+1.16f));}
  V3 pasaVidrio(V3 c0,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf k=1.f-vexp(-gr*.62f);V3 ag=mix(rgb(.12f,.20f,.23f),rgb(.26f,.36f,.38f),sst(-1.4f,-.4f,p.y));vf es=sst(.40f,.72f,noise3(v3(p.x*9.f+T,p.y*22.f,p.z*9.f-T*1.4f)));vf li=sst(-.09f,-.005f,p.y-supe(p));V3 rf=rd-n*(2.f*dot(n,rd));return mix(c0,ag,k*.72f)+rgb(.55f,.62f,.62f)*(li*(.05f+.55f*es))+v3(.30f,.34f,.36f)*(fr*(n.y>.3f?F(1):F(.25f)))+rgb(1,1,1)*(sp*.35f*(n.y>.3f?F(1):F(0)));}
  V3 fondo(V3)const{return rgb(.10f,.11f,.12f);}
};
static void movSueter(Tambor&e,float t){ // sube con el tambor, cae y se voltea
  e.girT=-t*1.75f;e.c={.12f*std::sin(t*1.75f+.2f),-.02f+.16f*std::sin(t*2.3f+1.1f),-.02f+.08f*std::sin(t*1.4f)};e.rot=.16f-.42f*std::sin(t*1.5f);e.gi=.34f*std::sin(t*1.15f+.3f);e.fas=t*2.6f;}
static void sueltas(Buf&B,const Cam&c,const Tambor&e,float t,int n,float al,float r=.0042f){ // hilitos que nacen en la tela y se van con el agua
  for(int i=0;i<n;i++){float per=1.5f+1.6f*azar(i,1),u=vol01((t+20)/per+azar(i,2));float t0=t-u*per;(void)t0;f3 b={(azar(i,3)-.5f)*1.5f,(azar(i,4)-.55f)*1.5f,-.30f-.35f*azar(i,5)};float an=.7f*u+e.rot*.5f;f3 p={b.x*std::cos(an)+b.y*std::sin(an),b.y*std::cos(an)-b.x*std::sin(an),b.z-.30f*u};p=p*(1+.30f*u)+f3{0,-.45f*u*u,0};float rr=std::sqrt(p.x*p.x+p.y*p.y);if(rr>1.45f)p=p*(1.45f/rr),p.z=b.z;p.y=mx(p.y,std::max(-1.40f,p.y*.35f-.95f),e.apl);{float q=std::sqrt(p.x*p.x+p.y*p.y);if(q>1.45f){p.x*=1.45f/q;p.y*=1.45f/q;}}float a=ss(0,.12f,u)*(1-ss(.82f,1,u))*al;{float s=(-1.1f-c.C.z)/(p.z-c.C.z),X=c.C.x+(p.x-c.C.x)*s,Y=c.C.y+(p.y-c.C.y)*s;a*=1-ss(1.02f,1.16f,std::sqrt(X*X+Y*Y));}f3 col=mx(f3{1.15f,.30f,.17f},f3{1.25f,1.0f,.75f},azar(i,6)*.55f);hebra(B,c,p,dirAz(i,7)+f3{0,0,.0f},.20f+.24f*azar(i,8),r*(.8f+.5f*azar(i,9)),col,a,i,t*2.2f,.80f,.17f);}}
static void esc_tambor(Buf&B,float t,Cam&c){Tambor e;movSueter(e,t);float k=eo(0,2.6f,t),q=ss(2.7f,5.6f,t);f3 C=mx(f3{.12f,.22f,-5.35f},f3{0,.12f,-4.35f},k),A=mx(f3{0,.02f,0},f3{0,-.02f,0},k);f3 ob=e.c+f3{.02f,.02f,-.1f};C=mx(C,ob+f3{.10f,.05f,-1.05f},q);A=mx(A,ob,q);c=mira(C,A,40,0,mx(.0030f,.0045f,q));traza(B,e,c);sueltas(B,c,e,t,(int)mx(60,230,ss(1.6f,4.2f,t)),1);dof(B,c);}
// regreso: el mismo suéter, ya gastado; el agua baja y se lleva los hilitos
static void esc_fin(Buf&B,float t,Cam&c){Tambor e;movSueter(e,mx(t,61.f+(t-61.f)*.45f,ss(60.5f,63,t)));e.gasto=.5f*ss(59.3f,61.6f,t);e.niv=mx(-.45f,-1.12f,ss(60.6f,63.2f,t));{float q=ss(61.2f,63.9f,t);e.apl=q;e.c=mx(e.c,f3{.02f,-.98f,.02f},q);e.rot=mx(e.rot,.10f,q);e.gi=mx(e.gi,.10f,q);float g=std::min(t,61.f+1.5f*(1-std::exp(-std::max(0.f,t-61.f)/1.5f)));e.girT=-g*1.75f;e.fas=g*2.6f;}float k=ss(59.0f,64.5f,t);c=mira(mx(f3{0,.12f,-3.9f},f3{.12f,.22f,-5.35f},k),{0,0,0},40,0,.0030f);traza(B,e,c);sueltas(B,c,e,t,260,1-.45f*e.apl);dof(B,c);}
// ================= 2. MALLA: el hilo por dentro, hecho de muchas fibras; se sueltan (ref. foto de punto jersey)
struct Malla:Base{ float av=0;
  Malla(){luz.L={-.55f,.75f,-.55f};luz.c={2.7f,2.6f,2.35f};luz.cielo={.20f,.30f,.35f};luz.suelo={.06f,.05f,.06f};luz.cL={.7f,.3f,.5f};luz.contra={.55f,.65f,.7f};luz.lsom=1.6f;luz.pen=7;luz.grosor=.20f;cerca=.2f;lejos=26;eps=.0022f;paso=.80f;pasos=150;luz.niebla=.055f;}
  static constexpr float W=1.30f,H=.86f,HH=.74f,AA=.205f,DZ=.228f,RY=.196f;
  struct N{vf d,arco,ang,sg;};
  static N hilo(V3 p){p.z=p.z+.16f*vsin(p.x*.55f+.4f)+.13f*vsin(p.y*.62f);vf x=p.x/W;x=x-vround(x);vf sg=x<0.f?F(-1):F(1);x=vabs(x)*W;vf k0=vround(p.y/H);N o{F(9),F(0),F(0),sg};const int S=10;static f3 q[S+1];static bool l=false;
    #pragma omp critical
    if(!l){for(int i=0;i<=S;i++){float s=PI*i/S;q[i]={W*s/(2*PI)+AA*std::sin(2*s),-HH*std::cos(s),DZ*std::cos(2*s)};}l=true;}
    vf bx=F(0),by=F(0),bz=F(0),tx=F(1),ty=F(0);for(int j=-1;j<=1;j++){V3 g=v3(x,p.y-(k0+(float)j)*H,p.z);for(int i=0;i<S;i++){f3 a=q[i],ba=q[i+1]-a;V3 pa=g-v(a);vf h=sat((pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)*(1/dot(ba,ba)));V3 r=pa-v(ba)*h;vf dd=dot(r,r);vi m=dd<o.d;o.d=m?dd:o.d;o.arco=m?(h+(float)i)*(2.6f/S):o.arco;bx=m?r.x:bx;by=m?r.y:by;bz=m?r.z:bz;float L=1/std::sqrt(ba.x*ba.x+ba.y*ba.y+1e-6f);tx=m?F(ba.x*L):tx;ty=m?F(ba.y*L):ty;}}
    o.d=vsqrt(o.d);o.ang=vatan2(bz,bx*ty-by*tx);o.d=o.d-RY;return o;}
  static vf dq(V3 p){vf b=vabs(p.z)-.75f;return b;}
  vf d(V3 p)const{vf b=dq(p);if(!any(b<.12f))return b;return vmax(hilo(p).d-.012f,b-.05f)*.92f;}
  static vf fib(const N&h){vf a=h.ang*(1.f/6.2831853f);vf c=vsin((a*3.f+h.arco*h.sg*2.3077f)*6.2831853f);vf f=vsin((a*17.f+h.arco*h.sg*6.1538f)*6.2831853f);return c*.020f+f*.0075f;}
  vf df(V3 p)const{N h=hilo(p);return h.d-fib(h)-noise3(p*30.f)*.006f;}
  Mat mat(V3 p,V3 n,V3 rd)const{N h=hilo(p);vf f=vsin((h.ang*(17.f/6.2831853f)+h.arco*h.sg*6.1538f)*6.2831853f),c=vsin((h.ang*(3.f/6.2831853f)+h.arco*h.sg*2.3077f)*6.2831853f);vf nv=sat(-dot(n,rd));V3 k=v(CORAL)*(.62f+.22f*f+.26f*c)*(.8f+.4f*noise3(p*21.f));Mat m=mate(k,.55f,.05f,.40f);m.emi=borde(nv,2.4f)*.45f;m.ce=rgb(.95f,.36f,.20f);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.06f,r.y*3.f,3);return mix(rgb(.010f,.030f,.038f),rgb(.045f,.12f,.14f),n);}
};
static void esc_malla(Buf&B,float t,Cam&c){Malla e;float k=ss(5.0f,7.4f,t),k2=ss(7.2f,10.6f,t);f3 C=mx(mx(f3{.3f,.2f,-2.5f},f3{-.5f,.9f,-4.0f},k),f3{.6f,1.5f,-8.2f},k2),A=mx(mx(f3{.1f,0,0},f3{.1f,.2f,0},k),f3{0,.3f,-1.5f},k2);c=mira(C,A,42,0,mx(.0060f,.0028f,k2));traza(B,e,c);dof(B,c);
  // las fibras salen de la malla y llenan el agua: más y más hasta el número
  int n=2600;float g=lin(5.2f,9.4f,t);for(int i=0;i<n;i++){float na=5.0f+4.3f*std::pow(i/(float)n,.55f);float u=t-na;if(u<0)continue;f3 o={(azar(i,1)-.5f)*7.6f,(azar(i,2)-.5f)*12.f,-.25f};f3 v0={(azar(i,3)-.5f)*.8f,.20f+.5f*azar(i,4),-.5f-1.1f*azar(i,5)};float q=1-std::exp(-u*.8f);f3 p=o+v0*(q*2.0f)+f3{.16f*std::sin(t*.9f+i),.10f*u,.0f};f3 col=mx(f3{1.0f,.26f,.14f},f3{1.3f,.85f,.6f},azar(i,6)*.6f);col=col*(.45f+.65f*azar(i,9));hebra(B,c,p,dirAz(i,7)+f3{0,0,-.2f}*(1-q),.55f+.65f*azar(i,8),.0125f,col,ss(0,.35f,u)*.95f,i,t*.9f,1.f,.17f,12);}(void)g;}
