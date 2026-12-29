#pragma once
#include "nariz.h"
#include "cocina.h"
// ---- ESCUELA de New London antes de 1937 (1 = 1 m; ref. foto de la época: auditorio al centro con arco, alas de un piso con techo a cuatro aguas)
struct Escuela:Base{ 
  Escuela(){luz.L={-.55f,.55f,-.62f};luz.c={2.9f,2.5f,1.9f};luz.cielo={.36f,.42f,.50f};luz.suelo={.20f,.16f,.11f};luz.cL={.6f,.4f,.6f};luz.contra={.2f,.22f,.25f};luz.lsom=26;luz.pen=11;luz.niebla=.0035f;cerca=.5f;lejos=420;eps=.018f;paso=.85f;pasos=190;psom=30;}
  static vf techo(V3 q,float a,float c,float al){vf x=vabs(q.x)-a,z=vabs(q.z)-c;return vmax(vmax(x,z)*al*.86f+q.y*.86f,-q.y);} // cuatro aguas: base en y=0
  static vf auto_(V3 q){vf d=caja(q-v3(-.55f,1.15f,0),1.02f,.55f,.62f,.24f);d=smin(d,caja(q-v3(-1.35f,.85f,0),.62f,.32f,.55f,.25f),.20f);d=smin(d,caja(q-v3(1.0f,.93f,0),.86f,.30f,.36f,.14f),.08f);d=vmin(d,smin(caja(q-v3(1.86f,.84f,0),.07f,.42f,.24f,.06f),caja(q-v3(0,.50f,0),1.75f,.12f,.45f,.05f),.03f));d=vmin(d,len(v3(q.x-1.62f,q.y-.98f,vabs(q.z)-.50f))-.13f);V3 a=v3(vabs(q.x),q.y,vabs(q.z));vf ru=disco(yz(a-v3(1.32f,.36f,.72f)),.36f,.10f,.04f);vf gu=smax(disco(yz(a-v3(1.32f,.42f,.72f)),.52f,.17f,.08f),-(a.y-.40f),.05f);d=smin(d,gu,.03f);d=vmin(d,caja(a-v3(0,.36f,.76f),1.1f,.04f,.14f,.03f));return vmin(d,ru);}
  static constexpr int NA=3;
  static V3 la(V3 p,int i){static const f3 A[3]={{14.5f,0,-6.5f},{4.0f,0,-9.f},{-9.5f,0,-12.f}};static const float g[3]={.35f,-.12f,.12f};return ry(p-v(A[i]),g[i]);}
  vf dd(V3 p,vf&id)const{vf d=p.y+.0f;id=F(0);
    {V3 q=p-v3(0,0,16.f);vf cu=vmax(vmax(vabs(q.x)-7.2f,vabs(q.z)-16.f),q.y-8.2f);vf hg=vmax((vabs(q.x)*.50f+q.y-11.8f)*.89f,vabs(q.z)-15.8f);hg=vmax(vmax(hg,8.0f-q.y),vabs(q.x)-7.2f);vf w=vmin(cu,hg);
      V3 e=p-v3(0,3.1f,0);vf ar=vsqrt(e.x*e.x+vmax(e.y,0.f)*vmax(e.y,0.f))-2.25f;w=smax(w,-vmax(ar,vabs(p.z)-1.0f),.05f);cual(d,id,w,1); // arco de entrada
      vf bo=vmax(vabs(ar-.22f)-.20f,vabs(p.z)-.14f);bo=vmax(bo,-p.y);cual(d,id,bo,4);
      vf te=vmax(vabs((vabs(q.x)*.50f+q.y-12.05f)*.89f)-.16f,vmax(vabs(q.z)-16.3f,vabs(q.x)-7.7f));cual(d,id,te,2);cual(d,id,caja(p-v3(0,.2f,-1.4f),3.4f,.2f,1.6f,.04f),4);cual(d,id,caja(p-v3(0,1.6f,.85f),1.5f,1.7f,.08f,.02f),5);}
    {V3 q=v3(vabs(p.x)-24.f,p.y,p.z-10.f);vf w=vmax(vmax(vabs(q.x)-17.f,vabs(q.z)-7.f),q.y-4.6f);vf vx=vabs(fract((q.x+17.f)/2.0f)-.5f)*2.f;vf hv=vmax(vmax(vx-.72f,vabs(q.y-2.55f)-1.15f),q.z+6.75f);w=vmax(w,-vmax(hv,-(q.z+7.4f)));cual(d,id,w,1);cual(d,id,techo(q-v3(0,4.6f,0),17.8f,7.8f,.50f),2);cual(d,id,vmin(caja(q-v3(0,4.55f,0),17.9f,.10f,7.9f,.03f),caja(q-v3(0,1.32f,-7.05f),17.f,.07f,.10f,.02f)),4);}
    {vf bo=vmax(vabs(p.y-1.f)-1.4f,vabs(p.z+14.f)-7.f);if(any(bo<.5f))for(int i=0;i<NA;i++){V3 q=la(p,i);vf b2=len(q-v3(0,.8f,0))-2.6f;if(!any(b2<d))continue;cual(d,id,auto_(q),6+i);}else cual(d,id,vmax(bo,.4f),6);}
    {V3 q=v3(vabs(p.x)-10.5f,p.y-.75f,p.z-1.2f);vf ar=elip(q,1.6f,1.0f,1.0f)-(noise3(p*2.6f)-.5f)*.5f;cual(d,id,ar*.8f,9);q=v3(p.x-24.f*sel(p.x>0.f,v3(1,1,1),v3(-1,-1,-1)).x,p.y-.3f,p.z-2.2f);cual(d,id,(elip(q,14.f,.75f,.7f)-(noise3(p*2.2f)-.5f)*.55f)*.7f,9);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;vf g=gran(p*.5f),f=noise3(p*5.f);V3 s=mix(rgb(.40f,.29f,.17f),rgb(.54f,.42f,.27f),g)*(.85f+.25f*f);s=mix(s,mix(rgb(.12f,.17f,.05f),rgb(.27f,.28f,.09f),f),sst(-3.5f,-2.f,p.z+g*2.f)*(1.f-sst(2.6f,2.2f,vabs(p.x))));Mat m=mate(s,.9f,.03f);
    V3 pa=mix(rgb(.56f,.48f,.35f),rgb(.68f,.60f,.46f),gran(p*.9f));pa=pa*(.92f+.10f*noise(p.x*14.f+p.z*14.f,p.y*14.f));m=elige((id>.5f)&(id<1.5f),mate(pa,.8f,.04f),m);
    vi in=(id>.5f)&(id<1.5f)&(vabs(p.x)>7.5f)&(p.z>3.10f)&(p.z<3.6f)&(p.y<3.8f)&(p.y>1.3f);vf vx=fract((vabs(p.x)-24.f+17.f)/2.0f)-.5f;vf ba=vmin(vabs(vx)*2.f,vmin(vabs(vabs(vx)*2.f-.38f),vabs(p.y-2.6f)));m=elige(in,elige(ba<.045f,mate(rgb(.62f,.58f,.48f),.6f,.04f),mate(rgb(.030f,.040f,.050f),.10f,.06f)),m);
    {vf fi=fract(p.x*2.2f*sst(.0f,.2f,vabs(n.z)-vabs(n.x))+p.z*2.2f*sst(.0f,.2f,vabs(n.x)-vabs(n.z)));V3 t=mix(rgb(.24f,.095f,.050f),rgb(.38f,.165f,.090f),noise3(p*3.f))*(.65f+.5f*sst(.0f,.5f,vabs(fi-.5f)*2.f));m=elige((id>1.5f)&(id<2.5f),mate(t,.8f,.04f),m);}
    m=elige((id>3.5f)&(id<4.5f),mate(rgb(.62f,.58f,.49f)*(.9f+.15f*f),.7f,.04f),m);m=elige((id>4.5f)&(id<5.5f),mate(rgb(.10f,.055f,.03f),.4f,.05f),m);
    for(int i=0;i<NA;i++){V3 q=la(p,i);static const f3 C[3]={{.36f,.35f,.30f},{.022f,.024f,.030f},{.035f,.045f,.060f}};V3 a=v(C[i]);V3 az_=v3(vabs(q.x),q.y,vabs(q.z));vf ru=len(v3(az_.x-1.32f,q.y-.36f,F(0)))-.36f;vi vi_=(q.y>1.18f)&(q.y<1.55f)&(((vabs(vabs(q.x+.55f)-.42f)<.36f)&(az_.z>.45f))|((q.x>.30f)&(az_.z<.46f)&(q.x<.55f)));a=sel(vi_,rgb(.012f,.015f,.018f),a);Mat M=mate(a,.18f,.06f);M=elige((ru<.02f)&(az_.z>.60f),mate(sel(ru<-.20f,rgb(.4f,.4f,.38f),rgb(.02f,.02f,.02f)),.6f,.04f),M);m=elige((id>5.5f+i)&(id<6.5f+i),M,m);}
    m=elige(id>8.5f,mate(mix(rgb(.035f,.07f,.020f),rgb(.12f,.18f,.05f),noise3(p*6.f)),.8f,.04f,.2f),m);return m;}
  V3 fondo(V3 r)const{vf y=vmax(r.y,.02f);vf n=fbm(r.x/y*.35f+2.f,r.z/y*.35f+T*.02f,5);V3 c=mix(rgb(.95f,.86f,.70f),rgb(.30f,.48f,.72f),sst(-.02f,.55f,r.y));c=mixc(c,rgb(1.25f,1.18f,1.05f),sst(.50f,.72f,n)*.75f*sst(.02f,.15f,r.y));vf ar=.035f+.035f*fbm(r.x*30.f,F(3.f),3);return mix(rgb(.10f,.13f,.07f),c,sst(-.004f,.004f,r.y-ar));}
};
// ---- BAJO EL EDIFICIO: espacio cerrado con pilares, tierra, vigas y un tubo con una unión que fuga (1 = 1 dm)
struct Sotano:Base{
  Sotano(){luz.L={-.35f,.45f,-.80f};luz.c={2.6f,2.3f,1.8f};luz.cielo={.085f,.095f,.115f};luz.suelo={.040f,.034f,.028f};luz.cL={.7f,.2f,.7f};luz.contra={.25f,.32f,.42f};luz.lsom=9;luz.pen=7;luz.niebla=.018f;cerca=.3f;lejos=110;eps=.006f;paso=.85f;pasos=170;psom=64;}
  vf dd(V3 p,vf&id)const{vf d=(p.y-(fbm(p.x*.28f,p.z*.28f,4)-.5f)*1.6f)*.8f;id=F(0);cual(d,id,13.f-p.y,1);{vf x=fract(p.x/6.f+.5f)*6.f-3.f;cual(d,id,caja(v3(x,p.y-12.3f,F(0)),.5f,1.0f,1,.05f),2);}
    {vf cx=clamp(vround((p.x-7.f)/16.f),-2.f,2.f),cz=clamp(vround((p.z-9.f)/15.f),0.f,4.f);V3 q=v3(p.x-7.f-cx*16.f,p.y-6.f,p.z-9.f-cz*15.f);cual(d,id,caja(q,1.5f,6.5f,1.5f,.12f),1);cual(d,id,caja(q-v3(0,-5.4f,0),2.2f,.9f,2.2f,.12f),1);}
    {V3 q=p-v3(0,8.4f,3.2f);vf r=vsqrt(q.y*q.y+q.z*q.z);vf t=r-.52f;t=vmin(t,disco(xy(q),.74f,.62f,.08f));t=vmin(t,disco(xy(q-v3(.0f,0,0)),.80f,.10f,.05f));cual(d,id,t,3);vf x=fract(q.x/9.f)*9.f-4.5f;vf c=vmin(vmax(vabs(r-.58f)-.05f,vabs(x)-.16f),caja(v3(x,q.y-2.3f,q.z),.05f,1.8f,.05f,.02f));cual(d,id,c,4);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;(void)n;V3 s=mix(rgb(.20f,.115f,.060f),rgb(.36f,.235f,.135f),gran(p*.8f))*(.7f+.55f*noise3(p*5.f));Mat m=mate(s,.95f,.03f);V3 c=mix(rgb(.30f,.28f,.24f),rgb(.44f,.41f,.36f),gran(p*.7f))*(.8f+.3f*noise3(p*6.f));m=elige((id>.5f)&(id<1.5f),mate(c,.9f,.04f),m);m=elige((id>1.5f)&(id<2.5f),mate(c*rgb(.8f,.75f,.7f),.8f,.04f),m);vf ox=sst(.25f,.85f,gran(p*1.4f));m=elige((id>2.5f)&(id<3.5f),mate(mix(rgb(.24f,.24f,.25f),rgb(.48f,.19f,.07f),ox*.85f),.5f,.14f),m);m=elige(id>3.5f,mate(rgb(.2f,.18f,.16f),.5f,.3f),m);return m;}
  V3 fondo(V3)const{return rgb(.006f,.007f,.009f);}
};
// ---- LIJADORA eléctrica de banda sobre el banco del taller (1 = 10 cm)
struct Lija:Base{ float on=0,ch=0;
  Lija(){luz.L={-.50f,.80f,-.45f};luz.c={2.4f,2.05f,1.55f};luz.cielo={.15f,.17f,.21f};luz.suelo={.10f,.075f,.05f};luz.cL={.7f,.35f,.6f};luz.contra={.45f,.5f,.6f};luz.lsom=3.4f;cerca=.2f;lejos=40;eps=.002f;paso=.85f;pasos=170;psom=26;}
  static constexpr f3 SW{1.05f,1.60f,-.0f};
  static vf man(V3 q,f3 c,float a,float b,float r){V3 e=q-v(c);vf x=vabs(e.x)-a+.22f,y=vabs(e.y)-b+.22f;vf X=vmax(x,0.f),Y=vmax(y,0.f);vf k=vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-.22f;return vsqrt(k*k+e.z*e.z)-r;}
  vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,7.5f-p.z,1);cual(d,id,caja(p-v3(-.6f,.14f,.2f),3.6f,.14f,.95f,.03f),2);V3 q=p-v3(-.2f,.28f,0);vf bo=len(q-v3(.2f,.7f,0))-2.6f;if(any(bo<1.0f)){
      vf x=vabs(q.x)-1.05f;vf X=vmax(x,0.f);vf be=vsqrt(X*X+(q.y-.33f)*(q.y-.33f))-.31f;be=vmax(be,vabs(q.z+.15f)-.38f);cual(d,id,be,3);
      vf c=caja(q-v3(0,.62f,-.06f),1.05f,.26f,.47f,.12f);c=smin(c,disco(yz(q-v3(-.1f,.98f,.05f)),.44f,.62f,.10f),.10f);c=vmax(c,-vmax(vabs(fract(q.x*7.f)-.5f)*.14f-.028f,vmax(vabs(q.y-1.05f)-.18f,-(q.z+.52f)))) ;cual(d,id,c,4);
      vf h=man(q,{1.00f,1.02f,0},.52f,.34f,.115f);cual(d,id,h,5);cual(d,id,smin(disco(q-v3(-.98f,1.06f,0),.20f,.12f,.08f),cap(q,{-.98f,.8f,0},{-.98f,1.0f,0},.09f),.05f),5);
      V3 s=q-v(SW-f3{-.2f,.28f,0})-v3(0,.045f,0);cual(d,id,disco(s-v3(0,-.0f,0),.085f,.035f,.01f),4);cual(d,id,cono(s,{0,.02f,0},{mx(-.07f,.07f,on),.16f,0},.026f,.040f),6);
      vf w=vmin(cap(q,{1.50f,.95f,0},{1.95f,.75f,.1f},.055f),cap(q,{1.95f,.75f,.1f},{2.4f,-.2f,.5f},.050f));cual(d,id,w,7);}else cual(d,id,vmax(bo,.3f),4);
    cual(d,id,vmin(cap(p,{2.2f,.06f,.5f},{3.4f,.06f,2.2f},.05f),cap(p,{3.4f,.06f,2.2f},{2.4f,.06f,5.f},.05f)),7);
    {V3 w=p-v3(0,0,7.3f);vf s=cap(w,{-2.6f,3.2f,0},{-2.6f,5.0f,0},.10f);s=vmin(s,caja(w-v3(-2.6f,2.4f,0),.55f,.9f,.05f,.03f));s=vmin(s,cap(w,{.6f,2.0f,0},{.6f,4.6f,0},.12f));s=vmin(s,caja(w-v3(.6f,4.7f,0),.55f,.18f,.14f,.05f));s=vmin(s,vmin(cap(w,{2.6f,2.2f,0},{2.6f,4.2f,0},.09f),cap(w,{2.6f,4.2f,0},{2.6f,5.0f,0},.17f)));cual(d,id,s,8);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;(void)n;vf po=sst(.58f,.75f,gran(p*6.f)+vexp(-(p.z*p.z*.6f+p.x*p.x*.06f))*.22f);Mat m=mate(mixc(madera(p*.7f)*1.1f,rgb(.55f,.40f,.23f),po*.6f),.7f,.04f);m=elige((id>.5f)&(id<1.5f),mate(madera(v3(p.x*.45f,p.z,p.y*.4f))*.55f,.8f,.04f),m);V3 cl=mix(rgb(.52f,.34f,.17f),rgb(.68f,.48f,.27f),fbm(p.x*1.2f,p.z*16.f,4));m=elige((id>1.5f)&(id<2.5f),mate(cl,.6f,.04f),m);
    m=elige((id>2.5f)&(id<3.5f),mate(rgb(.36f,.19f,.10f)*(.6f+.8f*noise3(p*60.f)),.9f,.03f),m);m=elige((id>3.5f)&(id<4.5f),mate(rgb(.38f,.385f,.38f)*(.75f+.35f*gran(p*5.f)),.30f,.42f),m);m=elige((id>4.5f)&(id<5.5f),mate(rgb(.075f,.030f,.018f),.22f,.05f),m);m=elige((id>5.5f)&(id<6.5f),mate(rgb(.55f,.45f,.25f),.25f,.5f),m);m=elige((id>6.5f)&(id<7.5f),mate(rgb(.020f,.018f,.016f),.7f,.04f),m);m=elige(id>7.5f,mate(rgb(.16f,.11f,.075f),.5f,.2f),m);
    if(ch>0){V3 e=p-v(SW);m.emi=m.emi+vexp(-dot(e,e)*1.8f)*ch;m.ce=m.a*rgb(3.f,4.f,6.f);}return m;}
  V3 fondo(V3)const{return rgb(.03f,.025f,.02f);}
};
// ---- CENOTAFIO de New London, granito rosa (1 = 1 m; 9.8 m de alto: dos columnas, dintel y bloque con relieve)
struct Ceno:Base{
  Ceno(){luz.L={-.62f,.30f,-.55f};luz.c={2.6f,1.65f,.95f};luz.cielo={.20f,.24f,.36f};luz.suelo={.10f,.085f,.075f};luz.cL={.7f,.3f,.6f};luz.contra={.4f,.35f,.45f};luz.lsom=7;luz.pen=10;cerca=.5f;lejos=200;eps=.006f;paso=.82f;pasos=190;psom=30;luz.niebla=.003f;}
  static vf fig(V3 q,float al,float in){V3 e=v3(q.x-q.y*in,q.y,q.z)*(1/al);vf d=elip(e-v3(0,2.16f,0),.135f,.175f,.15f);d=vmin(d,cap(e,{0,1.85f,0},{0,2.05f,0},.065f));vf c=smin(cap(e,{-.17f,1.74f,0},{.17f,1.74f,0},.085f),cono(e,{0,1.62f,0},{0,1.15f,0},.20f,.145f),.05f);c=smin(c,cono(e,{0,1.08f,0},{0,.52f,0},.165f,.245f),.04f);d=smin(d,c,.02f);d=vmin(d,vmin(cap(v3(vabs(e.x),e.y,e.z),{.255f,1.70f,-.02f},{.285f,1.02f,-.05f},.055f),cono(v3(vabs(e.x),e.y,e.z),{.11f,.50f,0},{.11f,.06f,-.02f},.080f,.060f)));return d*al;}
  vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,caja(p-v3(0,.15f,0),5.2f,.15f,3.4f,.04f),1);cual(d,id,caja(p-v3(0,.42f,0),3.3f,.14f,2.0f,.04f),1);V3 q=p-v3(0,.55f,0);V3 a=v3(vabs(q.x),q.y,q.z);vf c=caja(a-v3(1.32f,3.0f,0),.74f,3.05f,.78f,.06f);c=vmax(c,(vabs(a.x-1.32f)+vabs(q.z)-1.32f)*.707f);cual(d,id,c,1);cual(d,id,caja(q-v3(0,6.42f,0),2.22f,.36f,.95f,.05f),1);
    V3 w=q-v3(0,8.03f,0);vf b=caja(w,2.08f,1.25f,.80f,.30f);if(any(b<.6f)){V3 f=v3(w.x,w.y+1.17f,w.z+.80f);f.z=f.z*1.4f;V3 g=v3(vabs(f.x),f.y,f.z*1.35f);g.z=g.z+.07f;vf r=fig(v3(f.x,f.y,g.z),1.0f,0);r=vmin(r,fig(v3(g.x-.72f,g.y,g.z),.74f,.0f));r=vmin(r,fig(v3(g.x-1.42f,g.y,g.z),.96f,.0f));r=r*.55f;b=smin(b,r,.012f);}cual(d,id,b,1);
    {V3 u=p-v3(0,.2f,-4.2f);u.x=vabs(u.x)-2.6f;cual(d,id,caja(u,1.4f,.62f,.35f,.06f),1);}
    {vf t=vmin(elip(v3(vabs(p.x)-15.f,p.y-6.f,p.z-26.f),7.f,6.f,5.f),elip(v3(vabs(p.x)-29.f,p.y-7.f,p.z-34.f),9.f,8.f,6.f))-(noise3(p*.6f)-.5f)*1.5f-(noise3(p*1.9f)-.5f)*.5f;cual(d,id,t*.7f,2);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;(void)n;Mat m=mate(mix(rgb(.075f,.10f,.030f),rgb(.17f,.19f,.06f),gran(p*1.4f))*(.7f+.6f*noise3(p*11.f)),.9f,.03f);vf a=noise3(p*19.f),b=noise3(p*41.f+v3(5,5,5));V3 g=mix(rgb(.52f,.36f,.30f),rgb(.68f,.53f,.45f),a);g=mixc(g,rgb(.14f,.12f,.12f),sst(.70f,.78f,b));m=elige((id>.5f)&(id<1.5f),mate(g,.6f,.045f),m);m=elige(id>1.5f,mate(mix(rgb(.025f,.045f,.015f),rgb(.07f,.10f,.03f),noise3(p*2.f)),.9f,.03f),m);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*2.2f+T*.008f,r.y*7.f,5);V3 c=mix(rgb(1.05f,.52f,.24f),rgb(.12f,.18f,.36f),sst(.0f,.50f,r.y));return mixc(c,mix(rgb(1.2f,.62f,.40f),rgb(.42f,.32f,.42f),sst(.1f,.5f,r.y)),sst(.48f,.70f,n)*.7f);}
};
// ---- DUCTO con dosificador: gota a gota, el gas sale con olor (1 = 10 cm)
struct Ducto:Base{ f3 go[3]={{0,-90,0},{0,-90,0},{0,-90,0}};float gr=.07f;
  Ducto(){luz.L={-.50f,.75f,-.55f};luz.c={2.7f,2.4f,1.95f};luz.cielo={.36f,.44f,.54f};luz.suelo={.17f,.14f,.10f};luz.cL={.7f,.3f,.6f};luz.contra={.35f,.38f,.42f};luz.lsom=4.f;luz.pen=9;cerca=.3f;lejos=220;eps=.003f;paso=.86f;pasos=180;psom=26;hayVidrio=true;luz.niebla=.004f;}
  static constexpr float DX=-1.1f;
  vf dd(V3 p,vf&id)const{vf d=(p.y+5.2f-fbm(p.x*.10f,p.z*.10f,3)*.8f)*.9f;id=F(0);vf r=vsqrt(p.y*p.y+p.z*p.z);vf t=vabs(r-1.12f)-.075f;t=smax(t,-vmax(vmax(p.z+.10f,-p.y-.55f),vabs(p.x-.3f)-3.3f),.025f);
    V3 q=p-v3(DX,0,0);vf rq=vsqrt(q.x*q.x+q.z*q.z);t=vmax(t,-vmax(rq-.13f,-p.y));cual(d,id,t,1);{V3 b=p;b.x=vabs(p.x-.3f)-5.6f;vf bri=disco(xy(b),1.62f,.13f,.04f);bri=vmin(bri,disco(xy(b-v3(.30f,0,0)),1.62f,.13f,.04f));bri=smax(bri,-(r-1.05f),.01f);cual(d,id,bri,1);vf an=vround(vatan2(p.z,p.y)/.7854f)*.7854f;V3 e=v3(b.x-.15f,p.y-vcos(an)*1.38f,p.z-vsin(an)*1.38f);cual(d,id,disco(xy(e),.13f,.34f,.03f),3);}
    vf tu=vmax(vabs(rq-.17f)-.045f,vabs(p.y-1.45f)-.40f);cual(d,id,tu,3);cual(d,id,vmin(disco(q-v3(0,1.90f,0),.36f,.07f,.02f),disco(q-v3(0,3.12f,0),.36f,.07f,.02f)),3);cual(d,id,vmin(cap(v3(vabs(q.x)-.28f,q.y,q.z),{0,1.9f,0},{0,3.1f,0},.035f),cono(q,{0,2.95f,0},{0,3.1f,0},.05f,.10f)),3);
    vf va=len(q-v3(0,3.50f,0))-.27f;va=vmin(va,cap(q,{0,3.2f,0},{0,3.9f,0},.13f));V3 w=rx(q-v3(0,3.50f,-.62f),PI*.5f);va=vmin(va,vmin(aro(w,.30f,.045f),cap(q,{0,3.5f,0},{0,3.5f,-.62f},.05f)));{vf an2=vabs(vsin(vatan2(w.z,w.x)*1.5f));vf rw=vsqrt(w.x*w.x+w.z*w.z);va=vmin(va,vmax(vmax(rw-.30f,vabs(w.y)-.025f),(an2*rw-.05f)*.6f));}cual(d,id,va,4);
    vf ta=vsqrt(rq*rq+vmax(vabs(q.y-5.2f)-.95f,0.f)*vmax(vabs(q.y-5.2f)-.95f,0.f)*1.6f)-.80f;ta=vmin(ta*.8f,disco(q-v3(0,5.2f,0),.84f,.05f,.02f));cual(d,id,ta,2);cual(d,id,cap(q,{0,6.6f,0},{0,7.1f,0},.12f),3);
    {V3 s=p;s.x=vabs(p.x-.3f)-4.3f;cual(d,id,vmin(caja(s-v3(0,-3.2f,0),.28f,2.2f,.9f,.06f),smax(caja(s-v3(0,-1.1f,0),.36f,.5f,1.3f,.05f),-(r-1.19f),.01f)),5);}
    for(int i=0;i<3;i++)if(go[i].y>-50){vf x=len((p-v(go[i]))*v3(1,.86f,1))-gr;cual(d,id,x*.9f,6);}
    {V3 s=p-v3(26.f,-5.f,75.f);V3 a=v3(vabs(s.x),s.y,vabs(s.z));vf h=s.y/36.f;vf an=mix(F(5.f),F(1.1f),h);vf t2=vmax(vmax(vabs(a.x-an),vabs(a.z-an))-.28f,s.y-36.f);vf fr=vabs(fract(h*6.f)-.5f)*-1.f+.5f;t2=vmin(t2,vmax(vmax(vabs(vmax(a.x,a.z)-an)-.18f,vmin(a.x,a.z)-an),vmin(fr*6.f-.18f,vabs(vmin(a.x,a.z)/an-fract(h*6.f)*2.f+1.f)*2.f-.3f)));t2=vmax(t2,s.y-36.f);cual(d,id,t2*.5f,7);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{V3 q=p-v3(DX,2.51f,0);return vmax(vabs(vsqrt(q.x*q.x+q.z*q.z)-.20f)-.018f,vabs(q.y)-.55f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr_,vf fr,vf nv,vf sp)const{(void)p;(void)gr_;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));return c*rgb(.90f,.95f,.94f)+reflejo(rf)*(fr*.55f+.03f)+rgb(1,1,1)*sp*.8f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));V3 s=mix(rgb(.30f,.21f,.11f),rgb(.42f,.34f,.17f),gran(p*.35f))*(.7f+.6f*noise3(p*4.f));s=mix(s,rgb(.17f,.19f,.06f)*(.6f+.8f*noise3(p*7.f)),sst(.45f,.65f,fbm(p.x*.2f,p.z*.2f,3)));Mat m=mate(s,.95f,.03f);
    vf r=vsqrt(p.y*p.y+p.z*p.z);vf ox=sst(.55f,.75f,gran(p*1.8f));V3 t=mix(rgb(.075f,.16f,.19f),rgb(.27f,.12f,.055f),ox*.6f);t=sel((r<1.06f)&(vabs(p.x-.3f)<5.f),rgb(.12f,.125f,.13f)*(.8f+.4f*noise3(p*8.f)),t);t=sel((r>1.05f)&(r<1.19f)&((n.z<-.98f)|(vabs(n.x)>.9f)|(n.y<-.0f)*0)&(vabs(p.x-.3f)<3.4f)&(p.z>-.13f)&(p.z<-.05f),rgb(.60f,.60f,.58f),t);m=elige((id>.5f)&(id<1.5f),mate(t,.38f,.12f),m);
    m=elige((id>1.5f)&(id<2.5f),mate(mix(rgb(.80f,.48f,.03f),rgb(.45f,.24f,.05f),sst(.62f,.8f,gran(p*2.f))*.6f),.30f,.05f),m);m=elige((id>2.5f)&(id<3.5f),mate(rgb(.40f,.40f,.39f)*(.8f+.3f*noise3(p*9.f)),.28f,.5f),m);m=elige((id>3.5f)&(id<4.5f),mate(rgb(.50f,.045f,.025f),.32f,.05f),m);m=elige((id>4.5f)&(id<5.5f),mate(mix(rgb(.38f,.36f,.32f),rgb(.50f,.47f,.42f),gran(p*2.f)),.9f,.04f),m);
    Mat g=mate(rgb(.95f,.66f,.05f),.08f,.06f,.7f);g.emi=bor(nv,1.6f)*.8f+.25f;g.ce=rgb(1.2f,.80f,.08f);m=elige((id>5.5f)&(id<6.5f),g,m);m=elige(id>6.5f,mate(rgb(.09f,.075f,.06f),.8f,.04f),m);return m;}
  V3 fondo(V3 r)const{static const Escuela e;return e.fondo(r);} V3 reflejo(V3 r)const{return mix(v(luz.suelo),rgb(.75f,.80f,.85f),sst(-.1f,.4f,r.y));}
};
// ---- JAPÓN: método de la bolsa triangular: tres bolsas, solo una tiene olor (1 = 10 cm; bolsas de 3 litros)
struct Bolsas:Base{ float inf[3]={1,1,1};float je=0; // je: émbolo
  Bolsas(){luz.L={-.45f,.85f,-.40f};luz.c={2.5f,2.5f,2.4f};luz.cielo={.36f,.41f,.46f};luz.suelo={.16f,.16f,.16f};luz.cL={.6f,.3f,.7f};luz.contra={.35f,.42f,.5f};luz.lsom=3.5f;cerca=.3f;lejos=40;eps=.0024f;paso=.85f;pasos=170;psom=24;hayVidrio=true;}
  static constexpr float XB[3]={-1.36f,0,1.36f},ZB[3]={1.5f,-.75f,1.5f},YB[3]={4.30f,1.36f,4.30f};
  static V3 lb(V3 p,int i){return ry(p-v3(XB[i],YB[i],ZB[i]),i==0?.14f:i==2?-.14f:0.f);}
  static vf bol(V3 q,float inf){vf x=q.x/.98f,y=q.y/1.18f;vf x2=x*x,y2=y*y;vf k=sat(1.f-x2*x2*x2)*sat(1.f-y2*y2*y2);vf g=vsqrt(k)*.60f*inf+.010f;vf an=vatan2(q.y,q.x);vf r=vsqrt(x2+y2);g=g-sst(.45f,1.05f,r)*(vcos(an*22.f+vsin(an*5.f)*3.f)*.030f+.02f);return vmax((vabs(q.z)-g)*.50f,vmax(vabs(q.x)-.99f,vabs(q.y)-1.19f));}
  vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,9.f-p.z,1);cual(d,id,caja(p-v3(0,1.47f,1.6f),2.9f,1.47f,.85f,.06f),0);for(int i=0;i<3;i++){V3 q=lb(p,i);vf bo=len(q-v3(0,.4f,0))-2.5f;if(!any(bo<d))continue;vf t=vmin(disco(q-v3(0,1.27f,0),.15f,.15f,.03f),cap(q,{0,1.35f,0},{0,1.62f,0},.075f));cual(d,id,t,2);vf ms=vmax(vabs(vsqrt(q.x*q.x+q.z*q.z)-(.10f+(q.y-1.6f)*.62f))*.8f-.022f,vabs(q.y-1.80f)-.20f);cual(d,id,ms,3);cual(d,id,vmin(caja(q-v3(0,-1.28f,0),.80f,.075f,.42f,.04f),v3(vabs(q.x)-.76f,q.y,q.z).x*0.f+cap(v3(vabs(q.x)-1.08f,q.y,q.z),{0,-1.3f,.0f},{0,.9f,0},.035f)),4);cual(d,id,caja(q-v3(0,-1.30f,0),1.12f,.05f,.40f,.03f),4);}
    {V3 q=p-v3(1.16f,2.20f,-.75f);q=rz(q,-.46f);/* jeringa hacia la bolsa de en medio */vf bo=len(q-v3(.9f,0,0))-1.6f;if(any(bo<d)){vf n=cap(q,{-.62f,0,0},{0,0,0},.012f);cual(d,id,vmin(n,disco(xy(q-v3(.05f,0,0)),.06f,.07f,.02f)),5);float e=.62f*(1-je);cual(d,id,vmin(vmin(disco(xy(q-v3(.16f+e,0,0)),.118f,.05f,.02f),cap(q,{.2f+e,0,0},{1.25f+e,0,0},.035f)),disco(xy(q-v3(1.27f+e,0,0)),.17f,.03f,.015f)),6);cual(d,id,disco(xy(q-v3(1.0f,0,0)),.21f,.022f,.01f),6);}}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{vf d=F(9);for(int i=0;i<3;i++){V3 q=lb(p,i);vf bo=len(q)-1.75f;if(!any(bo<d))continue;d=vmin(d,bol(q,inf[i]));}V3 q=rz(p-v3(1.16f,2.20f,-.75f),-.46f);return vmin(d,vmax(vabs(vsqrt(q.y*q.y+q.z*q.z)-.135f)-.012f,vabs(q.x-.55f)-.44f));}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;V3 rf=rd-n*(2.f*dot(n,rd));return c*(rgb(.90f,.94f,.95f)*(1.f-.30f*bor(nv,1.6f)))+rgb(.34f,.42f,.45f)*(bor(nv,2.2f)*.55f+.035f)+rgb(.02f,.03f,.035f)*(1.f-vexp(gr*-.8f))+reflejo(rf)*(fr*.75f+.07f)+rgb(1,1,1)*sp;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)n;(void)rd;Mat m=mate(rgb(.20f,.22f,.23f)*(.95f+.08f*noise3(p*3.f)),.22f,.05f);{vf g=vmin(vabs(fract(p.x/3.4f+.5f)-.5f)*3.4f,vabs(p.y-4.6f));V3 c=mix(rgb(.10f,.19f,.22f),rgb(.13f,.24f,.27f),noise3(p*.7f));c=c*(.45f+.55f*sst(.02f,.06f,g));m=elige((id>.5f)&(id<1.5f),mate(c,.5f,.045f),m);}
    m=elige((id>1.5f)&(id<2.5f),mate(rgb(.62f,.60f,.55f),.5f,.045f,.2f),m);m=elige((id>2.5f)&(id<3.5f),mate(rgb(.66f,.68f,.69f),.25f,.05f,.3f),m);m=elige((id>3.5f)&(id<5.5f),mate(rgb(.42f,.43f,.44f),.22f,.55f),m);m=elige(id>5.5f,mate(rgb(.70f,.72f,.73f),.35f,.05f,.2f),m);return m;}
  V3 fondo(V3)const{return rgb(.08f,.14f,.16f);}
  V3 reflejo(V3 r)const{vf a=vatan2(r.x,-r.z);vf ve=sst(.50f,.38f,vabs(a+.70f))*sst(.15f,.28f,r.y)*sst(.95f,.85f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(3.2f,3.3f,3.3f)*ve;}
};
// ---- ALBERCA OLÍMPICA (50 × 25 × 2 m = 2 500 m³) y una cucharada (14.5 ml): 1 contra 172 millones, en volumen (1 = 10 cm)
struct Alberca:Base{
  Alberca(){luz.L={-.50f,.72f,-.35f};luz.c={2.9f,2.7f,2.3f};luz.cielo={.42f,.55f,.70f};luz.suelo={.22f,.21f,.19f};luz.cL={.6f,.3f,.7f};luz.contra={.25f,.28f,.32f};luz.lsom=6.f;luz.pen=10;cerca=.3f;lejos=3000;eps=.0028f;paso=.92f;pasos=190;psom=26;}
  static constexpr float W=125,L=500,Z0=2.6f;
  static V3 lc(V3 p){return ry(p-v3(.0f,.225f,0),.42f);}
  static vf cuch(V3 q){vf o=elip(q,.365f,.170f,.245f);vf i=elip(q-v3(0,.030f,0),.345f,.165f,.225f);vf d=smax(o,-i,.012f);d=smax(d,q.y-.01f,.012f);vf m=cono(q,{.33f,-.005f,0},{.62f,.09f,0},.034f,.030f);V3 e=v3(q.x,q.y*2.2f,q.z);m=smin(m,cono(e,{.62f,.20f,0},{1.75f,-.24f,0},.042f,.105f)*.5f,.03f);return smin(d,m,.03f);}
  vf dd(V3 p,vf&id)const{id=F(0);V3 q=p-v3(0,0,Z0+L*.5f);vf h=vmax(vabs(q.x)-W,vabs(q.z)-L*.5f);vf d=smax(p.y,-h,.06f);cual(d,id,p.y+3.0f,1);{V3 b=v3(p.x-(vround(p.x/25.f-.5f)+.5f)*25.f,p.y+2.95f,p.z);vf ex=vmax(vmax(vabs(p.x)-101.f,Z0-p.z),p.z-Z0-L);vf bz=vabs(fract(p.z/1.4f)-.5f)*1.4f;vf r=vsqrt(b.x*b.x+b.y*b.y)-.55f;cual(d,id,vmax(vmax(r,ex),.62f-bz*0.f-.70f),2);}
    {V3 b=v3(p.x-(clamp(vround(p.x/25.f),-4.f,4.f))*25.f,p.y,p.z-Z0-L-6.f);cual(d,id,caja(b-v3(0,3.5f,0),2.6f,3.6f,3.0f,.1f),4);}
    vf bo=len(p-v3(.6f,.3f,-.3f))-1.7f;if(any(bo<1.0f)){V3 l=lc(p);cual(d,id,cuch(l),3);cual(d,id,smax(elip(l-v3(0,.030f,0),.342f,.162f,.222f),l.y+.022f,.008f),5);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));
    vf X=p.x/2.5f,Z=p.z/2.5f;vf e=vmax(vabs(fract(X)-.5f),vabs(fract(Z)-.5f));V3 c=mix(rgb(.52f,.47f,.39f),rgb(.64f,.59f,.50f),gran(p*1.6f))*(.88f+.2f*noise3(p*17.f));vf lj=vsqrt(p.x*p.x+p.z*p.z);c=c*(1.f-.45f*sst(.482f,.492f,e)*sst(160.f,20.f,lj));{vf q=vmin(vabs(p.z-Z0+1.55f)-1.35f,F(9));c=sel((q<0.f)&(p.z<Z0+.2f)&(vabs(p.x)<W+3.f),mix(rgb(.70f,.68f,.62f),rgb(.76f,.74f,.69f),noise3(p*3.f)),c);}Mat m=mate(c,.65f,.045f);
    {vf z=p.z,x=p.x;vf o=vsin(x*.9f+z*.35f+T*2.1f)*.5f+vsin(x*-.5f+z*.8f+T*1.7f)*.5f;vf fz=1.f/(1.f+lj*.012f);vf bx=x+rd.x/vmax(-rd.y,.15f)*17.f*.7f+o*.8f,bz=z+rd.z/vmax(-rd.y,.15f)*17.f*.7f;vf cl=vabs(bx-vround(bx/25.f)*25.f);vf ca=vabs(vsin(bx*.55f+T*.8f+vsin(bz*.4f)*1.4f)*vsin(bz*.5f-T*.7f+vsin(bx*.35f)*1.6f));V3 a=mix(rgb(.012f,.24f,.36f),rgb(.05f,.46f,.56f),sst(.35f,.0f,ca)*fz*.8f+.2f);a=mix(a,rgb(.012f,.05f,.11f),sst(1.7f,1.2f,cl)*.8f*(vabs(bx)<112.f?F(1):F(0)));Mat w=mate(a,.10f,.05f);w.emi=vexp(vlog(vmax(1.f-nv,1e-4f))*4.f)*.55f;w.ce=rgb(.45f,.62f,.80f);m=elige((id>.5f)&(id<1.5f),w,m);}
    m=elige((id>1.5f)&(id<2.5f),mate(sel(fract(p.z/14.f)<.5f,rgb(.62f,.06f,.03f),rgb(.75f,.74f,.70f)),.4f,.05f),m);m=elige((id>2.5f)&(id<3.5f),mate(rgb(.48f,.48f,.47f),.14f,.6f),m);m=elige((id>3.5f)&(id<4.5f),mate(rgb(.70f,.71f,.72f),.5f,.05f),m);Mat g=mate(rgb(.95f,.66f,.04f),.06f,.06f,.8f);g.emi=F(.16f);g.ce=rgb(1.2f,.80f,.08f);m=elige(id>4.5f,g,m);return m;}
  V3 fondo(V3 r)const{vf y=vmax(r.y,.03f);vf n=fbm(r.x/y*.3f+4.f,r.z/y*.3f,5);V3 c=mix(rgb(.70f,.88f,1.05f),rgb(.16f,.40f,.85f),sst(.0f,.55f,r.y));c=mixc(c,rgb(1.25f,1.25f,1.25f),sst(.50f,.72f,n)*.8f*sst(.03f,.2f,r.y));vf ar=.022f+.030f*fbm(r.x*26.f,F(8.f),4);return mix(rgb(.045f,.11f,.035f),c,sst(-.003f,.003f,r.y-ar));}
  V3 reflejo(V3 r)const{return fondo(v3(r.x,vabs(r.y),r.z))+rgb(4.f,3.8f,3.4f)*sst(.93f,.97f,dot(r,v(nrm(luz.L))));}
};
