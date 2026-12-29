#pragma once
#include "com.h"
static Tex TP,TR_,TZ;
// ================= MÉXICO en relieve real (Terrarium) con la distribución de la especie (registros de iNaturalist, grado de investigación)
struct Mapa:Base{ float ln=0,ls=0; static f3 en(float lon,float lat,float y=0){return{((lon+118.5f)/32.5f-.5f)*10,y,((lat-13.5f)/20.f-.5f)*6.667f};}
  Mapa(){luz.L={-.65f,.52f,.40f};luz.c={2.7f,2.4f,1.95f};luz.cielo={.18f,.23f,.32f};luz.suelo={.04f,.05f,.06f};luz.cL={.5f,.4f,.8f};luz.contra={.3f,.4f,.5f};luz.lsom=.8f;luz.pen=8;cerca=.5f;lejos=40;eps=.0032f;paso=.50f;pasos=260;}
  vf alt(V3 p,vf&pa,vf&re,vf&z)const{vf u=p.x*.1f+.5f,w=.5f-p.z*(1.f/6.667f);vi in=(u>0.f)&(u<1.f)&(w>0.f)&(w<1.f);pa=in?TP.en(u,w):F(0);re=in?TR_.en(u,w):F(0);z=in?TZ.en(u,w):F(0);vf ti=sst(.12f,.36f,pa),mx_=sst(.50f,.85f,pa);return ti*.035f+mx_*.07f+re*.40f*(.35f+.65f*mx_)*ti-.015f;}
  vf dd(V3 p,vf*id)const{vf a,b,z;vf d=p.y-alt(p,a,b,z),m=p.y;if(id)*id=d<m?F(0):F(1);return vmin(d,m);}
  vf d(V3 p)const{return dd(p,nullptr);} vf df(V3 p)const{vf i;vf x=dd(p,&i);return x-(i>.5f?noise(p.x*9.f+T*.3f,p.z*9.f)*.005f:noise(p.x*60.f,p.z*60.f)*.004f);}
  NOI Mat mat(V3 p,V3 n,V3)const{vf id,pa,re,z;dd(p,&id);alt(p,pa,re,z);vf f=fbm(p.x*5.f,p.z*5.f,4);vf mxx=sst(.50f,.85f,pa);vf sel_=sst(1.2f,3.0f,p.x)*sst(.4f,-.8f,p.z);V3 a=mix(rgb(.35f,.23f,.125f),rgb(.075f,.125f,.045f),sat(sel_+sst(.12f,.02f,re)*.45f+f*.3f-.12f));a=mixc(a,rgb(.44f,.33f,.22f),sst(.35f,.65f,re));V3 g=rgb(.075f,.078f,.078f)*(.7f+.6f*f);V3 c=mix(g,a,mxx);vf sur=sst(-.75f,-1.15f,p.z);vf k=z*mix(F(ln),F(ls),sur);c=mixc(c,rgb(.22f,.42f,.07f),k*.85f);Mat L=mate(c,.85f,.03f);L.emi=k*.85f;L.ce=rgb(.62f,.92f,.16f);Mat M=mate(mix(rgb(.008f,.028f,.050f),rgb(.030f,.105f,.130f),sst(0.f,.22f,pa)),.28f,.05f);return elige(id<.5f,L,M);}
  V3 fondo(V3)const{return rgb(.006f,.012f,.020f);}
};
// ================= TEJIDO que guarda agua: células de parénquima vistas en el corte. 1 unidad = 150 µm (una célula)
struct Mol{f3 p;float s,a;int tipo;}; // 0 agua · 1 sacarosa (dos anillos)
struct Tej:Base{ float tur=1,az=0; std::vector<Mol> m; std::vector<int> cel[1]; 
  Tej(){luz.L={-.45f,.80f,-.45f};luz.c={2.5f,2.5f,2.4f};luz.cielo={.20f,.27f,.34f};luz.suelo={.05f,.07f,.05f};luz.cL={.4f,.5f,.8f};luz.contra={.9f,1.1f,1.1f};luz.lsom=1.6f;luz.pen=8;luz.grosor=.25f;cerca=.4f;lejos=40;eps=.0022f;paso=.80f;pasos=170;psom=24;luz.niebla=.045f;}
  struct Vo{vf b,id,cx,cz;};
  static NOI Vo voro(vf x,vf y){vf X=vfloor(x),Y=vfloor(y);vf m1=F(9),ax=F(0),ay=F(0),id=F(0);for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){vf cx=X+(float)i,cy=Y+(float)j;vi h=hashi(toi(cx)*3+7,toi(cy)*5+1);vf px=cx+.5f+(h2f(h)-.5f)*.62f,py=cy+.5f+(h2f(h*5+7)-.5f)*.62f;vf d=(px-x)*(px-x)+(py-y)*(py-y);vi q=d<m1;ax=q?px:ax;ay=q?py:ay;id=q?h2f(h*11+3):id;m1=q?d:m1;}
    vf b=F(9);for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){vf cx=X+(float)i,cy=Y+(float)j;vi h=hashi(toi(cx)*3+7,toi(cy)*5+1);vf px=cx+.5f+(h2f(h)-.5f)*.62f,py=cy+.5f+(h2f(h*5+7)-.5f)*.62f;vf ux=px-ax,uy=py-ay;vf l=ux*ux+uy*uy;vf d=((ax+px)*.5f-x)*ux+((ay+py)*.5f-y)*uy;b=l>1e-4f?vmin(b,d/vsqrt(l+1e-9f)):b;}return{b,id,ax,ay};}
  vf alto(const Vo&v_)const{vf a=v_.b;vf h=vsqrt(vmax(1.f-(1.f-sat(a*(1.f/.44f)))*(1.f-sat(a*(1.f/.44f))),0.f));return (.10f+.42f*tur)*h*(.80f+.35f*v_.id);}
  static vf uno(V3 p,const Mol&w,vf*id){V3 q=p-v(w.p);vf bo=len(q)-(w.tipo?.30f:.17f)*w.s;if(!any(bo<.25f)){if(id)*id=F(0);return bo;}q=rz(ry(q,w.a),w.a*.7f)*(1/w.s);vf d,I=F(0);if(w.tipo==0){d=len(q)-.085f;vf h=vmin(len(q-v3(.080f,.055f,0))-.052f,len(q-v3(-.080f,.055f,0))-.052f);I=h<d?F(2):F(1);d=vmin(d,h);}
    else{d=F(9);for(int k=0;k<6;k++){float a=k*1.0472f;f3 c={-.140f+.092f*std::cos(a),.092f*std::sin(a),(k%2)*.030f};cual(d,I,len(q-v(c))-.046f,k==1?4:3);}for(int k=0;k<5;k++){float a=k*1.2566f+.6f;f3 c={.140f+.080f*std::cos(a),.080f*std::sin(a),(k%2)*.026f};cual(d,I,len(q-v(c))-.044f,k==1?4:3);}cual(d,I,len(q-v3(.0f,-.055f,.02f))-.048f,4);cual(d,I,len(q-v3(-.20f,.165f,.0f))-.042f,4);cual(d,I,len(q-v3(.21f,-.145f,.0f))-.042f,4);}
    if(id)*id=I;return bo<.25f?d*w.s:bo;}
  vf ds(V3 p)const{SB=true;vf x=dd(p,nullptr);SB=false;return x;}
  NOI vf dd(V3 p,vf*id)const{vf d,I=F(0);vf t=p.y-.66f;if(SB||any(t<.35f)){Vo o=voro(p.x,p.z);vf h=alto(o);vf w=.070f*sst(.036f,.010f,o.b)+.02f;h=vmax(h*sst(.012f,.055f,o.b),w+.10f*tur);d=(p.y-h-.004f*noise(p.x*30.f,p.z*30.f))*.45f;}else d=t;if(!SB)for(auto&w:m){if(w.s<.03f)continue;vf i1;vf x=uno(p,w,&i1);I=x<d?i1:I;d=vmin(d,x);}if(id)*id=I;return d;}
  vf d(V3 p)const{return dd(p,nullptr);} vf df(V3 p)const{return dd(p,nullptr);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,&id);Vo o=voro(p.x,p.z);vf nv=sat(-dot(n,rd));vf li=sst(.040f,.016f,o.b);vf nu=noise3(v3(p.x*5.f,p.y*5.f,p.z*5.f));vf k=sst(0.f,.30f,F(az*1.30f)-o.id);V3 ag=mix(rgb(.006f,.055f,.085f),rgb(.040f,.19f,.20f),nu*.55f+o.id*.55f);V3 am=mix(rgb(.25f,.065f,.003f),rgb(.56f,.21f,.016f),nu*.7f+o.id*.35f);V3 c=mix(ag,am,k)+rgb(.16f,.17f,.0f)*(k*(1.f-k)*3.f);vf dx=p.x-o.cx-.12f,dz=p.z-o.cz+.05f;vf nuc=vexp(-(dx*dx+dz*dz)*190.f)*(1.f-k);c=mixc(c,rgb(.62f,.72f,.50f),nuc*.45f);
    vf gt=noise(p.x*23.f,p.z*23.f);c=c*(.86f+.24f*gt);vf hal=vexp(-(o.b-.10f)*(o.b-.10f)*260.f);Mat C=mate(c,.10f,.05f,.45f);C.emi=bor(nv,1.8f)*.22f+hal*.22f;C.ce=mix(rgb(.45f,.95f,1.05f),rgb(1.1f,.62f,.16f),k);Mat Pa=mate(mix(rgb(.42f,.52f,.24f),rgb(.66f,.72f,.42f),gt),.5f,.04f,.5f);Pa.emi=F(.16f);Pa.ce=rgb(.75f,.92f,.5f);Mat m_=elige(li>.5f,Pa,C);
    auto q=[&](f3 col,float e){Mat x=mate(v(col),.22f,.05f,.4f);x.emi=bor(nv,2.f)*e;x.ce=v(col)*1.6f;return x;};return elige(id<.5f,m_,elige(id<1.5f,q({.10f,.42f,.95f},.6f),elige(id<2.5f,q({.80f,.88f,.95f},.3f),elige(id<3.5f,q({.98f,.62f,.12f},.6f),q({.92f,.20f,.06f},.5f)))));}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f,r.y*3.f,3);return mix(rgb(.006f,.016f,.022f),rgb(.030f,.070f,.080f),n);}
};
