#pragma once
#include "dentro.h"
// ================= ONDAS: el mismo renglón de la foto en las 13 tomas; al promediarlas el grano se cancela. Atrás, una red neuronal apagada
static Tex REN;static void haceRenglon(){for(int i=0;i<5;i++)VIC[i].chica(VIS[i],i?10:20);REN.w=512;REN.h=15;REN.d.assign(512*15,0);std::vector<float> l(512);for(int x=0;x<512;x++){float s=0;for(int j=-3;j<=3;j++)for(int k=-3;k<=3;k++){int X=std::min(767,std::max(0,(int)(x*1.5f)+j*2)),Y=430+k*3;const float*c[3]={&FOT.c[0].d[Y*768+X],&FOT.c[1].d[Y*768+X],&FOT.c[2].d[Y*768+X]};s+=.3f**c[0]+.58f**c[1]+.12f**c[2];}l[x]=std::pow(s/49,.6f);}
  for(int i=0;i<13;i++)for(int x=0;x<512;x++){float g=x/512.f*62;int a=g;float f=g-a;f=f*f*(3-2*f);REN.d[(i+1)*512+x]=azar(a+i*101,3)*(1-f)+azar(a+1+i*101,3)*f;}for(int x=0;x<512;x++){REN.d[x]=l[x];}}
struct Ondas:Base{ float sp=.62f,gr=1,red=1;static constexpr float W=2.45f;
  Ondas(){cerca=2;lejos=40;eps=.004f;pasos=190;paso=.8f;luz.L={-.35f,.85f,-.45f};luz.c={1.7f,1.6f,1.5f};luz.cielo={.22f,.28f,.42f};luz.suelo={.06f,.06f,.10f};luz.lsom=3;luz.contra={.6f,.8f,1.2f};luz.cL={.4f,.6f,.7f};}
  vf alt(vf x,vf i)const{vf u=clamp(x/(2*W)+.5f,0,1)*511.f;vi a=toi(clamp(vfloor(u),0,510));vf f=u-tof(a);auto g=[&](vi r){return mix(recoge(REN.d.data(),r*512+a),recoge(REN.d.data(),r*512+a+1),f);};return g(CERO)*1.25f+(g(toi(i)+1)-.5f)*gr*.85f;}
  vf d2(V3 p,vf&id,vf&i)const{i=clamp(vround(p.z/sp),0,12);vf bo=caja(p-v3(0,.95f,sp*6),W+.05f,1.55f,sp*6.5f+.1f,.02f);vf d=bo;id=F(1);if(any(bo<.2f)){vf y=alt(p.x,i);vf z=p.z-i*sp;vf e=vmax((vabs(p.y-y)-.055f)*.33f,vmax(vabs(z)-std::max(.36f*sp,.05f),vabs(p.x)-W));d=bo<.2f?vmax(e,bo-.1f):bo;}
    cual(d,id,p.y+.95f,0);
    {V3 q=p-v3(-1.95f,3.35f,sp*6+2.2f);vf ix=clamp(vround(q.x/1.3f),0,3);vi me=(ix>.5f)&(ix<2.5f);vf n=me?F(2.f):F(1.5f);n=me?F(2.f):F(1.f);vf iy=vmin(vmax(vround(q.y/.62f),-n),n);cual(d,id,len(v3(q.x-ix*1.3f,q.y-iy*.62f,q.z))-.17f,2);}
    return d;}
  vf d(V3 p)const{vf i,j;return d2(p,i,j);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{vf id,i;d2(p,id,i);vf u=clamp(p.x/(2*W)+.5f,.002f,.998f);vf hh=sat(p.y/1.7f);V3 c=mix(rgb(.16f,.42f,.55f),rgb(.95f,.55f,.16f),hh)*(.8f+.35f*(1.f-gr));Mat m=mate(rgb(.014f,.018f,.032f),.35f,.05f);Mat o=mate(c,.38f,.06f,.2f);o.ce=c;o.emi=F(.42f);m=elige(id==1.f,o,m);Mat r=mate(rgb(.16f,.17f,.21f),.35f,.07f);r.ce=rgb(.62f,.28f,1.f);r.emi=F(red*1.6f);return elige(id==2.f,r,m);}
  V3 fondo(V3 d)const{return mix(rgb(.018f,.024f,.048f),rgb(.055f,.050f,.095f),sat(d.y*1.5f+.4f));}
};
static void hilosRed(Buf&B,const Cam&c,const Ondas&e){f3 O{-1.95f,3.35f,e.sp*6+2.2f};for(int a=0;a<3;a++){int n0=(a==0)?1:2,n1=(a==2)?1:2;for(int i=-n0;i<=n0;i++)for(int j=-n1;j<=n1;j++){f3 p=O+f3{a*1.3f,i*.62f,0},q=O+f3{(a+1)*1.3f,j*.62f,0};linea3(B,c,{p,q},.012f,.012f,mx(f3{.10f,.11f,.14f},f3{.55f,.28f,.95f},e.red),.8f);}}}
// ================= MURO de 5,000 fotos (50 × 100). Una mano ajusta el color; una onda las corrige. Celda 1.10 × .84
struct Muro:Base{ float onda=-1,k0=1,desl=0,man=0,hun=0; Mano M; // k0: qué tan naranja está la del centro
  static constexpr float A=1.10f,H=.84f,EX=.02f;
  Muro(){cerca=.5f;lejos=400;eps=.0025f;pasos=120;luz.L={-.45f,.65f,-.75f};luz.c={1.5f,1.5f,1.5f};luz.cielo={.40f,.42f,.48f};luz.suelo={.16f,.14f,.14f};luz.lsom=1.2f;luz.grosor=.05f;luz.contra={.5f,.5f,.6f};luz.cL={.7f,.4f,.4f};
    M.yaw=.9f;M.b={0,0,0};M.pr[0]=0;M.pr[1]=1.6f;M.pr[2]=2.2f;M.pr[3]=2.4f;}
  static constexpr float ES=.36f;
  V3 lm(V3 p)const{V3 q=(p-v(mb))*(1.f/ES);return M.loc(rx(q,.25f));} f3 mb{.10f,-.85f,-1.f};
  vf d2(V3 p,vf&id,vf&ix,vf&iy)const{ix=clamp(vfloor(p.x/A+.5f),-25,24);iy=clamp(vfloor(p.y/H+.5f),-50,49);V3 q=v3(p.x-ix*A,p.y-iy*H,p.z);id=F(0);vf d=.05f-p.z;cual(d,id,caja(q-v3(0,.02f,0),.50f,.375f,.022f,.01f),1);
    if(man>.01f){vf y=p.y+.60f;V3 s=v3(p.x,y,p.z+.16f-hun);cual(d,id,caja(s,.50f,.045f,.03f,.03f),2);cual(d,id,vmax(rho2(p.x-desl*.42f,y)-.085f,vabs(p.z+.20f-hun)-.045f),3);V3 h=lm(p);vf bo=M.caj(h)*ES;if(any(bo<.1f)){vf i2;vf e=M.d(h,i2)*ES;vi a=e<d;id=a?i2+10.f:id;d=vmin(d,e);}else d=vmin(d,bo+.02f);}
    return d;}
  vf d(V3 p)const{vf i,a,b;return d2(p,i,a,b);} vf df(V3 p)const{vf i,a,b;vf x=d2(p,i,a,b);if(man>.01f){V3 h=lm(p);x=x-(i>9.f?M.mic(h,i-10.f)*ES:F(0));}return x;}
  vf ds(V3 p)const{vf d=F(.6f)-p.z*0.f;if(man>.01f){vf i;V3 h=lm(p);vf bo=M.caj(h)*ES;d=any(bo<.1f)?M.d(h,i)*ES:bo+.05f;}return d;}
  float lej=0;static V3 vi1(const Tex3*X,vf w,vf u,vf v){V3 c=X[0].en(u,v);for(int i=1;i<5;i++)c=sel(w==(float)i,X[i].en(u,v),c);return c;} V3 vis(vf w,vf u,vf v)const{return lej<=0?vi1(VIS,w,u,v):lej>=1?vi1(VIC,w,u,v):mix(vi1(VIS,w,u,v),vi1(VIC,w,u,v),F(lej));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,ix,iy;d2(p,id,ix,iy);vf qx=p.x-ix*A,qy=p.y-iy*H-.02f;Mat m=mate(rgb(.055f,.058f,.070f),.8f,.03f);vi a=toi(ix)+40,b=toi(iy)+60;vi ce=(ix==0.f)&(iy==0.f);
    vf w=vfloor(h2f(hashi(a*3,b))*4.99f);w=ce?F(0):w;vf fl=h2f(hashi(a+5,b*3))>.5f?F(1):F(-1);fl=ce?F(1):fl;vf zo=ce?F(1):.72f+.28f*h2f(hashi(a,b*7));vf u=qx/.95f*fl*zo+.5f,v0=.5f-qy/.70f*zo;V3 c=vis(w,clamp(u,.003f,.997f),clamp(v0,.003f,.997f));
    vf k=h2f(hashi(a*11,b+3))*2.f-1.f;k=(k>0.f?F(.45f):F(-.45f))+k*.55f;vf r=rho2(ix*A,iy*H)+h2f(hashi(a,b))*3.f;k=k*sst(onda-3.f,onda+1.f,r);k=ce?F(k0):k;vf br=.65f+.6f*h2f(hashi(a+2,b*13));br=ce?F(1):br;vf an=sst(3.f,.0f,vabs(r-onda));c=v3(c.x*(1.f+k*.65f),c.y*(1.f+vabs(k)*-.12f),c.z*(1.f-k*.72f))*br;c=c+rgb(.5f,.6f,.7f)*an*.25f*(onda>0?1.f:0.f);
    vi mar=(vabs(qx)>.475f)|(vabs(qy)>.352f);Mat f=mate(sel(mar,rgb(.75f,.74f,.70f),c*.35f),.35f,.04f);f.ce=c;f.emi=mar?F(.0f):F(.62f);m=elige(id==1.f,f,m);
    if(man>.01f){Mat s=mate(rgb(.05f,.05f,.05f),.4f,.05f);s.ce=mix(rgb(.12f,.38f,1.f),rgb(1.1f,.50f,.08f),sat(p.x+.5f));s.emi=F(.9f);m=elige(id==2.f,s,m);m=elige(id==3.f,mate(rgb(.75f,.75f,.78f),.25f,.10f),m);m=elige(id>9.f,M.mat(lm(p),n,rd,id-10.f),m);}return m;}
  V3 fondo(V3)const{return rgb(.020f,.024f,.038f);}
};
// ================= REJA de pixeles: con cada temblor la rejilla cae en otro lugar y llena los huecos (3 × 3 por pixel)
struct Reja:Base{ float sx=0,sy=0,alto=1;int ns=0;float cre=0; static constexpr float S=.48f;static constexpr int NX=10,NY=17;
  Reja(){cerca=2;lejos=40;eps=.003f;pasos=140;paso=.8f;luz.L={-.55f,.65f,-.65f};luz.c={1.2f,1.2f,1.3f};luz.cielo={.35f,.40f,.50f};luz.suelo={.10f,.10f,.13f};luz.lsom=1.5f;luz.contra={.4f,.7f,1.f};luz.cL={.6f,.6f,.4f};}
  static V3 ima(vf x,vf y){return GAT.en(clamp(x/(S*NX)*.60f+.445f,.002f,.998f),clamp(.36f-y/(S*NX)*.45f,.002f,.998f));}
  vf lleno(vi a,vi b)const{alignas(64) static const float O[16]={4,0,7,2,8,5,6,3,1,0,0,0,0,0,0,0};vf o=recoge(O,a+b*3);return sat(F((float)ns+cre)-o);}
  vf d2(V3 p,vf&id,V3&c)const{const float f=S/3;vf cx=clamp(vfloor(p.x/S+NX*.5f),0,NX-1),cy=clamp(vfloor(p.y/S+NY*.5f),0,NY-1);vf x0=(cx+.5f-NX*.5f)*S,y0=(cy+.5f-NY*.5f)*S;vf ax=clamp(vfloor((p.x-x0)/f+1.5f),0,2),ay=clamp(vfloor((p.y-y0)/f+1.5f),0,2);vf xf=x0+(ax-1.f)*f,yf=y0+(ay-1.f)*f;vf l=lleno(toi(ax),toi(ay));
    V3 g=lum3(ima(x0,y0)),h=ima(xf,yf);(void)g;V3 cg=ima(x0,y0);vf z=p.z;vf hc=.10f+vmin(lum3(cg).x,1.2f)*.10f*alto;vf hf=(.10f+vmin(lum3(h).x,1.2f)*.07f)*l;vf d=vmax(vmax(vabs(p.x-x0),vabs(p.y-y0))-S*.5f+.010f,-z-hc);id=F(0);c=cg;vf e=vmax(vmax(vabs(p.x-xf),vabs(p.y-yf))-f*.5f+.005f,-z-hc-hf);vi si=(l>.02f)&(e<=d+.004f);id=si?F(1):id;c=sel(si,mix(rgb(1.1f,1.3f,1.5f),h,sst(.35f,1.f,l)),c);d=vmin(d,l>.02f?e:F(9));d=vmax(d,z-.3f);
    vf lx=(p.x-sx)/S+NX*.5f,ly=(p.y-sy)/S+NY*.5f;vf gx=vabs(lx-vround(lx))*S,gy=vabs(ly-vround(ly))*S;vf w=vmax(vmin(gx,gy)-.011f,vabs(z+.66f)-.011f);w=vmax(w,vmax(vabs(p.x-sx)-S*NX*.5f-.011f,vabs(p.y-sy)-S*NY*.5f-.011f));id=w<d?F(2):id;return vmin(d,w);}
  vf d(V3 p)const{vf i;V3 c;return d2(p,i,c);} vf df(V3 p)const{return d(p);} vf ds(V3 p)const{vf i;V3 c;return d2(p,i,c)+(i==2.f?F(.02f):F(0));}
  Mat mat(V3 p,V3 n,V3)const{vf id;V3 c;d2(p,id,c);Mat m=mate(c*.45f+rgb(.02f,.02f,.02f),.45f,.05f);m.ce=c;m.emi=F(.55f)*(.55f+.45f*sat(-n.z));Mat g=mate(rgb(.1f,.3f,.35f),.3f,.1f);g.ce=rgb(.35f,1.1f,1.3f);g.emi=F(.85f);return elige(id==2.f,g,m);}
  V3 fondo(V3)const{return rgb(.016f,.022f,.042f);}
};
// ================= RED neuronal: la foto cruza cuatro capas y sale sin grano
struct Red:Base{ float zp=-6;static constexpr int NC=4;static constexpr float DZ=1.5f,Z0=-2.25f,PX=.78f,PY=.84f;
  Red(){cerca=2;lejos=50;eps=.003f;pasos=140;luz.L={-.45f,.75f,-.5f};luz.c={1.2f,1.2f,1.5f};luz.cielo={.28f,.30f,.48f};luz.suelo={.08f,.06f,.12f};luz.lsom=3;luz.contra={.8f,.5f,1.4f};luz.cL={.6f,.5f,.4f};}
  vf d2(V3 p,vf&id,vf&iz)const{iz=clamp(vround((p.z-Z0)/DZ),0,NC-1);vf ix=clamp(vround(p.x/PX),-2,2),iy=clamp(vround(p.y/PY),-3,3);vf d=len(v3(p.x-ix*PX,p.y-iy*PY,p.z-Z0-iz*DZ))-.105f;id=F(0);cual(d,id,caja(p-v3(0,0,zp),1.5f,2.0f,.016f,.012f),1);return d*.95f;}
  vf d(V3 p)const{vf i,j;return d2(p,i,j);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{vf id,iz;d2(p,id,iz);vf dz=Z0+iz*DZ-zp;vf on=vexp(dz*dz*-5.f)+(dz<0.f?F(.22f):F(.05f));Mat m=mate(rgb(.20f,.16f,.32f),.28f,.08f);m.ce=rgb(1.1f,.55f,1.9f);m.emi=on*1.4f;
    float pas=0;for(int i=0;i<NC;i++)pas+=ss(-.05f,.45f,zp-(Z0+i*DZ));V3 c=toma(FOT,p.x/3.f+.5f,.5f-p.y/4.f,CERO+9,F(1.1f+pas*pas*pas*2.2f),mx(.7f,1,pas/4));if(pas>3)c=mix(c,FOT.en(clamp(p.x/3.f+.5f,.002f,.998f),clamp(.5f-p.y/4.f,.002f,.998f)),F(pas-3));vf bd=vmax(vabs(p.x)-1.5f,vabs(p.y)-2.f);c=mixc(c,rgb(.8f,.95f,1.f),sst(-.05f,-.035f,bd));Mat h=mate(rgb(.02f,.02f,.02f),.35f,.04f);h.ce=c;h.emi=F(.95f);(void)n;return elige(id==1.f,h,m);}
  V3 fondo(V3 d)const{return mix(rgb(.020f,.018f,.045f),rgb(.055f,.040f,.10f),sat(d.y*1.4f+.5f));}
};
static void hilosRed2(Buf&B,const Cam&c,const Red&e){for(int a=0;a<3;a++){float zm=Red::Z0+(a+.5f)*Red::DZ-e.zp;float on=std::exp(-zm*zm*2.2f)+(zm<0?.12f:.05f);for(int i=0;i<35;i++)for(int k=0;k<3;k++){int x=i%5-2,y=i/5-3,x2=std::min(2,std::max(-2,x+(int)(azar(i*3+k,a+1)*3)-1)),y2=std::min(3,std::max(-3,y+(int)(azar(i*3+k,a+9)*3)-1));linea3(B,c,{{x*Red::PX,y*Red::PY,Red::Z0+a*Red::DZ},{x2*Red::PX,y2*Red::PY,Red::Z0+(a+1)*Red::DZ}},.010f,.010f,f3{.55f,.30f,1.f}*(on*1.5f),.8f,true);}}}
