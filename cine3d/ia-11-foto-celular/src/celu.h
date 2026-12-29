#pragma once
#include "mundos.h"
static const f3 LUZF{.35f,.95f,1.f}; // orilla de las tomas
// ================= CELULAR genérico en la mano derecha, con las tomas que salen de su pantalla. El callejón al fondo. 1 unidad ≈ 2.5 cm
struct Celu:Base{ float to=0,yaw=0,pit=.10f,rol=0;f3 pos{0,0,0};
  float pn=1,pb=1,pg=1; int psem=3; int nb=0;float bx[16],by[16]; float fl=0; // pantalla: tomas promediadas, brillo, grano, barrido, destello
  int nh=0;alignas(64) float hx[16]={0},hy[16]={0},hz[16]={0},hb[16]={0};float hn=1; // tomas sueltas (coordenadas del celular)
  float fb=.5f,gris=0,fox=0,foy=0,cal=1; // fondo
  static constexpr float FW=1.27f,FH=1.69f,FY=.62f;
  Celu(){cerca=2;lejos=60;eps=.004f;pasos=110;luz.L={-.45f,.75f,-.6f};luz.c={1.05f,1.05f,1.25f};luz.cielo={.30f,.34f,.48f};luz.suelo={.20f,.13f,.08f};luz.lsom=5;luz.grosor=.35f;luz.contra={1.3f,.75f,.35f};luz.cL={.8f,.4f,.7f};}
  V3 lo(V3 p)const{V3 q=p-v(pos);if(rol)q=rz(q,rol);return rx(ry(q,yaw),pit);}
  f3 af(f3 q)const{float c=std::cos(pit),s=std::sin(pit);f3 a{q.x,q.y*c+q.z*s,q.z*c-q.y*s};c=std::cos(yaw);s=std::sin(yaw);f3 b{a.x*c+a.z*s,a.y,a.z*c-a.x*s};c=std::cos(rol);s=std::sin(rol);return f3{b.x*c+b.y*s,b.y*c-b.x*s,b.z}+pos;}
  vf d2(V3 p,vf&id)const{V3 q=lo(p);id=F(0);vf d=caja(q,1.45f,3.0f,.14f,.13f);cual(d,id,vmax(caja(q-v3(0,0,-.10f),1.36f,2.90f,.06f,.05f),q.z+.12f),1);
    cual(d,id,vmin(caja(q-v3(-1.46f,1.1f,0),.02f,.42f,.04f,.015f),caja(q-v3(1.46f,1.45f,0),.02f,.24f,.04f,.015f)),5);
    {vf r=rho2(q.x-.82f,q.y-2.32f);vf z=q.z-.14f,zb=-.05f-z;cual(d,id,vmax(vmax(smax(r-.40f,z-.07f,.03f),.28f-r),zb),5);cual(d,id,vmax(vmax(r-.30f,z-.035f),zb),6);cual(d,id,vmax(vmax(rho2(q.x-.18f,q.y-2.32f)-.11f,z-.012f),zb),7);}
    vf bo=caja(q-v3(.1f,-3.f,.3f),2.6f,3.6f,1.9f,.1f);if(any(bo<.3f)){
    vf h=caja(rz(q-v3(.55f,-2.1f,.62f),.18f),1.35f,1.55f,.40f,.38f);for(int i=0;i<4;i++){float y=-.55f-.62f*i;float l=i==3?.12f:0;h=smin(h,cono(q,{1.0f,y-.25f,.75f},{-1.25f+l,y+.05f,.60f},.32f,.28f),.12f);h=smin(h,cono(q,{-1.25f+l,y+.05f,.60f},{-1.70f+l,y+.10f,.10f},.27f,.24f),.08f);h=smin(h,cono(q,{-1.70f+l,y+.10f,.10f},{-1.50f+l,y+.12f,-.22f},.235f,.19f),.06f);}
    f3 b1={1.75f,-2.45f,.35f},b2=mx(f3{1.75f,-1.75f,-.62f},f3{1.42f,-2.22f,-.72f},to),b3=mx(f3{.95f,-1.35f,-1.05f},f3{.33f,-2.12f,-.42f},to);h=smin(h,cono(q,b1,b2,.52f,.36f),.35f);h=smin(h,cono(q,b2,b3,.35f,.25f),.10f);vf bo2=bo;h=smin(h,cono(q,{.9f,-3.2f,.8f},{1.6f,-8.f,1.6f},.95f,1.05f),.6f);
    vf hh=h;f3 u=nrm(b3-b2);V3 w=q-v(b3+f3{0,.02f,-.17f});vf un=elip(v3(w.x*-u.x+w.y*-u.y,w.x*u.y-w.y*u.x,w.z),.24f,.17f,.09f);for(int i=0;i<4;i++){float y=-.55f-.62f*i,l=i==3?.12f:0;un=vmin(un,elip(rz(q-v3(-1.60f+l,y+.12f,-.33f),0),.14f,.12f,.07f));}cual(d,id,hh,2);cual(d,id,un,3);(void)bo2;}else d=vmin(d,bo);
    cual(d,id,cono(q,{1.35f,-5.6f,1.25f},{2.2f,-11.f,2.1f},1.28f,1.6f),4);
    if(nh){vf e=F(99);for(int i=0;i<nh;i++)e=vmin(e,caja(q-v3(hx[i],hy[i],hz[i]),FW,FH,.016f,.012f));cual(d,id,e,10);}
    return d*.9f;}
  vf d(V3 p)const{vf i;return d2(p,i);} vf df(V3 p)const{vf i;vf x=d2(p,i);V3 q=lo(p);return x-(i==2.f?noise3(q*13.f)*.007f+noise3(q*31.f)*.004f:i==4.f?vsin(q.y*30.f)*vsin(q.x*30.f)*.012f:F(0));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;d2(p,id);V3 q=lo(p);Mat m=mate(rgb(.030f,.032f,.040f),.25f,.06f);
    if(any(id==1.f)){vf u=q.x/(2*FW)+.5f,w=.5f-(q.y-FY)/(2*FH);vi den=(u>0.f)&(u<1.f)&(w>0.f)&(w<1.f);V3 c;vi s=toi(F((float)psem));if(nb){c=v3(0,0,0);for(int i=0;i<nb;i++)c=c+FOT.en(clamp(u+bx[i],.002f,.998f),clamp(w+by[i],.002f,.998f));c=grano(c*F(pb/nb),u,w,s,F(pn));}else{c=FOT.en(clamp(u,.002f,.998f),clamp(w,.002f,.998f))*F(pb);if(pg>0)c=mix(c,grano(c,u,w,s,F(pn)),F(pg));}
      c=c+rgb(1.6f,1.7f,1.8f)*fl;V3 ui=rgb(.006f,.006f,.008f);vf r=rho2(q.x,q.y+2.02f);ui=mixc(ui,rgb(.95f,.95f,.95f),vmax(sst(.02f,.0f,vabs(r-.40f)-.018f),sst(.31f,.29f,r)*(1.f-.5f*to)));ui=mixc(ui,rgb(.35f,.36f,.38f),vmin(sst(.02f,.0f,vabs(q.x)-.62f),sst(.02f,.0f,vabs(q.y-2.60f)-.0f)*0.f));{vf mo=vmax(sst(.15f,.13f,rho2(q.x,q.y-2.58f))-sst(.15f,.13f,rho2(q.x-.08f,q.y-2.63f)),0.f);ui=mixc(ui,rgb(1.3f,.95f,.35f),mo);}ui=mixc(ui,rgb(.16f,.17f,.19f),vmax(sst(.21f,.19f,rho2(q.x+.85f,q.y+2.02f)),sst(.21f,.19f,rho2(q.x-.85f,q.y+2.02f))));
      Mat s2=mate(rgb(.01f,.01f,.012f),.10f,.04f);s2.ce=sel(den,c,ui);s2.emi=F(.95f);m=elige(id==1.f,s2,m);}
    V3 pi=pielc(q,3.6f)*1.25f;m=elige(id==2.f,mate(pi,.47f,.035f,.35f),m);m=elige(id==3.f,mate(rgb(.50f,.30f,.23f),.24f,.045f,.3f),m);m=elige(id==4.f,mate(mix(rgb(.04f,.14f,.17f),rgb(.07f,.24f,.27f),vsin(q.x*30.f+q.y*30.f)*.5f+.5f),.85f,.02f),m);
    m=elige(id==5.f,mate(rgb(.10f,.105f,.12f),.28f,.14f),m);{vf r=rho2(q.x-.82f,q.y-2.32f);Mat l=mate(mix(rgb(.004f,.004f,.010f),rgb(.02f,.022f,.03f),sst(.14f,.20f,r)),.05f,.08f);vf rf=sst(.05f,.0f,rho2(q.x-.75f,q.y-2.41f)-.02f);l.ce=rgb(.10f,.05f,.30f)*sst(.17f,.02f,rho2(q.x-.88f,q.y-2.25f))+rgb(.6f,.8f,1.f)*rf+rgb(.05f,.16f,.12f)*sst(.03f,.0f,vabs(r-.155f));l.emi=F(1);m=elige(id==6.f,l,m);}m=elige(id==7.f,mate(rgb(.80f,.72f,.50f),.3f,.06f),m);
    if(nh){vi cu=CERO;vf md=F(99);for(int i=0;i<nh;i++){vf e=caja(q-v3(hx[i],hy[i],hz[i]),FW,FH,.016f,.012f);vi a=e<md;cu=a?CERO+i:cu;md=vmin(md,e);}V3 z=q-v3(recoge(hx,cu),recoge(hy,cu),recoge(hz,cu));vf u=z.x/(2*FW)+.5f,w=.5f-z.y/(2*FH);V3 c=toma(FOT,u,w,cu+7,F(hn),.62f);vf bd=vmax(vabs(z.x)-FW,vabs(z.y)-FH);vf br=recoge(hb,cu);c=c+rgb(1.5f,1.6f,1.8f)*br;vf or_=vmax(sst(-.030f,-.020f,bd),sst(.8f,.5f,vabs(n.z)*0.f+vabs(rd.z)*0.f+1.f));c=mixc(c,rgb(.75f,.9f,1.f),or_);Mat h=mate(rgb(.03f,.03f,.035f),.3f,.04f);h.ce=c;h.emi=F(.92f);m=elige(id==10.f,h,m);}
    return m;}
  V3 fondo(V3 d)const{vf z=vmax(vabs(d.z),.15f);vf u=clamp(.5f+(d.x/z+fox)*(cal*.85f),.003f,.997f),w=clamp(.5f-(d.y/z+foy)*(cal*.48f)-.02f,.003f,.997f);V3 c=PANO.en(u,w);V3 g=lum3(c)*rgb(.85f,.95f,1.15f);c=c*rgb(.62f,.78f,1.30f)*(.55f+.45f*sat(lum3(c).x*1.2f));return mix(c,g,F(gris))*F(fb);}
};
// ================= LA PILA: 13 tomas en mosaicos que se acomodan pedacito por pedacito y se juntan
struct Pila:Base{ static constexpr int N=13,NX=6,NY=8;static constexpr float S=.5f; alignas(64) float cz[16]={0},cx[16]={0},cy[16]={0},alm[N*48+16]={0};float hue=.05f,nn=1,bri=.62f,limpio=0;
  Pila(){cerca=2;lejos=40;eps=.003f;pasos=130;luz.L={-.4f,.7f,-.6f};luz.c={1.1f,1.1f,1.3f};luz.cielo={.12f,.16f,.26f};luz.suelo={.05f,.05f,.08f};luz.lsom=3;luz.contra={.4f,.8f,1.f};luz.cL={.6f,.6f,.5f};}
  vf una(V3 q,int i,vi&k)const{vf ix=clamp(vfloor(q.x/S+NX*.5f),0,NX-1),iy=clamp(vfloor(q.y/S+NY*.5f),0,NY-1);k=toi(iy)*NX+toi(ix);vf a=1.f-recoge(alm+i*48,k);vf jx=(h2f(hashi(k+i*61,k*3+1))-.5f)*a*hue*2.6f,jy=(h2f(hashi(k*5+3,k+i*97))-.5f)*a*hue*2.6f,jz=(h2f(hashi(k*7+5,k+i*13))-.5f)*a*.16f;float hs=S*.5f;V3 z=v3(q.x-(ix+.5f-NX*.5f)*S-jx,q.y-(iy+.5f-NY*.5f)*S-jy,q.z-jz);vf h=F(hs+.0005f)-a*hue*1.35f;return vmax(vmax(vabs(z.x)-h,vabs(z.y)-h),vabs(z.z)-.012f);}
  vf d2(V3 p,vi&cu,vi&k)const{vf d=F(99);cu=CERO;k=CERO;for(int i=0;i<N;i++){vi kk;vf e=una(p-v3(cx[i],cy[i],cz[i]),i,kk);vi a=e<d;cu=a?CERO+i:cu;k=a?kk:k;d=vmin(d,e);}return d*.85f;}
  vf d(V3 p)const{vi a,b;return d2(p,a,b);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{vi i,k;d2(p,i,k);V3 q=p-v3(recoge(cx,i),recoge(cy,i),recoge(cz,i));vf al=recoge(alm,i*48+k),a=1.f-al;vf sx=(h2f(hashi(i*3+1,i+9))-.5f)*.07f*a+(h2f(hashi(k+i*61,k*3+1))-.5f)*.05f*a,sy=(h2f(hashi(i*5+2,i+4))-.5f)*.05f*a+(h2f(hashi(k*5+3,k+i*97))-.5f)*.04f*a;vf u=q.x/(S*NX)+.5f+sx,w=.5f-q.y/(S*NY)+sy;vi fr=i==0;
    V3 c=sel(fr,toma(FOT,u,w,i+7,F(nn),bri),toma(FOT,u,w,i+7,F(1),.62f));if(limpio>0)c=mix(c,FOT.en(clamp(u,.002f,.998f),clamp(w,.002f,.998f)),fr?F(limpio):F(0));vf bri2=al*(1.f-al)*4.f;c=c+rgb(.08f,.45f,.62f)*bri2*.38f;vf ca=sst(.6f,.3f,vabs(n.z));c=mixc(c,rgb(.35f,.75f,1.f),ca);Mat m=mate(rgb(.03f,.03f,.035f),.35f,.04f);m.ce=c;m.emi=F(.95f);return m;}
  V3 fondo(V3 d)const{return mix(rgb(.020f,.030f,.060f),rgb(.045f,.040f,.075f),sat(d.y*1.4f+.5f));}
};
