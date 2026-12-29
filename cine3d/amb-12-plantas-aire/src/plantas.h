#pragma once
#include "hojas.h"
// ---- Plantas del reporte de la NASA (1989). En cm; la maceta se apoya en y=0. Formas copiadas de fotos de iNaturalist.
// k=0 potos (Epipremnum aureum) · 1 lengua de suegra (Dracaena trifasciata) · 2 cuna de Moisés (Spathiphyllum)
struct Lam{f3 c,d,n,l;float L,W,cur,id;};
static Lam lam(f3 c,f3 d,f3 n,float L,float W,float cur,int id){Lam h;h.c=c;h.d=nrm(d);h.n=nrm(n-h.d*dot(n,h.d));h.l=cruz(h.n,h.d);h.L=L;h.W=W;h.cur=cur;h.id=id;return h;}
struct Planta{ int k=0; f3 pos{0,0,0}; float vai=0; std::vector<Hj> hj; std::vector<Lam> la; std::vector<std::array<f3,3>> pec; std::vector<std::vector<f3>> tallo;
  Planta(int k_=0):k(k_){
    if(k==0){auto H=[&](f3 b,f3 c,f3 d,f3 n,float L,int id){hj.push_back(hoja(c,d,n,L,id,.12f,.24f));pec.push_back({b,mx(b,c,.55f)+f3{0,1.6f,0},c});};
      H({.3f,0,1.2f},{-3.4f,10.8f,.4f},{-.82f,.10f,-.48f},{-.10f,.80f,-.60f},9.0f,1);H({.7f,0,1.5f},{3.6f,9.2f,-.2f},{.74f,-.08f,-.66f},{.15f,.80f,-.58f},9.4f,2);H({.2f,0,1.9f},{-1.0f,12.0f,1.0f},{-.42f,.15f,-.72f},{0,.72f,-.70f},9.6f,3);
      H({.9f,0,2.2f},{4.6f,12.4f,2.6f},{.80f,.20f,-.40f},{-.1f,.86f,-.5f},9.2f,4);H({-.2f,0,2.2f},{-5.2f,13.8f,3.2f},{-.86f,.10f,-.26f},{.05f,.88f,-.46f},9.0f,5);H({.4f,0,2.6f},{1.4f,15.6f,2.6f},{.20f,.34f,-.62f},{0,.66f,-.74f},9.2f,6);
      H({0,0,2.8f},{-3.4f,16.6f,4.6f},{-.62f,.40f,-.1f},{.1f,.75f,-.65f},8.4f,7);H({.9f,0,2.8f},{6.2f,17.0f,5.2f},{.7f,.38f,-.1f},{-.1f,.8f,-.6f},8.8f,8);H({.3f,0,3.f},{.2f,20.2f,4.6f},{-.15f,.70f,-.45f},{0,.45f,-.9f},8.2f,9);
      // dos guías que cuelgan por el borde, como en las fotos
      auto G=[&](std::vector<f3> p,int id){{std::vector<f3> q;int n=p.size();for(int i=0;i+1<n;i++)for(int k=0;k<4;k++){float u=k*.25f;f3 a=p[std::max(0,i-1)],b=p[i],c=p[i+1],d=p[std::min(n-1,i+2)];q.push_back((b*2.f+(c-a)*u+(a*2.f-b*5.f+c*4.f-d)*(u*u)+(b*3.f-a-c*3.f+d)*(u*u*u))*.5f);}q.push_back(p[n-1]);tallo.push_back(q);}for(size_t i=2;i<p.size();i++){float s=(i%2)?1:-1;f3 t=nrm(p[i]-p[i-1]);f3 o=nrm(cruz(t,f3{0,0,-1}));f3 e=p[i]+o*(s*1.7f)+f3{0,.5f,-1.1f};pec.push_back({p[i],mx(p[i],e,.6f)+f3{0,.5f,-.3f},e});hj.push_back(hoja(e,o*(s*.75f)+f3{0,-.70f,-.15f},f3{s*o.x*.2f,.35f,-.95f},7.6f-.35f*i,id+(int)i,.10f,.22f));}};
      G({{-2.f,.2f,-1.f},{-5.f,2.6f,-4.5f},{-7.6f,1.8f,-7.6f},{-9.2f,-2.2f,-8.9f},{-9.8f,-6.2f,-9.2f}},12);G({{2.2f,.2f,-.5f},{6.0f,2.4f,-4.6f},{8.6f,.6f,-7.0f},{9.8f,-3.6f,-7.8f}},21);}
    if(k==1){for(int i=0;i<11;i++){float a=i*2.4f+.5f,r=.8f+.30f*i,in=.05f+.028f*i;f3 o={std::cos(a),0,std::sin(a)};la.push_back(lam(o*r+f3{0,-1.f,0},o*in+f3{0,1,0},o*-1.f+f3{.25f*std::sin(i*3.f),0,.25f*std::cos(i*5.f)},38.f-1.7f*i+4*azar(i,3),5.6f-.10f*i,-.06f+.02f*(i%3),i+1));}}
    if(k==2){for(int i=0;i<15;i++){float a=i*2.4f+.2f,e=1.15f-.045f*i;f3 o={std::cos(a),0,std::sin(a)};f3 b=o*1.4f;f3 c=o*(4.2f+.42f*i)+f3{0,19.f-.62f*i+2.f*azar(i,5),0};la.push_back(lam(c,o*(1.f)+f3{0,.55f*e-.12f,0},f3{0,1,0}-o*.35f,17.f-.2f*i,7.6f-.08f*i,.26f,i+1));pec.push_back({b,mx(b,c,.6f)+f3{0,2.2f,0},c});}
      for(int i=0;i<3;i++){float a=1.0f+i*2.3f;f3 o={std::cos(a),0,std::sin(a)-.4f};f3 c=o*(4.5f+i)+f3{0,29.f-2.4f*i,0};pec.push_back({f3{0,0,0},f3{0,14,0},c});la.push_back(lam(c,f3{0,1,0}+o*.18f,f3{.25f*(i-1),0,-1},10.5f,6.6f,-.10f,-(i+1)));}}
  }
  static void lado(V3 p,const Lam&h,vf&u,vf&w,vf&z){V3 q=p-v(h.c);u=q.x*h.d.x+q.y*h.d.y+q.z*h.d.z;w=q.x*h.l.x+q.y*h.l.y+q.z*h.l.z;z=q.x*h.n.x+q.y*h.n.y+q.z*h.n.z;}
  static vf ancho(const Lam&h,vf t,int k){if(h.id<0)return h.W*.5f*vsqrt(t)*(1.f-t*t*.985f)*1.25f;if(k==1)return h.W*.5f*(.50f+.50f*sst(0.f,.5f,t))*vsqrt(vmax(1.f-sst(.50f,1.f,t)*.995f,0.f));return h.W*.5f*vsin(3.14159f*vexp(vlog(vmax(t,1e-4f))*.75f));}
  static vf lamD(V3 p,const Lam&h,int k){V3 m=p-v(h.c+h.d*(h.L*.5f));vf bo=len(m)-h.L*.62f;if(!any(bo<1.f+MARG))return bo;vf u,w,z;lado(p,h,u,w,z);vf t=clamp(u*(1/h.L),0,1),aw=vabs(w);vf an=ancho(h,t,k);vf s=F(h.cur)*u*u*(1/h.L)*-1.f;if(k==1)s=s+w*w*.07f+vsin(u*.22f+h.id)*.5f;else if(h.id<0)s=s+w*w*.09f;else s=s+aw*.30f+vcos((u-aw*.9f)*4.2f)*.045f*sst(.2f,1.2f,aw)+vsin(w*1.1f+u*.5f+h.id)*.18f;vf ot=vmax(aw-an,vmax(-u,u-h.L));float g=k==1?.13f:.045f;return smax(ot*.8f,vabs(z-s)-g,.04f)*.72f;}
  vf dist(V3 P,vf&id,vf&sb)const{ // P en cm, relativo a la planta
    V3 p=P-v3(0,14.f,0);vf r2=vsqrt(p.x*p.x+p.z*p.z);id=F(1);sb=F(0);vf d;
    {vf bo=vmax(r2-9.2f,vabs(p.y+6.f)-8.6f);if(any(bo<1.2f+MARG)){vf rc=6.0f+(p.y+14.f)*.168f;vf cu=vmax((r2-rc)*.98f,vmax(p.y+.6f,-14.f-p.y));vf b2=smax(vabs(r2-8.30f)-.62f,vabs(p.y+.55f)-1.40f,.35f);cu=vmax(cu,-(vmax(r2-vmin(F(7.7f),rc-.55f),-6.f-p.y)));d=vmin(cu,b2);
        Tie t=tierra(p.x,p.z);vf g=vmax(vmax((p.y-t.h*.8f+.55f)*.5f,r2-7.70f),-1.8f-p.y);id=g<d?F(2):id;d=vmin(d,g);}else d=bo;}
    float hh=k==1?19.f:k==2?15.f:7.f,R=k==1?25.f:k==2?25.f:25.5f;vf bo=len(p-v3(0,hh,0))-R;if(!any(bo<1.2f+MARG)){d=vmin(d,bo);return d;}
    if(vai!=0){vf q=sst(-1.f,24.f,p.y);p.x=p.x-q*(vai*2.2f);p.z=p.z-q*(vai*1.1f);}
    for(size_t i=0;i<hj.size();i++){HR o=hojaD(p,hj[i],.035f);sb=o.d<d?F((float)i):sb;id=o.d<d?F(3):id;d=vmin(d,o.d);}
    for(size_t i=0;i<la.size();i++){vf o=lamD(p,la[i],k);sb=o<d?F((float)i):sb;id=o<d?F(5):id;d=vmin(d,o);}
    for(size_t i=0;i<pec.size();i++){auto&a=pec[i];f3 mm=mx(a[0],a[2],.5f);vf b=len(p-v(mm))-(lg(a[2]-a[0])*.5f+2.6f);if(!any(b<d))continue;vf t=F(9);for(int j=0;j<4;j++){float u0=j*.25f,u1=u0+.25f;auto Pn=[&](float u){return bez(a[0],mx(a[0],a[1],.8f),mx(a[2],a[1],.6f),a[2],u);};t=vmin(t,cono(p,Pn(u0),Pn(u1),.24f-.10f*u0,.24f-.10f*u1));}id=t<d?F(4):id;d=vmin(d,t);}
    for(auto&s:tallo)for(size_t i=0;i+1<s.size();i++){vf t=cap(p,s[i],s[i+1],.22f);id=t<d?F(4):id;d=vmin(d,t);}
    if(k==2)for(int i=0;i<3;i++){const Lam&h=la[la.size()-3+i];vf t=cap(p,h.c+h.n*.9f,h.c+h.d*5.6f+h.n*1.3f,.50f);id=t<d?F(6):id;d=vmin(d,t);}
    return d;}
  vf dm(V3 p,vf&id,vf&sb)const{return dist((p-v(pos))*10.f,id,sb)*.1f;} // en decímetros
  Mat mat(V3 P,V3 n,V3 rd,vf id,vf sb)const{V3 p=P-v3(0,14.f,0);
    vf f=fbm(p.x*.5f+p.z*.4f,p.y*.35f,4),g=noise3(p*8.f);V3 c=mix(rgb(.36f,.125f,.058f),rgb(.56f,.235f,.120f),f*.8f+g*.25f);c=mixc(c,rgb(.62f,.45f,.34f),sst(.52f,.75f,fbm(p.x*.9f+7.f,p.y*1.1f+p.z*.6f,4))*.38f);if(k==1)c=mix(rgb(.52f,.50f,.45f),rgb(.66f,.64f,.58f),f);if(k==2)c=mix(rgb(.10f,.17f,.20f),rgb(.16f,.26f,.30f),f);Mat M=mate(c,k==0?.82f:.4f,.035f);
    vi e=(id>1.5f)&(id<2.5f);if(any(e))M=elige(e,matTierra(p.x,p.z,tierra(p.x,p.z),F(.35f),p.y),M);
    if(vai!=0){vf q=sst(-1.f,24.f,p.y);p.x=p.x-q*(vai*2.2f);p.z=p.z-q*(vai*1.1f);}
    e=(id>2.5f)&(id<3.5f);if(any(e))for(size_t i=0;i<hj.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHoja(p,n,rd,hj[i],F(0)),M);}
    M=elige((id>3.5f)&(id<4.5f),mate(rgb(.115f,.25f,.045f),.4f,.045f,.3f),M);
    e=(id>4.5f)&(id<5.5f);if(any(e))for(size_t i=0;i<la.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(!any(q))continue;const Lam&h=la[i];vf u,w,z;lado(p,h,u,w,z);vf t=clamp(u*(1/h.L),0,1),an=ancho(h,t,k),aw=vabs(w);
        if(k==1){vf ba=noise(u*1.15f+noise(w*1.6f+h.id*3.f,u*.6f)*2.2f,F(h.id*7.f)+w*.12f);V3 a=mix(rgb(.028f,.085f,.030f),rgb(.17f,.27f,.12f),sst(.42f,.62f,ba)*.85f);a=mixc(a,rgb(.62f,.58f,.16f),sst(.62f,.42f,an-aw));M=elige(q,mate(a,.36f,.045f,.10f),M);}
        else if(h.id<0){vf ve=vabs(fract((u-aw*.8f)*1.1f)-.5f);M=elige(q,mate(mix(rgb(.70f,.72f,.60f),rgb(.80f,.80f,.74f),sst(.02f,.2f,ve))*F(1.f),.45f,.04f,.5f),M);}
        else {vf fa=(u-aw*.9f)*.67f,fr=fa-vround(fa);V3 a=mix(rgb(.012f,.075f,.016f),rgb(.030f,.135f,.028f),fbm(u*.3f+h.id*3.f,w*.4f,3));a=mixc(a,rgb(.09f,.22f,.06f),vexp(-aw*aw*30.f)*.8f+vexp(-fr*fr*160.f)*.22f);M=elige(q,mate(a,.27f,.05f,.38f),M);}}
    e=id>5.5f;if(any(e))M=elige(e,mate(mix(rgb(.62f,.52f,.24f),rgb(.78f,.70f,.42f),noise3(p*9.f)),.8f,.03f,.2f),M);
    return M;}
};
// ---- Mini plantas en maceta de 10 cm y estantería de 1 m² (10 × 10 macetas por nivel). En decímetros.
static vf corz(vf u,vf w,float L,float an){vf t=clamp(u*(1/L),0,1);return vmax(vabs(w)-vsqrt(t)*(1.f-t)*(1.f-.18f*t)*(an*L),vmax(-u,u-L));}
static vf mini(V3 q,vf s,vf esp,vf&id){ // esp 0,1,2
  vf r=vsqrt(q.x*q.x+q.z*q.z);vf rc=.29f+q.y*.16f;vf d=vmax((r-rc)*.95f,vmax(q.y-.74f,-q.y));d=vmax(d,-vmax(r-rc+.03f,.67f-q.y));d=vmin(d,vmax(vabs(r-.405f)-.022f,vabs(q.y-.70f)-.055f));id=F(10);cual(d,id,vmax(r-.37f,vabs(q.y-.58f)-.08f),12);
  vf a0=vatan2(q.z,q.x)+s*6.283f;auto sec=[&](float n,float o,vf&x,vf&w){vf k=a0*(n/6.28318f)+o;k=(k-vround(k))*(6.28318f/n);x=r*vcos(k);w=r*vsin(k);};
  vf y=(q.y-.7f)/(.85f+.3f*fract(s*7.3f))+.7f;vf x,w,l=F(9);vi fz=CERO;vi e0=esp<.5f,e2=esp>1.5f,e1=~e0&~e2;
  if(any(e0)){sec(5,0,x,w);vf u=x-.07f;vf z=y-1.06f-.35f*u+1.1f*u*u-vabs(w)*.25f;vf h=vmax(corz(u,w,.42f,1.02f),vabs(z)-.011f);sec(4,.4f,x,w);u=x-.03f;z=y-1.34f-.55f*u+1.2f*u*u-vabs(w)*.25f;h=vmin(h,vmax(corz(u,w,.36f,1.0f),vabs(z)-.011f));h=vmin(h,vmax(r-.022f,vabs(y-.98f)-.36f));l=e0?h*.62f:l;}
  if(any(e1)){sec(4,0,x,w);vf t=(y-.62f)*(1/1.42f);vf h=vmax(vabs(x-.07f-.20f*t-.10f*t*t+w*w*1.2f)-.013f,vmax(vabs(w)-.088f*(.55f+.45f*sst(0,.45f,t))*vsqrt(vmax(1.f-sst(.45f,1.f,t)*.99f,0.f)),vmax(-t,t-1.f)));sec(3,.35f,x,w);t=(y-.62f)*(1/1.15f);h=vmin(h,vmax(vabs(x-.03f-.09f*t)-.013f,vmax(vabs(w)-.085f*vsqrt(vmax(1.f-sst(.4f,1.f,t)*.99f,0.f)),vmax(-t,t-1.f))));l=e1?h*.62f:l;}
  if(any(e2)){sec(6,0,x,w);vf u=x-.05f;vf z=y-1.12f-.70f*u+1.5f*u*u-vabs(w)*.3f;vf h=vmax(corz(u,w,.45f,.62f),vabs(z)-.011f);sec(5,.5f,x,w);u=x-.02f;z=y-1.36f-.95f*u+1.5f*u*u-vabs(w)*.3f;h=vmin(h,vmax(corz(u,w,.36f,.62f),vabs(z)-.011f));h=vmin(h,vmax(r-.03f,vabs(y-1.0f)-.36f));V3 g=q;g.y=y;vf fl=vmin(cap(g,{0,1.2f,0},{.03f,1.62f,-.03f},.020f),vmax(vmax(vabs(g.x-.03f)-.105f*vsqrt(vmax((g.y-1.52f)*2.6f,0.f))*vmax(1.94f-g.y,0.f)*4.2f,vabs(g.z+.05f+(g.x-.03f)*(g.x-.03f)*-1.6f)-.011f),vmax(1.52f-g.y,g.y-1.94f))*.6f);h=h*.6f;fz=e2&(fl<h);l=e2?vmin(h,fl):l;}
  vi m=l<d;id=m?(fz?F(13):F(11)):id;d=vmin(d,l);return d;}
static const float PASO=2.15f; // altura entre repisas
struct Rack{f3 c{0,0,0};float n=0,todas=1,pocas=1;bool on=false;}; // n: repisas crecidas; pocas/todas: 10 macetas o las 100 de abajo
static vf rackD(V3 p,const Rack&R,vf&id){id=F(9);V3 q=p-v(R.c);float top=std::max(1.f,R.n)*PASO+.4f;vf bo=caja(q-v3(0,top*.5f,0),5.15f,top*.5f+.05f,5.15f,.05f);if(!any(bo<.35f+MARG*.1f))return bo;
  float nl=std::ceil(std::max(R.n,1.f)-1e-3f);vf ly=clamp(vfloor((q.y+.05f)*(1/PASO)),0.f,nl-1.f);vf y=q.y-ly*PASO;vf ix=clamp(vfloor(q.x),-5.f,4.f),iz=clamp(vfloor(q.z),-5.f,4.f);V3 l=v3(q.x-ix-.5f,y,q.z-iz-.5f);
  vf s=h2f(hashi(toi(ix)*7+toi(ly)*131+11,toi(iz)*13+(int)R.c.x+7));vf m10=ix+5.f+(iz+5.f)*3.f+ly*4.f;m10=m10-vfloor(m10*.1f+.001f)*10.f;vi po=m10<.5f;float ul=nl-1,gu=sat(F(R.n>=1?R.n-ul:1.f))[0];vf g=ly>ul-.5f?F(gu):F(1);g=ly<.5f?(po?F(R.pocas):F(R.todas)):g;g=vmax(g,.02f);
  vf esp=ly+ix+iz*2.f;esp=esp-vfloor(esp*(1/3.f)+.001f)*3.f;esp=vround(esp);vf k;V3 lq=v3(l.x/(g*.4f+.6f),l.y/g,l.z/(g*.4f+.6f));vf d=mini(lq,s,esp,k)*vmin(g,1.f);d=g<.05f?F(.3f):d;id=k;
  vf ce=vmin(.5f-vabs(l.x),.5f-vabs(l.z));vf in=vmax(vmax(vabs(q.x),vabs(q.z))-5.f,0.f);d=vmin(d,vmax(ce,in*.0f)+.07f+in+MARG*.04f);
  if(R.n>1.001f){vf top2=clamp(ly,1.f,9.f);vf bd=caja(v3(q.x,q.y-top2*PASO+.04f,q.z),5.08f,.04f,5.08f,.01f);vf b2=caja(v3(q.x,q.y-clamp(ly+1.f,1.f,nl-1.f)*PASO+.04f,q.z),5.08f,.04f,5.08f,.01f);cual(d,id,vmin(nl>1.5f?bd:F(9),nl>1.5f?b2:F(9)),9);V3 a=v3(vabs(q.x)-5.02f,q.y-top*.5f+.2f,vabs(q.z)-5.02f);cual(d,id,caja(a,.09f,top*.5f-.2f,.09f,.01f),9);}
  return vmax(d,bo-.0f);}
static Mat rackM(V3 p,const Rack&R,vf id){V3 q=p-v(R.c);vf ly=clamp(vfloor((q.y+.05f)*(1/PASO)),0.f,9.f),ix=clamp(vfloor(q.x),-5.f,4.f),iz=clamp(vfloor(q.z),-5.f,4.f);vf s=h2f(hashi(toi(ix)*7+toi(ly)*131+11,toi(iz)*13+(int)R.c.x+7));vf esp=ly+ix+iz*2.f;esp=vround(esp-vfloor(esp*(1/3.f)+.001f)*3.f);
  Mat M=mate(mix(rgb(.30f,.185f,.095f),rgb(.44f,.29f,.165f),noise3(v3(p.x*.8f,p.y*9.f,p.z*7.f))),.6f,.04f);V3 b=mix(rgb(.40f,.145f,.070f),rgb(.56f,.24f,.125f),s);M=elige((id>9.5f)&(id<10.5f),mate(b*(.85f+.3f*noise3(p*9.f)),.8f,.035f),M);
  vf nn=noise3(p*13.f);V3 g=sel(esp<.5f,mix(rgb(.035f,.15f,.020f),rgb(.40f,.46f,.12f),sst(.50f,.80f,nn)),sel(esp<1.5f,mix(rgb(.035f,.10f,.036f),rgb(.17f,.25f,.10f),sst(.4f,.65f,noise(p.y*15.f+nn*2.f,s*9.f))),rgb(.018f,.100f,.022f)*(.8f+.7f*nn)));
  M=elige((id>10.5f)&(id<11.5f),mate(g,.34f,.05f,.35f),M);M=elige((id>11.5f)&(id<12.5f),mate(rgb(.045f,.028f,.018f)*(.5f+nn),.9f,.03f),M);return elige(id>12.5f,mate(rgb(.92f,.92f,.84f),.5f,.04f,.7f),M);}
// ---- aire: rayitas que viajan por una curva y se abren
static void flujo(Buf&B,const Cam&c,f3 a,f3 b,f3 d,f3 e,float ab0,float ab1,int n,float t,float al,f3 col,float r=.045f,float vel=.42f,int sem=0){if(al<=.01f)return;for(int i=0;i<n;i++){int j=i+sem*977;float u=t*vel*(.75f+.5f*azar(j,41))+azar(j,42);u-=std::floor(u);f3 o={azar(j,43)*2-1,azar(j,44)*2-1,azar(j,45)*2-1};std::vector<f3> p;for(int k=0;k<9;k++){float s=u*1.18f-.18f+.18f*k/8.f;s=std::min(1.f,std::max(0.f,s));f3 q=bez(a,b,d,e,s)+o*mx(ab0,ab1,s);q.y+=.25f*ab1*std::sin(s*7+j+t*.8f)*s;p.push_back(q);}linea3(B,c,p,r*.25f,r,col,al*std::sin(PI*u),true);}}
static void mota3(Buf&B,const Cam&c,f3 p,float r,f3 col,float a){float x,y,z;if(a<.01f||!proy(c,p,x,y,z)||z<.1f)return;float R=std::min(40*U(),std::max(1.2f*U(),r/z/c.tv*HT*.5f));mancha(B,x,y,R,col*a,z);}
static const f3 HUMO={.62f,.30f,.055f},AZU={.30f,.55f,.75f};
