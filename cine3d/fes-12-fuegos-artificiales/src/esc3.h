#pragma once
#include "esc2.h"
// ================= ESPECTROSCOPIO de Bunsen y Kirchhoff (ref. grabado original, Annalen der Physik 110, 1860, lám. VI fig. 1)
// A caja de madera negra por dentro sobre tres patas · B tubo con rendija · C catalejo · D mechero con chimenea cónica · E soporte con alambre · F prisma
struct Aparato:Base{ float giro=0,gota=0,baja=0; bool frasco=false; f3 fl={.3f,.5f,1.f};
  Aparato(){luz.L={-.35f,.85f,-.60f};luz.c={1.35f,1.14f,.92f};luz.cielo={.105f,.105f,.125f};luz.suelo={.07f,.045f,.03f};luz.cL={.9f,.3f,.2f};luz.contra={.35f,.30f,.25f};luz.lsom=3.2f;luz.pen=7;cerca=.3f;lejos=30;eps=.0024f;paso=.88f;pasos=170;hayVidrio=true;}
  static constexpr float Y=2.02f; static constexpr f3 B0={.55f,Y,.02f},B1={2.40f,Y,-.552f},C0={-.50f,Y,.04f},C1={-3.35f,Y,-.86f},FL={3.42f,0,-.87f},E0={3.05f,0,-1.95f};
  static vf anillo(V3 p,f3 a,f3 d,float r,float gr,float h){V3 q=p-v(a);vf s=dot(q,v(d));vf ra=len(q-v(d)*s)-r;return vmax(vabs(ra)-gr,vabs(s)-h);}
  static vf tuboC(V3 p,f3 a,f3 b,float r){f3 d=nrm(b-a);float L=std::sqrt(dot(b-a,b-a));V3 q=p-v(a);vf s=dot(q,v(d));vf ra=len(q-v(d)*s);return vmax(ra-r,vabs(s-L*.5f)-L*.5f)-.006f;}
  vf caja_(V3 p)const{vf der=(p.x-1.05f-(p.z+.80f)*.47f)*.905f;vf pl=vmax(vmax(-1.40f-p.x,der),vabs(p.z-.10f)-.90f);vf ex=vmax(pl,vabs(p.y-2.02f)-.56f);vf in=vmax(pl+.06f,-(p.y-1.53f));return vmax(ex,-in);}
  vf metal(V3 p)const{f3 db=nrm(B1-B0),dc=nrm(C1-C0);auto L=[](f3 a,f3 b,float k){return a+(b-a)*k;};
    vf m=tuboC(p,B0,L(B0,B1,.62f),.150f);m=vmin(m,tuboC(p,L(B0,B1,.5f),B1,.115f));m=vmin(m,anillo(p,L(B0,B1,.62f),db,.150f,.022f,.03f));m=vmin(m,anillo(p,L(B0,B1,.345f),db,.20f,.055f,.03f));m=vmin(m,anillo(p,L(B0,B1,.03f),db,.155f,.02f,.05f));
    {V3 q=p-v(B1);vf s=dot(q,v(db));vf ra=len(q-v(db)*s);vf di=vmax(ra-.235f,vabs(s)-.022f);vf ren=vmax(vabs(q.y)-.10f,vabs(dot(q,v(cruz(db,f3{0,1,0}))))-.014f);m=vmin(m,vmax(di,-ren));}
    m=vmin(m,tuboC(p,C0,L(C0,C1,.46f),.150f));m=vmin(m,tuboC(p,L(C0,C1,.40f),L(C0,C1,.72f),.122f));m=vmin(m,tuboC(p,L(C0,C1,.68f),C1,.098f));m=vmin(m,anillo(p,L(C0,C1,.03f),dc,.155f,.02f,.05f));m=vmin(m,anillo(p,L(C0,C1,.46f),dc,.150f,.022f,.03f));m=vmin(m,anillo(p,L(C0,C1,.72f),dc,.122f,.020f,.03f));m=vmin(m,anillo(p,C1,dc,.115f,.030f,.06f));m=vmin(m,anillo(p,L(C0,C1,.33f),dc,.20f,.055f,.03f));
    // patas y soporte
    f3 P[3]={{-1.15f,0,.75f},{-.10f,0,-.62f},{1.35f,0,.72f}};for(auto&a:P){m=vmin(m,cap(p,a,a+f3{0,1.47f,0},.034f));m=vmin(m,Cohete::cil(p-v(a),.085f,0,.045f));}
    m=vmin(m,Cohete::cil(p-v(E0),.26f,0,.06f));m=vmin(m,Cohete::cil(p-v(E0),.11f,.05f,.20f));m=vmin(m,cap(p,E0,E0+f3{0,1.45f,0},.050f));m=vmin(m,cap(p,E0+f3{0,1.4f,0},E0+f3{0,2.75f,0},.022f));m=vmin(m,caja(p-v(E0+f3{0,1.62f-baja,0}),.075f,.075f,.075f,.02f));
    return m;}
  f3 aro()const{f3 q=FL-E0;float L=std::sqrt(q.x*q.x+q.z*q.z),a=std::atan2(q.x,q.z)-giro;return E0+f3{std::sin(a)*L,1.98f-baja,std::cos(a)*L};}
  vf alambre(V3 p)const{f3 a=aro(),o=E0+f3{0,1.62f-baja,0};f3 d=nrm(f3{a.x-o.x,0,a.z-o.z});vf m=cap(p,o,a-d*.075f,.013f);V3 q=p-v(a);vf r=vsqrt(q.x*q.x+q.y*q.y+q.z*q.z);vf h=dot(q,v(cruz(d,f3{0,1,0})));vf ra=vsqrt(vmax(r*r-h*h,0.f))-.070f;return vmin(m,vsqrt(ra*ra+h*h)-.012f);}
  vf mechero(V3 p)const{V3 q=p-v(FL);vf r=vsqrt(q.x*q.x+q.z*q.z);vf m=Cohete::cil(q,.30f,0,.05f);m=vmin(m,smin(Cohete::cil(q,.22f,.05f,.13f),Cohete::cil(q,.10f,.1f,.30f),.08f));m=vmin(m,Cohete::cil(q,.055f,.25f,1.62f));vf pr=.36f-.15f*sst(.78f,1.62f,q.y);vf co=vmax(vmax(r-pr,-(r-pr+.022f)),vabs(q.y-1.20f)-.42f)*.9f;m=vmin(m,co);for(int i=0;i<3;i++){float a=i*2.094f+.4f;m=vmin(m,cap(q,{0,.84f,0},{.40f*std::cos(a),.80f,.40f*std::sin(a)},.016f));}return m;}
  vf manguera(V3 p)const{f3 a=FL+f3{.10f,.20f,0};f3 b[6]={a,a+f3{.45f,.10f,-.05f},a+f3{.85f,-.02f,-.22f},a+f3{1.3f,-.14f,-.35f},a+f3{1.9f,-.33f,-.45f},a+f3{3.6f,-.36f,-.9f}};vf m=F(9);for(int i=0;i<5;i++)m=smin(m,cap(p,b[i],b[i+1],.052f),.05f);return m;}
  static vf prismaS(V3 p,float s){V3 q=ry(p-v3(.02f,2.0f,.16f),.05f);vf a=-q.z-s*.289f,b=q.x*.866f+q.z*.5f-s*.289f,c=-q.x*.866f+q.z*.5f-s*.289f;return vmax(vmax(a,vmax(b,c)),vabs(q.y)-.42f)-.012f;}
  static constexpr f3 BO={1.02f,.012f,-2.62f},PL={2.10f,-.0f,-2.62f};
  vf frascoS(V3 p)const{V3 q=p-v(BO);vf r=vsqrt(q.x*q.x+q.z*q.z);vf pr=.40f-.255f*sst(1.28f,1.80f,q.y)+.035f*sst(2.18f,2.24f,q.y);return vmax(vmax(r-pr,-q.y),q.y-2.34f)-.02f;}
  static constexpr float DX=2.23f,DZ=-2.74f,DH=.72f;
  vf taco(V3 p)const{return caja(p-v3(DX,DH*.5f,DZ),.40f,DH*.5f,.34f,.02f);}
  vf aguaD(V3 p)const{V3 q=p-v3(DX,DH,DZ);return vmax(len(v3(q.x,q.y-.42f,q.z))-.405f,q.y-.27f);}
  vf capsula(V3 p)const{V3 q=p-v3(DX,DH,DZ);vf b=len(v3(q.x,q.y-.42f,q.z));vf s=vmax(vabs(b-.42f)-.018f,q.y-.36f);return vmin(s,Cohete::cil(q,.17f,-.0f,.035f))*.9f;}
  vf vidrio(V3 p)const{vf m=prismaS(p,.86f);if(frasco)m=vmin(m,frascoS(p)*.75f);if(gota>0)m=vmin(m,len(p-v(aro()))-.105f*gota);return m*.9f;}
  vf tabla(V3 p)const{return caja(p-v3(.45f,-.11f,-.45f),4.1f,.11f,2.75f,.03f);}
  vf d(V3 p)const{vf m=vmin(p.y+.22f,tabla(p));m=vmin(m,caja_(p));vf b=vmax(vabs(p.y-1.4f)-1.7f,F(0));(void)b;m=vmin(m,metal(p));m=vmin(m,vmin(alambre(p),vmin(mechero(p),manguera(p))));m=vmin(m,Cohete::cil(p-v3(.02f,1.52f,.16f),.42f,.03f,.085f));if(frasco)m=vmin(m,vmin(capsula(p),vmin(taco(p),aguaD(p))));return m;}
  vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{vf ta=tabla(p),ca=caja_(p),me=metal(p),al=alambre(p),mc=mechero(p),mg=manguera(p),cp=frasco?capsula(p):F(9);
    vf ve=fbm(p.x*.9f+3.f,p.z*11.f+fbm(p.x*1.2f,p.z*2.f,3)*4.f,5);Mat m=mate(mix(rgb(.055f,.028f,.015f),rgb(.13f,.068f,.034f),ve),.42f,.045f);vf mn=p.y+.22f;auto pon=[&](vf d2,const Mat&q){m=elige(d2<mn,q,m);mn=vmin(mn,d2);};
    vf v2=fbm(p.x*1.1f+8.f,p.z*9.f+p.y*9.f+fbm(p.x*1.6f,p.z*1.7f,3)*3.f,5);pon(ta,mate(mix(rgb(.17f,.095f,.052f),rgb(.33f,.205f,.12f),v2),.5f,.045f));
    vf v3_=fbm(p.x*1.3f+p.z*1.3f+2.f,p.y*12.f+fbm(p.x*2.f+p.z,p.y*2.f,3)*3.f,5);vf der=(p.x-1.05f-(p.z+.80f)*.47f)*.905f;vf pl=vmax(vmax(-1.40f-p.x,der),vabs(p.z-.10f)-.90f);vi den=(pl<-.040f)&(p.y>1.50f);pon(ca,mate(sel(den,rgb(.022f,.021f,.022f),mix(rgb(.115f,.050f,.026f),rgb(.25f,.120f,.062f),v3_)),.48f,.045f));
    pon(Cohete::cil(p-v3(.02f,1.52f,.16f),.42f,.03f,.085f),mate(rgb(.16f,.105f,.045f),.6f,.12f));
    Mat L=mate(rgb(.42f,.265f,.085f),.27f,.45f);L.rug=.24f+.12f*noise3(p*6.f);pon(me,L);pon(al,mate(rgb(.62f,.60f,.57f),.3f,.5f));Mat H=mate(rgb(.12f,.115f,.11f),.42f,.22f);vf hb=sst(1.35f,1.62f,p.y);H.a=mix(H.a,rgb(.20f,.125f,.085f),hb);pon(mc,H);pon(mg,mate(rgb(.13f,.052f,.035f),.6f,.05f));if(frasco){pon(taco(p),mate(mix(rgb(.10f,.055f,.03f),rgb(.20f,.115f,.065f),v2),.6f,.04f));pon(cp,mate(rgb(.72f,.70f,.66f),.22f,.05f,.2f));Mat ag=mate(rgb(.10f,.26f,.34f),.08f,.06f);pon(aguaD(p),ag);
      vf sx=p.x-BO.x-.16f,sz=p.z-BO.z-.18f;vf so=vexp(-vmax(vsqrt(sx*sx+sz*sz)-.34f,0.f)*4.5f);m.a=sel(p.y<.02f,m.a*(1.f-.62f*so),m.a);}
    // luz de la flama sobre lo que la rodea
    V3 a=v(FL+f3{0,2.25f,0})-p;vf di=len(a);vf nl=sat(dot(n,a*(1.f/di))*.85f+.15f);m.ce=m.a*v(fl);m.emi=nl*1.5f/(.35f+di*di);return m;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z);V3 c=mix(rgb(.030f,.022f,.017f),rgb(.050f,.046f,.045f),sst(-.4f,.6f,r.y));vf ve=sst(.30f,.24f,vabs(a+.52f))*sst(.00f,.05f,r.y+.02f)*sst(.75f,.68f,r.y);vf cz=sst(.010f,.022f,vabs(a+.52f))*sst(.010f,.022f,vabs(r.y-.34f));(void)cz;return c;}
  V3 reflejo(V3 r)const{vf u=sst(-.25f,.45f,r.y);vf ve=sst(.5f,.4f,vabs(vatan2(r.x,-r.z)+.6f))*sst(.1f,.2f,r.y)*sst(.9f,.8f,r.y);vf ff=vexp((dot(r,v(nrm(f3{.8f,.15f,-.2f})))-1.f)*14.f);return mix(v(luz.suelo),v(luz.cielo)*1.3f,u)+rgb(.75f,.72f,.70f)*ve+v(fl)*(ff*.9f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{V3 re=reflejo(rd-n*(2.f*dot(n,rd)));vi ag=p.z<-1.3f;V3 t=c*mix(rgb(.90f,.96f,.95f),rgb(.40f,.55f,.56f),1.f-nv);V3 o=t+re*(fr*.75f+.05f)+rgb(1,1,1)*sp+rgb(.05f,.07f,.08f)*(1.f-nv)*1.1f;
    vf y=p.y-BO.y;vi li=ag&(y<1.42f);V3 w=c*rgb(.62f,.86f,.92f)*vexp(-gr*.55f)+re*(fr*.55f+.03f)+rgb(1,1,1)*sp+rgb(.045f,.105f,.125f)*(.45f+.9f*(1.f-nv));vf li2=vexp(-(y-1.42f)*(y-1.42f)*2600.f);V3 q=sel(li,w,o)+rgb(.35f,.45f,.5f)*(li2*.7f);
    V3 g=ry(p-v3(.02f,2.0f,.16f),.05f);float s=.86f;vf A=-g.z-s*.289f,b_=g.x*.866f+g.z*.5f-s*.289f,c_=-g.x*.866f+g.z*.5f-s*.289f;vf m1=vmax(A,vmax(b_,c_)),m3=vmin(A,vmin(b_,c_));vf m2=A+b_+c_-m1-m3;vf ar=vmax(vexp(-(m1-m2)*(m1-m2)*2600.f)*(vabs(n.y)<.5f?F(1):F(0)),vexp(-(vabs(g.y)-.42f)*(vabs(g.y)-.42f)*5000.f)*vexp(-m1*m1*3000.f));vf ca=(n.y>.7f?F(.10f):sat(n.x*.22f+.10f)+.03f);o=o+rgb(.62f,.80f,.86f)*(ar*.85f+ca);
    V3 dg=p-v(aro());vi go=ag&(dot(dg,dg)<.022f);q=sel(go,c*rgb(.45f,.75f,.9f)+re*(fr*.6f+.06f)+rgb(.10f,.34f,.50f)*(1.1f-.6f*nv)+rgb(1,1,1)*sp,q);return sel(ag,q,o);}
};
// Flama de mechero: cono interior azul verdoso y manto; la sal la tiñe desde el alambre hacia arriba
static void flama(Buf&B,const Cam&c,f3 b,float h,float w,f3 sal,float te,float t){float x0,y0,z0,x1,y1,z1;if(!proy(c,b,x0,y0,z0)||!proy(c,b+f3{0,h,0},x1,y1,z1))return;float H=y0-y1;if(H<=2)return;float W=w/h*H;int X0=std::max(0,(int)(x0-W*1.6f)),X1=std::min(WD-1,(int)(x0+W*1.6f)),Y0=std::max(0,(int)(y1-H*.1f)),Y1=std::min(HT-1,(int)y0);
  #pragma omp parallel for
  for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){size_t k=(size_t)y*WD+x;if(z0>B.z[k]*1.004f)continue;float q=(y0-y)/H;float sw=.10f*q*q*std::sin(t*6.1f-q*5)+.05f*q*std::sin(t*11.3f-q*9);float u=(x+.5f-x0-(x1-x0)*q)/W-sw;float pf=(.34f+1.05f*std::sqrt(q))*std::pow(std::max(0.f,1-q*(1.f+.05f*std::sin(t*9))),.72f);float a=std::fabs(u)/std::max(pf,1e-3f);float e=1-ss(.72f,1.04f,a);if(e<=0)continue;float bo=.42f+.75f*a*a*a;
      float pi=.30f*(1-q/.36f);float ai=q<.36f?std::fabs(u)/std::max(pi*1.0f,1e-3f):9;float ci=ai<1.15f?std::exp(-(ai-1)*(ai-1)*26):0;float base=ss(0,.05f,q);f3 az={.10f,.26f,.85f};f3 co=az*(bo*e*.50f)+f3{.25f,.75f,1.f}*(ci*.95f);float s=te*ss(.10f,.32f,q)*(1-ss(.80f,1.0f,q))*e;co=mx(co,sal*(1.25f+.9f*(1-a*a))+f3{.35f,.35f,.35f}*(.5f*std::max(0.f,1-a*1.6f)),s*.93f);float*o=B.at(x,y);float ta=1-.35f*e*base;o[0]=o[0]*ta+co.x*base;o[1]=o[1]*ta+co.y*base;o[2]=o[2]*ta+co.z*base;}
  float xx,yy,zz;if(te>0&&proy(c,b+f3{0,h*.42f,0},xx,yy,zz))mancha(B,xx,yy,W*2.6f,sal*(.10f*te),0);}
// ================= HUELLAS: láminas de vidrio negro con las líneas en los lugares de la lámina original (Annalen 110, lám. V, 1860)
struct Raya{float u,an;f3 c;};
static const std::vector<Raya> RNA={{.747f,.0035f,{1.f,.66f,.05f}}};
static const std::vector<Raya> RSR={{.405f,.0030f,{.13f,.42f,1.f}},{.775f,.0085f,{1.f,.30f,.03f}},{.800f,.0022f,{.45f,.07f,.02f}},{.821f,.0024f,{.65f,.05f,.03f}},{.836f,.0030f,{.85f,.05f,.04f}},{.852f,.0034f,{1.f,.045f,.05f}},{.868f,.0036f,{1.f,.04f,.06f}},{.885f,.0036f,{.9f,.03f,.06f}}};
static const std::vector<Raya> RBA={{.580f,.0065f,{.12f,.95f,.30f}},{.607f,.0060f,{.16f,1.f,.24f}},{.622f,.0030f,{.18f,.9f,.18f}},{.638f,.0050f,{.25f,1.f,.16f}},{.680f,.0050f,{.36f,1.f,.10f}},{.706f,.0026f,{.45f,.65f,.05f}},{.718f,.0026f,{.52f,.60f,.05f}},{.745f,.0045f,{.80f,.52f,.05f}},{.775f,.0065f,{.75f,.24f,.03f}},{.822f,.0026f,{.36f,.03f,.03f}}};
static const std::vector<Raya> RCS={{.3835f,.0030f,{.10f,.30f,1.f}},{.3975f,.0026f,{.075f,.22f,.62f}},{.747f,.0035f,{.80f,.52f,.04f}},{.866f,.0026f,{.60f,.03f,.05f}}};
struct Laminas:Base{ float br[4]={},agua=0; float bri(int i,float u)const{return i==3&&u>.5f?agua:br[i];} static constexpr float AN=2.45f,AL=.92f,DY=2.42f;
  Laminas(){luz.L={-.4f,.8f,-.7f};luz.c={1.2f,1.15f,1.1f};luz.cielo={.10f,.11f,.14f};luz.suelo={.03f,.02f,.02f};luz.cL={.8f,.4f,.4f};luz.contra={.5f,.42f,.3f};luz.lsom=1.5f;cerca=.3f;lejos=24;eps=.0022f;paso=.95f;pasos=110;}
  vf marco(V3 q)const{return vmax(caja(q,AN+.09f,AL+.09f,.11f,.03f),-caja(q-v3(0,0,-.10f),AN,AL,.12f,.01f));}
  vf d(V3 p)const{vf m=.55f-p.z;for(int i=0;i<4;i++){V3 q=p-v3(0,-i*DY,0);m=vmin(m,vmin(marco(q),caja(q-v3(0,0,.04f),AN,AL,.05f,.005f)));m=vmin(m,vmin(cap(q,{-1.7f,.98f,.08f},{-1.7f,DY-.98f,.08f},.03f),cap(q,{1.7f,.98f,.08f},{1.7f,DY-.98f,.08f},.03f)));}return m;}
  vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{vf g=fbm(p.x*2.f,p.y*2.f,4);Mat m=mate(mix(rgb(.045f,.030f,.022f),rgb(.085f,.058f,.040f),fbm(p.x*9.f,p.y*.9f,4)),.55f,.04f);m.ce=v3(0,0,0);m.emi=F(1);vf mn=.55f-p.z;
    const std::vector<Raya>*R[4]={&RNA,&RSR,&RBA,&RCS};
    for(int i=0;i<4;i++){V3 q=p-v3(0,-i*DY,0);vf dm=vmin(marco(q),vmin(cap(q,{-1.7f,.98f,.08f},{-1.7f,DY-.98f,.08f},.03f),cap(q,{1.7f,.98f,.08f},{1.7f,DY-.98f,.08f},.03f))),dv=caja(q-v3(0,0,.04f),AN,AL,.05f,.005f);Mat L=mate(rgb(.40f,.25f,.085f),.30f,.4f);L.ce=v3(0,0,0);L.emi=F(1);m=elige(dm<mn,L,m);mn=vmin(mn,dm);
      Mat V=mate(rgb(.008f,.009f,.012f),.12f,.05f);vf u=q.x/(2.f*AN)+.5f;V3 e=v3(0,0,0);for(auto&r:*R[i]){vf du=(u-r.u)/(r.an);vf k=vexp(-du*du*du*du);vf ha=vexp(-vabs(du)*.30f);e=e+v(r.c)*((k*3.1f+ha*.16f)*bri(i,r.u));}V.ce=e*sst(AL,AL-.03f,vabs(q.y));V.emi=F(1);m=elige(dv<mn,V,m);mn=vmin(mn,dv);
      // luz de las líneas sobre el marco y la pared
      vf cx=F(0);V3 c2=v3(0,0,0);for(auto&r:*R[i]){vf dx=q.x-(r.u-.5f)*2.f*AN;vf dy=vmax(vabs(q.y)-AL,0.f);c2=c2+v(r.c)*(vexp(-(dx*dx+dy*dy*1.6f)*5.f)*bri(i,r.u)*.30f/(float)std::max<size_t>(1,R[i]->size()/3));}(void)cx;m.ce=m.ce+c2*m.a*F(6.f);}
    (void)g;return m;}
  V3 fondo(V3)const{return v3(.02f,.015f,.012f);}
  V3 reflejo(V3 r)const{vf u=sst(-.25f,.45f,r.y);vf b=sst(.10f,.02f,vabs(r.x*.6f+r.y-.55f));return mix(v(luz.suelo),v(luz.cielo),u)+rgb(.55f,.6f,.7f)*b;}
};
