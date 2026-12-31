#pragma once
#include "macro.h"
// ---- MANANTIAL de Yellowstone (1 u = 2 m): agua azul al centro, tapetes de microbios amarillos y naranjas en la orilla, costra gris, pinos y vapor
struct Manantial:Base{
  Manantial(){luz.L={-.60f,.52f,.30f};luz.c={3.1f,2.75f,2.3f};luz.cielo={.38f,.50f,.66f};luz.suelo={.20f,.18f,.15f};luz.cL={-.5f,.3f,.8f};luz.contra={.5f,.45f,.35f};luz.lsom=9;luz.pen=7;luz.niebla=.0060f;cerca=.3f;lejos=130;eps=.010f;paso=.80f;pasos=190;psom=30;}
  V3 fondo(V3 r)const{vf y=r.y;V3 c=mix(rgb(.52f,.70f,.88f),rgb(.09f,.27f,.66f),sst(-.02f,.45f,y));vf n=fbm(r.x*2.2f/(vabs(y)+.18f)*.5f+T*.01f,y*7.f/(vabs(y)+.35f),5);c=mix(c,rgb(.95f,.93f,.90f),sst(.46f,.72f,n)*sst(.02f,.16f,y)*.85f);vf h1=.085f+.045f*noise(r.x*3.2f+4.f,F(1.f))+.018f*noise(r.x*11.f,F(3.f)),h2=.045f+.030f*noise(r.x*5.f+9.f,F(2.f))+.012f*noise(r.x*60.f,F(5.f));c=mix(c,rgb(.20f,.27f,.34f),sst(.004f,-.004f,y-h1));c=mix(c,rgb(.055f,.095f,.085f),sst(.004f,-.004f,y-h2));return c;}
  static vf rr(V3 p){vf a=vatan2(p.x,p.z);V3 q=p;vf n=noise(q.x*.55f+3.f,q.z*.55f)*1.5f+noise(q.x*1.6f,q.z*1.6f)*.45f;vf r=vsqrt(p.x*p.x*.72f+p.z*p.z)+n-1.0f;(void)a;return r;}
  static vf canal(V3 p){vf c=p.x-1.4f-vsin(p.z*.55f)*1.2f+(p.z+5.f)*.22f;vf w=1.3f-(p.z+5.f)*.16f;return vabs(c)/vmax(w,.6f)+sst(-3.5f,-1.f,p.z)*3.f;}
  NOI vf alt(V3 p)const{vf r=rr(p);vf cu=-.0f+sst(4.2f,6.4f,r)*.22f-sst(4.9f,1.2f,r)*2.6f;vf ca=canal(p);cu=cu-sst(1.2f,.2f,ca)*.13f*sst(4.5f,5.5f,r);vf te=(noise(p.x*1.7f,p.z*1.7f)*.10f+noise(p.x*6.f,p.z*6.f)*.030f+noise(p.x*17.f,p.z*17.f)*.010f)*sst(4.6f,6.5f,r);vf le=sst(9.f,30.f,p.z)*1.7f;return cu+te+le;}
  NOI vf pinos(V3 p)const{vf d=F(6);vf za=p.z-23.f;if(!any((za>-7.f)&(za<22.f)))return vmax(vabs(za-7.f)-13.f,F(.5f));const float C=2.6f;vf ix=vround(p.x*(1/C)),iz=vround(za*(1/C));iz=clamp(iz,0,6);vi h=hashi(toi(ix),toi(iz)+7);vf a=h2f(h),b=h2f(hashi(h,h+1)),e=h2f(hashi(h,h+2));V3 q=v3(p.x-ix*C-(a-.5f)*1.0f,p.y-1.2f-iz*.12f,za-iz*C-(b-.5f)*1.0f);vf al=4.2f+e*3.2f;vf y=q.y/al;vf ang=vatan2(q.x,q.z);vf R=(1.f-y)*(.62f+.25f*b);vf pi=fract(q.y*1.9f+a*3.f+noise(ang*2.f,q.y)*.5f);R=R*(.55f+.65f*pi)+.02f+noise(ang*4.f+a*9.f,q.y*5.f)*.16f*(1.f-y);vf r=vsqrt(q.x*q.x+q.z*q.z);vf ho=vmax(r-R,vmax(q.y-al,.7f-q.y))*.5f;vf tr=vmax(r-.10f,vmax(q.y-al*.9f,-q.y-.8f));vf x=vmin(ho,tr);vi si=e>.12f;vf pared=C*.5f-vmax(vabs(p.x-ix*C),vabs(za-iz*C));x=si?x:F(9);return vmin(x,vmax(pared,F(0))+.10f);}
  NOI vf dd(V3 p,vf&id)const{vf d=F(20);id=F(0);cual(d,id,(p.y-alt(p))*.72f,0);vf ag=vmax(p.y+.015f*0.f,rr(p)-6.0f);cual(d,id,ag,1);vf pi=pinos(p);cual(d,id,pi,2);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf r=rr(p)+(fbm(p.x*2.2f,p.z*2.2f,4)-.5f)*1.1f;vf no=fbm(p.x*5.f,p.z*5.f,4);
    V3 co=mix(rgb(.004f,.045f,.20f),rgb(.008f,.17f,.36f),sst(1.0f,3.0f,r));co=mix(co,rgb(.03f,.40f,.40f),sst(2.7f,3.9f,r));co=mix(co,rgb(.42f,.50f,.10f),sst(3.7f,4.5f,r));co=mix(co,rgb(.85f,.50f,.03f),sst(4.3f,5.0f,r));co=mix(co,rgb(.62f,.19f,.02f),sst(5.0f,6.1f,r));co=mix(co,rgb(.24f,.085f,.028f),sst(6.0f,7.2f,r));
    vf ca=canal(p);vf hil=noise(p.x*5.f+vsin(p.z*1.1f)*1.5f,p.z*.7f);V3 cc=mix(rgb(.62f,.24f,.025f),rgb(.24f,.085f,.028f),hil);cc=mix(cc,rgb(.80f,.52f,.08f),sst(.55f,.1f,ca)*.7f);V3 cos=mix(rgb(.40f,.37f,.33f),rgb(.62f,.60f,.56f),no);cos=cos*(.75f+.35f*noise(p.x*14.f,p.z*14.f));V3 su=mix(co,cos,sst(6.6f,8.2f,r));su=mix(su,cc,sst(1.35f,.75f,ca)*sst(5.6f,6.6f,r));su=mix(su,mix(rgb(.13f,.15f,.055f),rgb(.24f,.21f,.09f),no),sst(12.f,17.f,p.z));
    Mat m=mate(su,.75f,.035f,.1f);vf hu=sst(8.2f,6.2f,r)+sst(1.3f,.7f,ca);m.rug=mix(m.rug,F(.32f),sat(hu)*.8f);
    Mat a=mate(co*.9f,.10f,.045f,0);m=elige((id>.5f)&(id<1.5f),a,m);Mat pi=mate(mix(rgb(.022f,.070f,.028f),rgb(.095f,.175f,.055f),gran(p*3.f)),.85f,.03f,.2f);m=elige(id>1.5f,pi,m);return m;}
  V3 reflejo(V3 r)const{return fondo(v3(r.x,vabs(r.y),r.z))*.9f;}
};
// ---- BACTERIAS en el agua caliente (1 u = 2 µm): bastones y filamentos amarillos
struct Bac{f3 a,b;float r;};
struct Caldo:Base{std::vector<Bac> v_;float den=0;f3 zc{0,0,0};
  Caldo(){luz.L={-.5f,.80f,-.45f};luz.c={2.8f,2.6f,2.1f};luz.cielo={.34f,.36f,.34f};luz.suelo={.16f,.10f,.05f};luz.cL={.6f,.4f,.7f};luz.contra={1.2f,.95f,.55f};luz.lsom=4;luz.pen=6;luz.grosor=.28f;luz.niebla=.045f;cerca=.3f;lejos=40;eps=.008f;paso=.85f;pasos=140;psom=18;}
  V3 fondo(V3 r)const{return plasma(r,rgb(.020f,.050f,.050f),rgb(.30f,.24f,.075f));} V3 reflejo(V3 r)const{return fondo(r)*1.6f+rgb(.25f,.25f,.22f)*sst(.2f,.8f,r.y);}
  NOI vf una(V3 p,const Bac&b)const{V3 pa=p-v(b.a);f3 ba=b.b-b.a;float L=std::sqrt(dot(ba,ba));vf s=(pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)*(1/(L*L));vf h=sat(s);vf d=len(pa-v(ba)*h)-b.r;int n=std::max(1,(int)std::round(L/2.6f));if(n>1){vf q=fract(h*(float)n);vf t=vmin(q,1.f-q)*(L/n);d=d+vexp(-t*t*150.f)*b.r*.22f*sst(.02f,.06f,h)*sst(.98f,.94f,h);}return d*.85f;}
  NOI vf dd(V3 p,vf&u)const{vf d=F(6);u=F(0);int i=0;for(auto&b:v_){f3 c=(b.a+b.b)*.5f,e=b.b-b.a;float R=.5f*std::sqrt(dot(e,e))+b.r+.05f;vf bo=len(p-v(c))-R;if(any(bo<d)){vf x=bo>.3f?bo:una(p,b);u=x<d?F((float)i):u;d=vmin(d,x);}i++;}vf o=noise3(p*7.f)*.012f+noise3(p*17.f)*.005f;return d-o;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf u;dd(p,u);vf nv=sat(-dot(n,rd));vf no=gran(p*3.f);V3 c=mix(rgb(.62f,.34f,.030f),rgb(.86f,.60f,.13f),no);Mat m=mate(c,.34f,.055f,.65f);vf ce=sst(.35f,.95f,nv);m.a=mix(m.a,rgb(.34f,.15f,.025f),ce*sst(.35f,.65f,noise3(p*2.1f+v3(3.f,1.f,7.f)))*.75f);m.emi=bor(nv,1.8f)*.55f+.03f+F(den*.6f)*ce;m.ce=mix(rgb(1.f,.78f,.32f),rgb(.35f,1.f,.45f),F(den));return m;}
};
// ---- CARRETERA de noche entre secuoyas (1 u = 1 m)
struct Camino:Base{float zc=0;float alba=0;float idea=0; // zc: dónde va el coche
  Camino(){luz.L={-.45f,.60f,.55f};luz.c={.075f,.10f,.17f};luz.cielo={.018f,.028f,.055f};luz.suelo={.004f,.005f,.008f};luz.cL={-.4f,.4f,.8f};luz.contra={.03f,.045f,.08f};luz.lsom=9;luz.pen=6;luz.niebla=.013f;cerca=.4f;lejos=120;eps=.010f;paso=.82f;pasos=200;psom=22;}
  static float cx(float z){return 5.5f*std::sin(z*.040f)+2.2f*std::sin(z*.093f+1.f);} static float dcx(float z){return 5.5f*.040f*std::cos(z*.040f)+2.2f*.093f*std::cos(z*.093f+1.f);}
  static vf vx(vf z){return vsin(z*.040f)*5.5f+vsin(z*.093f+1.f)*2.2f;}
  void amanece(float k){alba=k;luz.c={mx(.075f,1.5f,k),mx(.10f,.80f,k),mx(.17f,.34f,k)};luz.cielo={mx(.018f,.20f,k),mx(.028f,.17f,k),mx(.055f,.22f,k)};luz.L={mx(-.45f,.28f,k),mx(.60f,.22f,k),mx(.55f,.93f,k)};}
  V3 fondo(V3 r)const{vf y=r.y;V3 c=mix(rgb(.020f,.032f,.070f),rgb(.004f,.008f,.024f),sst(0.f,.6f,y));V3 q=norm(r);if(alba>0){vf g=vexp(-(q.x-.26f)*(q.x-.26f)*3.f-(y-.06f)*(y-.06f)*9.f);V3 a=mix(rgb(.70f,.30f,.10f),rgb(.10f,.14f,.32f),sst(-.02f,.6f,y))+rgb(1.6f,.75f,.20f)*g;c=mix(c,a,F(alba));}
    vf hh=.10f+.10f*noise(q.x*3.f+2.f,F(1.f))+.02f*noise(q.x*26.f,F(4.f));return mix(c,mix(rgb(.004f,.007f,.014f),rgb(.10f,.06f,.07f),F(alba)),sst(.004f,-.004f,y-hh));}
  NOI vf alt(V3 p,vf dx)const{vf a=vabs(dx);vf ba=sst(3.6f,12.f,dx*-1.f)*3.8f-sst(3.8f,14.f,dx)*3.f;vf te=(noise(p.x*.9f,p.z*.9f)*.35f+noise(p.x*3.1f,p.z*3.1f)*.14f+noise(p.x*9.f,p.z*9.f)*.05f)*sst(3.5f,4.6f,a);return ba+te-.05f*sst(3.3f,3.8f,a);}
  NOI vf troncos(V3 p)const{const float C=6.4f;vf iz=vround(p.z*(1/C));vf d=F(5);for(int k=0;k<2;k++){vf la=F(k?1.f:-1.f);for(int j=0;j<2;j++){vi h=hashi(toi(iz)*4+k*2+j,toi(iz)+31);vf a=h2f(h),b=h2f(hashi(h,h+1)),e=h2f(hashi(h,h+2));vf z0=iz*C+(a-.5f)*2.2f;vf x0=vx(z0)+la*(6.0f+j*4.6f+b*2.6f);vf R=.42f+e*.62f;V3 q=v3(p.x-x0,p.y,p.z-z0);vf r=vsqrt(q.x*q.x+q.z*q.z);vf an=vatan2(q.x,q.z);R=R*(1.f+.55f*vexp(-vmax(p.y+1.5f,0.f)*.9f))-p.y*.006f;vf x=r-R;if(any(x<.5f)){vf su=noise(an*9.f*(.6f+e),p.y*.22f+a*9.f)*.10f+noise(an*22.f,p.y*.8f)*.045f;x=x+su;}d=vmin(d,x*.8f);}}
    vf pared=C*.5f-vabs(p.z-iz*C)+1.35f;return vmin(d,vmax(pared,.25f));}
  V3 lc(V3 p)const{float y=std::atan(dcx(zc));V3 q=p-v3(cx(zc)+1.55f*std::cos(y),0,zc-1.55f*std::sin(y));return ry(q,y);} // sistema del coche
  NOI vf coche(V3 q,vf&id)const{vf bo=caja(q-v3(0,.68f,0),.90f,.74f,2.02f,.05f);id=F(0);if(!any(bo<.25f))return bo+.02f;vf ax=vabs(q.x);
    vf c=caja(v3(q.x,q.y-.56f,q.z),.80f,.30f,1.88f,.13f);V3 w=q-v3(0,1.02f,-.42f);vf an=.70f-w.y*.30f;vf ca=caja(v3(w.x*(.70f/1.f)/vmax(an,.4f),w.y,w.z+w.y*.10f),.70f,.33f,1.22f,.12f)*.8f;c=smin(c,ca,.06f);
    for(int k=0;k<2;k++){vf zz=q.z-(k?1.15f:-1.15f),yy=q.y-.30f;vf r=vsqrt(zz*zz+yy*yy);c=smax(c,-vmax(r-.36f,.55f-ax),.03f);}
    cual(c,id,caja(v3(q.x,q.y-.44f,q.z+1.90f),.80f,.085f,.07f,.04f),2); // defensa
    cual(c,id,caja(v3(ax-.60f,q.y-.68f,q.z+1.865f),.17f,.085f,.04f,.02f),3); // calaveras
    vf vi_=caja(v3(q.x,q.y-1.08f,q.z+1.60f-(q.y-1.08f)*.12f),.55f,.19f,.09f,.05f);cual(c,id,vi_,4);cual(c,id,caja(v3(ax-.655f+(q.y-1.08f)*.22f,q.y-1.08f,q.z+.36f),.05f,.17f,.92f,.04f),4);
    for(int k=0;k<2;k++){vf zz=q.z-(k?1.15f:-1.15f),yy=q.y-.30f;vf r=vsqrt(zz*zz+yy*yy);vf ll=smax(r-.30f,vabs(ax-.70f)-.10f,.04f);cual(c,id,ll,5);}
    cual(c,id,caja(v3(q.x,q.y-.66f,q.z+1.875f),.24f,.07f,.03f,.01f),6);return bo>.25f?bo+.02f:c;}
  NOI vf dd(V3 p,vf&id,vf&dx)const{dx=p.x-vx(p.z);vf d=F(20);id=F(0);cual(d,id,(p.y-alt(p,dx))*.75f,0);vf c;V3 q=lc(p);vf k=coche(q,c);{vi m=k<d;id=m?c+10.f:id;d=vmin(d,k);}cual(d,id,troncos(p),1);return d;}
  vf d(V3 p)const{vf i,x;return dd(p,i,x);} vf df(V3 p)const{return d(p);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id,dx;dd(p,id,dx);vf a=vabs(dx);vf no=fbm(p.x*3.f,p.z*3.f,4);V3 as=rgb(.052f,.052f,.056f)*(.65f+.8f*noise(p.x*34.f,p.z*34.f));vf li=sst(.17f,.14f,vabs(a-.22f+.0f)*1.f+.09f);li=sst(.065f,.050f,vabs(a-.15f));vf bl=sst(.065f,.05f,vabs(a-3.05f));vf ga=.72f+.28f*sst(.25f,.45f,noise(p.x*9.f,p.z*9.f));as=mix(as,rgb(.72f,.42f,.03f),li*ga);as=mix(as,rgb(.62f,.62f,.60f),bl*ga);V3 su=mix(rgb(.045f,.030f,.018f),rgb(.035f,.060f,.020f),sst(.35f,.65f,no));su=su*(.6f+.8f*noise3(p*6.f));V3 c=mix(as,su,sst(3.35f,3.6f,a));Mat m=mate(c,.75f,.035f);
    vf vet=noise(p.x*7.f+p.z*7.f,p.y*.8f);m=elige((id>.5f)&(id<1.5f),mate(mix(rgb(.075f,.030f,.017f),rgb(.21f,.095f,.052f),vet),.85f,.03f),m);
    // faros: dos conos de luz que salen del coche
    V3 q=lc(p);V3 nq=n;{float y=std::atan(dcx(zc));nq=ry(n,y);}vf lu=F(0);for(int k=-1;k<2;k+=2){V3 w=q-v3(k*.58f,.66f,1.95f);vf l=len(w);V3 u=w*(1.f/vmax(l,.05f));vf co=vexp(-(u.x*u.x*5.5f+(u.y+.055f)*(u.y+.055f)*34.f))*sst(.0f,.25f,u.z);vf nl=sat(-dot(nq,u))*.85f+.15f;lu=lu+co*(nl*.55f+.20f)*330.f/(l*l+60.f);}
    V3 fl=rgb(1.f,.86f,.60f);m.emi=F(1.f);m.ce=m.a*fl*lu;{vf l2=len(q-v3(0,.6f,-2.6f));vf ro=sat(1.f-(q.z+1.9f)*4.f)*.20f/(l2*l2+.6f);m.ce=m.ce+m.a*rgb(1.f,.06f,.03f)*(ro*6.f);}
    if(any(id>9.5f)){vf k=id-10.f;Mat w=mate(rgb(.30f,.31f,.33f),.28f,.12f);w=elige((k>1.5f)&(k<2.5f),mate(rgb(.030f,.030f,.033f),.5f,.05f),w);w=elige((k>3.5f)&(k<4.5f),mate(rgb(.010f,.012f,.016f),.08f,.06f),w);w=elige((k>4.5f)&(k<5.5f),mate(rgb(.014f,.014f,.015f),.8f,.03f),w);w.emi=F(1.f);w.ce=w.a*.05f*rgb(.5f,.7f,1.f)+w.a*(rgb(1.f,.85f,.6f)*(.10f*sat(nq.z*-1.f+.3f)));vi ca=(k>2.5f)&(k<3.5f);w=elige(ca,mate(rgb(.40f,.01f,.01f),.3f,.05f),w);w.ce=sel(ca,rgb(2.8f,.10f,.045f),w.ce);w.emi=F(1.f);vi pl=k>5.5f;w=elige(pl,mate(rgb(.35f,.35f,.32f),.6f,.04f),w);w.emi=F(1.f);w.ce=sel(pl,rgb(.20f,.19f,.15f),w.ce);m=elige(id>9.5f,w,m);}return m;}
  V3 reflejo(V3 r)const{return fondo(r)*2.f+rgb(.02f,.03f,.05f);}
};
