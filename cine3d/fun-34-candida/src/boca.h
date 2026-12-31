#pragma once
#include "busto.h"
// ================= BOCA de frente (ref. fotos PMC2807722 y Thrush.JPG de Wikimedia). 1 = 1 cm
static inline vf anil(vf x,vf y,float a,float b){vf u=x/a,w=y/b;vf k0=vsqrt(u*u+w*w+1e-6f);vf p=u/a,q=w/b;return k0*(k0-1.f)/vmax(vsqrt(p*p+q*q),1e-4f);}
struct Boca:Base{float ab=1,pl=0,cap_=0,alg=0;f3 cp{0,0,0};float cinc=.2f;float len_=0;
  Boca(){cerca=3;lejos=44;eps=.006f;pasos=150;paso=.80f;psom=22;luz.L={-.30f,.50f,-.95f};luz.c={1.95f,1.78f,1.62f};luz.cielo={.27f,.29f,.35f};luz.suelo={.17f,.10f,.09f};luz.lsom=3.2f;luz.pen=6;luz.grosor=.30f;luz.contra={.5f,.55f,.7f};luz.cL={.8f,.3f,-.2f};}
  float hy()const{return .12f+1.80f*ab;}
  NOI vf cav(V3 p)const{vf e=anil(p.x,p.y,2.42f,hy());vf h=vmax(e,p.z-3.f);vf c=elip(p-v3(0,-.05f,4.0f),2.75f,.75f+1.95f*ab,3.6f);return smin(h,c,.5f);}
  NOI vf cara(V3 p)const{V3 a=v3(vabs(p.x),p.y,p.z);vf d=elip(p-v3(0,.6f,7.2f),6.9f,10.f,7.2f);
    d=smin(d,elip(p-v3(0,-4.7f,1.5f),2.3f,1.6f,1.7f),1.4f);vf na=cono(p,{0,7.4f,-.2f},{0,4.45f,-1.35f},.62f,.80f);na=smin(na,elip(a-v3(.92f,4.15f,-.45f),.60f,.55f,.70f),.40f);na=smax(na,-elip(a-v3(.46f,3.62f,-.78f),.27f,.26f,.40f),.12f);d=smin(d,na,.55f);
    d=d+.10f*vexp(-p.x*p.x*9.f)*sst(2.2f,2.6f,p.y)*sst(3.7f,3.3f,p.y); // surco sobre el labio
    float h=hy();vf yy=p.y+(p.y>0.f?vexp(-p.x*p.x*5.f)*.13f:F(0));vf e=anil(p.x,yy,2.62f,h+.12f);vf zl=.085f*p.x*p.x-.02f;vf an=sat(1.f-p.x*p.x*(1/7.6f));vf rl=(p.y>0.f?F(.36f):F(.47f))*(.45f+.55f*an);vf q=(p.z-zl)*.85f;vf la=vsqrt(e*e+q*q)-rl;
    d=smax(d,-anilz(p,h),.25f);return smin(d,la,.22f);}
  vf anilz(V3 p,float h)const{return smin(vmax(anil(p.x,p.y,2.55f,h+.06f),p.z-3.f),elip(p-v3(0,-.05f,4.0f),2.75f,.75f+1.95f*ab,3.6f),.5f);}
  NOI vf lengua(V3 p)const{float b=-1.45f-.30f*(ab-1)-len_*.1f;V3 q=rx(p-v3(0,b+.06f,2.55f),-.10f);vf d=elip(q,1.80f,.92f,2.95f);d=smin(d,elip(p-v3(0,b+.10f,4.9f),1.85f,1.15f,1.6f),.6f);return d+.11f*vexp(-p.x*p.x*16.f)*sst(.2f,1.4f,p.z)*sst(5.5f,3.5f,p.z)*sst(b-.1f,b+.4f,p.y);}
  // dientes en arco: s=1 arriba, -1 abajo
  NOI vf dien(V3 p,float s,vf&en)const{float R=s>0?2.0f:1.84f,yc=s>0?.42f+.86f*ab:-.55f-1.15f*ab,yg=s>0?yc+.62f:yc-.62f;vf x=p.x*(1/R),z=(p.z-2.75f)*(1/(R*1.12f));vf rr=vsqrt(x*x+z*z);vf a=vatan2(x,-z);const float da=.395f;vf i=clamp(vfloor(a/da),-4.f,3.f);vf l=(a-(i+.5f)*da)*(R*.98f),r=(rr-1.f)*(R*1.05f);vf ce=vabs(i+.5f);vf an=F(.395f)-.022f*(ce-.5f);vf h=F(.52f)-(vabs(ce-1.5f)<.2f?F(.05f):F(0));V3 q=v3(l,p.y-yc,r);q.z=q.z+(q.y*s)*.06f;vf d=caja3(q,an,h,F(.17f)+.05f*ce,.13f);
    vf gy_=(p.y-yg)*.9f+.08f*vcos(l*(6.28f/.79f));vf g=vsqrt(gy_*gy_+r*r)-.33f;g=vmax(g,p.z-4.2f);en=g<d?F(4):F(3);return vmin(d,g)*.86f;}
  static vf caja3(V3 q,vf a,vf b,vf c,float r){vf x=vabs(q.x)-(a-r),y=vabs(q.y)-(b-r),z=vabs(q.z)-(c-r);vf X=vmax(x,0.f),Y=vmax(y,0.f),Z=vmax(z,0.f);return vsqrt(X*X+Y*Y+Z*Z)+vmin(vmax(x,vmax(y,z)),0.f)-r;}
  vf bola(V3 p)const{V3 q=p-v(cp);vf r=len(q);if(!any(r<cinc+.7f))return r-cinc-.3f;return r-cinc*(1.f+.22f*(gran(q*(2.6f/cinc*.6f))-.45f)+.07f*(noise3(q*(11.f/cinc))-.5f));}
  NOI vf dd(V3 p,vf&id)const{vf d=cara(p);id=F(0);vf e;for(int s=1;s>-2;s-=2){vf x=dien(p,s,e);id=x<d?e:id;d=vmin(d,x);}cual(d,id,elip(p-v3(0,.62f+.3f*(ab-1),6.3f),.30f,.62f,.30f),5);
    cual(d,id,lengua(p),2);if(cap_>0)cual(d,id,cap(p,cp-f3{.62f,.10f,.42f},cp+f3{.62f,.10f,-.42f},.36f*cap_),6);if(alg>0)cual(d,id,bola(p)*.8f,7);return d;}
  NOI vf d(V3 p)const{vf i;return dd(p,i);}
  // placas: 0..1; empiezan en islas y crecen (sobre la lengua y por dentro de los cachetes)
  NOI vf placa(V3 p,vf id)const{if(pl<=0)return F(0);vf n=fbm(p.x*1.5f+4.f,p.z*1.15f+p.y*.6f+2.f,4),m=n+.24f-.10f*p.x*p.x-.03f*(p.z-2.5f)*(p.z-2.5f);vf c=fbm(p.z*1.5f+9.f,p.y*1.4f+1.f,4)-.05f;vf in=sst(.35f,.8f,p.z)*sst(1.45f,1.9f,vabs(p.x))*sst(.40f,.20f,anilz(p,hy()));m=id==2.f?m:c*in;m=m+(noise3(p*7.f)-.5f)*.16f;float u=mx(.90f,.40f,pl);return sst(u,u+.20f,m)*((id==2.f)|(id==0.f)?F(1):F(0));}
  static vf puntos(V3 p){vf x=p.x*3.3f,z=p.z*2.9f+p.y*2.9f;vf X=vfloor(x),Z=vfloor(z);vi h=hashi(toi(X)*5+1,toi(Z)*9+4);vf a=h2f(h),b=h2f(h*5+7);vf u=x-X-.5f-(a-.5f)*.5f,w=z-Z-.5f-(b-.5f)*.5f;return sst(.27f,.13f,vsqrt(u*u+w*w))*(h2f(h*11+3)>.25f?F(1):F(0));}
  NOI vf df(V3 p)const{vf id;vf d=dd(p,id);vf pq=placa(p,id);vf le=(noise(p.x*15.f,p.z*15.f+p.y*15.f)-.5f)*.045f+puntos(p)*.018f;vf cu=pq*(.055f+.075f*gran(p*3.6f));vf r=id==2.f?le*(1.f-pq*.6f)+cu:F(0);vf po=(noise3(p*11.f)-.5f)*.010f;vf lab=sst(3.0f,2.5f,vabs(p.x))*sst(-3.f,-2.3f,p.y)*sst(3.f,2.3f,p.y)*vsin(p.x*15.f+noise(p.x*3.f,p.y*2.f)*5.f)*.010f;r=id==0.f?po+lab+cu:r;return d-r;}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf g=gran(p*1.7f);V3 sk=mix(rgb(.50f,.265f,.17f),rgb(.64f,.37f,.25f),g);Mat m=mate(sk,.50f,.035f,.30f);
    float h=hy();vf e=anil(p.x,p.y,2.62f,h+.12f);vf lb=sst(.50f,.36f,e+(p.y>0.f?F(.10f):F(0)))*sst(1.6f,.9f,p.z);Mat L=mate(mix(rgb(.52f,.145f,.12f),rgb(.66f,.24f,.20f),g),.32f,.05f,.40f);vf in=sst(.30f,.75f,p.z)*sst(.45f,.25f,anilz(p,h));Mat I=mate(mix(rgb(.50f,.10f,.09f),rgb(.66f,.18f,.16f),g)*mix(F(1),F(.45f),sst(3.f,7.f,p.z)),.24f,.06f,.45f);m={mixc(m.a,L.a,lb),mix(m.rug,L.rug,lb),mix(m.esp,L.esp,lb),mix(m.sss,L.sss,lb),F(0),v3(0,0,0)};m=elige(in>.5f,I,m);
    vf pq=placa(p,id);vf gr=gran(p*5.f);Mat T_=mate(mixc(mix(rgb(.60f,.18f,.17f),rgb(.76f,.33f,.30f),noise(p.x*13.f,p.z*13.f+p.y*13.f)),rgb(.60f,.075f,.07f),puntos(p)*.8f),.30f,.06f,.42f);m=elige(id==2.f,T_,m);V3 pc=mix(rgb(.62f,.55f,.38f),rgb(.82f,.78f,.65f),gr);vf kp=pq*(id==2.f?1.f-.75f*puntos(p):F(1));m.a=mixc(m.a,pc,kp);m.rug=mix(m.rug,F(.62f),pq);m.esp=mix(m.esp,F(.035f),pq);m.emi=m.emi+pq*(id==0.f?F(.30f):F(.04f));m.ce=mix(m.ce,rgb(.95f,.88f,.72f),pq);
    m=elige(id==3.f,mate(mix(rgb(.72f,.66f,.54f),rgb(.84f,.81f,.73f),noise(p.x*5.f,p.y*2.f)),.16f,.06f,.35f),m);m=elige(id==4.f,mate(mix(rgb(.60f,.19f,.18f),rgb(.72f,.29f,.26f),g),.26f,.06f,.4f),m);m=elige(id==5.f,I,m);
    V3 q=p-v(cp);vf la=q.x*.82f+q.y*.13f-q.z*.55f;m=elige(id==6.f,mate(sel(la>.02f,rgb(.86f,.86f,.84f),rgb(.05f,.42f,.52f)),.14f,.07f,.2f),m);m=elige(id==7.f,mate(rgb(.80f,.80f,.80f)*(.70f+.4f*gran(q*4.f)),.95f,.01f,.35f),m);return m;}
  NOI V3 fondo(V3 d)const{return mix(rgb(.10f,.12f,.16f),rgb(.30f,.34f,.40f),sat(d.y+.5f));}
};
// ================= PAREJA de perfil. 1 = 10 cm. Los dos inclinan la cabeza al revés, como en un beso.
struct Pareja:Base{Bus a,b;float rol=.52f,noche=0;
  Pareja(){cerca=2;lejos=60;eps=.005f;pasos=150;paso=.80f;psom=24;b.yaw=PI;luz.L={-.35f,.72f,-.62f};luz.c={2.5f,2.05f,1.55f};luz.cielo={.20f,.25f,.38f};luz.suelo={.16f,.09f,.06f};luz.lsom=5;luz.grosor=.25f;luz.contra={1.5f,.95f,.5f};luz.cL={.3f,.5f,1.f};}
  V3 q_(V3 p,const Bus&u,float r)const{V3 q=u.loc(p);vf k=sst(-2.3f,-1.2f,q.y)*r;vf c=vcos(k),s=vsin(k),y=q.y+.52f;return v3(q.x,y*c-q.z*s-.52f,q.z*c+y*s);}
  static vf corto(V3 q){vf li=q.y-.70f+sst(.75f,-.25f,q.x)*.95f;return sst(-.03f,.05f,li)*sst(.30f,.36f,rho2(q.x,q.y*.9f));}
  static vf largo(V3 q){vf z=vabs(q.z);vf s=elip(q-v3(.03f,.51f,0),1.05f,.86f,.86f);s=smax(s,(q.x-.46f)-sst(.35f,.95f,q.y)*.50f,.10f);vf c=cono(v3(q.x,q.y,z),{-.35f,.25f,.62f},{-.62f,-1.75f,.60f},.36f,.42f);c=smin(c,cono(q,{-.75f,.3f,0},{-.95f,-1.9f,0},.50f,.60f),.35f);vf m=vsin(q.z*16.f+noise(q.x*2.f,q.y*1.3f)*5.f)*.5f+vsin(q.x*23.f+noise(q.z*3.f,q.y*1.5f)*6.f)*.5f;return smin(s,c,.25f)-m*.022f;}
  NOI vf d2(V3 p,vf&id)const{id=F(1);vf d=F(1e3f);auto cab=[&](const Bus&u,float r,float k,bool L){V3 q=q_(p,u,r);vf bb=vmin(len(q-v3(.05f,.1f,0))-1.42f,elip(q-v3(-.3f,-3.4f,0),1.4f,2.7f,2.4f));vf e;if(any(bb<.3f)){e=vmin(piel(q,u),bb+1.6f);cual(d,id,e,k);if(L)cual(d,id,vmin(largo(q)*.75f,bb+1.6f),k+1);}else cual(d,id,bb+.05f,k);};cab(a,rol,10,false);cab(b,rol,20,true);return d;}
  NOI vf d(V3 p)const{vf i;return d2(p,i);}
  NOI vf df(V3 p)const{vf i;vf x=d2(p,i);V3 q=q_(p,a,rol);vf pe=corto(q)*(noise(q.x*9.f+q.y*4.f,q.z*30.f+q.y*13.f)*.035f+.04f);V3 r=q_(p,b,rol);vf h=noise(r.x*26.f+r.y*2.f,r.z*26.f)*.016f;return x-(i==10.f?pe:i==21.f?h:F(0));}
  NOI Mat mat(V3 p,V3 n,V3)const{vf id;d2(p,id);Mat m=mate(rgb(.02f,.02f,.02f));auto per=[&](const Bus&u,float r,float k,V3 p1,V3 p2,V3 r1,V3 r2,V3 pe,bool co){V3 q=q_(p,u,r);vf g=gran(q*3.f);Mat s=mate(mix(p1,p2,g),.45f,.035f,.35f);vf lb=sst(.13f,.06f,vabs(q.y+.515f))*sst(.86f,.93f,q.x)*sst(.26f,.16f,vabs(q.z));s.a=mixc(s.a,rgb(.52f,.13f,.11f),lb*.75f);V3 a_=v3(q.x,q.y,vabs(q.z));
      vf pa=sst(.030f,.012f,vabs(q.y-.035f-(q.x-.9f)*.1f))*sst(.80f,.86f,q.x)*sst(.17f,.22f,a_.z)*sst(.45f,.40f,a_.z);s.a=mixc(s.a,pe*.5f,pa); // ojos cerrados: línea de pestañas
      vf ce=sst(.05f,.02f,vabs(q.y-.30f-(q.x-.8f)*.25f))*sst(.68f,.76f,q.x)*sst(.08f,.14f,a_.z);s.a=mixc(s.a,pe,ce*.75f);if(co)s=elige(corto(q)>.5f,mate(pe*(.7f+.6f*noise(q.x*9.f+q.y*4.f,q.z*30.f)),.42f,.06f),s);
      vf ro=q.y+1.52f+.22f*sst(.7f,.2f,vabs(q.z))*sst(-.6f,.3f,q.x);s=elige(ro<0.f,mate(mix(r1,r2,noise(q.x*3.f+q.y*2.f,q.z*3.f))*(.85f+.3f*noise(q.y*60.f,q.x*9.f+q.z*9.f)),.85f,.02f),s);m=elige(id==k,s,m);m=elige(id==k+1.f,mate(pe*(.6f+.9f*noise(q.x*22.f+q.z*6.f,q.z*22.f+q.y)),.36f,.07f,.1f),m);};
    per(a,rol,10,rgb(.42f,.205f,.12f),rgb(.60f,.34f,.21f),rgb(.05f,.16f,.22f),rgb(.08f,.22f,.29f),rgb(.020f,.013f,.010f),true);per(b,rol,20,rgb(.50f,.27f,.17f),rgb(.70f,.42f,.28f),rgb(.52f,.20f,.08f),rgb(.64f,.28f,.12f),rgb(.075f,.030f,.014f),false);return m;}
  NOI V3 fondo(V3 d)const{V3 c=mix(rgb(.050f,.030f,.040f),rgb(.13f,.075f,.060f),sat(d.y*1.4f+.5f));for(int i=0;i<9;i++){float x=(azar(i,31)-.5f)*.36f,y=.06f+azar(i,32)*.24f,r=.012f+.030f*azar(i,33);vf q=rho2(d.x-x,d.y-y);c=c+rgb(.62f,.33f,.12f)*(sst(r,r*.75f,q)*(.10f+.30f*azar(i,34)));}return c;}
};
