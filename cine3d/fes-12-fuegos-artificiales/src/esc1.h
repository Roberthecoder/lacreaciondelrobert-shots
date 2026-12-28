#pragma once
#include "nucleo.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline f3 azar3(int i,int k){return{azar(i,k)*2-1,azar(i,k+50)*2-1,azar(i,k+90)*2-1};}
// ================= PUEBLO de noche: casas de azotea plana con pretil, tinacos, iglesia con dos torres y cúpula (metros)
struct Pueblo:Base{ f3 ch={-26,0,92}; float ondaR=-1;f3 ondaP={0,0,0}; bool lejosM=false;
  Pueblo(){luz.L={.1f,.9f,.6f};luz.c={.04f,.04f,.06f};luz.cielo={.050f,.066f,.115f};luz.suelo={.030f,.022f,.016f};luz.lsom=4.6f;luz.pen=5;luz.niebla=.0011f;cerca=.5f;lejos=900;eps=.03f;paso=.92f;pasos=210;psom=14;}
  static constexpr float C=9.f;
  struct Ce{vf d,dt,h,a,b;V3 q;};
  Ce celda(V3 p)const{vf ix=vround(p.x/C),iz=vround(p.z/C);vi H=hashi(toi(ix)*7+31,toi(iz)*13+17);vf a=h2f(H),b=h2f(H*5+7),c=h2f(H*11+3);vf mx5=ix-5.f*vround(ix*.2f),mz6=iz-6.f*vround((iz+2.f)/6.f)+2.f;vi calle=(vabs(mx5)<.5f)|(vabs(mz6)<.5f);
    vf cx=p.x-ch.x,cz=p.z-ch.z;calle=calle|((vabs(ix*C-ch.x)<14.f)&(vabs(iz*C-ch.z)<17.f));(void)cx;(void)cz;
    vf h=3.0f+vfloor(a*2.75f)*2.7f;V3 q=v3(p.x-ix*C-(b-.5f)*.5f,p.y,p.z-iz*C-(c-.5f)*.5f);vf wx=3.5f+b*.55f,wz=3.6f+c*.45f;
    vf ex=vabs(q.x)-wx,ez=vabs(q.z)-wz,ey=p.y-h;vf d=vmax(vmax(ex,ez),ey);{vf X=vmax(ex,0.f),Y=vmax(ey,0.f),Z=vmax(ez,0.f);d=vmin(d,0.f)+vsqrt(X*X+Y*Y+Z*Z);}
    vf hueco=vmax(vmax(ex+.22f,ez+.22f),h-.75f-p.y);d=vmax(d,-hueco);
    // tinaco negro sobre base, y cuartito de la escalera
    float R=.62f;V3 t=v3(q.x-(b-.5f)*3.6f,p.y-h+.75f,q.z-(c-.5f)*3.4f);vf tr=vsqrt(t.x*t.x+t.z*t.z);vf dt=vmax(tr-R*(1.f-.45f*sst(1.55f,2.15f,t.y)),vabs(t.y-1.25f)-.95f)-.03f;vf db=vmax(tr-.70f,vabs(t.y-.15f)-.18f);
    vf dc=vmax(vmax(vabs(q.x+1.7f)-1.25f,vabs(q.z-1.7f)-1.3f),p.y-h-1.65f);d=vmin(d,b>.45f?dc:F(9));d=vmin(d,db);dt=a>.18f?dt:F(9);
    d=calle?F(9):d;dt=calle?F(9):dt;vf bo=vmin(C*.5f-vabs(p.x-ix*C),C*.5f-vabs(p.z-iz*C));vf pad=vmax(bo,0.f)+.6f;return{vmin(d,pad),vmin(dt,pad),h,a,b,q};}
  vf iglesia(V3 p)const{V3 q=p-v(ch);vf bb=vmax(vmax(vabs(q.x)-11.f,vabs(q.z)-13.f),q.y-24.f);if(!any(bb<3.f))return bb;vf ax=vabs(q.x);
    vf na=vmax(vmax(ax-4.6f,vabs(q.z)-11.f),q.y-9.5f);vf fr=vmax(vmax(ax-6.4f,vabs(q.z+11.f)-1.1f),q.y-11.2f+vmax(ax-2.f,0.f)*.35f);
    V3 t=v3(ax-5.9f,q.y,q.z+10.6f);vf to=caja(t-v3(0,7.f,0),1.75f,7.f,1.75f,.1f);to=vmin(to,caja(t-v3(0,14.3f,0),2.0f,.28f,2.0f,.08f));vf cu=caja(t-v3(0,16.2f,0),1.45f,1.9f,1.45f,.08f);vf ar=vmin(vmax(vabs(t.x)-.62f,vabs(t.y-15.9f)-1.1f),vmax(vabs(t.z)-.62f,vabs(t.y-15.9f)-1.1f));cu=vmax(cu,-ar);to=vmin(to,cu);
    to=vmin(to,vmax(len(t-v3(0,18.f,0))-1.5f,18.f-t.y));to=vmin(to,cap(t,{0,19.4f,0},{0,20.8f,0},.07f));to=vmin(to,cap(t,{-.35f,20.3f,0},{.35f,20.3f,0},.07f));
    V3 k=q-v3(0,9.5f,4.5f);vf kr=vsqrt(k.x*k.x+k.z*k.z);vf dr=vmax(kr-3.6f,k.y-2.2f);vf cp=len(v3(k.x,k.y-2.2f,k.z))-3.7f;cp=vmax(cp,2.0f-k.y);vf li=vmax(kr-.7f,k.y-7.4f);return vmin(vmin(vmin(na,fr),to),vmin(vmin(dr,cp),vmin(li,cap(k,{0,7.f,0},{0,8.9f,0},.07f))));}
  vf d(V3 p)const{Ce c=celda(p);vf x=vmin(c.d,c.dt);x=vmax(x,p.y-11.4f);x=vmin(x,iglesia(p));return vmin(x,p.y);}
  vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{Ce c=celda(p);vf ig=iglesia(p);vf cc=c.a*7.f-vfloor(c.a*7.f);
    V3 w=rgb(.62f,.55f,.44f);w=sel(cc<.80f,rgb(.60f,.17f,.22f),w);w=sel(cc<.62f,rgb(.16f,.33f,.50f),w);w=sel(cc<.44f,rgb(.62f,.36f,.10f),w);w=sel(cc<.26f,rgb(.66f,.62f,.55f),w);
    vf gr=noise(p.x*1.3f+p.z*.7f,p.y*1.7f+p.z*.4f);w=w*(.62f+.5f*gr);vi techo=n.y>.6f;w=sel(techo,rgb(.24f,.15f,.12f)*(.7f+.6f*gr),w);
    Mat m=mate(w,.85f,.03f);
    // ventanas encendidas: rectángulos en los muros
    vf u=(vabs(n.x)>vabs(n.z)?c.q.z:c.q.x);vf fl=vfloor(p.y/2.7f),yy=p.y-fl*2.7f;vf cu=vround(u/2.3f);vf du=vabs(u-cu*2.3f),dv=vabs(yy-1.45f);vi H=hashi(toi(vround(p.x/C))*31+toi(cu)*5+toi(fl)*101,toi(vround(p.z/C))*17+toi(vabs(n.x)>vabs(n.z)?F(1):F(0)));vf rr=h2f(H);vi ven=(du<.48f)&(dv<.62f)&(vabs(n.y)<.3f)&(p.y<c.h-.6f)&(vabs(cu)<1.5f);
    vf cruz=sst(.02f,.05f,vmin(du,vabs(yy-1.6f)));vi on=ven&(rr<.40f);m.a=sel(ven,rgb(.03f,.035f,.05f),m.a);m.rug=ven?F(.2f):m.rug;vf br=h2f(H*3+1);m.ce=sel(on,mix(rgb(1.f,.50f,.17f),rgb(1.f,.72f,.38f),br),v3(0,0,0));m.emi=on?(.35f+1.0f*br)*(.35f+.65f*cruz):F(0);
    Mat ti=mate(rgb(.022f,.022f,.025f),.34f,.05f);m=elige(c.dt<vmin(c.d,ig),ti,m);
    // suelo: calle con charcos de luz de faroles
    vf lx=p.x-18.f*vround(p.x/18.f),lz=p.z-18.f*vround(p.z/18.f);vf fa=vexp(-(lx*lx+lz*lz)*.03f);Mat su=mate(rgb(.036f,.033f,.032f),.7f,.04f);su.ce=rgb(1.f,.52f,.20f);su.emi=fa*.06f;m=elige(p.y<.05f,su,m);
    V3 q=p-v(ch);Mat I=mate(rgb(.70f,.50f,.30f)*(.7f+.4f*gr),.85f,.03f);vi cup=(q.y>11.6f)&(q.z>.6f);I.a=sel(cup,rgb(.42f,.17f,.08f),I.a);I.ce=rgb(1.f,.56f,.22f);I.emi=.30f*vexp(-vabs(q.y-1.f)*.16f)*sat(.75f-n.y)+((vabs(q.y-15.9f)<1.2f)&(len(v3(vabs(q.x)-5.9f,F(0),q.z+10.6f))<1.6f)?F(.5f):F(0));m=elige(ig<vmin(vmin(c.d,c.dt),p.y),I,m);
    if(ondaR>0){vf dd=(len(p-v(ondaP))-ondaR)*.075f;vf k=vexp(-dd*dd)+.55f*vexp(-(dd+3.f)*(dd+3.f))+.28f*vexp(-(dd+6.f)*(dd+6.f));m.ce=m.ce*m.emi+(m.a*1.1f+rgb(.035f,.05f,.06f))*rgb(.55f,.85f,1.f)*(k*(.55f+.45f*sat(n.y+n.z)));m.emi=F(1);}
    return m;}
  static V3 noche(V3 r){vf e=r.y;V3 c=mix(rgb(.020f,.026f,.058f),rgb(.0035f,.0055f,.018f),sst(-.02f,.62f,e));c=c+rgb(.085f,.038f,.014f)*vexp(-vmax(e,0.f)*15.f);
    V3 g=r*F(95.f);V3 i=v3(vround(g.x),vround(g.y),vround(g.z));vi H=hashi(toi(i.x)*73+toi(i.z)*19,toi(i.y)*37+5);vf h=h2f(H);V3 f=g-i;vf es=(h>.984f?vexp(-dot(f,f)*26.f):F(0))*sst(.05f,.3f,e);return c+rgb(.8f,.9f,1.f)*(es*.55f);}
  V3 fondo(V3 r)const{V3 c=noche(r);vf a=vatan2(r.x,r.z);vf m=.030f+.060f*fbm(a*3.1f+4.f,F(.5f),5)+.075f*sst(.55f,.0f,vabs(a-.34f));vf ho=sst(.0015f,-.0015f,r.y-m);V3 ce=rgb(.0060f,.0080f,.0155f);vf gx=a*170.f,gy=r.y*260.f;vf ix=vround(gx),iy=vround(gy);vi H=hashi(toi(ix),toi(iy)+99);vf h=h2f(H);vf dx=gx-ix,dy=gy-iy;vf lu=(h>.90f+sat(r.y*1.6f)?vexp(-(dx*dx+dy*dy)*16.f):F(0))*sst(.085f,.0f,r.y);ce=ce+mix(rgb(1.f,.55f,.22f),rgb(1.f,.8f,.55f),h2f(H*7))*(lu*.8f);return mix(c,ce,ho);}
};
// ================= ESTALLIDO: bolitas encendidas que frenan con el aire y caen; cada una deja su estela (ref. fotos de Make: vol. 85 y Popular Science)
struct Flor{f3 P;float R,t0;f3 col;int n,se;float vida;float g=1;float pal=0;}; 
static f3 rumboF(int i,int n,int se){float z=1-2*(i+.5f)/n,a=i*2.39996323f+se,r=std::sqrt(std::max(0.f,1-z*z));f3 d={r*std::cos(a),z,r*std::sin(a)};return nrm(d+azar3(i+se*977,11)*.10f);}
static f3 posF(const Flor&F_,f3 d,float v,float s){float k=1-std::exp(-2.5f*s);return F_.P+d*(F_.R*v*k)+f3{0,-F_.g*F_.R*(.034f*s*s+.014f*s*s*s),0};}
static f3 satur(f3 c,float k){return{std::pow(c.x,k),std::pow(c.y,k),std::pow(c.z,k)};}
static float luzF(const Flor&f,float t){float a=t-f.t0;if(a<0)return 0;return std::exp(-a*1.5f)*1.0f*(1-ss(f.vida*.7f,f.vida,a))+1.6f*std::exp(-a*14);}
static void pintaF(Buf&B,const Cam&c,const Flor&f,float t,float gr=.0062f){float a=t-f.t0;if(a<0||a>f.vida*1.1f)return;float sx,sy,sz;
  if(proy(c,f.P,sx,sy,sz)){float px=HT*.5f/(sz*c.tv);float fl=std::exp(-a*11);mancha(B,sx,sy,f.R*.34f*px*(.55f+fl),(f.col*1.5f+f3{.40f,.34f,.26f})*(1.5f*fl),sz*.9f);
    // resplandor en el humo
    float h=std::exp(-a*1.0f)*(1-ss(f.vida*.6f,f.vida,a));mancha(B,sx,sy,f.R*.62f*px,f.col*(.070f*h),sz*.9f);}
  const int NS=14;
  for(int i=0;i<f.n;i++){f3 d=rumboF(i,f.n,f.se);float v=.86f+.22f*azar(i,f.se+5);float vi_=f.vida*(.80f+.30f*azar(i,f.se+9));float la=.12f+.80f*std::min(1.f,a*1.2f);float fin=1-ss(vi_*.62f,vi_,a);if(fin<=.003f)continue;float tit=a>vi_*.5f?.55f+.75f*azar(i+(int)(t*24)*131,3):1;
    float s0=std::max(0.f,a-la),X0=0,Y0=0,Z0=0;bool ok=proy(c,posF(f,d,v,s0),X0,Y0,Z0);
    for(int k=1;k<=NS;k++){float q=(float)k/NS,s=s0+(a-s0)*q;float X,Y,Z;bool o2=proy(c,posF(f,d,v,s),X,Y,Z);if(ok&&o2){float px=HT*.5f/(Z*c.tv);float r=std::max(.62f*U(),f.R*gr*(.40f+.60f*q)*px);float e=fin*tit*(.05f+.95f*q*q)*1.30f;f3 co=f.col;float ca=std::exp(-s*4.2f)*.75f;co=mx(co,f.col*.45f+f3{.55f,.40f,.24f},std::min(.55f,ca));co=mx(co,f3{.85f,.88f,.95f},f.pal);trazo(B,X0,Y0,X,Y,r,co*(e*1.55f),1,Z,true);}X0=X;Y0=Y;Z0=Z;ok=o2;}
    if(ok){float px=HT*.5f/(Z0*c.tv);f3 co=mx(mx(f.col,f3{1,1,1},.07f),f3{.85f,.88f,.95f},f.pal);mancha(B,X0,Y0,std::max(1.5f*U(),f.R*gr*1.7f*px),co*(1.9f*fin*tit),Z0);}}}
// Cohete que sube: estela dorada con chispas que caen
static f3 posS(f3 a,f3 b,float u){float k=1-(1-u)*(1-u)*.85f-.15f*(1-u);return f3{mx(a.x,b.x,u)+.9f*std::sin(u*5),mx(a.y,b.y,k),mx(a.z,b.z,u)};}
static void subida(Buf&B,const Cam&c,f3 a,f3 b,float t0,float t1,float t,f3 col={1.f,.58f,.22f}){if(t<t0||t>t1+.9f)return;float L=t1-t0;const int N=60;float X0,Y0,Z0;bool ok=false;for(int i=0;i<=N;i++){float tt=t0+L*i/N;if(tt>t)break;float ed=t-tt;f3 p=posS(a,b,(tt-t0)/L)+f3{(azar(i,71)-.5f)*1.1f,-1.5f*ed-2.f*ed*ed,(azar(i,72)-.5f)*1.1f};float X,Y,Z;bool o=proy(c,p,X,Y,Z);if(o&&ok){float px=HT*.5f/(Z*c.tv);float e=std::exp(-ed*3.6f);trazo(B,X0,Y0,X,Y,std::max(.6f*U(),.30f*px),col*(1.4f*e),1,Z,true);for(int k=0;k<2;k++){f3 q=p+azar3(i*3+k,40)*(.35f+1.9f*ed)+f3{0,-3*ed*ed,0};float x,y,z;if(proy(c,q,x,y,z))mancha(B,x,y,std::max(1.f*U(),.13f*px),col*(1.3f*e*azar(i+(int)(t*48)*7,k)),z);}}X0=X;Y0=Y;Z0=Z;ok=o;}
  if(t<t1){float x,y,z;if(proy(c,posS(a,b,(t-t0)/L),x,y,z)){float px=HT*.5f/(z*c.tv);mancha(B,x,y,1.1f*px,f3{3.f,2.0f,1.0f},z);}}}
