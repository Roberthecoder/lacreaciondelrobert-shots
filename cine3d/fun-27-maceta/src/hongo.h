#pragma once
// Leucocoprinus birnbaumii, de bolita (primordio) a sombrero abierto. 1 unidad = 1 cm.
// Medidas: Kuo 2016 (sombrero 2.5–5 cm, pie 3–10 cm × 2–5 mm, base hinchada, anillo tipo pulsera) y Bartsch, tesis LMU (sombrero 2–6 cm).
#include "nucleo.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
// puntos repartidos: distancia al más cercano y su número
static inline void cel3(V3 p,vf&d,vf&id){vf X=vfloor(p.x-.5f),Y=vfloor(p.y-.5f),Z=vfloor(p.z-.5f);d=F(9);id=F(0);for(int i=0;i<8;i++){vf cx=X+(float)(i&1),cy=Y+(float)((i>>1)&1),cz=Z+(float)(i>>2);vi h=hashi(toi(cx)*3+toi(cz)*57+5,toi(cy)*7+toi(cz)*131+9);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);vf x=p.x-cx-.5f-(a-.5f)*.6f,y=p.y-cy-.5f-(b-.5f)*.6f,z=p.z-cz-.5f-(c-.5f)*.6f;vf q=x*x+y*y+z*z;vi m=q<d;d=m?q:d;id=m?h2f(h*17+11):id;}d=vsqrt(d);}
struct Cd{vf d,id,x,y;}; static inline Cd cel2(vf px,vf py){vf X=vfloor(px-.5f),Y=vfloor(py-.5f);Cd o{F(9),F(0),F(0),F(0)};for(int i=0;i<4;i++){vf cx=X+(float)(i&1),cy=Y+(float)(i>>1);vi h=hashi(toi(cx)*3+5,toi(cy)*7+9);vf a=h2f(h),b=h2f(h*5+7);vf x=px-cx-.5f-(a-.5f)*.6f,y=py-cy-.5f-(b-.5f)*.6f;vf q=x*x+y*y;vi m=q<o.d;o.d=m?q:o.d;o.id=m?h2f(h*17+11):o.id;o.x=m?x:o.x;o.y=m?y:o.y;}o.d=vsqrt(o.d);return o;}
struct Hg{f3 b{0,0,0};float s=1,e=1,ix=0,iz=0,gi=0;float id=0;float bl=0;bool suelto=false;f3 up{0,1,0};float ani=1;};
struct HP{float ym,R,Hc,Hb,rs,rb,yr,t,gw,hu,um,top;};
static float tabla(const float*v,float s){static const float S[5]={0,.5f,1,2,3};s=std::min(3.f,std::max(0.f,s));int i=0;while(i<3&&s>S[i+1])i++;float k=(s-S[i])/(S[i+1]-S[i]);return mx(v[i],v[i+1],k*k*(3-2*k)*.5f+k*.5f);}
static HP forma(float s){static const float Y[5]={.10f,.72f,1.70f,3.45f,4.75f},R[5]={.15f,.42f,.98f,1.45f,2.35f},C[5]={.15f,.44f,1.42f,2.15f,1.28f},B[5]={.13f,.30f,.80f,.02f,.02f},S[5]={.09f,.27f,.34f,.24f,.21f},Q[5]={.12f,.34f,.46f,.44f,.42f},A[5]={.1f,.6f,1.35f,2.35f,3.05f};HP h;h.ym=tabla(Y,s);h.R=tabla(R,s);h.Hc=tabla(C,s);h.Hb=std::max(.02f,tabla(B,s));h.rs=tabla(S,s);h.rb=tabla(Q,s);h.yr=tabla(A,s);h.hu=ss(1.15f,1.75f,s);h.t=mx(h.R,.075f,h.hu);h.gw=mx(.12f,.62f,ss(1.2f,2.0f,s));h.um=ss(1.9f,3.f,s);h.top=h.ym+h.Hc;return h;}
static inline V3 aHongo(V3 p,const Hg&h){V3 q=p-v(h.b);if(h.suelto){f3 u=nrm(h.up);f3 r=nrm(cruz(u,std::fabs(u.z)<.9f?f3{0,0,1}:f3{1,0,0})),w=cruz(r,u);q=v3(q.x*r.x+q.y*r.y+q.z*r.z,q.x*u.x+q.y*u.y+q.z*u.z,q.x*w.x+q.y*w.y+q.z*w.z);}return q*(1/h.e);}
static inline V3 aSomb(V3 q,float IX,float IZ,const HP&k){float u=k.ym/k.top;V3 p=v3(q.x-IX*u*u,q.y-k.ym,q.z-IZ*u*u);float ax=std::atan(std::min(.8f,std::max(-.8f,2*IX*u/k.top))),az=std::atan(std::min(.8f,std::max(-.8f,2*IZ*u/k.top)));return rx(rz(p,ax),-az);}
// parte: 0 pie, 1 sombrero (piel), 2 laminillas, 3 anillo
static vf hongo(V3 p,const Hg&h,const HP&k,vf*parte=nullptr,bool fino=true){V3 q=aHongo(p,h);float cy=k.top*.5f,Rb=std::max(k.top*.56f+.25f,k.R+.55f)+std::fabs(h.ix)*.6f+std::fabs(h.iz)*.6f;Rb=std::sqrt(k.top*k.top*.25f+k.R*k.R)+.3f+.7f*(std::fabs(h.ix)+std::fabs(h.iz));vf bo=len(q-v3(h.ix*.4f,cy,h.iz*.4f))-Rb;if(!any(bo<1.05f))return bo*h.e;
  const float pr=std::min(1.f,k.top/3.1f),IX=h.ix*pr,IZ=h.iz*pr;V3 qc=aSomb(q,IX,IZ,k);vf uu=vmax(q.y,0.f)*(1/k.top);uu=uu*uu;q.x=q.x-IX*uu;q.z=q.z-IZ*uu;vf r=vsqrt(q.x*q.x+q.z*q.z);const vf rp=r;const V3 qp=q;
  // pie con base hinchada
  vf yy=vmax(q.y,-.5f);vf ra=k.rs+(k.rb-k.rs)*vexp(-yy*yy*(1/(.16f+.10f*k.ym*k.ym)));ra=ra*(.72f+.28f*sst(-.55f,-.18f,q.y));vf pie=vmax(smax((r-ra)*.80f,-.42f-q.y,.30f),q.y-(k.ym+k.Hc*mx(.15f,.72f,ss(.75f,1.3f,h.s))));pie=pie-sst(.12f,-.15f,q.y)*(noise3(q*4.5f)-.35f)*.13f;
  if(fino)pie=pie-(noise3(q*6.f)-.5f)*.014f;
  // sombrero
  q=v3(qc.x,qc.y+k.ym,qc.z);r=vsqrt(q.x*q.x+q.z*q.z);V3 c=qc;vf rr=r*(1/k.R);vf arr=c.y+(k.um*.75f+.22f*ss(1.2f,1.9f,h.s)*(1-k.um))*k.Hc*1.45f*rr*rr*(1.f-vmin(rr,1.f))*(c.y>-.3f?F(1):F(0));vf hh=c.y>0.f?F(k.Hc):F(mx(k.Hb,k.Hc,ss(1.25f,1.45f,h.s)));
  vf an=vatan2(q.z,q.x);vf X=r*(1/k.R),Yv=arr/hh;vf k0=vsqrt(X*X+Yv*Yv);vf k1=vsqrt(X*X*(1/(k.R*k.R))+Yv*Yv/(hh*hh));vf E=k0*(k0-1.f)/vmax(k1,1e-4f);
  E=E-k.um*.10f*vexp(-r*r*5.f);
  float es=ss(1.5f,2.4f,h.s);vf surco=es>0?vcos(an*46.f)*(.034f*es)*sst(.30f,.85f,X):F(0);
  vf gr=E;if(fino&&any(vabs(E)<.18f)){vf w,wi;V3 dir=v3(q.x*(1/k.R),arr/hh,q.z*(1/k.R));dir=dir*(1.f/vmax(len(dir),.05f));float K=mx(9.f,11.5f,ss(.8f,2.f,h.s));V3 dk=dir*K+v3(h.id*3.1f,h.id*1.7f,2.f);dk.x=dk.x+(noise3(dk*2.3f)-.5f)*.9f;dk.y=dk.y*1.25f+(noise3(dk*2.1f+v3(7.f,3.f,1.f))-.5f)*.9f;cel3(dk,w,wi);vf pres=sst(-.05f+.62f*k.um*0,.25f,wi-.30f*ss(1.6f,3.f,h.s)*sst(.15f,.8f,X));vf wa=sst(.66f,.02f,w)*pres;float am=mx(.062f,.036f,ss(1.f,2.6f,h.s))*std::min(1.f,k.R*1.15f);gr=E-wa*am;}
  vf dq=gr-surco;vf som=dq;vf gil=F(9);
  if(k.hu>.02f){som=vmax(som,-(E+k.t));som=vmax(som,-(c.y+.02f)+surco*.6f);
    if(k.hu>.35f){const float N=38;auto lam=[&](float des,vf rmin){vf fa=an*(N/6.2831853f)+des;fa=vabs(fa-vround(fa))*r*(6.2831853f/N);vf ond=vsin(r*5.f+des*9.f)*.012f;return vmax(fa-.024f,rmin-r);};
      vf l=vmin(lam(0,F(k.rs+.12f)),lam(.5f,F(k.R*.46f)));l=vmin(l,lam(.25f,F(k.R*.70f)));l=vmin(l,lam(.75f,F(k.R*.70f)));vf dep=E+k.t;/* <0 adentro */
      vf anc=k.gw*sst(1.05f,.60f,X)*sst(.05f,.35f,X)+.05f;gil=vmax(vmax(l,E+k.t*.5f),vmax(-(E+k.t+anc),-(c.y+.0f)));(void)dep;gil=gil*.75f;}}
  vf d=vmin(pie,som*.80f);vf ani=F(9);
  q=qp;r=rp;if(k.hu>.05f&&h.ani>.01f){vf irr=noise(q.x*(1.3f/k.rs)*.5f+h.id*3.f,q.z*(1.3f/k.rs)*.5f+7.f);vf y=q.y-k.yr-(irr-.5f)*.12f;float al=.105f*k.hu*h.ani;vf ry0=k.rs+(k.rb-k.rs)*vexp(-F(k.yr*k.yr)*(1/(.16f+.10f*k.ym*k.ym)));vf rr0=ry0+.045f+(y+al)*(.36f+.28f*irr);vf a1=vmax(vabs(r-rr0)-.016f,0.f),a2=vmax(vabs(y)-al*(.75f+.5f*irr),0.f);ani=vsqrt(a1*a1+a2*a2)-.014f;ani=smin(ani,vsqrt((r-ry0-.01f)*(r-ry0-.01f)+(y+al)*(y+al))-.035f,.06f)*.85f;d=vmin(d,ani);}
  d=vmin(d,gil);
  if(parte){vf m=F(0);vf so=som*.80f;m=so<pie?F(1):m;vf b=vmin(so,pie);m=gil<b?F(2):m;b=vmin(b,gil);m=ani<b?F(3):m;/* por dentro del sombrero la carne es pálida */*parte=m;}
  return d*h.e;}
static Mat matHongo(V3 p,V3 n,V3 rd,const Hg&h,const HP&k){vf pt;hongo(p,h,k,&pt);V3 q=aHongo(p,h);const float pr=std::min(1.f,k.top/3.1f),IX=h.ix*pr,IZ=h.iz*pr;V3 qc=aSomb(q,IX,IZ,k);vf uu=vmax(q.y,0.f)*(1/k.top);uu=uu*uu;q.x=q.x-IX*uu;q.z=q.z-IZ*uu;q=sel(pt<.5f,q,v3(qc.x,qc.y+k.ym,qc.z));vf r=vsqrt(q.x*q.x+q.z*q.z);vf X=r*(1/k.R);vf an=vatan2(q.z,q.x);float ab=ss(1.3f,3.f,h.s),jo=1-ss(.6f,1.6f,h.s);
  vf nn=fbm(q.x*1.6f+h.id*3.f,q.y*1.6f+q.z*1.3f,3),f=noise3(q*16.f);
  V3 jov=mix(rgb(.68f,.40f,.012f),rgb(.80f,.54f,.028f),nn*.8f+f*.3f),med=mix(rgb(.72f,.55f,.075f),rgb(.80f,.66f,.15f),nn),vie=mix(rgb(.66f,.60f,.25f),rgb(.75f,.71f,.41f),nn);V3 piel=mix(mix(med,jov,F(jo)),vie,F(ab));
  // copos dorados y centro más oscuro (no café)
  V3 c=v3(q.x*(1/k.R),(q.y-k.ym)*(1/k.Hc),q.z*(1/k.R));V3 dir=c*(1.f/vmax(len(c),.05f));vf w,wi;float K=mx(9.f,11.5f,ss(.8f,2.f,h.s));V3 dk=dir*K+v3(h.id*3.1f,h.id*1.7f,2.f);dk.x=dk.x+(noise3(dk*2.3f)-.5f)*.9f;dk.y=dk.y*1.25f+(noise3(dk*2.1f+v3(7.f,3.f,1.f))-.5f)*.9f;cel3(dk,w,wi);vf pres=sst(-.05f,.25f,wi-.30f*ss(1.6f,3.f,h.s)*sst(.15f,.8f,X));vf wa=sst(.55f,.15f,w)*pres;
  piel=mixc(piel,mix(rgb(.95f,.72f,.10f),rgb(.70f,.40f,.05f),F(ab*.75f)+.25f*wi),wa*(.25f+.60f*ab));piel=mixc(piel,rgb(.70f,.42f,.055f),sst(.42f,.10f,X)*(q.y>k.ym?F(1):F(0))*(.15f+.60f*ab));
  vf su=vcos(an*46.f);piel=piel*(1.f-.16f*ss(1.5f,2.4f,h.s)*sst(.35f,.9f,X)*sst(.3f,-.9f,su));
  V3 pie=mix(mix(rgb(.70f,.48f,.035f),rgb(.70f,.59f,.15f),F(ab)),rgb(.62f,.38f,.03f),vexp(-vmax(q.y,0.f)*1.6f)*.8f);pie=pie*(.86f+.24f*f);pie=mixc(pie,mix(rgb(.020f,.012f,.008f),rgb(.11f,.065f,.038f),f),sst(.16f,-.10f,q.y+(noise3(q*5.f)-.5f)*.5f));
  V3 la=mix(rgb(.80f,.70f,.29f),rgb(.86f,.80f,.48f),sst(0.f,1.f,X));
  V3 col=sel(pt<.5f,pie,sel(pt<1.5f,piel,sel(pt<2.5f,la,rgb(.72f,.58f,.13f))));
  col=mix(col,v3(dot(col,v3(.30f,.55f,.15f)),dot(col,v3(.30f,.55f,.15f)),dot(col,v3(.30f,.55f,.15f)))*v3(F(1.30f),F(1.24f),F(1.04f)),F(h.bl));
  // tierra pegada en la base
  Mat M=mate(col,.62f,.035f,.55f);M.sss=pt<.5f?F(.28f):F(.42f);M.emi=((pt>1.5f)&(pt<2.5f))?F(.11f*(1-h.bl)):F(0);M.ce=rgb(.95f,.84f,.42f);(void)n;(void)rd;return M;}
