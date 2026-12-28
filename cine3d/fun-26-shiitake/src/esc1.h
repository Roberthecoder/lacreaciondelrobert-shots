#pragma once
#include "hongo.h"
#include "reb.h"
// ================= 1. TABLA: un shiitake crudo se parte en dos y se abre; alrededor, enteros y rebanadas. 1 unidad ≈ radio del sombrero (3.5 cm)
struct Tabla:Base{ float cu=1,abre=1,plato=0;Rebs RP;float kny=9; Shi H,A,B2,C;
  Tabla(){luz.L={-.62f,.80f,-.42f};luz.c={2.9f,2.6f,2.15f};luz.cielo={.26f,.29f,.35f};luz.suelo={.15f,.10f,.07f};luz.cL={.8f,.35f,.6f};luz.contra={.55f,.45f,.32f};luz.lsom=3.0f;luz.pen=7;luz.grosor=.20f;cerca=.4f;lejos=60;eps=.0022f;paso=.86f;pasos=240;
    H.se=1.f;H.ab=.92f;H.alto=.62f;A.se=2.3f;A.ab=.55f;A.alto=.55f;B2.se=4.1f;B2.ab=1.f;B2.alto=.55f;C.se=5.7f;C.ab=.8f;C.alto=.6f;}
  static constexpr float Y=.96f; // alto del centro del sombrero cuando está parado
  static constexpr float YAW=.62f;
  // media pieza: lado -1 izquierda, 1 derecha. Coordenadas propias (x = normal del corte)
  V3 loc(V3 p,int s)const{float a=abre;f3 c=s<0?mx(f3{-.03f*cu,Y,0},f3{-.22f,Y,-.35f},a):mx(f3{.03f*cu,Y,0},f3{1.08f,Y,.85f},a);return ry(p-v(c),YAW+(s<0?.95f:-1.30f)*a);}
  struct R{vf d,k,id;};
  R todo(V3 p,float pad=.2f)const{R o;o.d=vmin(p.y,F(50));o.k=F(0);o.id=F(0);auto pon=[&](vf d,float k,vf id){vi m=d<o.d;o.d=m?d:o.d;o.k=m?F(k):o.k;o.id=m?id:o.id;};
    // tabla de cortar
    vf tb=caja(ry(p-v3(.1f,-.05f,.5f),.10f),3.6f,.16f,3.0f,.07f);pon(tb,1,F(0));
    {vf bo=len(p-v3(0,.75f,0))-2.2f;if(any(bo<pad)){if(cu<=0){vf id;V3 q=ry(p-v3(0,Y,0),YAW);vf d=H.d(q,id);pon(bo<pad?vmax(d,bo):bo,2,id);}else for(int s=-1;s<=1;s+=2){vf id;V3 q=loc(p,s);vf d=H.d(q,id);d=smax(d,-q.x*(float)s,.012f);pon(bo<pad?vmax(d,bo):bo,s<0?3:4,id);}}else pon(vmax(bo,pad),2,F(0));}
    auto hongo=[&](const Shi&S,f3 c,float e,float gx,float gy,float k){vf bo=len(p-v(c))-1.45f*e;if(!any(bo<pad)){pon(vmax(bo,pad),k,F(0));return;}V3 q=rx(ry(p-v(c),gy),gx)*(1/e);vf id;vf d=S.d(q,id)*e;pon(bo<pad?d:bo,k,id);};
    hongo(A,PA,.72f,.35f,.4f,5);if(plato<.5f)hongo(B2,PB,.80f,2.62f,.9f,6);hongo(C,PC,.92f,.10f,2.f,7);
    // cuchillo
    if(kny<5){V3 q=ry(p-v3(0,kny,0),YAW);vf z=q.z+.6f;vf fi=vmax(vabs(q.x)-(.004f+sat(q.y/1.1f)*.030f),vmax(-q.y+.10f*vmax(-z-1.2f,0.f)*vmax(-z-1.2f,0.f),q.y-1.05f));fi=vmax(fi,vmax(-z-2.6f,z-3.4f));pon(fi*.8f,8,F(0));pon(caja(q-v3(0,.62f,4.6f),.13f,.30f,1.8f,.10f),9,F(0));}
    if(plato>.0f){V3 w=p-v(PL);vf bp=vmax(vsqrt(w.x*w.x+w.z*w.z)-1.75f,w.y-1.1f);if(any(bp<pad)){pon(bp<pad?vmax(platoDi(w,1.72f),bp):bp,12,F(0));vf k;vf x=RP.d(p,k,pad*1.5f);x=bp<pad?x:bp+.1f;vi m=x<o.d;o.d=m?x:o.d;o.k=m?20.f+k:o.k;}else pon(vmax(bp,pad),12,F(0));}
    return o;}
  f3 PA{-1.95f,.80f,1.75f},PB{2.05f,.62f,.35f},PC{1.0f,.98f,2.75f};
  f3 PL{.70f,.10f,-2.15f};
  vf d(V3 p)const{return todo(p).d;} vf ds(V3 p)const{return todo(p,1.1f).d;}
  const Shi& cual(int k)const{return k==5?A:k==6?B2:k==7?C:H;}
  V3 enH(V3 p,int k)const{if(k==2)return ry(p-v3(0,Y,0),YAW);if(k==3||k==4)return loc(p,k==3?-1:1);if(k==5)return rx(ry(p-v(PA),.4f),.35f)*(1/.72f);if(k==6)return rx(ry(p-v(PB),.9f),2.62f)*(1/.80f);return rx(ry(p-v(PC),2.f),.10f)*(1/.92f);}
  vf df(V3 p)const{R o=todo(p);vf x=F(0);for(int k=2;k<=7;k++){vi m=(o.k>k-.5f)&(o.k<k+.5f);if(!any(m))continue;V3 q=enH(p,k);vf f=cual(k).fino(q,o.id);if(k==3||k==4)f=vabs(q.x)<.016f?noise(q.y*40.f,q.z*40.f)*.004f:f;x=m?f:x;}return o.d-x;}
  Mat mat(V3 p,V3 n,V3 rd)const{R o=todo(p);V3 cb=madera(p.x*.8f+3.f,p.z,rgb(.20f,.110f,.055f),rgb(.40f,.250f,.135f));vf raya=sst(.60f,.72f,noise(p.x*1.1f+p.z*7.f,p.z*1.6f-p.x*.4f));cb=cb*(1.f-.10f*raya);Mat m=mate(cb,.55f,.04f);m=elige(o.k<.5f,mate(madera(p.z*.5f,p.x,rgb(.050f,.034f,.028f),rgb(.115f,.078f,.058f)),.45f,.045f),m);
    for(int k=2;k<=7;k++){vi e=(o.k>k-.5f)&(o.k<k+.5f);if(!any(e))continue;V3 q=enH(p,k);Mat M=cual(k).mat(q,o.id);if(k==3||k==4){Mat K=mate(cual(k).corte(v3(q.z,q.y,F(0))),.50f,.045f,.60f);M=elige(vabs(q.x)<.016f,K,M);}m=elige(e,M,m);}
    Mat ac=mate(rgb(.60f,.61f,.62f),.24f,.62f);{V3 q=ry(p-v3(0,kny,0),YAW);vf pu=noise(q.z*3.f,q.y*70.f)*.6f+noise(q.z*9.f,q.y*150.f)*.4f;vf fil=sst(.20f,.15f,q.y);ac.a=mix(rgb(.13f,.135f,.14f),rgb(.27f,.28f,.29f),pu);ac.a=mixc(ac.a,rgb(.50f,.51f,.52f),fil);ac.emi=F(1.f);ac.ce=rgb(.20f,.21f,.23f)*(vexp(-(q.y-.62f-q.z*.10f)*(q.y-.62f-q.z*.10f)*14.f)*(.6f+.5f*pu)+fil*.6f);}m=elige((o.k>7.5f)&(o.k<8.5f),ac,m);m=elige((o.k>8.5f)&(o.k<9.5f),mate(rgb(.045f,.030f,.024f),.4f,.05f),m);if(plato>0){m=elige((o.k>11.5f)&(o.k<12.5f),platoM(p-v(PL),1.72f),m);vi e=o.k>19.5f;if(any(e))m=elige(e,RP.mat(p,o.k-20.f),m);}return m;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z);V3 c=mix(rgb(.030f,.022f,.018f),rgb(.075f,.065f,.060f),sst(-.3f,.7f,r.y));vf ve=sst(.62f,.36f,vabs(a+.55f))*sst(.02f,.12f,r.y)*sst(.85f,.6f,r.y);return c+rgb(1.0f,.85f,.60f)*(ve*.5f);}
  V3 reflejo(V3 r)const{vf ve=sst(.60f,.40f,vabs(vatan2(r.x,-r.z)+.85f))*sst(.20f,.32f,r.y)*sst(.95f,.85f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(3.6f,3.3f,2.8f)*ve;}
};
