#pragma once
#include "esc1.h"
static inline vf gran(V3 p,float f){vf a=noise3(p*f),b=noise3(p*(f*2.3f)),c=noise3(p*(f*4.7f));return sst(.22f,.80f,a*.34f+b*.38f+c*.28f);} // citoplasma granuloso, fino
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline f3 rot3(f3 p,f3 k,float a){float c=std::cos(a),s=std::sin(a);return p*c+cruz(k,p)*s+k*(dot(k,p)*(1-c));}
// zoospora: cuerpo arriñonado con surco; ejes: ad (adelante), ar (surco)
struct Zoo{f3 c,ad,ar;float e=1,sur=1,al=1;bool vivo=true;};
static vf zooD(V3 p,const Zoo&z){V3 q=p-v(z.c);f3 o=cruz(z.ad,z.ar);vf x=q.x*z.ad.x+q.y*z.ad.y+q.z*z.ad.z,y=q.x*z.ar.x+q.y*z.ar.y+q.z*z.ar.z,w=q.x*o.x+q.y*o.y+q.z*o.z;float e=z.e;x=x/(e*z.al);y=y/e;w=w/e;float s=z.sur;y=y+x*x*(.45f*s);vf d=elip(v3(x,y,w),.50f+.02f*s,.42f-.05f*s,.42f-.07f*s);if(s>.02f){vf su=vsqrt((y-.40f)*(y-.40f)+w*w)-.13f*s;d=smax(d,-su,.10f);}vf L=len(q)/e;float ra=.80f*std::max(1.f,z.al);d=L>ra+.25f?L-ra+.08f:d*.92f;return d*e;}
// flagelos: el de pelitos va adelante; el liso, más largo, atrás (Tran et al. 2022)
static void flagelos(Buf&B,const Cam&c,const Zoo&z,float t,float k,f3 col,int id){if(k<=.01f)return;f3 o=cruz(z.ad,z.ar);f3 b=z.c+z.ar*(.30f*z.e);std::vector<f3> A,P;int n=26;for(int i=0;i<=n;i++){float s=(float)i/n;float w1=std::sin(s*11.f-t*21.f+id*1.7f)*.15f*std::min(1.f,s*4),w2=std::sin(s*6.5f-t*9.f+id)*.20f*std::min(1.f,s*3);A.push_back(b+(z.ad*(s*1.65f*k)+z.ar*(.12f*s)+o*(w1*k))*z.e);P.push_back(b+(z.ad*(-s*2.55f*k)+z.ar*(.18f*std::sin(s*3))+o*(w2*k))*z.e);}
  linea3(B,c,A,.021f*z.e,.013f*z.e,col,.95f);linea3(B,c,P,.022f*z.e,.007f*z.e,col,.95f);for(int i=2;i<n;i++){f3 g=nrm(A[i+1]-A[i]);f3 s1=cruz(g,z.ar);for(int j=-1;j<=1;j+=2){std::vector<f3>h={A[i],A[i]+(s1*(.17f*j)-g*.10f)*(z.e*k)};linea3(B,c,h,.0055f*z.e,.003f*z.e,col,.6f);}}}
// ================= 4. ESPORANGIO en agua: se divide en 10 y salen por el poro (ref. MSU fig. 7b). 1 unidad = 10 µm
struct Espo:Base{ std::vector<Zoo> z; float div=0,poro=0,mem=1; f3 pos[10];
  Espo(){luz.L={-.45f,.85f,.35f};luz.c={2.5f,2.6f,2.5f};luz.cielo={.30f,.42f,.46f};luz.suelo={.05f,.09f,.11f};luz.cL={.4f,.45f,.8f};luz.contra={.9f,1.1f,1.1f};luz.lsom=2.2f;luz.pen=6;luz.grosor=.45f;cerca=.4f;lejos=26;eps=.003f;hayVidrio=true;
    f3 q[10]={{-.42f,-.95f,.05f},{.40f,-.90f,-.12f},{0,-.55f,.55f},{-.66f,-.18f,-.12f},{.66f,-.15f,.12f},{.02f,-.22f,-.55f},{-.42f,.52f,.22f},{.42f,.55f,-.12f},{.02f,.35f,.52f},{0,1.02f,.0f}};for(int i=0;i<10;i++)pos[i]=q[i];}
  vf cas(V3 p)const{vf y=p.y+.02f;vf r=vsqrt(p.x*p.x+p.z*p.z);vf an=1.22f*(1.f-.13f*y);vf d=elip(v3(r,y,F(0)),1.f,1.62f,1.f)*1.f;(void)an;vf s=vsqrt((r/(an))*(r/an)+(y/1.62f)*(y/1.62f));vf s1=vsqrt((r/(an*an))*(r/(an*an))+(y/(1.62f*1.62f))*(y/(1.62f*1.62f)));d=s*(s-1.f)/vmax(s1,1e-4f);vf pa=vsqrt(r*r+(y-1.62f)*(y-1.62f))-.20f;d=smin(d,pa,.22f);vf pe=vmax(vabs(y+1.85f)-.28f,r-.13f);return smin(d,pe,.16f);}
  vf vidrio(V3 p)const{vf d=cas(p);if(poro>0){vf r=vsqrt(p.x*p.x+p.z*p.z);d=smax(d,-(vmax(r-.27f*poro,1.50f-p.y)),.05f);}return d*.9f;}
  vf d(V3 p)const{vf d=F(9);float k=mx(1.15f,.05f,div);for(size_t i=0;i<z.size();i++){vf bo=len(p-v(z[i].c))-.62f*z[i].e*std::max(1.f,z[i].al);if(!any(bo<.55f+k*.5f)){d=vmin(d,vmax(bo,.3f));continue;}vf q=zooD(p,z[i]);d=k>.06f?smin(d,q,k):vmin(d,q);}if(div<1){vf in=cas(p)+.13f;d=smax(d,in,.12f);}return d;}
  vf df(V3 p)const{vf n=noise3(p*13.f)*.6f+noise3(p*27.f)*.4f;return d(p)-n*.030f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.4f);vf g=gran(p,11.f);Mat m=mate(mix(rgb(.17f,.095f,.030f),rgb(.66f,.45f,.17f),g),.30f,.05f,.75f);m.emi=bo*.9f;m.ce=rgb(.95f,.80f,.48f);return m;}
  V3 agua(V3 r)const{vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.2f+(r.y-.05f)*(r.y-.05f)*1.6f));V3 k=mix(rgb(.006f,.030f,.040f),rgb(.055f,.175f,.200f),sat(c*.85f+n*.35f-.08f));return k;}
  V3 fondo(V3 r)const{return agua(r);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*1.7f);vf li=vexp(-(nv-.30f)*(nv-.30f)*130.f);V3 k=c*(1.f-.42f*bo)*v3(F(.97f),F(1.f),F(.96f));V3 rf=rd-n*(2.f*dot(n,rd));k=k+agua(rf)*(fr*.8f)+rgb(.62f,.80f,.78f)*(bo*.42f+li*.10f)+rgb(1,1,1)*(sp*.8f)+rgb(.030f,.050f,.045f)*sat(gr*.3f);return mix(c,k,F(mem));}
};
// ================= 5. ENTRADA: corte de la hoja, estoma, tubo germinal e hifas entre las células. 1 unidad = 10 µm
struct Entra:Base{ Zoo z; bool cu=true; float tubo=0,hif=0; struct H{f3 a,b;float t0,t1,r0,r1;}; std::vector<H> h; float ver=1;
  Entra(){luz.L={-.35f,.95f,-.55f};luz.c={2.9f,2.9f,2.5f};luz.cielo={.32f,.42f,.40f};luz.suelo={.07f,.12f,.05f};luz.cL={.6f,.4f,.7f};luz.contra={.35f,.5f,.4f};luz.lsom=4.f;luz.pen=7;luz.grosor=.9f;cerca=.5f;lejos=60;eps=.006f;paso=.85f;pasos=170;
    auto A=[&](f3 a,f3 b,float t0,float t1,float r0=.26f,float r1=.24f){h.push_back({a,b,t0,t1,r0,r1});};
    A({0,.35f,-.45f},{0,-.6f,-.42f},0,.10f,.16f,.17f);A({0,-.6f,-.42f},{.05f,-2.0f,-.42f},.10f,.22f,.17f,.24f);
    A({.05f,-2.0f,-.42f},{-1.55f,-3.15f,-.45f},.22f,.40f);A({-1.55f,-3.15f,-.45f},{-1.75f,-5.2f,-.4f},.40f,.56f);A({-1.75f,-5.2f,-.4f},{-3.4f,-6.6f,-.45f},.56f,.72f);A({-1.55f,-3.15f,-.45f},{-3.5f,-3.0f,-.45f},.46f,.66f);A({-3.5f,-3.0f,-.45f},{-5.4f,-3.9f,-.45f},.66f,.86f);A({-1.75f,-5.2f,-.4f},{-.2f,-7.4f,-.45f},.62f,.84f);
    A({.05f,-2.0f,-.42f},{1.75f,-3.0f,-.45f},.26f,.44f);A({1.75f,-3.0f,-.45f},{1.65f,-5.1f,-.4f},.44f,.60f);A({1.65f,-5.1f,-.4f},{3.3f,-6.5f,-.45f},.60f,.78f);A({1.75f,-3.0f,-.45f},{3.7f,-3.4f,-.45f},.50f,.70f);A({3.7f,-3.4f,-.45f},{5.4f,-2.9f,-.45f},.70f,.90f);A({1.65f,-5.1f,-.4f},{.4f,-7.f,-.45f},.70f,.90f);A({-3.4f,-6.6f,-.45f},{-3.2f,-8.8f,-.45f},.72f,.92f);A({3.3f,-6.5f,-.45f},{3.2f,-8.8f,-.45f},.78f,.95f);}
  static vf epi(V3 p){vf ix=vround((p.x)/4.2f+(p.x>0.f?F(.5f):F(-.5f))*0.f);(void)ix;vf ax=vabs(p.x);vf k=vmax(vround((ax-3.55f)/3.9f),0.f);vf cz=vround((p.z-1.6f+k*1.3f)/4.6f);V3 q=v3(ax-3.55f-k*3.9f,p.y+.62f+noise(p.x*.4f,p.z*.4f)*.12f,p.z-1.6f+k*1.3f-cz*4.6f);vf d=caja(q,1.90f,.60f,2.25f,.34f);vf cz2=vmax(vround((p.z-4.85f)/4.6f),0.f);return vmin(d,caja(v3(p.x,q.y,p.z-4.85f-cz2*4.6f),1.62f,.60f,2.25f,.34f));}
  static vf guarda(V3 p){vf ax=vabs(p.x);vf z=p.z;vf r=.98f-.055f*z*z*.35f;vf dx=ax-r;vf d=vsqrt(dx*dx*1.05f+(p.y+.45f)*(p.y+.45f))-.60f+.05f*z*z*.4f;return vmax(d,vabs(z)-2.4f)*.9f;}
  static vf meso(V3 p){const float Cx=3.4f,Cy=2.75f,Cz=3.2f;vf iy=vmin(vround((p.y+4.15f)/Cy),0.f);vf od=iy-2.f*vfloor(iy*.5f);vf x=p.x-od*1.7f-1.7f;vf ix=vround(x/Cx),iz=vmax(vround((p.z-.9f)/Cz),0.f);vi h=hashi(toi(ix)*3+toi(iy)*17+5,toi(iz)*11+toi(iy)*7+9);vf a=h2f(h),b=h2f(h*7+3);V3 q=v3(x-ix*Cx-(a-.5f)*.35f,p.y+4.15f-iy*Cy-(b-.5f)*.35f,p.z-.9f-iz*Cz);q=q*(1.f-.08f*a);return elip(q,1.45f,1.16f,1.35f)*.9f;}
  vf hoja(V3 p,vf&id)const{vf e=epi(p),g=guarda(p),m=meso(p);vf d=e;id=F(0);id=g<d?F(1):id;d=vmin(d,g);id=m<d?F(2):id;d=vmin(d,m);return smax(d,-(p.z+.10f),.05f);}
  vf pat(V3 p)const{vf d=F(9);for(auto&s:h){float k=lin(s.t0,s.t1,hif);if(k<=0)continue;f3 b=mx(s.a,s.b,k);d=smin(d,cono(p,s.a,b,s.r0,mx(s.r0,s.r1,k)),.16f);}vf n=noise3(p*1.6f)-.5f;return d-n*.05f;}
  vf dd(V3 p,vf&id)const{vf d=hoja(p,id);vf q=pat(p);if(cu)q=vmin(q,zooD(p,z));id=q<d?F(3):id;return vmin(d,q);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf d0=dd(p,i);return d0-(i>2.5f?noise3(p*9.f)*.03f:noise3(p*3.f)*.015f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);vi co=(n.z<-.85f)&(p.z<-.02f);vf den=vmax(-vmin(epi(p),vmin(guarda(p),meso(p))),0.f);vf pared=sst(.17f,.10f,den);
    vf cl=noise3(v3(p.x*2.6f,p.y*2.6f,p.z*2.6f+7.f));vf cx=p.x*3.4f,cy=p.y*3.4f;vf ox=vfloor(cx),oy=vfloor(cy);vi hh=hashi(toi(ox),toi(oy));vf ax=cx-ox-.3f-.4f*h2f(hh),ay=cy-oy-.3f-.4f*h2f(hh*7+1);vf cloro=sst(.30f,.20f,vsqrt(ax*ax*.8f+ay*ay*1.3f))*sst(.80f,.45f,den);V3 ce=mix(rgb(.050f,.115f,.045f),rgb(.055f,.27f,.030f),cloro);ce=sel(id<.5f,rgb(.10f,.17f,.12f)*(.8f+.4f*cl),ce);ce=mixc(ce,rgb(.36f,.50f,.24f),pared);V3 fu=mix(rgb(.055f,.17f,.030f),rgb(.13f,.30f,.06f),noise3(p*1.4f));fu=sel(id<.5f,rgb(.12f,.25f,.065f)*(.75f+.5f*noise3(p*1.1f)),fu);fu=sel((id>.5f)&(id<1.5f),rgb(.12f,.32f,.06f)*(.6f+.9f*cloro),fu);Mat L=mate(sel(co,ce,fu),.38f,.045f,.45f);
    vf g=gran(p,7.f);Mat H=mate(mix(rgb(.17f,.095f,.030f),rgb(.70f,.47f,.17f),g),.28f,.05f,.55f);H.emi=bo*.60f;H.ce=rgb(1.0f,.78f,.40f);return elige(id>2.5f,H,L);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f,r.y*3.f,3);return mix(rgb(.008f,.030f,.034f),rgb(.05f,.15f,.15f),sst(.0f,.45f,r.y+.25f)*.8f+n*.2f);}
};
// ================= 6. PAREDES: dos hilos iguales por fuera; al abrirlos, distinta pared
struct Pared:Base{ float cre=0,cor=0,q1=0,q2=0;
  Pared(){luz.L={-.5f,.75f,-.6f};luz.c={2.5f,2.5f,2.4f};luz.cielo={.24f,.30f,.36f};luz.suelo={.05f,.05f,.07f};luz.cL={.5f,.4f,.8f};luz.contra={.6f,.7f,.8f};luz.lsom=3.f;luz.pen=7;luz.grosor=.5f;cerca=.8f;lejos=30;eps=.003f;paso=.85f;pasos=150;}
  static constexpr float X0=1.02f,R=.62f,W=.15f;
  float alto(int i)const{return mx(-5.f,i?2.75f:2.95f,eo(0,1,lin(i*.10f,1.f,cre)));}
  vf hilo(V3 p,int i,vf&in)const{float s=i?1:-1;float top=alto(i);vf cx=F(s*X0)+.10f*vsin(p.y*.9f+s*1.2f)+0.f;V3 q=v3(p.x-cx,p.y,p.z-.05f*vcos(p.y*.8f));vf y=vmax(q.y-top,0.f);vf r=vsqrt(q.x*q.x+q.z*q.z+y*y);vf ex=r-R;
    if(cre>.55f){float k=lin(.6f,1.f,cre);f3 a={s*X0*1.0f,(i?.9f:-.2f),0};f3 b=a+f3{s*2.3f*k,1.9f*k,1.1f*k};ex=smin(ex,cono(p,a,b,.40f,.36f),.35f);}
    in=ex+W;vf d=ex;if(cor>0){float yc=mx(3.6f,-2.9f,cor);vf cut=vmax(-(p.z+.02f),yc-p.y);/* quita el frente por encima de yc */vf hu=-vmax(p.z+.02f,yc-p.y);d=smax(d,hu,.02f);(void)cut;}
    return d;}
  vf dd(V3 p,vf&id)const{vf a,b;vf d0=hilo(p,0,a),d1=hilo(p,1,b);vf d=vmin(d0,d1);id=d0<d1?F(0):F(1);const float P[4][6]={{-3.4f,-6,4.5f,-2.6f,6,5.5f},{3.2f,-6,5.5f,4.4f,6,4.f},{-.6f,-6,6.5f,.9f,6,7.5f},{-5.f,-1,7.f,5.f,3,6.5f}};for(int i=0;i<4;i++){f3 u={P[i][0],P[i][1],P[i][2]},w={P[i][3],P[i][4],P[i][5]};vf q=cap(v3(p.x+.35f*vsin(p.y*.7f+i*2.f),p.y,p.z),u,mx(u,w,ss(0,1,cre)),.42f);id=q<d?F(2):id;d=vmin(d,q);}return d*.92f;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-noise3(p*9.f)*.012f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf a,b;hilo(p,0,a);hilo(p,1,b);vf in=id<.5f?a:b;vi co=(n.z<-.9f)&(p.z>-.10f)&(p.z<.05f);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);vf g=gran(p,6.5f);
    Mat F0=mate(mix(rgb(.20f,.19f,.15f),rgb(.42f,.40f,.33f),g),.42f,.05f,.45f);F0.emi=bo*.45f;F0.ce=rgb(.62f,.70f,.70f);F0=elige(id>1.5f,mate(rgb(.10f,.12f,.12f),.5f,.04f,.3f),F0);
    // corte: pared con fibras + citoplasma
    vf ww=sst(-.015f,.015f,in);vf fib=vabs(vsin(p.y*52.f+noise(p.x*9.f,p.y*3.f)*5.f+(in)*60.f));vf fi2=vabs(vsin(in*150.f+noise(p.y*4.f,p.x*8.f)*2.5f));V3 pq=mix(rgb(.55f,.20f,.045f),rgb(1.0f,.50f,.13f),fib*.5f+fi2*.5f),pc=mix(rgb(.03f,.34f,.30f),rgb(.16f,.86f,.70f),fib*.5f+fi2*.5f);V3 pw=sel(id<.5f,pq,pc);
    vf nu=F(9);for(int i=0;i<9;i++){float s=i%2?1:-1;(void)s;vf dx=p.x-(id<.5f?F(-X0):F(X0))+((i*37%10)/10.f-.5f)*.5f,dy=p.y+3.2f-i*.72f;nu=vmin(nu,vsqrt(dx*dx+dy*dy)-.13f);}V3 ci=mix(rgb(.055f,.050f,.060f),rgb(.24f,.21f,.20f),g);ci=mixc(ci,rgb(.42f,.33f,.52f),sst(.03f,-.02f,nu));
    // el hongo lleva tabiques con un poro; el moho de agua, no
    vf ty=vabs(fract((p.y+.75f)/2.6f)-.5f)*2.6f;vf tab=sst(.075f,.055f,F(1.3f)-ty)*sst(.05f,.09f,vabs(p.x+X0+.0f))*(id<.5f?F(1):F(0));ci=mixc(ci,pq,tab);Mat C=mate(mix(ci,pw,ww),.45f,.045f,.25f);vf bri=(id<.5f?F(q1):F(q2))*sat(ww+tab);C.emi=bri*.75f;C.ce=pw;return elige(co,C,F0);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+2.f,r.y*3.f,3);return mix(rgb(.006f,.008f,.014f),rgb(.030f,.042f,.060f),n);}
};
// ================= 7. PARIENTES: alga parda, diatomea, moho de agua… y un hongo, lejos
struct Parien:Base{ Zoo z; float alg=0,dia=0,seta=0,lejosK=0; bool conZ=true;
  Parien(){luz.L={-.35f,.9f,-.45f};luz.c={2.4f,2.6f,2.5f};luz.cielo={.20f,.34f,.40f};luz.suelo={.02f,.05f,.07f};luz.cL={.3f,.6f,.8f};luz.contra={.5f,.8f,.9f};luz.lsom=2.5f;luz.pen=7;luz.grosor=.18f;cerca=.8f;lejos=40;eps=.0035f;paso=.72f;pasos=190;luz.niebla=.022f;hayVidrio=true;}
  f3 ps()const{return mx(f3{1.55f,.95f,3.6f},f3{2.45f,1.75f,9.5f},lejosK);}
  vf alga(V3 p,vf&w)const{vf d=F(9);w=F(0);V3 q=p-v3(-1.35f,-.55f,1.1f);float H=2.95f*alg;if(H<.05f)return d;for(int i=0;i<4;i++){float an=(i-1.5f)*.30f,fa=i*1.7f;V3 b=rz(ry(q,(i-1.5f)*.5f),-an);vf y=clamp(b.y,0,H*(1-.10f*i));vf s=y/ (H*(1-.10f*i));vf x=b.x-.16f*vsin(y*1.6f-T*1.3f+fa)*s-.0f;vf zz=b.z-.14f*vsin(y*2.3f-T*1.6f+fa*2)*s-.030f*vsin(y*7.f+fa+x*3.f)*sst(.04f,.26f,vabs(x));vf an2=.33f*sst(.06f,.34f,s)*vsqrt(vmax(1.f-s*s*s,0.f))*(1.f+.10f*vsin(y*9.f+fa))+.026f*(1.f-s)+.006f;vf dy=b.y-y;vf e=vsqrt(vmax(vabs(x)-an2,0.f)*vmax(vabs(x)-an2,0.f)+zz*zz+dy*dy)-.018f;w=e<d?vabs(x)/an2:w;d=vmin(d,e*.62f);}
    d=smin(d,cono(q,{-.35f,-5.f,.3f},{0,.18f*alg,0},.085f,.06f),.1f);return d;}
  // diatomea pennada (como Navicula): caja de vidrio alargada
  V3 ld(V3 p)const{V3 q=p-v3(.20f,.10f+.05f*std::sin(T*1.1f),-.15f);q=rz(q,-.62f+.05f*std::sin(T*.8f));q=ry(q,.55f);return q*(1/std::max(.03f,dia));}
  static vf dia0(V3 q){vf t=clamp(q.y/1.0f,-1,1);vf an=.30f*vsqrt(1.f-t*t*.96f)*(1.f-.22f*t*t);vf dx=vmax(vabs(q.x)-an,0.f),dz=vmax(vabs(q.z)-.12f,0.f),dy=vmax(vabs(q.y)-1.f,0.f);return (vsqrt(dx*dx+dz*dz+dy*dy)-.045f)*.8f;}
  vf dseta(V3 p,vf&id)const{id=F(0);if(seta<=.02f)return F(9);f3 c=ps();float e=seta;V3 q=(p-v(c))*(1/e);vf r=vsqrt(q.x*q.x+q.z*q.z);vf bo=len(q-v3(0,-.1f,0))-1.25f;if(!any(bo<.4f))return vmax(bo,.2f)*e;vf pie=cono(q,{0,-1.05f,0},{.03f,.22f,0},.15f,.105f);vf ani=vmax(vabs(q.y+.02f-.25f*r)-.012f,vabs(r-.16f)-.09f);vf so=elip(v3(q.x,q.y-.14f+r*r*.10f,q.z),.80f,.46f,.80f);so=smax(so,-(q.y-.13f+r*.05f),.03f);vf an=vatan2(q.z,q.x);vf lam=vmax(vmax(vabs(q.y-.075f)-.075f,r-.72f),(vabs(vsin(an*23.f))*r*.07f-.012f))*.6f;vf d=smin(pie,ani,.03f);id=so<d?F(1):id;d=vmin(d,so);id=lam<d?F(2):id;d=vmin(d,lam);return d*e;}
  vf dd(V3 p,vf&id)const{vf w,k;vf d=alga(p,w);id=F(0);if(dia>.02f){V3 q=ld(p);vf g=vmin(elip(q-v3(-.10f,.30f,0),.10f,.42f,.07f),elip(q-v3(.10f,-.30f,0),.10f,.42f,.07f))*dia*.9f;id=g<d?F(1):id;d=vmin(d,g);}vf s=dseta(p,k);id=s<d?3.f+k:id;d=vmin(d,s);if(conZ){vf q=zooD(p,z);id=q<d?F(2):id;d=vmin(d,q);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-(i>1.5f?noise3(p*13.f)*.018f:noise3(p*6.f)*.006f)*(i>2.5f?F(.3f):F(1));}
  vf vidrio(V3 p)const{if(dia<=.02f)return F(1e3f);return dia0(ld(p))*dia;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)gr;V3 q=ld(p);vf es=vabs(vsin(q.y*58.f))*sst(.03f,.07f,vabs(q.x));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*1.6f);V3 rf=rd-n*(2.f*dot(n,rd));vf ra=sst(.022f,.008f,vabs(q.x))*sst(.92f,.80f,vabs(q.y))*(n.z<-.3f?F(1):F(.2f));return c*(1.f-.35f*bo)+rgb(.55f,.85f,.88f)*(bo*.55f+es*.085f+ra*.25f+.02f)+fondo(rf)*fr+rgb(1,1,1)*(sp*.9f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.4f);vf w;alga(p,w);vf a=noise3(p*3.f);Mat A=mate(mix(rgb(.050f,.036f,.008f),rgb(.17f,.125f,.026f),a*.7f+w*.35f),.36f,.045f,.45f);A.emi=bo*.12f;A.ce=rgb(.8f,.6f,.2f);Mat G=mate(mix(rgb(.42f,.24f,.04f),rgb(.70f,.45f,.09f),noise3(p*14.f)),.5f,.04f,.6f);vf g=gran(p,11.f);Mat Z=mate(mix(rgb(.22f,.13f,.04f),rgb(.86f,.60f,.24f),g),.28f,.05f,.75f);Z.emi=bo*.6f;Z.ce=rgb(1.05f,.85f,.48f);
    Mat S=mate(rgb(.62f,.55f,.44f)*(.75f+.4f*noise3(p*9.f)),.6f,.04f,.3f),K=mate(mix(rgb(.30f,.12f,.055f),rgb(.52f,.27f,.12f),noise3(p*5.f)),.38f,.045f,.25f),M=mate(rgb(.66f,.56f,.43f),.7f,.04f,.4f);Mat m=elige(id<.5f,A,elige(id<1.5f,G,Z));Mat s=elige(id>4.5f,M,elige(id>3.5f,K,S));return elige(id>2.5f,s,m);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*2.5f+T*.03f,r.y*2.5f,3);vf l=sst(-.5f,.6f,r.y);return mix(rgb(.003f,.012f,.022f),rgb(.022f,.085f,.110f),l*.8f+n*.25f);}
};
