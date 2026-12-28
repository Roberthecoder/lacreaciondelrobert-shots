#pragma once
#include "nucleo.h"
#include "robert.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
// ================= 1. COCINA: papa cortada que se pudre + jitomate (ref. MSU E2945 fig. 6; fotos de jitomate con tizón)
struct Cocina:Base{ float rot=0,rotJ=0,resto=0; Robert3D rb; bool conR=false;
  Cocina(){luz.L={-.55f,.95f,-.62f};luz.c={2.75f,2.35f,1.85f};luz.cielo={.27f,.30f,.38f};luz.suelo={.13f,.085f,.055f};luz.cL={.8f,.35f,.6f};luz.contra={.55f,.42f,.28f};luz.lsom=3.2f;luz.pen=7;luz.grosor=.22f;cerca=.4f;lejos=22;eps=.0022f;paso=.88f;pasos=260;}
  // papa cortada
  static V3 lp(V3 p){return rx(p-v3(0,.70f,0),.20f);} 
  static vf cuerpo(V3 q){vf b=noise3(v3(q.x*1.7f+3.f,q.y*1.7f+5.f,q.z*1.7f+1.f))-.5f;return elip(v3(q.x,q.y*(1.f-.06f*q.x),q.z),.98f,.73f,.74f)-b*.085f;}
  static vf jit(V3 q,float R){vf an=vatan2(q.z,q.x);vf r=vsqrt(q.x*q.x+q.z*q.z);vf lob=vcos(an*5.f+.7f)*.022f*sst(.1f,.6f,r/R);vf yy=q.y+.16f*R*vexp(-r*r*(14.f/(R*R)))*(q.y>0.f?F(1):F(-.3f));return elip(v3(q.x,yy,q.z),R,R*.84f,R)-lob*R;}
  static vf caliz(V3 q,float R){float y0=R*.70f;vf an=vatan2(q.z,q.x);float s=6.2831853f/6.f;vf k=vround(an/s);an=an-k*s;vf r=vsqrt(q.x*q.x+q.z*q.z);vf x=r*vcos(an),z=r*vsin(an);vf h=q.y-y0-R*(.10f*vsin(x*(9.f/R))*.6f+.05f)+x*x*(.42f/R);vf w=R*.085f*(1.f-sst(.08f*R,.62f*R,x))+.004f;vf se=vsqrt(vmax(vabs(z)-w,0.f)*vmax(vabs(z)-w,0.f)+vmax(vabs(h)-R*.012f,0.f)*vmax(vabs(h)-R*.012f,0.f)+vmax(x-R*.60f,0.f)*vmax(x-R*.60f,0.f))-R*.010f;return vmin(se*.7f,cono(q,{0,y0-.05f*R,0},{.10f*R,y0+.30f*R,.05f*R},R*.055f,R*.075f));}
  static constexpr float JX=1.86f,JZ=.10f;
  // resto de la mesa: papas y jitomates en desorden
  struct Celda{vf d,tipo,id;V3 q;};
  Celda otros(V3 p,float pad=.10f)const{const float C=1.95f;vf ix=vround((p.x-.35f)/C),iz=clamp(vround((p.z-2.25f)/C),0.f,6.f);vi h=hashi(toi(ix)*7+31,toi(iz)*13+17);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);V3 q=v3(p.x-.35f-ix*C-(a-.5f)*.26f,p.y,p.z-2.25f-iz*C-(b-.5f)*.26f);vf es=.70f+.18f*c;vi J=(b*7.f-vfloor(b*7.f))>.52f;
    vf ca=vcos(a*6.28f),sa=vsin(a*6.28f);V3 g=v3(q.x*ca-q.z*sa,q.y-.60f*es,q.z*ca+q.x*sa);g=g*(1.f/es);vf dp=cuerpo(g),dj=vmin(jit(g+v3(0,.02f,0),.70f),caliz(g+v3(0,.02f,0),.70f));vf d=(J?dj:dp)*es;vf bx=C*.5f-vabs(p.x-.35f-ix*C),bz=C*.5f-vabs(p.z-2.25f-iz*C);d=vmin(d,vmax(vmin(bx,bz),0.f)+pad);return{d,J?F(1):F(0),a,g};}
  vf ds(V3 p)const{return d(p,.42f);}
  vf d(V3 p,float pad=.10f)const{vf dm=p.y;V3 q=lp(p);vf pa=F(9);{vf bo=len(p-v3(0,.7f,0))-1.12f;if(!any(bo<.25f))pa=bo;else{pa=smax(cuerpo(q),-q.z,.05f);pa=bo<.25f?pa:bo;}}V3 j=p-v3(JX,.60f,JZ);vf bj=len(j)-.98f;vf dj=bj;if(any(bj<.25f)){dj=vmin(jit(j,.74f),caliz(j,.74f));dj=bj<.25f?dj:bj;}vf o=otros(p,pad).d;vf t=vmin(vmin(dm,pa),vmin(dj,o));if(conR){vf i;t=vmin(t,rb.d(p,i));}return t;}
  vf df(V3 p)const{V3 q=lp(p);vf x=d(p);vf f=noise3(v3(q.x*26.f,q.y*26.f,q.z*26.f))*.0045f;vf k=(p.y>.01f?F(1):F(0));if(conR){vf i;k=rb.d(p,i)<x+.004f?F(0):k;}return x-f*k;}
  static V3 piel(V3 q,vf les){vf n=fbm(q.x*5.f+q.z*4.f,q.y*5.f+q.z*3.f,4),m=noise3(v3(q.x*34.f,q.y*34.f,q.z*34.f));V3 c=mix(rgb(.46f,.30f,.15f),rgb(.66f,.47f,.26f),n);c=c*(.78f+.34f*m);vf oj=noise3(v3(q.x*3.1f+9.f,q.y*3.1f,q.z*3.1f));c=mixc(c,rgb(.24f,.14f,.07f),sst(.80f,.90f,oj)*.8f);return mixc(c,rgb(.115f,.060f,.048f)*(.75f+.7f*n),les);}
  Mat mat(V3 p,V3 n,V3)const{V3 q=lp(p),j=p-v3(JX,.60f,JZ);vf pa=smax(cuerpo(q),-q.z,.05f),dt=jit(j,.74f),dc=caliz(j,.74f);Celda o=otros(p);const float e=.012f;
    // mesa de madera
    vf tb=vfloor(p.x/.92f+.5f);vf gx=p.x*9.f+fbm(p.x*2.2f+tb*7.f,p.z*.55f,4)*7.f;vf ve=fbm(gx,p.z*.9f+tb*3.f,4),fi=noise(p.x*90.f,p.z*3.5f);V3 cm=mix(rgb(.165f,.082f,.038f),rgb(.40f,.225f,.112f),ve*.85f+fi*.22f);vf ju=vabs(p.x/.92f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);cm=cm*(.22f+.78f*sst(.004f,.018f,ju));Mat R=mate(cm,.48f,.045f);R.rug=.40f+.28f*ve;
    // papa cortada: adentro, pudrición seca café rojiza que avanza desde la piel con bordes en dedos
    vf dep=-cuerpo(q);V3 di=norm(v3(q.x,q.y*1.25f,F(0)));vf an=vatan2(q.y,q.x);vf lado=.52f+.48f*vcos(an-.85f);vf ded=fbm(q.x*3.4f+2.f,q.y*3.4f+7.f,4)-.47f,ded2=noise(an*5.5f+1.f,dep*3.f)-.5f,gr=noise(q.x*46.f,q.y*46.f),gr2=noise(q.x*110.f,q.y*110.f);(void)di;
    vf av=rot*(.20f+.62f*lado)+ (ded*.42f+ded2*.16f)*sat(F(rot*3.f));vf k=sst(-.045f,.055f,av-dep);vf bor=sst(-.13f,0.f,av-dep);
    V3 ca=mix(rgb(.80f,.63f,.33f),rgb(.90f,.77f,.49f),fbm(q.x*3.f,q.y*3.f,3));vf ani=vexp(-(dep-.115f)*(dep-.115f)*2600.f);ca=ca*(1.f-.13f*ani);ca=ca*(.94f+.10f*gr2);ca=mixc(ca,rgb(.60f,.34f,.13f),bor*.65f);V3 cr=mix(rgb(.155f,.052f,.022f),rgb(.42f,.17f,.062f),gr*.55f+ded+.35f);cr=cr*(.62f+.6f*gr2);ca=mix(ca,cr,k);
    Mat C=mate(ca,.42f,.05f,.55f);C.rug=mix(F(.34f),F(.82f),k);C.sss=mix(F(.50f),F(.06f),k);vi corte=(q.z<.030f)&(dep>.018f);
    vf lp0=sst(.30f,-.10f,len(q-v3(.62f,.45f,.15f))-rot*1.15f+(fbm(q.x*4.f,q.y*4.f+q.z*3.f,3)-.5f)*.5f)*F(ss(0.f,.25f,rot));Mat P=mate(piel(q,lp0*.9f),.66f,.035f,.10f);Mat PA=elige(corte,C,P);
    // jitomate
    auto jito=[&](V3 g,vf les,vf se){vf m=fbm(g.x*2.f+se*9.f,g.y*2.f+g.z*2.f,3);V3 c=mix(rgb(.62f,.030f,.012f),rgb(.80f,.115f,.020f),m*.8f);c=mixc(c,rgb(.70f,.30f,.05f),sst(.42f,.62f,g.y)*.55f);vf ar=fbm(g.x*7.f,g.y*7.f+g.z*5.f,4);V3 cl=mix(rgb(.050f,.026f,.014f),rgb(.24f,.105f,.042f),ar);vf l2=les;c=mixc(c,rgb(.42f,.10f,.02f),sst(.05f,.5f,l2));c=mixc(c,cl,sst(.40f,.62f,l2));Mat M=mate(c,.16f,.05f,.45f);M.rug=mix(F(.17f),F(.36f)+ar*.2f,sst(.4f,.6f,l2));M.sss=mix(F(.42f),F(.05f),l2);return M;};
    vf lj=sst(.18f,-.18f,len(j-v3(-.34f,.14f,-.62f))-rotJ*.62f+(fbm(j.x*3.5f+4.f,j.y*3.5f,4)-.5f)*.42f)*F(ss(0.f,.2f,rotJ));Mat JI=jito(j,lj,F(.3f));Mat CZ=mate(mix(rgb(.075f,.15f,.03f),rgb(.17f,.29f,.07f),noise3(j*9.f)),.62f,.04f,.25f);
    // los demás
    vf w=sst(.25f,-.25f,len(o.q-v3(.35f,.30f,-.55f))-(sat(F(resto*2.2f)-o.id*1.1f))*.95f+(fbm(o.q.x*4.f,o.q.y*4.f+o.q.z*3.f,3)-.5f)*.5f)*sat(F(resto*12.f)-o.id*6.f);vf cza=caliz(o.q+v3(0,.02f,0),.70f),jja=jit(o.q+v3(0,.02f,0),.70f);Mat OT=elige(o.tipo>.5f,elige(cza<jja,CZ,jito(o.q+v3(0,.02f,0),w,o.id)),mate(piel(o.q,w),.66f,.035f,.10f));
    vf dj=vmin(dt,dc);Mat m=elige(p.y<o.d,R,OT);vf mm=vmin(p.y,o.d);m=elige(dj<mm,elige(dc<dt,CZ,JI),m);m=elige(pa<vmin(mm,dj),PA,m);if(conR){vf i;vf r=rb.d(p,i);vi cu=r<vmin(vmin(mm,dj),pa);if(any(cu))m=elige(cu,rb.mat(p,n,v3(0,0,1),i),m);}return m;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z);vf v0=sst(-.3f,.7f,r.y);V3 c=mix(rgb(.045f,.028f,.018f),rgb(.085f,.070f,.062f),v0);vf ve=sst(.62f,.36f,vabs(a+.62f))*sst(.02f,.12f,r.y)*sst(.85f,.6f,r.y);c=c+rgb(1.1f,.85f,.55f)*(ve*.55f);return c;}
  V3 reflejo(V3 r)const{vf ve=sst(.55f,.40f,vabs(vatan2(r.x,-r.z)+.75f))*sst(.25f,.35f,r.y)*sst(.95f,.85f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(4.2f,3.8f,3.1f)*ve;}
};
// ================= 2. HOJA de papa compuesta (ref. MSU fig. 1, 2 y 5a)
struct HojaG{ struct F1{float bx,by,an,L;}; static constexpr int N=7; F1 f[N]={{0,.66f,.03f,1.42f},{.10f,.36f,-1.10f,1.10f},{-.10f,.27f,1.14f,1.06f},{.10f,-.42f,-1.20f,1.10f},{-.10f,-.55f,1.22f,1.08f},{.09f,-1.18f,-1.26f,.92f},{-.09f,-1.30f,1.24f,.90f}};
  struct R{vf d,u,vv,h,ot;vi id;vf L;};
  R en(V3 q,float gro,float comba)const{R o;o.d=F(9);o.ot=F(9);o.u=o.vv=o.h=F(0);o.id=CERO;o.L=F(1);for(int i=0;i<N;i++){float c=std::cos(f[i].an),s=std::sin(f[i].an);vf x=q.x-f[i].bx,y=q.y-f[i].by;vf u=y*c-x*s,w=x*c+y*s;float L=f[i].L;vf t=clamp(u/L,0,1);vf an=vsqrt(t*(1.f-t))*(1.f-t*.62f)*(.335f*L/.375f)*(1.f-.55f*vexp(-(1.f-t)*9.f));an=an+(noise(u*9.f/L+i*7.f,F(i*3.1f))-.5f)*.016f;
      float zi=((i%3)*.035f-(i?.05f:0.f))*std::min(1.f,comba/.30f);vf arco=comba*(w*w*.70f/L+(t-.35f)*(t-.35f)*.55f*L+(noise(u*2.6f+i*5.f,w*2.6f)-.5f)*.16f)+zi;vf aw=vabs(w);vf fa=(u-aw*(.78f-.35f*aw/vmax(an,.02f)))*(7.f/L);vf fr=fa-vround(fa);vf ven=vexp(-fr*fr*60.f)*sst(1.02f,.55f,aw/vmax(an,.01f))+vexp(-aw*aw*(1800.f/(L*L)));vf inf=vcos(fr*6.2831f)*-.0042f*sst(.0f,.12f,aw)+(noise(u*17.f/L,w*17.f/L)-.5f)*.011f;vf h=q.z-arco-inf*L;vf ot=vmax(aw-an,vmax(-u,u-L));vf dd=smax(ot*.72f,vabs(h)-gro-ven*.003f*L,.02f)*.72f;vi m=dd<o.d;o.d=m?dd:o.d;o.ot=m?ot:o.ot;o.u=m?u:o.u;o.vv=m?w:o.vv;o.h=m?h:o.h;o.id=m?(CERO+i):o.id;o.L=m?F(L):o.L;}
    return o;}
  vf tallo(V3 q)const{return vmin(cono(q,{0,-3.2f,.10f},{0,.66f,0},.052f,.024f),vmin(cap(q,{0,.45f,0},{.05f,.50f,0},.018f),cap(q,{0,-.25f,.01f},{-.05f,-.27f,0},.018f)));}
};
static const f3 LES[5]={{.16f,1.32f,.33f},{-.62f,.86f,.20f},{.78f,.30f,.24f},{-.72f,-.02f,.17f},{.05f,1.86f,.16f}};
struct Hoja:Base{ HojaG g; float giro=0,les=0,pelo=0;
  Hoja(){luz.L={-.45f,.85f,-.75f};luz.c={2.5f,2.4f,2.0f};luz.cielo={.25f,.31f,.30f};luz.suelo={.05f,.09f,.04f};luz.cL={.6f,.6f,.7f};luz.contra={.35f,.45f,.22f};luz.lsom=1.4f;luz.pen=8;luz.grosor=.05f;cerca=.3f;lejos=14;eps=.0016f;paso=.80f;pasos=150;}
  V3 loc(V3 p)const{V3 q=rz(p,.10f+.02f*std::sin(T*1.3f));q=ry(q,giro+.05f*std::sin(T*1.1f+1));return q;}
  vf mancha(V3 q)const{vf m=F(0);for(int i=0;i<5;i++){vf dx=q.x-LES[i].x,dy=q.y-LES[i].y;vf r=vsqrt(dx*dx+dy*dy)+(fbm(q.x*6.f+i*3.f,q.y*6.f,4)-.47f)*.30f*LES[i].z*2.2f;m=vmax(m,sst(1.05f,.62f,r/(LES[i].z*std::max(.02f,les)*1.12f)));}return m*F(ss(0.f,.12f,les));}
  vf pelusa(V3 q)const{vf m=mancha(q);vf pa=sst(.18f,.60f,fbm(q.x*10.f+17.f,q.y*10.f+5.f,4));return sat(sst(.08f,.40f,m)*(.42f+.62f*pa)+sst(1.02f,.70f,m)*sst(.08f,.40f,m)*.5f);}
  vf d(V3 p)const{V3 q=loc(p);auto r=g.en(q,.0065f,.30f);vf x=r.d;if(pelo>0){vi env=r.h>0.f;vf k=pelusa(q)*(env?F(1):F(0))*sst(.004f,-.03f,r.ot);if(any(k>.01f)){vf n=noise3(v3(q.x*150.f,q.y*150.f,q.z*80.f))*.6f+noise3(v3(q.x*62.f,q.y*62.f,q.z*40.f))*.4f;x=x-k*pelo*(.003f+.022f*n*n);}}return vmin(x,g.tallo(q));}
  vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{V3 q=loc(p);auto r=g.en(q,.0065f,.30f);vf ta=g.tallo(q);vf aw=vabs(r.vv);vf wmx=.30f*r.L;vf fa=(r.u-aw*(.78f-.35f*sat(aw/wmx)))*7.f/r.L;vf fr=fa-vround(fa);vf ven=sat(vexp(-fr*fr*150.f)*.75f+vexp(-aw*aw*2600.f/(r.L*r.L)));vf red=noise(q.x*30.f,q.y*30.f);vf re2=vexp(-vabs(noise(q.x*17.f,q.y*17.f)-.5f)*26.f);vi env=r.h>0.f;
    V3 haz=mix(rgb(.022f,.070f,.014f),rgb(.060f,.150f,.030f),fbm(q.x*3.f,q.y*3.f,3)*.8f+red*.25f);haz=mixc(haz,rgb(.13f,.24f,.07f),ven*.55f+re2*.10f);V3 en=mix(rgb(.090f,.155f,.065f),rgb(.135f,.215f,.095f),red);en=mixc(en,rgb(.22f,.30f,.15f),ven*.7f);V3 c=sel(env,en,haz);
    vf m=mancha(q);vf ha=sst(0.f,.30f,m);c=mixc(c,rgb(.24f,.30f,.07f),ha*.7f);vf ar=fbm(q.x*11.f,q.y*11.f,4);V3 cl=mix(rgb(.030f,.015f,.012f),rgb(.115f,.056f,.034f),ar);cl=cl*(1.f-.25f*ven);c=mixc(c,cl,sst(.30f,.62f,m));vf k=pelusa(q)*(env?F(pelo):F(0))*sst(.004f,-.03f,r.ot);vf fi=noise3(v3(q.x*95.f,q.y*95.f,q.z*60.f));c=mixc(c,rgb(.80f,.82f,.78f)*(.55f+.6f*fi),k*(.35f+.85f*fi));
    Mat M=mate(c,.50f,.04f,.6f);M.rug=mix(env?F(.70f):F(.42f),F(.9f),sat(k+m*.5f));M.sss=mix(F(.42f),F(.06f),m);Mat TA=mate(rgb(.16f,.25f,.08f),.5f,.04f,.3f);return elige(ta<r.d,TA,M);}
  V3 fondo(V3 r)const{vf x=r.x*5.f,y=r.y*5.f;vf n=fbm(x+2.f,y+T*.02f,3);V3 c=mix(rgb(.008f,.018f,.008f),rgb(.055f,.10f,.035f),sst(.25f,.75f,n));for(int i=0;i<9;i++){float bx=azar(i,1)*1.1f-.55f,by=azar(i,2)*1.4f-.6f,br=.05f+.07f*azar(i,3);vf d=vsqrt((r.x-bx)*(r.x-bx)+(r.y-by)*(r.y-by));c=c+rgb(.10f,.16f,.05f)*(sst(br,br*.72f,d)*(.25f+.5f*azar(i,4)));}return c;}
};
// ================= 3. PELUSA: esporangióforos con hinchazones y esporangios en forma de limón (ref. MSU fig. 7a). 1 unidad = 100 µm
static inline vf limon(V3 p,f3 b,f3 dd,float s){if(s<.02f)return F(9);V3 q=p-v(b);vf a=q.x*dd.x+q.y*dd.y+q.z*dd.z;vf r2=dot(q,q)-a*a;vf r=vsqrt(r2);a=a/s;r=r/s;vf am=a-.158f;vf an=.118f*(1.f-am*.55f);vf k0=vsqrt((am/.150f)*(am/.150f)+(r/an)*(r/an));vf k1=vsqrt((am/.0225f)*(am/.0225f)+(r/(an*an))*(r/(an*an)));vf e=k0*(k0-1.f)/vmax(k1,1e-5f);vf pa=vsqrt((a-.308f)*(a-.308f)+r*r)-.0205f;vf pa2=vmax(vabs(a-.005f)-.03f,0.f);vf pe=vsqrt(pa2*pa2+r*r)-.017f;return smin(smin(e,pa,.030f),pe,.02f)*s;}
struct Planta{f3 base;float rot,es;float te;};
struct Pelusa:Base{ std::vector<Planta> pl; bool bosque=false; float fase=1; float heroe=0; f3 hp{0,0,0},hd{0,-1,0}; float cam=0;
  Pelusa(){luz.L={-.35f,.75f,.65f};luz.c={2.6f,2.75f,2.7f};luz.cielo={.20f,.26f,.26f};luz.suelo={.05f,.06f,.03f};luz.cL={.35f,.5f,.8f};luz.contra={1.25f,1.35f,1.25f};luz.lsom=1.6f;luz.pen=7;luz.grosor=.16f;cerca=.5f;lejos=40;eps=.0012f;paso=.86f;pasos=150;luz.niebla=.075f;
    pl={{{0,0,0},.3f,1.f,0},{{-1.5f,0,1.0f},2.1f,.92f,.15f},{{1.45f,0,.8f},4.0f,1.05f,.25f},{{.65f,0,2.6f},5.3f,1.1f,.35f},{{-.9f,0,3.4f},1.1f,1.0f,.1f},{{2.6f,0,3.0f},3.0f,1.f,.3f},{{-2.7f,0,2.9f},.9f,1.05f,.2f}};}
  // tallo simpodial: zigzag con nudos; en cada nudo una rama con su limón
  static constexpr int NN=5; static f3 nudo(int i){static const f3 n[NN+1]={{0,-.1f,0},{.05f,1.35f,.03f},{-.06f,1.85f,-.03f},{.07f,2.32f,.05f},{-.03f,2.74f,-.04f},{.05f,3.10f,.02f}};return n[i];}
  static f3 punta(int i){static const f3 n[NN]={{.62f,1.72f,.20f},{-.60f,2.22f,-.16f},{.56f,2.70f,-.22f},{-.46f,3.08f,.16f},{.17f,3.42f,.02f}};return n[i];}
  vf planta(V3 q,float g,float lim,vf&esl)const{vf d=F(9),dl=F(9);g*=1.12f;for(int i=0;i<NN;i++){float k=lin(i*.14f,i*.14f+.30f,g);if(k<=0)break;f3 a=nudo(i),b=mx(a,nudo(i+1),k);float r0=.052f-.006f*i,r1=.046f-.006f*i;d=vmin(d,cono(q,a,b,r0,r1));if(k>=1)d=smin(d,len(q-v(nudo(i+1)))-(.066f-.006f*i),.05f);
      float kb=lin(i*.14f+.28f,i*.14f+.52f,g);if(kb>0){f3 n0=nudo(i+1),p1=mx(n0,punta(i),kb),md=mx(n0,punta(i),.5f*kb)+f3{0,-.05f*kb,0};d=smin(d,vmin(cono(q,n0,md,.032f,.027f),cono(q,md,p1,.027f,.020f)),.04f);
        float s=rebote(i*.09f,i*.09f+.55f,lim);if(s>.02f&&!(heroe>0&&i==0&&false)){f3 dd=nrm(punta(i)-n0+f3{0,.25f,0});vf l=limon(q,punta(i),dd,s*1.05f);dl=vmin(dl,l);}}}
    esl=dl<d?F(1):F(0);return vmin(d,dl);}
  static vf suelo(V3 p){vf n=noise(p.x*1.3f,p.z*1.3f)*.16f;vf cx=p.x*2.1f+noise(p.x*2.f,p.z*2.f)*.9f,cz=p.z*2.1f+noise(p.x*2.f+5.f,p.z*2.f)*.9f;vf a=vabs(fract(cx)-.5f),b=vabs(fract(cz+vfloor(cx)*.5f)-.5f);vf ce=sst(.5f,.30f,vmax(a,b));return p.y-n+.09f-ce*.050f;}
  vf rep(V3 p,vf&esl)const{const float C=1.22f;vf ix=vround(p.x/C),iz=vround(p.z/C);vi h=hashi(toi(ix)+77,toi(iz)+191);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);vf es=.62f+.40f*c;V3 q=v3(p.x-ix*C-(a-.5f)*.30f,p.y,p.z-iz*C-(b-.5f)*.30f);vf ca=vcos(a*43.f),sa=vsin(a*43.f);q=v3(q.x*ca-q.z*sa,q.y,q.z*ca+q.x*sa);q=q*(1.f/es);vf d=cono(q,nudo(0),nudo(2),.055f,.046f);vf dl=F(9);d=vmin(d,cono(q,nudo(2),nudo(5),.046f,.026f));
    for(int i=0;i<5;i++){f3 pp=punta(i);pp.x*=.62f;pp.z*=.62f;d=vmin(d,cono(q,nudo(i+1),pp,.030f,.020f));f3 dd=nrm(pp-nudo(i+1)+f3{0,.25f,0});vf l=limon(q,pp,dd,1.10f);dl=vmin(dl,l);}
    esl=dl<d?F(1):F(0);d=vmin(d,dl)*es;vf bx=C*.5f-vabs(p.x-ix*C),bz=C*.5f-vabs(p.z-iz*C);return vmin(d,vmax(vmin(bx,bz),0.f)+.07f);}
  vf dd(V3 p,vf&id)const{vf s=suelo(p);vf e;id=F(0);vf d=s;if(bosque){vi al=p.y<4.0f;if(any(al)){vf r=rep(p,e);id=r<d?1.f+e:id;d=vmin(d,r);}d=al?d:p.y-3.75f;return d;}
    for(auto&P:pl){V3 q=p-v(P.base);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-1.12f*P.es,q.y-4.1f*P.es);if(!any(bo<.3f)){d=vmin(d,vmax(bo,.25f));continue;}q=ry(q,P.rot+.03f*std::sin(T*1.2f+P.rot))*(1/P.es);vf r=planta(q,lin(P.te,P.te+.85f,fase),lin(P.te+.62f,P.te+1.25f,fase),e)*P.es;id=r<d?1.f+e:id;d=vmin(d,r);}
    if(heroe>0){vf l=limon(p,hp,hd,1.15f);id=l<d?F(3):id;d=vmin(d,l);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);}
  vf df(V3 p)const{vf i;vf x=dd(p,i);return x-noise3(p*38.f)*.0025f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nn=fbm(p.x*1.2f,p.z*1.2f,3);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);V3 cs=mix(rgb(.10f,.060f,.030f),rgb(.12f,.17f,.055f),nn);if(bosque){vf R=vsqrt(p.x*p.x+(p.z-4.f)*(p.z-4.f));cs=mixc(cs,rgb(.12f,.24f,.06f),sst(30.f,44.f,R+nn*8.f));}Mat S=mate(cs,.42f,.05f,.35f);Mat H=mate(rgb(.20f,.235f,.22f),.22f,.06f,.55f);H.emi=bo*.85f;H.ce=rgb(.62f,.72f,.68f);vf gn=noise3(p*40.f)*.6f+noise3(p*85.f)*.4f;gn=sst(.30f,.72f,gn);Mat L=mate(mix(rgb(.13f,.145f,.12f),rgb(.46f,.48f,.38f),gn),.18f,.06f,.70f);L.emi=bo*1.15f;L.ce=rgb(.72f,.80f,.70f);Mat He=mate(mix(rgb(.25f,.16f,.04f),rgb(.80f,.56f,.17f),gn),.18f,.06f,.75f);He.emi=bo*1.2f;He.ce=rgb(1.05f,.78f,.32f);Mat m=elige(id<.5f,S,elige(id<1.5f,H,L));return elige(id>2.5f,He,m);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*4.f+1.f,r.y*4.f,3);return mix(rgb(.006f,.012f,.010f),rgb(.050f,.075f,.045f),sst(.2f,.8f,n)*sst(-.7f,.5f,r.y)+.0f*n);}
};
