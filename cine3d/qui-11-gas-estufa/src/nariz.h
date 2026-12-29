#pragma once
#include "busto.h"
#include "hilos.h"
// ---- moléculas en el aire oscuro
struct Aire:Base{ Mols m; float gl=0;
  Aire(){luz.L={-.5f,.75f,-.6f};luz.c={2.7f,2.6f,2.4f};luz.cielo={.22f,.32f,.46f};luz.suelo={.05f,.06f,.10f};luz.cL={.6f,.3f,.7f};luz.contra={.35f,.65f,1.0f};luz.lsom=2.f;luz.pen=8;luz.niebla=.052f;cerca=.3f;lejos=30;eps=.002f;paso=.95f;pasos=110;psom=16;}
  vf dd(V3 p,vf&id)const{vf d=F(4.f);id=F(-1);m.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);return Mols::mat(id,sat(-dot(n,rd)),F(gl));}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.03f,r.y*3.f-T*.02f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.05f)*(r.y-.05f)*1.3f));return mix(rgb(.004f,.010f,.026f),rgb(.022f,.075f,.135f),sat(c*.9f+n*.45f-.12f));}
  V3 reflejo(V3 d)const{return mix(v(luz.suelo),v(luz.cielo),sst(-.3f,.5f,d.y))+rgb(1.5f,1.5f,1.4f)*(sst(.75f,.90f,dot(d,v(nrm(luz.L)))));}
};
// ---- CABEZA cortada por la mitad: cavidad nasal con cornetes (ref. Gray 153; medidas en decímetros)
static const float CAV[][2]={{1.005f,-.37f},{1.10f,-.36f},{1.075f,-.215f},{1.035f,-.10f},{.985f,.045f},{.90f,.145f},{.78f,.185f},{.54f,.180f},{.46f,.105f},{.40f,.0f},{.24f,-.06f},{.13f,-.18f},{.115f,-.60f},{.09f,-1.05f},{.0f,-3.0f},{.14f,-3.0f},{.215f,-1.05f},{.235f,-.70f},{.225f,-.55f},{.31f,-.42f},{.42f,-.375f},{.90f,-.365f},{1.01f,-.33f}};
struct Nariz:Base{ Bus b; float luzO=0,ner=0;
  Nariz(){luz.L={.45f,.62f,-.75f};luz.c={2.5f,2.35f,2.1f};luz.cielo={.24f,.31f,.40f};luz.suelo={.08f,.06f,.06f};luz.cL={.8f,.3f,.45f};luz.contra={.55f,.75f,.95f};luz.lsom=.9f;luz.pen=9;luz.grosor=.06f;cerca=.15f;lejos=26;eps=.0011f;paso=.80f;pasos=210;psom=24;b.craneo=false;}
  static vf cav(V3 q){vf bo=len(q-v3(.6f,-1.2f,0))-2.0f;if(!any(bo<.2f))return bo;return pol2(q.x,q.y,CAV,23)-.012f;}
  static vf corn(V3 q){auto t=[&](f3 a,f3 m,f3 c,float r){vf d=vmin(cono(q,a,m,r*.8f,r),cono(q,m,c,r,r*.55f));return d;};vf d=t({.90f,-.225f,.155f},{.62f,-.205f,.120f},{.32f,-.235f,.155f},.070f);d=vmin(d,t({.83f,-.030f,.155f},{.62f,-.055f,.118f},{.36f,-.105f,.155f},.058f));d=vmin(d,t({.66f,.085f,.150f},{.56f,.070f,.130f},{.42f,.025f,.150f},.034f));return d+(noise3(q*26.f)-.5f)*.008f;}
  static vf bulbo(V3 q){vf d=elip(q-v3(.63f,.268f,.01f),.115f,.030f,.045f);return smin(d,cap(q,{.55f,.268f,.01f},{.18f,.250f,.01f},.013f),.02f);}
  static vf nervios(V3 q){vf d=F(9);if(!any(len(q-v3(.65f,.20f,0))<.4f))return d;for(int i=0;i<7;i++){float x=.545f+.033f*i;d=vmin(d,vmin(cap(q,{x,.255f,.0f},{x+.004f*(i-3),.19f,.004f},.0055f),cap(q,{x+.004f*(i-3),.19f,.004f},{x+.012f*(i-3),.172f,.150f},.0045f)));}return d;}
  vf dd(V3 p,vf&id)const{V3 q=p;id=F(0);vf bo=vmax(len(q-v3(.0f,-1.f,0))-3.6f,-q.z-.12f);if(!any(bo<.3f))return bo+.05f;vf d=vmax(piel(q,b),-q.z);vf c=vmax(cav(q),q.z-(.155f-.105f*sst(.80f,1.0f,q.x+.25f*vmax(q.y,0.f))));d=vmax(d,-c);
    {vf bc=vmax(vmax(elip(q-v3(.86f,.37f,0),.050f,.105f,.09f),F(-9)),F(-9));bc=vmin(bc,elip(q-v3(.32f,.115f,0),.105f,.075f,.10f));d=smax(d,-bc,.01f);} // senos frontal y esfenoidal
    if(any(vabs(q.z-.1f)<.4f)){cual(d,id,vmax(corn(q),-q.z+.01f),1);cual(d,id,vmax(bulbo(q),-q.z-.02f),2);cual(d,id,nervios(q),3);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));V3 q=p;vi cara=(q.z<.006f)&(n.z<-.7f);
    // piel por fuera
    V3 s=mix(rgb(.50f,.275f,.19f),rgb(.58f,.345f,.245f),noise3(p*4.f));Mat m=mate(s*.85f,.45f,.045f,.2f);{vf dz=vabs(q.z)-.30f;vf ce=q.y-.292f+(vabs(q.z)-.22f)*(vabs(q.z)-.22f)*1.1f;m.a=mixc(m.a,rgb(.07f,.04f,.03f),sst(.034f,.004f,vabs(ce))*sst(.075f,.12f,vabs(q.z))*(q.x>.7f?F(.6f):F(0)));(void)dz;}
    // adentro de la cavidad: mucosa rosada y húmeda
    vf cv=cav(q);V3 mu=mix(rgb(.56f,.155f,.125f),rgb(.74f,.30f,.24f),gran(q*13.f));vf ol=sst(.05f,.14f,q.y+(noise3(q*18.f)-.5f)*.03f)*sst(.49f,.53f,q.x)*sst(.84f,.78f,q.x);mu=mixc(mu,rgb(.72f,.50f,.10f),ol*.75f);Mat M=mate(mu,.22f,.05f,.35f);M.emi=ol*(luzO*.55f);M.ce=rgb(1.1f,.72f,.08f);vi den=(cv<.004f)&(q.z>-.01f)&~cara;m=elige(den,M,m);
    // cara cortada: tejidos por zona
    {vf pi=piel(q,b);vf nn=noise3(q*30.f);V3 c=mix(rgb(.40f,.10f,.075f),rgb(.52f,.17f,.12f),fbm(q.x*9.f+q.y*4.f,q.y*24.f,3)); // músculo
      vf ce=elip(q-v3(.02f,.50f,0),.845f,.610f,.62f);ce=smax(ce,-(q.y+.13f-.40f*q.x),.05f);vf oc=elip(q-v3(-.33f,-.02f,0),.30f,.20f,.3f);
      vf bv=elip(q-v3(.02f,.50f,0),.915f,.690f,.7f);bv=smax(bv,-(q.y+.24f-.30f*q.x),.05f);bv=vmin(bv,pol2(q.x,q.y,HU,6));vf dip=noise3(q*70.f);
      c=sel(bv<0.f,mix(rgb(.70f,.60f,.43f),rgb(.42f,.25f,.16f),sst(.52f,.72f,dip)*sst(0.f,-.03f,bv)),c);
      // vértebras y médula
      {vf iy=vround((q.y+.42f)/.19f);iy=vmin(iy,0.f);vf yy=q.y+.42f-iy*.19f;vf ve=vmax(vabs(q.x+.02f+.02f*iy)-.085f,vabs(yy)-.078f);c=sel((q.y<-.30f)&(ve<0.f),mix(rgb(.70f,.60f,.43f),rgb(.48f,.30f,.2f),dip*.6f),c);vf me=vabs(q.x+.20f+.02f*vmin((q.y+.42f)/.19f,0.f))-.045f;c=sel((q.y<-.05f)&(me<0.f),rgb(.72f,.62f,.50f),c);}
      // paladar, dientes, lengua, mandíbula
      vf pa=caja(v3(q.x-.67f,q.y+.418f,F(0)),.29f,.030f,1,.02f);c=sel(pa<0.f,rgb(.68f,.58f,.42f),c);vf le=elip(q-v3(.56f,-.66f,0),.335f,.205f,.4f);c=sel(le<0.f,mix(rgb(.52f,.15f,.13f),rgb(.66f,.25f,.21f),fbm(q.x*22.f,q.y*9.f,3)),c);c=sel(vabs(le-.008f)<.008f,rgb(.06f,.015f,.012f),c);
      vf di=vmin(caja(v3(q.x-.935f,q.y+.475f,F(0)),.030f,.062f,1,.02f),caja(v3(q.x-.915f,q.y+.600f,F(0)),.028f,.055f,1,.02f));c=sel(di<0.f,rgb(.86f,.82f,.70f),c);vf ma=elip(q-v3(.865f,-.79f,0),.060f,.125f,.2f);c=sel(ma<0.f,mix(rgb(.70f,.60f,.43f),rgb(.45f,.28f,.18f),sst(.5f,.7f,dip)*sst(0.f,-.02f,ma)),c);
      // cerebro con surcos, cuerpo calloso y cerebelo
      vf gi=vabs(noise(q.x*8.5f+3.f+noise(q.x*4.f,q.y*4.f)*2.f,q.y*8.5f)-.5f);V3 cb=mix(rgb(.24f,.085f,.080f),rgb(.66f,.42f,.36f),sst(.0f,.075f,gi));vf cc=vabs(elip(q-v3(.06f,.36f,0),.34f,.17f,.3f))-.030f;cb=sel((cc<0.f)&(q.y>.34f),rgb(.76f,.66f,.55f),cb);cb=sel((elip(q-v3(.06f,.33f,0),.31f,.14f,.3f)<0.f)&(cc>0.f),rgb(.52f,.31f,.26f),cb);c=sel(ce<0.f,cb,c);
      V3 cl=mix(rgb(.38f,.16f,.13f),rgb(.64f,.40f,.33f),sst(-.3f,.6f,vsin(vatan2(q.y+.02f,q.x+.33f)*17.f+len(q-v3(-.33f,-.02f,0))*14.f)));c=sel(oc<0.f,cl,c);vf tr=cap(q,{-.02f,.22f,0},{-.17f,-.30f,0},.085f);c=sel((tr<0.f)&(oc>0.f),rgb(.70f,.55f,.44f),c);
      c=sel(pi>-.035f,mix(rgb(.70f,.44f,.26f),s,sst(-.022f,-.014f,pi)),c);c=sel((cv<.022f)&(cv>-.01f),mu,c);
      Mat C=mate(c*(.86f+.24f*nn),.34f,.05f,.12f);m=elige(cara,C,m);}
    m=elige((id>.5f)&(id<1.5f),M,m);Mat B=mate(rgb(.72f,.56f,.24f),.3f,.05f,.4f);B.emi=F(.04f+.6f*ner);B.ce=rgb(1.1f,.72f,.08f);Mat N=mate(rgb(.76f,.58f,.18f),.3f,.05f,.4f);N.emi=F(.06f+.55f*luzO);N.ce=rgb(1.1f,.72f,.08f);m=elige((id>1.5f)&(id<2.5f),B,m);m=elige(id>2.5f,N,m);(void)nv;return m;}
  static constexpr float HU[6][2]={{.99f,.12f},{.86f,.50f},{.74f,.225f},{.10f,.19f},{.0f,-.26f},{.42f,.03f}};
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f,r.y*3.f,3);return mix(rgb(.010f,.022f,.036f),rgb(.05f,.11f,.15f),sat(vexp(-(r.x*r.x*3.f+r.y*r.y*2.f))*.9f+n*.3f-.1f));}
};
// camino del aire por la nariz: u 0–1. arriba=1 llega al techo (olfato); 0 sigue a la garganta
static f3 aireN(float u,int arriba,float z){f3 a={1.42f,-.95f,z},b={1.10f,-.42f,z},c={1.06f,-.22f,z},e=arriba?f3{.93f,-.02f,z}:f3{.88f,-.12f,z},g=arriba?f3{.80f,.11f,z}:f3{.55f,-.135f,z},h=arriba?f3{.66f,.150f,z}:f3{.26f,-.18f,z},k=arriba?f3{.60f,.155f,z}:f3{.18f,-.8f,z};const f3 P[7]={a,b,c,e,g,h,k};float x=u*6;int i=std::min(5,(int)x);x-=i;f3 p0=P[std::max(0,i-1)],p1=P[i],p2=P[i+1],p3=P[std::min(6,i+2)];return (p1*2.f+(p2-p0)*x+(p0*2.f-p1*5.f+p2*4.f-p3)*(x*x)+(p1*3.f-p0-p2*3.f+p3)*(x*x*x))*.5f;}
// ---- TECHO DE LA NARIZ: epitelio olfativo visto de lado (1 = 5 µm). El tejido está arriba; los cilios cuelgan hacia el aire
struct Epit:Base{ Hilos h; Mols m; float g[7]={0,0,0,0,0,0,0}; f3 so[7];
  Epit(){luz.L={-.45f,.35f,-.80f};luz.c={2.3f,2.2f,2.1f};luz.cielo={.20f,.27f,.38f};luz.suelo={.10f,.12f,.18f};luz.cL={.6f,-.2f,.6f};luz.contra={.35f,.7f,1.0f};luz.lsom=2.f;luz.pen=7;luz.grosor=.4f;luz.niebla=.030f;cerca=.3f;lejos=34;eps=.0025f;paso=.85f;pasos=170;psom=18;}
  static constexpr float XS[7]={-4.6f,-3.0f,-1.45f,.15f,1.70f,3.25f,4.8f};
  void arma(float t){h.limpia();for(int i=0;i<7;i++){float x=XS[i];float ys=2.9f+1.7f*azar(i,3);so[i]={x+.25f*(azar(i,4)-.5f),ys,-.30f};f3 kn={x+.5f*(azar(i,5)-.5f),-.30f,-.55f};
      for(int k=0;k<=8;k++){float u=k/8.f;f3 q=mx(so[i],kn,u);q.x+=.12f*std::sin(u*6+i);h.mete(q,u>.93f?.20f:.115f-.02f*u+(u<.15f?.10f:0),i,k==8);}
      for(int k=0;k<=8;k++){float u=k/8.f;f3 q=so[i]+f3{(.0f-x)*.05f*u+.18f*std::sin(u*5+i*2),u*7.f,.1f*u};h.mete(q,k==0?.20f:.070f,i,k==8);}
      for(int c=0;c<10;c++){float a=c*.628f+i,L=1.9f+1.5f*azar(i*11+c,6);f3 di={std::cos(a),0,std::sin(a)*.75f};for(int k=0;k<=7;k++){float u=k/7.f;f3 q=kn+di*(L*u)+f3{0,-.12f-.50f*std::sin(u*1.9f)*(1-.25f*u)+.16f*std::sin(t*2.1f+c*1.7f+u*5+i)*u,0}+f3{.12f*std::sin(t*1.6f+u*6+c),0,.10f*std::cos(t*1.3f+u*5+c)}*u;h.mete(q,.052f-.022f*u,i+10,k==7);}}}
    h.agrupa();}
  vf sup(V3 p)const{return -p.y+.05f*vsin(p.x*6.9f)*vsin(p.z*6.9f);}
  vf dd(V3 p,vf&id)const{id=F(0);vf d=vmax(sup(p),-p.z)*.95f;vf bo=vmin(p.y+3.2f,F(9));(void)bo;d=h.dist(p,d,id,1);for(int i=0;i<7;i++)cual(d,id,elip(p-v(so[i]),.52f,.68f,.52f),40+i);m.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));
    vf col=p.x*1.15f+.25f*vsin(p.y*.8f)+.15f*vsin(p.y*2.1f+p.x);vf ic=vfloor(col),fc=col-ic-.5f;vf r1=h2f(hashi(toi(ic)+77,toi(vfloor(p.z*1.2f)))),r2=h2f(hashi(toi(ic)+31,toi(ic)*0+5));V3 c=mix(rgb(.120f,.050f,.110f),rgb(.215f,.095f,.150f),r1*.6f+.4f*noise3(p*3.f));c=c*(.45f+.55f*sst(.5f,.40f,vabs(fc)));
    auto nu=[&](float y0,float al,V3 k){vf y=(p.y-y0-r2*.6f)/al;vf e=vsqrt(fc*fc*7.5f+y*y);vf s=sst(1.f,.85f,e);V3 q=k*(.7f+.6f*noise3(p*9.f));c=mix(c,q,s);};nu(1.35f,.55f,rgb(.13f,.085f,.30f));nu(6.6f,.38f,rgb(.17f,.06f,.24f)); // núcleos de sostén y basales
    c=mix(c,mix(rgb(.30f,.13f,.12f),rgb(.42f,.21f,.17f),fbm(p.x*3.f,p.y*9.f,3)),sst(7.55f,7.7f,p.y));{vf ho=vabs(fract(p.x*.30f+.45f)-.5f);V3 hu=mix(rgb(.52f,.43f,.30f),rgb(.68f,.59f,.43f),noise3(p*4.f));c=mix(c,mix(rgb(.30f,.13f,.12f),hu,sst(.13f,.17f,ho)),sst(9.2f,9.4f,p.y));}
    Mat m_=mate(c,.45f,.045f,.25f);m_.emi=sst(.35f,.0f,p.y)*.18f;m_.ce=rgb(.35f,.75f,.85f);
    vf gi=F(0);for(int i=0;i<7;i++){vi a=((id>.5f+i)&(id<1.5f+i))|((id>10.5f+i)&(id<11.5f+i))|((id>39.5f+i)&(id<40.5f+i));gi=a?F(g[i]):gi;}
    V3 nc=mix(rgb(.16f,.42f,.50f),rgb(.30f,.60f,.62f),noise3(p*6.f));vi nuc=(id>39.5f)&(id<47.5f);Mat N=mate(nc,.28f,.05f,.6f);N.a=mix(N.a,rgb(.85f,.45f,.03f),sat(gi*1.4f));N.emi=bor(nv,2.f)*.40f+.05f+gi*.55f;N.ce=mix(rgb(.25f,.80f,.95f),rgb(1.3f,.62f,.03f),sat(gi*1.6f));m_=elige(((id>.5f)&(id<19.f))|nuc,N,m_);
    return elige((id>19.5f)&(id<30.f),Mols::mat(id,nv,F(.25f)),m_);}
  V3 fondo(V3 r)const{vf c=vexp(-(r.x*r.x*2.f+(r.y+.25f)*(r.y+.25f)*2.f));return mix(rgb(.005f,.012f,.028f),rgb(.035f,.095f,.140f),sat(c+fbm(r.x*3.f,r.y*3.f+T*.03f,3)*.4f-.15f));}
};
