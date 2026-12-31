#pragma once
#include "casa.h"
// ================= PLAYA (nivel del mar; Cancún: arena blanca, agua turquesa, hoteles a lo lejos)
struct Playa:Base{ Olla o;
  Playa(){luz.L={-.45f,.80f,-.42f};luz.c={2.7f,2.5f,2.15f};luz.cielo={.42f,.55f,.70f};luz.suelo={.42f,.37f,.29f};luz.cL={.5f,.4f,.7f};luz.contra={.3f,.36f,.4f};luz.lsom=6;luz.pen=11;cerca=.3f;lejos=420;eps=.003f;paso=.88f;pasos=200;psom=26;hayVidrio=true;o.c={0,.655f,0};}
  static vf aren(V3 p){return -3.3f+(fbm(p.x*.22f+3.f,p.z*.22f,3)-.45f)*.9f-sst(3.f,22.f,p.z)*1.6f+(noise(p.x*2.6f,p.z*1.7f)-.5f)*.07f;}
  static vf mar(V3 p){vf q=p.z+vsin(p.x*.05f+1.f)*5.f+vsin(p.x*.13f)*1.6f;float f=T*.55f;vf on=vsin(q*.42f+f*2.f+vsin(p.x*.06f)*1.2f);on=on*on*on;vf cre=vmax(on,0.f)*sst(16.f,30.f,q)*sst(95.f,45.f,q);return -4.55f+cre*.85f+(noise(p.x*.9f+T*.5f,q*1.6f+T)-.5f)*.12f*sst(12.f,20.f,q)+.18f*std::sin(T*.9f);}
  static vf hot(V3 p){V3 q=p-v3(-46.f,-4.f,205.f);vf d=caja(q-v3(0,14.f,0),13.f,14.f,7.f,.3f);d=vmin(d,caja(q-v3(0,29.f,0),9.f,3.f,6.f,.3f));d=vmin(d,caja(q-v3(21.f,11.5f,3.f),6.5f,11.5f,6.f,.3f));d=vmin(d,caja(q-v3(-26.f,7.f,10.f),11.f,7.f,6.f,.3f));d=vmin(d,caja(q-v3(-50.f,10.f,20.f),10.f,10.f,6.f,.3f));return vmin(d,caja(q-v3(34.f,3.5f,14.f),5.f,3.5f,5.f,.3f));}
  vf dd(V3 p,vf&id)const{vf d=(p.y-aren(p))*.8f;id=F(0);cual(d,id,(p.y-mar(p))*.75f,1);cual(d,id,vmax(d,1.f),0);d=vmin((p.y-aren(p))*.8f,(p.y-mar(p))*.75f);id=(p.y-aren(p))*.8f<(p.y-mar(p))*.75f?F(0):F(1);
    {vf h=hot(p);cual(d,id,h,2);}
    {V3 q=p-v3(0,-.16f,0);cual(d,id,caja(q,2.9f,.15f,2.1f,.05f),3);V3 l=v3(vabs(q.x),q.y,vabs(q.z));cual(d,id,cap(l,{2.45f,-.1f,1.65f},{2.75f,-4.2f,1.85f},.14f),3);cual(d,id,vmax(cap(l,{-3.f,-1.1f,1.75f},{3.f,-1.1f,1.75f},.10f),-9.f),3);}
    {V3 q=p-v3(9.5f,-4.f,17.f);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-6.2f,vabs(q.y-6.f)-7.f);if(any(bo<1.f)){vf r=vsqrt(q.x*q.x+q.z*q.z),an=vatan2(q.z,q.x);vf te=(vabs(q.y-(11.8f-r*.62f)+.10f*vabs(vsin(an*40.f+r*2.f)))-.16f)*.7f;te=smax(te,r-5.3f-.25f*vsin(an*23.f),.05f);cual(d,id,te,4);cual(d,id,cap(q,{0,-1.f,0},{0,11.5f,0},.20f),3);}else cual(d,id,vmax(bo,.4f),4);}
    parrilla(p,d,id);o.sol(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-(i<.5f?noise3(p*9.f)*.010f:F(0));}
  vf vidrio(V3 p)const{return o.vid(p);} V3 pasaVidrio(V3 c,V3,V3 n,V3 rd,vf gr,vf fr,vf,vf sp)const{V3 rf=rd-n*(2.f*dot(n,rd));return Olla::pasa(c,n,rd,gr,fr,sp,reflejo(rf)*.7f);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf a=aren(p),h=vmax(mar(p)-a,0.f);V3 ar=rgb(.72f,.64f,.51f)*(.86f+.16f*noise3(p*11.f))*(.9f+.14f*fbm(p.x*.5f,p.z*.5f,3));ar=mix(ar,rgb(.36f,.29f,.21f),sst(-4.15f,-4.5f,p.y)*.8f);Mat m=mate(ar,.85f,.03f);
    {vf z=p.z;V3 c=mix(rgb(.09f,.43f,.42f),rgb(.010f,.29f,.38f),sst(24.f,75.f,z));c=mix(c,rgb(.006f,.085f,.22f),sst(80.f,190.f,z+noise(p.x*.03f,p.z*.06f)*50.f));c=mix(rgb(.36f,.46f,.39f),c,sst(.0f,.55f,h));vf q=p.z+vsin(p.x*.05f+1.f)*5.f+vsin(p.x*.13f)*1.6f;vf on=vsin(q*.42f+T*1.1f+vsin(p.x*.06f)*1.2f);vf es=.8f*sst(.86f,1.12f,on+(fbm(p.x*1.2f,p.z*1.7f+T*.4f,4)-.5f)*.8f)*sst(15.f,28.f,q)*sst(95.f,50.f,q);es=vmax(es,sst(.13f,.03f,h)*sst(.45f,.7f,fbm(p.x*2.f+T*.2f,p.z*2.f,3)+.10f));c=mixc(c,rgb(.88f,.92f,.92f),es);Mat w=mate(c,.16f,.04f);w.rug=.10f+es*.6f;m=elige((id>.5f)&(id<1.5f),w,m);}
    {V3 q=p-v3(-46.f,-4.f,205.f);vi v_=(vabs(fract(q.x*.21f)-.5f)<.44f)&(vabs(fract(q.y*.38f)-.5f)<.24f);m=elige((id>1.5f)&(id<2.5f),mate(sel(v_,rgb(.16f,.22f,.27f),rgb(.66f,.56f,.41f)),.6f,.04f),m);}
    m=elige((id>2.5f)&(id<3.5f),mate(mix(rgb(.30f,.22f,.15f),rgb(.52f,.42f,.31f),fbm(p.x*1.1f,p.z*13.f+p.y*3.f,4))*sst(.006f,.02f,vabs(fract(p.z*.72f+.5f)-.5f)*1.f+(p.y<-.3f?F(1):F(0))),.7f,.04f),m);
    m=elige((id>3.5f)&(id<4.5f),mate(rgb(.34f,.25f,.13f)*(.45f+1.1f*noise(vatan2(p.z-17.f,p.x-9.5f)*60.f,p.y*2.f)),.9f,.02f),m);
    m=elige((id>39.5f)&(id<49.5f),o.mat(p,id,n,rd),m);return elige(id>49.5f,matParr(p,id),m);}
  V3 fondo(V3 r)const{V3 c=mix(rgb(.62f,.86f,1.12f),rgb(.055f,.27f,.80f),sst(-.02f,.55f,r.y));vf k=1.f/vmax(r.y+.12f,.05f);vf n=fbm(r.x*k*1.5f+4.f+T*.01f,r.z*k*1.1f,5);c=mixc(c,rgb(1.35f,1.35f,1.32f),sst(.56f,.74f,n)*sst(.02f,.12f,r.y)*.85f);return sel(r.y<-.001f,rgb(.01f,.10f,.24f),c);}
  V3 reflejo(V3 r)const{return mix(v(luz.suelo),mix(rgb(.7f,.88f,1.05f),rgb(.12f,.35f,.8f),sst(.0f,.7f,r.y)),sst(-.12f,.05f,r.y));}
};
// ================= CATEDRAL DE GUADALAJARA (fotos de Commons: dos torres con agujas de azulejo amarillo, remate curvo, cúpula y Sagrario) · la olla en primer plano sobre una barda
struct Gdl:Base{ Olla o;static constexpr float ZC=78,YB=-7;
  Gdl(){luz.L={-.55f,.62f,-.52f};luz.c={2.8f,2.45f,1.95f};luz.cielo={.36f,.46f,.62f};luz.suelo={.30f,.24f,.18f};luz.cL={.6f,.4f,.6f};luz.contra={.3f,.32f,.35f};luz.lsom=14;luz.pen=13;cerca=.3f;lejos=260;eps=.004f;paso=.82f;pasos=210;psom=30;hayVidrio=true;o.c={0,.655f,0};}
  static vf oct(V3 q){vf a=vabs(q.x),b=vabs(q.z);return vmax(vmax(a,b),(a+b)*.7071f);}
  static vf arcoH(vf x,vf y,float w,float h){return vmax(vabs(x)-w,vmin(y-h,vsqrt(x*x+(y-h)*(y-h))-w));}
  void torre(V3 q,vf&d,vf&id)const{vf bo=caja(q-v3(0,21.f,0),3.2f,22.f,3.2f,0);if(!any(bo<1.f)){cual(d,id,bo+.3f,1);return;}V3 a=v3(vabs(q.x),q.y,vabs(q.z));vf m=vmax(a.x,a.z),n=vmin(a.x,a.z);
    vf x=caja(q-v3(0,6.5f,0),2.35f,6.5f,2.35f,.05f);x=vmin(x,caja(v3(a.x-2.15f,q.y-6.5f,a.z-2.15f),.30f,6.5f,.30f,.03f));x=vmin(x,caja(q-v3(0,13.2f,0),2.75f,.30f,2.75f,.08f));
    vf b=caja(q-v3(0,16.2f,0),2.05f,2.8f,2.05f,.05f);b=smax(b,-vmax(arcoH(n,q.y-14.2f,.58f,2.5f),1.55f-m),.04f);b=vmin(b,caja(v3(a.x-1.90f,q.y-16.2f,a.z-1.90f),.24f,2.8f,.24f,.04f));b=vmin(b,caja(q-v3(0,19.1f,0),2.45f,.24f,2.45f,.08f));
    vf c=vmax(oct(q)-1.62f,vabs(q.y-21.1f)-1.9f);c=smax(c,-vmax(arcoH(n,q.y-19.7f,.42f,1.7f),1.15f-m),.04f);c=vmin(c,caja(q-v3(0,23.0f,0),1.95f,.18f,1.95f,.07f));
    vf pi=cono(v3(a.x-1.95f,q.y,a.z-1.95f),{0,19.2f,0},{0,20.9f,0},.26f,.05f);pi=vmin(pi,cono(v3(a.x-1.55f,q.y,a.z-1.55f),{0,23.1f,0},{0,24.6f,0},.20f,.04f));
    x=vmin(x,vmin(b,vmin(c,pi)));cual(d,id,x,1);
    vf R=1.62f*(1.f-(q.y-23.1f)*(1/13.2f));vf s=vmax(oct(q)-R,vmax(23.1f-q.y,q.y-36.1f))*.93f;{V3 g=v3(n,q.y-24.3f,m);vf ga=vmax(vmax(vabs(g.x)-.62f+vmax(g.y-.2f,0.f)*.62f,vabs(g.y)-1.15f),vabs(g.z-1.40f)-.22f);cual(d,id,vmin(s,ga),2);}
    vf cr=vmin(cap(q,{0,36.f,0},{0,38.1f,0},.10f),cap(q,{-.55f,37.3f,0},{.55f,37.3f,0},.09f));cual(d,id,cr,3);}
  vf dd(V3 p,vf&id)const{vf d=p.y-YB;id=F(0);V3 q=p-v3(0,YB,ZC);vf bo=caja(q-v3(5.f,16.f,14.f),24.f,24.f,17.f,0);
    if(any(bo<2.f)){torre(v3(vabs(q.x)-8.4f,q.y,q.z-1.f),d,id);
      vf x=caja(q-v3(0,6.0f,15.f),9.3f,6.0f,14.3f,.06f);x=smax(x,-vmax(arcoH(vabs(vabs(q.x)-2.35f)-2.35f,q.y,.95f,2.9f),q.z-1.6f),.05f);{V3 e=v3(vabs(vabs(q.x)-2.35f)-2.35f,q.y,q.z);e=v3(e.x,e.y-6.4f,e.z);x=smax(x,-vmax(vsqrt(e.x*e.x+e.y*e.y)-.55f,q.z-1.2f),.04f);}
      {vf k=vabs(vabs(vabs(q.x)-2.35f)-0.f);x=vmin(x,caja(v3(k,q.y-4.f,q.z-.62f),.22f,4.0f,.28f,.04f));x=vmin(x,caja(v3(vabs(q.x)-5.8f,q.y-4.8f,q.z-.62f),.26f,4.8f,.28f,.04f));x=vmin(x,caja(q-v3(0,8.2f,.6f),6.3f,.20f,.45f,.06f));}
      vf rr=vsqrt(q.x*q.x+(q.y-5.6f)*(q.y-5.6f));vf fr=vmax(vmax(rr-7.4f,vabs(q.z-1.2f)-.75f),8.2f-q.y);cual(d,id,vmin(x,fr),1);vf az=vmax(vmax(vabs(rr-7.45f)-.34f,vabs(q.z-1.1f)-1.0f),8.4f-q.y);cual(d,id,az,2);
      {V3 e=q;vf k=clamp(vround(q.x/1.25f),-5.f,5.f);vf xx=q.x-k*1.25f;vf yy=5.6f+vsqrt(vmax(60.8f-k*k*1.5625f,0.f));V3 s=v3(xx,q.y-yy,q.z-1.4f);x=cono(s,{0,-.2f,0},{0,.95f,0},.24f,.08f);x=vmin(x,vmin(cono(q,{0,13.f,1.4f},{0,15.4f,1.4f},.75f,.45f),len(q-v3(0,15.8f,1.4f))-.42f));cual(d,id,x*.9f,1);(void)e;}
      {V3 s=q-v3(12.8f,0,17.f);vf y=vmax(oct(s)-3.1f,vabs(q.y-12.f)-3.2f);y=smax(y,-vmax(arcoH(vmin(vabs(s.x),vabs(s.z)),q.y-10.8f,.62f,1.8f),2.6f-vmax(vabs(s.x),vabs(s.z))),.05f);y=vmin(y,vmax(oct(s)-3.5f,vabs(q.y-15.2f)-.22f));y=vmin(y,vmax(elip(s-v3(0,15.3f,0),3.05f,3.9f,3.05f),15.2f-q.y));y=vmin(y,vmin(disco(s-v3(0,19.8f,0),.75f,.9f,.05f),cono(s,{0,20.6f,0},{0,22.4f,0},.62f,.06f)));cual(d,id,y*.9f,5);
       V3 g=q-v3(16.6f,0,9.f);x=caja(g-v3(0,4.4f,4.5f),5.3f,4.4f,7.f,.06f);x=vmin(x,cap(v3(vabs(vabs(g.x)-2.3f)-.95f,q.y,g.z+3.2f),{0,.3f,0},{0,5.9f,0},.40f));x=vmin(x,caja(g-v3(0,6.4f,-2.8f),4.2f,.40f,1.1f,.06f));x=vmin(x,caja(g-v3(0,.2f,-3.0f),4.6f,.25f,1.6f,.04f));cual(d,id,x,1);cual(d,id,vmax(vmax(vabs(g.x)*.42f+(q.y-6.8f)*.9f-1.75f,6.8f-q.y),vabs(g.z+2.8f)-1.1f),2);}
    }else cual(d,id,vmax(bo,.8f),1);
    {V3 e=v3(p.x+18.5f,p.y-YB,p.z-60.f);vf k=clamp(vround(e.z/9.f),-1.f,1.f);V3 g=v3(e.x+k*1.5f,e.y-4.6f,e.z-k*9.f);vf a=elip(g,3.4f,2.9f,3.4f)-(noise3(g*1.3f)-.4f)*1.4f;cual(d,id,a*.6f,6);cual(d,id,cap(g,{0,-5.f,0},{0,-1.f,0},.35f),7);}
    {V3 q2=p-v3(0,-.32f,.1f);cual(d,id,caja(q2,14.f,.31f,2.2f,.09f),8);cual(d,id,caja(q2-v3(0,-4.f,.2f),13.f,4.f,1.6f,.05f),8);}
    parrilla(p,d,id);o.sol(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{return o.vid(p);} V3 pasaVidrio(V3 c,V3,V3 n,V3 rd,vf gr,vf fr,vf,vf sp)const{V3 rf=rd-n*(2.f*dot(n,rd));return Olla::pasa(c,n,rd,gr,fr,sp,reflejo(rf)*.7f);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);V3 q=p-v3(0,YB,ZC);vf X=p.x*.42f,Z=p.z*.42f;vf e=vmax(vabs(fract(X)-.5f),vabs(fract(Z)-.5f));V3 pi=mix(rgb(.40f,.31f,.24f),rgb(.52f,.43f,.34f),h2f(hashi(toi(vfloor(X))+90,toi(vfloor(Z))+90)));Mat m=mate(pi*(1.f-.35f*sst(.46f,.49f,e)),.8f,.04f);
    {vf u=q.x+q.z,w=q.y*1.6f;vf fi=vfloor(w);vf bx=u*.8f+fi*.5f;vf j=vmax(vabs(fract(w)-.5f),vabs(fract(bx)-.5f)-.02f);V3 c=mix(rgb(.40f,.31f,.23f),rgb(.60f,.49f,.37f),h2f(hashi(toi(vfloor(bx))+300,toi(fi)+40))*.6f+fbm(p.x*.5f,p.y*.5f,3)*.5f);c=c*(1.f-.28f*sst(.43f,.49f,j));vi pu=(vabs(q.x)<8.f)&(q.z>1.05f)&(q.z<2.6f)&(q.y<4.0f)&(n.z<-.5f);c=sel(pu,rgb(.085f,.045f,.024f),c);m=elige((id>.5f)&(id<1.5f)|((id>4.5f)&(id<5.5f)&(q.y<15.3f)),mate(c,.85f,.03f),m);
     vf an=vatan2(q.z-17.f,q.x-12.8f);V3 cu=mix(rgb(.52f,.36f,.17f),rgb(.40f,.24f,.12f),sst(.80f,.95f,vabs(vcos(an*4.f))));m=elige((id>4.5f)&(id<5.5f)&(q.y>15.3f),mate(cu,.5f,.05f),m);}
    {vf w=fract(q.y*1.15f),tx=vabs(q.x)-8.4f,tz=q.z-1.f;vf a=vatan2(tz,tx);vf ar=vabs(fract(a*(8/(2*PI))+.5f)-.5f);V3 c=mix(rgb(.88f,.52f,.045f),rgb(.62f,.30f,.035f),sst(.35f,.5f,vabs(w-.5f))*.7f);c=mix(c,rgb(.42f,.25f,.09f),sst(.40f,.47f,ar)*(q.y>25.6f?F(1):F(0)));c=c*(.85f+.25f*noise(q.x*3.f,q.y*3.f));m=elige((id>1.5f)&(id<2.5f),mate(c,.26f,.06f),m);}
    m=elige((id>2.5f)&(id<3.5f),mate(rgb(.05f,.05f,.05f),.5f,.05f),m);m=elige((id>5.5f)&(id<6.5f),mate(mix(rgb(.020f,.055f,.014f),rgb(.09f,.17f,.035f),noise3(p*1.6f)),.7f,.04f,.2f),m);m=elige((id>6.5f)&(id<7.5f),mate(rgb(.12f,.08f,.05f),.8f,.03f),m);
    {V3 c=mix(rgb(.33f,.26f,.19f),rgb(.55f,.46f,.35f),gran(p*1.7f))*(.82f+.3f*noise3(p*17.f));c=c*(.55f+.45f*sst(.010f,.035f,vabs(fract(p.x*.22f+.5f)-.5f)));m=elige((id>7.5f)&(id<8.5f),mate(c,.8f,.04f),m);}
    m=elige((id>39.5f)&(id<49.5f),o.mat(p,id,n,rd),m);return elige(id>49.5f,matParr(p,id),m);}
  V3 fondo(V3 r)const{V3 c=mix(rgb(.98f,.90f,.86f),rgb(.10f,.36f,.80f),sst(-.02f,.50f,r.y));vf k=1.f/vmax(r.y+.15f,.05f);vf n=fbm(r.x*k*1.1f+1.f+T*.01f,r.z*k*.7f,5);return mixc(c,rgb(1.30f,1.22f,1.18f),sst(.50f,.76f,n)*.75f);}
  V3 reflejo(V3 r)const{return mix(v(luz.suelo),mix(rgb(.95f,.92f,.9f),rgb(.20f,.42f,.8f),sst(.0f,.7f,r.y)),sst(-.12f,.08f,r.y));}
};
// ================= MESA: olla de barro con frijoles y dos huevos partidos (los mismos minutos: abajo ya cuajó, en lo alto todavía no)
struct Mesa:Base{ float cu=0; // cu: cuánto se abren los huevos
  static constexpr float PX=5.6f;
  Mesa(){luz.L={-.55f,.72f,-.40f};luz.c={2.3f,2.0f,1.6f};luz.cielo={.22f,.25f,.30f};luz.suelo={.11f,.085f,.06f};luz.cL={.6f,.35f,.7f};luz.contra={.35f,.38f,.42f};luz.lsom=4;luz.pen=8;luz.grosor=.16f;cerca=.2f;lejos=60;eps=.0022f;paso=.86f;pasos=180;psom=26;}
  static vf rad(vf y){vf t=(y-1.15f)*(1/1.35f);return 1.42f+.62f*vsqrt(vmax(1.f-t*t,0.f))-.0f*y;}
  static vf barro(V3 p){vf r=vsqrt(p.x*p.x+p.z*p.z);vf d=elip(p-v3(0,1.20f,0),2.02f,1.55f,2.02f);d=smax(d,p.y-2.30f,.06f);d=smin(d,vmax(vabs(r-1.66f)-.13f,vabs(p.y-2.42f)-.20f)-.02f,.14f);d=smax(d,-p.y,.05f);d=smax(d,-elip(p-v3(0,1.35f,0),1.86f,1.45f,1.86f),.03f);d=smax(d,-vmax(r-1.52f,1.9f-p.y),.03f);V3 a=v3(vabs(p.x)-2.02f,p.y-1.95f,p.z);vf k=vsqrt(a.x*a.x+a.y*a.y)-.30f;return smin(d,vsqrt(k*k+p.z*p.z)-.105f,.07f);}
  static f3 fri(int i){float a=i*2.39996f,R=1.42f*std::sqrt((i+.5f)/46);return{R*std::cos(a)+.03f*std::sin(T*1.7f+i),1.885f+.045f*std::sin(T*4.1f+i*1.9f),R*std::sin(a)+.03f*std::cos(T*1.3f+i)};}
  static vf huevo(V3 q){vf k=1.f-.13f*clamp(q.x,-1.f,1.f);return elip(v3(q.x,q.y*1.f,q.z)*1.f,1.02f,.76f,.76f)*(.9f)+(1.f-k)*.35f;} // punta hacia +x
  vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);
    {vf bo=vmax(vsqrt(p.x*p.x+p.z*p.z)-2.6f,p.y-3.f);if(any(bo<.4f)){cual(d,id,barro(p)*.9f,1);vf r=vsqrt(p.x*p.x+p.z*p.z);if(any((r<1.7f)&(p.y>1.4f)&(p.y<2.5f))){vf ol=(noise(p.x*2.6f+T*1.3f,p.z*2.6f-T)-.5f)*.12f+(noise(p.x*6.f-T*2.f,p.z*6.f+T*1.6f)-.5f)*.07f;cual(d,id,vmax(p.y-1.92f-ol,r-1.62f)*.75f,2);vf b=F(9);for(int i=0;i<46;i++){V3 q=p-v(fri(i));vf l=len(q)-.21f;if(!any(l<vmin(b,d)))continue;q=rz(ry(q,i*1.7f),.25f*std::sin(T*2.f+i));q.z=q.z+q.x*q.x*1.1f-.02f;b=vmin(b,elip(q,.175f,.098f,.108f)*.8f);}cual(d,id,b,3);
        for(int i=0;i<12;i++){float v_=.8f+.7f*azar(i,51),f=T*v_+azar(i,52)*7;int k=(int)f;f-=k;float a=azar(k*13+i,53)*6.283f,R=1.35f*std::sqrt(azar(k*7+i,54));cual(d,id,len(p-v3(R*std::cos(a),1.90f,R*std::sin(a)))-.15f*std::sin(PI*f),4);}
        for(int i=0;i<2;i++){f3 h={.35f-.9f*i,2.0f+.03f*std::sin(T*3+i),-.35f+.75f*i};V3 q=ry(p-v(h),.6f+1.9f*i);cual(d,id,vmax(elip(q,.42f,.035f,.15f+.0f*i),-(vabs(q.z)-9.f))-.012f,5);}}}else cual(d,id,bo+.05f,1);}
    {V3 q=p-v3(PX,0,-.2f);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-2.75f,vabs(q.y-.6f)-1.3f);if(any(bo<.3f)){vf r=vsqrt(q.x*q.x+q.z*q.z);vf pl=vabs(q.y-.10f-.24f*sst(1.55f,2.6f,r))-.045f;pl=vmax(pl*.9f,r-2.6f)-.02f;cual(d,id,pl,6);
        for(int i=0;i<2;i++){float sx=i?1.12f:-1.12f;V3 e=q-v3(sx,.56f,-.12f);e=ry(e,i?-1.35f:-1.75f);e=rz(e,0);e=rx(e,0);V3 k=e;vf hu=huevo(k);vf co=smax(hu,q.y-.60f-.0f,.025f);V3 y=k-v3(-.12f,.02f,0);vf ye=len(y)-.44f;vf fl=vmax(ye,q.y-(i?.565f:.612f));if(i){fl=smin(vmax(ye-.02f,q.y-.590f),vmin(elip(q-v3(sx+.02f,.602f,-.62f),.15f,.040f,.34f),elip(q-v3(sx+.05f,.595f,-.88f),.12f,.055f,.13f)),.09f);}vf ho=smax(co,-(ye-.0f-(i?.02f:0.f)),.02f);cual(d,id,ho,10+i);cual(d,id,fl,12+i);}
      }else cual(d,id,bo+.05f,6);}
    {V3 q=p-v3(2.95f,.0f,2.3f);cual(d,id,caja(rz(q-v3(0,.10f,0),.0f),.9f,.10f,.7f,.04f),7);} // servilleta doblada
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-((i>.5f)&(i<1.5f)?noise3(p*13.f)*.008f:F(0));}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;Mat m=mate(madera(p*.8f)*1.25f,.42f,.05f);vf r=vsqrt(p.x*p.x+p.z*p.z);
    {V3 c=mix(rgb(.34f,.115f,.045f),rgb(.50f,.20f,.085f),gran(p*1.6f));c=mixc(c,rgb(.035f,.022f,.018f),sst(.95f,.1f,p.y+.35f*fbm(p.x*2.f,p.z*2.f+p.y,3))*.85f);vf an=vatan2(p.z,p.x);vf gr=vabs(p.y-2.02f-.055f*vsin(an*16.f));c=mixc(c,rgb(.70f,.58f,.42f),sst(.030f,.018f,gr)*(r>1.4f?F(1):F(0))*.8f);Mat b=mate(c,.30f,.05f);b.rug=.26f+.35f*sst(1.0f,.2f,p.y);m=elige((id>.5f)&(id<1.5f),b,m);}
    m=elige((id>1.5f)&(id<2.5f),mate(rgb(.155f,.050f,.018f)*(.75f+.6f*noise(p.x*3.f,p.z*3.f)),.045f,.06f,.35f),m);
    {vf s=sst(.56f,.66f,noise3(p*11.f)*.6f+noise3(p*23.f)*.4f);m=elige((id>2.5f)&(id<3.5f),mate(mix(rgb(.46f,.235f,.135f),rgb(.20f,.070f,.040f),s),.24f,.05f,.2f),m);}
    {vf nv=sat(-dot(n,rd));Mat b=mate(rgb(.20f,.085f,.045f),.08f,.08f);b.emi=bor(nv,2.f)*.5f;b.ce=rgb(.8f,.6f,.45f);m=elige((id>3.5f)&(id<4.5f),b,m);}
    m=elige((id>4.5f)&(id<5.5f),mate(rgb(.045f,.115f,.022f),.45f,.05f,.4f),m);{V3 q=p-v3(PX,0,-.2f);vf rr=vsqrt(q.x*q.x+q.z*q.z);V3 c=mix(rgb(.72f,.70f,.64f),rgb(.035f,.12f,.36f),sst(.045f,.025f,vabs(rr-2.38f))+sst(.03f,.015f,vabs(rr-2.20f)));m=elige((id>5.5f)&(id<6.5f),mate(c,.14f,.05f),m);}
    m=elige((id>6.5f)&(id<7.5f),mate(mix(rgb(.62f,.56f,.45f),rgb(.45f,.06f,.05f),sst(.32f,.36f,vabs(fract(p.x*1.6f)-.5f))),.9f,.03f),m);
    V3 bl=rgb(.86f,.84f,.78f);{Mat a=mate(bl*(.96f+.05f*noise3(p*8.f)),.32f,.045f,.35f);Mat b=mate(mix(bl,rgb(.74f,.75f,.70f),sst(.75f,.45f,len(p-v3(PX+1.12f,.6f,-.3f)))*.7f),.16f,.05f,.5f);m=elige((id>9.5f)&(id<10.5f),a,m);m=elige((id>10.5f)&(id<11.5f),b,m);}
    {vf g=noise3(p*24.f)*.5f+noise3(p*11.f)*.5f;Mat a=mate(mix(rgb(.80f,.56f,.14f),rgb(.92f,.72f,.28f),g),.85f,.03f,.15f);Mat b=mate(mix(rgb(.88f,.27f,.010f),rgb(.95f,.40f,.02f),noise3(p*3.f)),.07f,.06f,.35f);m=elige((id>11.5f)&(id<12.5f),a,m);m=elige(id>12.5f,b,m);}
    return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f,r.y*3.f,3);return mix(rgb(.10f,.062f,.035f),rgb(.36f,.27f,.16f),sst(-.1f,.5f,r.y+n*.2f));}
  V3 reflejo(V3 r)const{vf a=vatan2(r.x,-r.z);vf ve=sst(.65f,.45f,vabs(a+.80f))*sst(.20f,.36f,r.y)*sst(.97f,.88f,r.y);vf cr=sst(.02f,.05f,vabs(a+.80f))*sst(.02f,.05f,vabs(r.y-.62f));return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(2.7f,2.6f,2.4f)*(ve*cr);}
};
// ================= CIMA DEL EVEREST: nieve, banderas de oración y, abajo, Lhotse y Makalu (relieve real)
struct Cima:Base{ Olla o;float no=0; // no: anochece
  Cima(){luz.L={-.62f,.50f,-.30f};luz.c={2.9f,2.7f,2.4f};luz.cielo={.26f,.38f,.62f};luz.suelo={.36f,.42f,.55f};luz.cL={.6f,.4f,.7f};luz.contra={.35f,.42f,.55f};luz.lsom=7;luz.pen=12;luz.grosor=.5f;cerca=.3f;lejos=70;eps=.003f;paso=.85f;pasos=200;psom=30;hayVidrio=true;o.c={0,.655f,0};}
  static vf nieve(V3 p){vf r=vsqrt(p.x*p.x*.55f+(p.z+1.f)*(p.z+1.f));vf h=-.02f-sst(2.2f,14.f,r)*5.5f+(fbm(p.x*.7f+2.f,p.z*.7f,4)-.45f)*sst(1.6f,3.6f,r)*1.1f;vf sa=noise(p.x*1.1f+p.z*.5f,p.z*5.f+noise(p.x*2.f,p.z)*2.f);return h+sa*.05f*sst(1.7f,2.4f,r);}
  struct Ban{f3 a,b;float co;};
  static f3 cu(int l,float u){static const f3 P[3][2]={{{-3.4f,4.9f,2.6f},{-9.5f,.2f,-1.6f}},{{-3.4f,4.9f,2.6f},{5.6f,.3f,6.0f}},{{-3.4f,4.7f,2.6f},{-7.f,-.6f,7.f}}};f3 a=P[l][0],b=P[l][1];f3 m=mx(a,b,u);m.y-=1.5f*u*(1-u)*(1+.10f*std::sin(T*2.1f+l));m.x+=.10f*std::sin(T*3.3f+u*7+l)*4*u*(1-u);return m;}
  vf band(V3 p,vf&id,vf d)const{vf bo=caja(p-v3(-2.f,2.4f,2.6f),8.6f,3.4f,5.6f,0);if(!any(bo<d))return d;for(int l=0;l<3;l++){const int N=l==1?9:7;for(int i=0;i<N;i++){float u=(i+.7f)/(N+.4f);f3 a=cu(l,u-.45f/N),b=cu(l,u+.45f/N),m=(a+b)*.5f,e=b-a;float L=std::sqrt(dot(e,e));vf cz=len(p-v(m)+v3(0,.35f,0))-L*.5f-.75f;if(!any(cz<d))continue;f3 X=e*(1/L),Z=nrm(cruz(X,f3{0,1,0}));f3 Y=cruz(Z,X);if(Y.y<0)Y=Y*-1.f;V3 q=p-v(m);vf x=q.x*X.x+q.y*X.y+q.z*X.z,y=q.x*Y.x+q.y*Y.y+q.z*Y.z,z=q.x*Z.x+q.y*Z.y+q.z*Z.z;vf ba=sat(-y*1.1f);z=z+(vsin(x*4.2f+y*2.f-T*9.f-i*1.3f)*.10f+.38f*(1.f+.25f*std::sin(T*4+i)))*ba;float w=L*.40f;vf f=vmax(vmax(vabs(x)-w,vabs(y+.42f)-.42f),vabs(z)-.012f)*.6f;id=f<d?F(70+(i+l*2)%5):id;d=vmin(d,f);vf cc=cap(p,a,b,.018f);id=cc<d?F(75):id;d=vmin(d,cc);}}return d;}
  vf dd(V3 p,vf&id)const{vf d=(p.y-nieve(p))*.75f;id=F(0);cual(d,id,cap(p,{-3.4f,-1.f,2.6f},{-3.4f,5.2f,2.6f},.055f),76);d=band(p,id,d);parrilla(p,d,id);o.sol(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-(i<.5f?(noise3(p*7.f)*.018f+noise3(p*19.f)*.006f)*(1-.6f*no):F(0));}
  vf vidrio(V3 p)const{return o.vid(p);} V3 pasaVidrio(V3 c,V3,V3 n,V3 rd,vf gr,vf fr,vf,vf sp)const{V3 rf=rd-n*(2.f*dot(n,rd));return Olla::pasa(c,n,rd,gr,fr,sp*(1-.8f*no),reflejo(rf)*.7f);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf r=vsqrt(p.x*p.x*.8f+p.z*p.z);V3 c=rgb(.80f,.83f,.88f)*(.94f+.08f*noise3(p*5.f));Mat m=mate(c,.55f,.05f,.30f);(void)r;
    static const float K[5][3]={{.025f,.10f,.50f},{.80f,.80f,.76f},{.62f,.035f,.030f},{.03f,.33f,.10f},{.85f,.55f,.03f}};for(int i=0;i<5;i++){vf t=noise(p.x*9.f+p.z*5.f,p.y*24.f);V3 k=rgb(K[i][0],K[i][1],K[i][2]);k=mixc(k,k*rgb(.35f,.35f,.4f),sst(.55f,.62f,t)*.8f);m=elige((id>69.5f+i)&(id<70.5f+i),mate(k,.8f,.03f,.5f),m);}
    m=elige(id>74.5f,mate(rgb(.20f,.18f,.16f),.5f,.1f),m);m=elige((id>39.5f)&(id<49.5f),o.mat(p,id,n,rd),m);return elige((id>49.5f)&(id<69.f),matParr(p,id),m);}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z)*(180/PI),e=vatan2(r.y,vsqrt(r.x*r.x+r.z*r.z))*(180/PI);vf w=(22.f-e)*(1/64.f);V3 c=CI.en((a+30.f)*(1/75.f),w)*1.35f;if(no>0){V3 q=mix(rgb(1.05f,.50f,.24f),rgb(.030f,.045f,.15f),sst(-3.f,17.f,e));vf ci=c.z>c.x*1.18f?F(1):F(0);(void)ci;vf cielo=sst(-6.f,-1.f,e);V3 g=c*rgb(.20f,.20f,.34f);V3 k=mix(g,q,cielo*sst(.0f,1.f,F(1)));vf es=vpow(noise(a*15.f,e*15.f),95.f)*sst(6.f,16.f,e)*(70.f*no*no);k=k+rgb(1,1,1)*es;c=mix(c,k,F(no));}return c;}
  V3 reflejo(V3 r)const{V3 c=mix(rgb(.62f,.68f,.78f),rgb(.10f,.22f,.55f),sst(-.05f,.6f,r.y));return c*(1-.75f*no);}
};
