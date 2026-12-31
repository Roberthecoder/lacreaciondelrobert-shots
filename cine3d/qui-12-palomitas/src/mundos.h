#pragma once
#include "pal.h"
static void luzCal(Luz&l){l.L={-.55f,.80f,-.42f};l.c={2.35f,2.10f,1.75f};l.cielo={.31f,.29f,.27f};l.suelo={.22f,.13f,.060f};l.cL={.8f,.35f,.6f};l.contra={.62f,.50f,.36f};l.lsom=1.9f;l.pen=7;l.grosor=.14f;}
static V3 refl(const Luz&l,V3 r){vf a=vatan2(r.x,-r.z);vf ve=sst(.55f,.40f,vabs(a+.75f))*sst(.20f,.35f,r.y)*sst(.95f,.85f,r.y);vf v2=sst(.8f,.3f,vabs(a-1.9f))*sst(-.05f,.3f,r.y);return mix(v(l.suelo),v(l.cielo),sst(-.2f,.5f,r.y))+rgb(3.4f,3.1f,2.6f)*ve+rgb(.55f,.48f,.38f)*v2;}
// ---- ADENTRO DE LA OLLA (1 = 1 cm): fondo de acero con aceite, granos y palomitas; radio 11
struct OllaIn:Base{Mont M;float ac=.17f,herv=1,lleno=0;
  OllaIn(){luzCal(luz);cerca=.25f;lejos=40;eps=.0035f;paso=.82f;pasos=170;psom=22;hayVidrio=true;}
  vf dd(const V3&p,vf&id)const{vf d=p.y;id=F(0);vf r=largo2(p.x,p.z);vf w=smin(11.f-r,d,.9f);id=w<d-.02f?F(1):id;d=w;vf bo=vabs(p.y-10.8f)-.25f;(void)bo;M.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return M.relieve(p,x,i);}
  vf sup(const V3&p)const{return (noise(p.x*2.6f+T*1.3f,p.z*2.6f-T*.9f)-.5f)*.045f*herv+(noise(p.x*6.f-T*2.1f,p.z*6.f+T*1.7f)-.5f)*.008f*herv;}
  vf vidrio(V3 p)const{return (p.y-ac-sup(p))*.9f;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)nv;gr=vmin(gr,1.6f);V3 rf=rd-n*(2.f*dot(n,rd));return c*v3(vexp(gr*-.12f),vexp(gr*-.50f),vexp(gr*-1.7f))+rgb(.040f,.017f,.002f)*(1.f-vexp(gr*-1.2f))+reflejo(rf)*rgb(.42f,.34f,.24f)*(fr+.05f)+rgb(1,.95f,.8f)*(sp*.9f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf an=vatan2(p.x,p.z),r=largo2(p.x,p.z);V3 a=rgb(.050f,.036f,.028f)*(.80f+.2f*noise(r*22.f,an*3.f)+.1f*noise(p.x*3.f,p.z*3.f));a=mixc(a,rgb(.075f,.032f,.010f),sst(.50f,.8f,fbm(p.x*.7f,p.z*.7f,3))*.6f);Mat m=mate(a,.30f,.16f);V3 b=rgb(.10f,.092f,.085f)*(.85f+.25f*noise(p.y*30.f,an*4.f));m=elige((id>.5f)&(id<1.5f),mate(b,.32f,.22f),m);M.mat(p,n,nv,id,m);return m;}
  V3 fondo(V3 r)const{return mix(rgb(.03f,.028f,.03f),rgb(.12f,.10f,.085f),sst(.0f,.7f,r.y));} V3 reflejo(V3 r)const{return refl(luz,r);}
};
// ---- GRANO CORTADO en la tabla (1 = 1 cm). Corte por el plano que pasa por el germen, como en las fotos de sección
struct Corte:Base{Mont M;float go=0;f3 gc{-.46f,.155f,-.20f};Ob h;
  Corte(){luzCal(luz);luz.c={2.6f,2.35f,2.0f};luz.lsom=1.3f;luz.grosor=.05f;cerca=.12f;lejos=30;eps=.0011f;paso=.8f;pasos=190;psom=26;hayVidrio=true;
    h=obj(9,{.12f,.385f,.05f},0,0,0);f3 N=nrm(f3{-.10f,.50f,-.86f});h.X=N*-1.f;h.Y=nrm(f3{.10f,.86f,.50f}-h.X*dot(f3{.10f,.86f,.50f},h.X));h.Z=cruz(h.X,h.Y);
    M.o={obj(9,{.42f,.275f,.75f},1.2f,1.5f,.2f),obj(9,{-.62f,.275f,.62f},2.6f,1.55f,.9f),obj(9,{1.10f,.275f,.35f},.3f,1.5f,2.f),obj(9,{-1.5f,.275f,1.4f},4.f,1.5f,.4f),obj(9,{.1f,.275f,1.9f},5.f,1.55f,.7f),obj(9,{1.6f,.275f,1.8f},1.f,1.5f,.1f),obj(9,{-.9f,.275f,2.6f},.6f,1.5f,.6f),obj(9,{2.4f,.275f,.9f},2.f,1.5f,.3f)};M.arma();}
  static vf med(const V3&q){return smax(kern(q)+kernB(q)*.4f,-q.x,.006f);}
  static void zonas(const V3&q,vf&pr,vf&ge,vf&ej,vf&ha){pr=-kern(v3(F(0),q.y,q.z));vf w=noise(q.z*17.f,q.y*17.f)-.5f;vf u=q.z+.115f,w2=q.y+.115f;float c=std::cos(.30f),s=std::sin(.30f);vf a=u*c-w2*s,b=w2*c+u*s;ge=vsqrt(a*a*(1/(.088f*.088f))+b*b*(1/(.185f*.185f)))-1.f+w*.10f;vf a2=a+.030f;ej=vsqrt(a2*a2*(1/(.030f*.030f))+b*b*(1/(.120f*.120f)))-1.f+w*.12f;vf e=q.z-.020f,f=q.y-.070f;ha=vsqrt(e*e*(1/(.120f*.120f))+f*f*(1/(.150f*.150f)))-1.f+w*.45f;}
  vf dd(const V3&p,vf&id)const{vf d=p.y;id=F(0);M.dist(p,d,id);V3 q=Mont::loc(h,p);vf bo=len(p-v(h.c))-.44f;cual(d,id,any(bo<.12f)?med(q):bo+.03f,50);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);V3 q=Mont::loc(h,p);vf pr,ge,ej,ha;zonas(q,pr,ge,ej,ha);vf ca=sst(.012f,.004f,q.x);vf r=ca*(sst(.02f,.0f,vabs(pr-.017f)*8.f)*-.0010f+sst(.10f,-.05f,ge)*.0022f-sst(.10f,.0f,vabs(ge))*.0025f+sst(.2f,-.3f,ha)*(noise3(q*85.f)-.5f)*.0060f+(noise3(q*40.f)-.5f)*.0016f);return x-((i>49.f)?r:F(0));}
  vf vidrio(V3 p)const{if(go<.01f)return F(9);V3 q=p-v(gc)+v3(0.f,gc.y-.105f*go,0.f);return elip(q,.192f*go,.150f*go,.192f*go);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{V3 rf=rd-n*(2.f*dot(n,rd));vf bajo=sst(.25f,.02f,p.y)*.5f;return c*rgb(.62f,.84f,.98f)+rgb(.05f,.22f,.38f)*(bajo+.22f)+reflejo(rf)*(fr*.8f+.06f)+rgb(1,1,1)*(sp*1.2f)+rgb(.12f,.35f,.55f)*(bor(nv,2.f)*.35f)+v3(gr*0.f,gr*0.f,gr*0.f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=mate(madera(v3(p.x*.17f+.3f,p.y,p.z*.17f))*1.15f,.42f,.045f);M.mat(p,n,nv,id,m);vi me=id>49.f;if(any(me)){V3 q=Mont::loc(h,p);vf pr,ge,ej,ha;zonas(q,pr,ge,ej,ha);vf g=noise3(q*26.f),f=noise3(q*90.f);
      V3 vi_=mix(rgb(.44f,.165f,.008f),rgb(.58f,.27f,.024f),g);vi_=mixc(vi_,rgb(.62f,.34f,.05f),sst(.10f,.03f,pr)*.4f);V3 hr=mix(rgb(.78f,.70f,.52f),rgb(.90f,.85f,.72f),f);V3 c=mix(vi_,hr,sst(.16f,-.16f,ha));V3 gm=mix(rgb(.70f,.52f,.22f),rgb(.80f,.65f,.36f),g);gm=mix(gm,rgb(.86f,.76f,.50f),sst(.12f,-.12f,ej));gm=mixc(gm,rgb(.42f,.25f,.08f),sst(.16f,.03f,vabs(ej))*.55f);c=mix(c,gm,sst(.05f,-.05f,ge));c=mixc(c,rgb(.38f,.21f,.06f),sst(.13f,.02f,vabs(ge))*.6f);
      vf tp=sst(-.255f,-.285f,q.y);c=mix(c,mix(rgb(.30f,.18f,.08f),rgb(.50f,.36f,.20f),noise(q.z*90.f,q.y*14.f)),tp);c=mixc(c,rgb(.07f,.028f,.010f),sst(.014f,.0f,vabs(q.y+.262f))*.8f);
      V3 pe=mix(rgb(.30f,.085f,.008f),rgb(.52f,.19f,.02f),noise(pr*900.f,F(1.f))*.6f+f*.4f);c=mix(pe,c,sst(.0155f,.0185f,pr));c=mixc(c,rgb(.80f,.55f,.18f),sst(.0028f,.0010f,vabs(pr-.0205f))*.6f);
      Mat a=mate(c,.44f,.045f,.16f);Mat b=matKern(q,nv);b.sss=F(.2f);m=elige(me,elige(q.x<.010f,a,b),m);}return m;}
  V3 fondo(V3 r)const{return mix(rgb(.045f,.030f,.020f),rgb(.13f,.10f,.075f),sst(-.1f,.6f,r.y));} V3 reflejo(V3 r)const{return refl(luz,r);}
};
// ---- celdas que se tocan (Voronoi 3D): apretadas = granos de almidón; con pared delgada y hueco = espuma de almidón
static void celdas(const V3&p,vf&d1,vf&d2,vf&k1){vf ix=vfloor(p.x-.5f),iy=vfloor(p.y-.5f),iz=vfloor(p.z-.5f);d1=F(9);d2=F(9);k1=F(0);for(int c=0;c<2;c++)for(int b=0;b<2;b++)for(int a=0;a<2;a++){vf X=ix+(float)a,Y=iy+(float)b,Z=iz+(float)c;vi i=toi(X)+toi(Z)*57,j=toi(Y)+toi(Z)*131;vi h=hashi(i,j);vf r1=h2f(h),r2=h2f(hashi(h,j)),r3=h2f(hashi(i,h));vf dx=p.x-X-.5f-(r1-.5f)*.55f,dy=p.y-Y-.5f-(r2-.5f)*.55f,dz=p.z-Z-.5f-(r3-.5f)*.55f;vf d=vsqrt(dx*dx+dy*dy+dz*dz);vi m=d<d1;d2=m?d1:vmin(d2,d);k1=m?r1:k1;d1=vmin(d1,d);}}
// ---- ADENTRO DEL GRANO (1 = 10 µm): granos de almidón apretados, agua entre ellos y la cáscara como techo
struct Dentro:Base{float niv=.6f,em=0,bur=0,fz=0;
  Dentro(){luz.L={-.35f,.75f,-.60f};luz.c={2.1f,1.75f,1.15f};luz.cielo={.38f,.25f,.11f};luz.suelo={.20f,.09f,.035f};luz.cL={.6f,.7f,.5f};luz.contra={.9f,.55f,.18f};luz.lsom=4.f;luz.pen=6;luz.grosor=.45f;cerca=.3f;lejos=26;eps=.010f;paso=.72f;pasos=170;psom=20;hayVidrio=true;}
  vf techo(const V3&p)const{vf r2=vmin((p.x*p.x+(p.z-1.f)*(p.z-1.f))*.045f,1.6f);return 3.35f+em*1.25f*vexp(-r2)-r2*.55f;}
  static vf hueco(const V3&p){vf a=elip(p-v3(0,1.1f,.8f),4.3f,3.2f,4.2f),b=cap(p,{0,1.5f,-13},{0,1.2f,0},3.0f);return smin(a,b,.8f);}
  vf dd(const V3&p,vf&id)const{V3 q=p*(1/1.55f);vf a,b,k;celdas(q,a,b,k);vf g=(vmax(a-(.40f+.07f*k),(a-b)*.5f+.035f))*1.55f*.85f;g=smax(g,-hueco(p)-.35f,.25f);id=F(0);vf d=vmax(g,p.y-techo(p)-.2f);vf w=techo(p)-p.y+(noise(p.x*.35f,p.z*2.2f)-.5f)*.22f;cual(d,id,w*.8f,1);if(bur>0)for(int i=0;i<16;i++){float u=std::fmod(T*(1.3f+.6f*azar(i,31))+azar(i,32),1.f);f3 c={(azar(i,33)-.5f)*6.2f,niv-1.9f*(1-u),(azar(i,34)-.45f)*5.f};cual(d,id,len(p-v(c))-(.10f+.34f*u)*bur*(1-ss(.93f,1.f,u)),2);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-((i<.5f)?noise3(p*4.f)*.05f:noise3(v3(p.x*1.5f,p.y*6.f,p.z*9.f))*.07f);}
  vf vidrio(V3 p)const{return smax((p.y-niv-(noise(p.x*1.3f+T*2.f,p.z*1.3f-T*1.6f)-.5f)*(.16f+.75f*bur))*.7f,hueco(p)-.5f,.2f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)nv;gr=vmin(gr,6.f);V3 rf=rd-n*(2.f*dot(n,rd));return c*v3(vexp(gr*-.42f),vexp(gr*-.12f),vexp(gr*-.05f))+rgb(.010f,.10f,.20f)*(1.f-vexp(gr*-.5f))+rgb(.45f,.62f,.72f)*(fr*.6f+.04f)+rgb(1,1,1)*(sp*.8f)+rf*F(0);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));V3 q=p*(1/1.55f);vf a,b,k;celdas(q,a,b,k);V3 c=mix(rgb(.70f,.50f,.24f),rgb(.86f,.74f,.50f),k)*(.85f+.25f*noise3(p*3.f));Mat m=mate(c,.42f,.05f,.5f);vf f=noise(p.x*.5f+3.f,p.z*5.f+p.y*3.f),f2=noise(p.x*2.f,p.z*14.f);Mat w=mate(mix(rgb(.30f,.085f,.008f),rgb(.58f,.23f,.025f),f*.65f+f2*.35f),.32f,.05f,.4f);w.emi=F(.10f+.55f*fz)*(.5f+f);w.ce=rgb(1.f,.36f,.05f);m=elige((id>.5f)&(id<1.5f),w,m);Mat bu=mate(rgb(.35f,.48f,.55f),.08f,.06f,.5f);bu.emi=bor(nv,1.6f)*.9f;bu.ce=rgb(.75f,.92f,1.f);return elige(id>1.5f,bu,m);}
  V3 fondo(V3)const{return rgb(.10f,.045f,.012f);} V3 reflejo(V3 r)const{return mix(v(luz.suelo),v(luz.cielo)*1.6f,sst(-.3f,.6f,r.y))+rgb(1.6f,1.2f,.7f)*sst(.93f,.985f,dot(r,v(nrm(luz.L))));}
};
// ---- ESPUMA de almidón cortada (1 = 10 µm): burbujas de unas decenas de micras con pared delgada
struct Espuma:Base{float in=1;
  Espuma(){luz.L={-.55f,.70f,-.50f};luz.c={2.3f,2.1f,1.75f};luz.cielo={.40f,.38f,.34f};luz.suelo={.26f,.19f,.11f};luz.cL={.6f,.5f,.6f};luz.contra={.8f,.65f,.4f};luz.lsom=9.f;luz.pen=5;luz.grosor=.8f;cerca=.5f;lejos=60;eps=.02f;paso=.7f;pasos=190;psom=22;}
  vf dd(const V3&p)const{float S=mx(3.2f,6.f,in);V3 q=p*(1/S)+v3(3.3f,1.7f,.4f);vf a,b,k;celdas(q,a,b,k);float g=mx(.17f,.040f,in);vf w=((a-b)*.5f*-1.f-g);w=smax(w*S*.85f,-(vmax(a-(.50f+.1f*k),(a-b)*.5f+g))*S*.85f*0.f-9.f,.1f);return smax(w,-(p.z+(noise(p.x*.22f,p.y*.22f)-.5f)*2.6f),.35f);}
  vf d(V3 p)const{return dd(p);} vf df(V3 p)const{return dd(p)-noise3(p*1.7f)*.05f;}
  Mat mat(V3 p,V3 n,V3 rd)const{(void)n;(void)rd;V3 c=mix(rgb(.72f,.62f,.42f),rgb(.86f,.80f,.64f),noise3(p*.5f));c=mixc(c,rgb(.70f,.46f,.17f),sst(3.f,14.f,p.z)*.8f);return mate(c,.40f,.05f,.75f);}
  V3 fondo(V3)const{return rgb(.30f,.19f,.08f);} V3 reflejo(V3 r)const{return mix(v(luz.suelo),v(luz.cielo),sst(-.3f,.5f,r.y));}
};
// ---- MESA con frasco de agua (1 = 1 cm): el grano se hunde, la palomita flota
struct Mesa:Base{Mont M;static constexpr float VX=6.2f,NA=5.2f;float ola=0;
  Mesa(){luzCal(luz);luz.c={2.5f,2.3f,2.0f};luz.lsom=3.f;cerca=.3f;lejos=60;eps=.004f;paso=.82f;pasos=170;psom=22;hayVidrio=true;}
  vf dd(const V3&p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,vmin(9.f-p.z+0.f*p.x,F(50)),2);V3 q=p-v3(VX,0,0);vf r=largo2(q.x,q.z);vf t=vmin(largo2(r-2.62f,q.y-6.9f)-.12f,vmax(r-2.62f,vabs(q.y-.12f)-.10f));cual(d,id,t*.9f,1);M.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return M.relieve(p,x,i);}
  vf vidrio(V3 p)const{V3 q=p-v3(VX,0,0);vf r=largo2(q.x,q.z);vf pa_=vmax(vabs(r-2.68f)-.05f,vabs(q.y-3.5f)-3.4f)*.9f;return vmin(pa_,smax(r-2.6f,vmax(q.y-NA-ola*vcos(r*4.f-T*11.f)*.09f*sst(2.6f,.3f,r),.25f-q.y),.08f));}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));vf wa=sst(NA+.03f,NA-.03f,p.y),li=sst(.09f,.01f,vabs(p.y-NA));c=mix(c,c*rgb(.62f,.84f,.92f)+rgb(.008f,.040f,.055f),wa)+rgb(.30f,.40f,.42f)*li;return c*v3(vexp(gr*-.085f),vexp(gr*-.030f),vexp(gr*-.018f))*.93f+rgb(.012f,.040f,.055f)+reflejo(rf)*(fr*.75f+.04f)+rgb(1,1,1)*(sp*.8f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=mate(madera(v3(p.x*.17f+.3f,p.y,p.z*.17f))*1.2f,.42f,.045f);Mat g=mate(rgb(.12f,.16f,.165f),.06f,.10f,.3f);g.emi=bor(nv,2.f)*.35f;g.ce=rgb(.6f,.8f,.85f);m=elige((id>.5f)&(id<1.5f),g,m);m=elige((id>1.5f)&(id<2.5f),mate(rgb(.10f,.19f,.20f)*(.9f+.2f*noise(p.x*.8f,p.y*.8f)),.8f,.03f),m);M.mat(p,n,nv,id,m);return m;}
  V3 fondo(V3)const{return rgb(.06f,.09f,.09f);} V3 reflejo(V3 r)const{return refl(luz,r);}
};
// ---- FOGÓN: la cocina con olla abierta o con olla exprés sobre el quemador (1 = 10 cm)
struct Fogon:Base{Cocina co;Mont M;bool ex=false;float gi=0;static constexpr float Y0=.655f;
  Fogon(){luz=co.luz;luz.c=luz.c*1.45f;luz.cielo=luz.cielo*1.35f;luz.suelo=luz.suelo*1.3f;luz.contra={.5f,.45f,.38f};luz.grosor=.04f;cerca=.2f;lejos=60;eps=.0016f;paso=.85f;pasos=180;psom=24;hayVidrio=true;co.per=1.45f;}
  static vf olla(const V3&p){vf r=largo2(p.x,p.z);vf x=vabs(r-1.13f)-.018f,y=vabs(p.y-.52f)-.52f;vf d=vmin(vmax(x,y),vmax(vabs(p.y-.03f)-.03f,r-1.13f));d=vmin(d,largo2(r-1.145f,p.y-1.04f)-.030f);V3 q=v3(vabs(p.x)-1.15f,p.y-.80f,p.z);vf as=largo2(q.x,q.z);d=vmin(d,q.x>0.f?largo2(as-.24f,q.y)-.040f:F(9));return d-.006f;}
  vf expr(const V3&p0,vf&k)const{V3 p=ry(p0,.95f);vf r=largo2(p.x,p.z);vf d=smax(r-1.16f,vabs(p.y-.68f)-.68f,.10f);k=F(60);vf t=smax(len(p-v3(0,-.65f,0))-2.36f,1.36f-p.y,.04f);t=vmax(t,r-1.24f);t=vmin(t,disco(p-v3(0,1.37f,0),1.24f,.055f,.04f));cual(d,k,t,61);
    vf m=smin(caja(p-v3(0,1.12f,-1.95f),.17f,.12f,.82f,.09f),caja(p-v3(0,1.25f,-1.25f),.20f,.15f,.22f,.07f),.06f);m=vmin(m,caja(p-v3(0,1.42f,-1.92f),.155f,.10f,.80f,.08f));m=vmin(m,caja(p-v3(0,1.15f,1.40f),.30f,.10f,.22f,.08f));cual(d,k,m,62);
    V3 q=p-v3(0,1.70f,0);cual(d,k,disco(q-v3(0,.06f,0),.055f,.12f,.01f),61);V3 w=rz(ry(q-v3(0,.16f,0),gi),.10f*std::sin(T*17.f));cual(d,k,smin(disco(w-v3(0,.12f,0),.135f,.10f,.03f),disco(w-v3(0,.255f,0),.085f,.05f,.02f),.03f),63);V3 u=p-v3(.52f,1.62f,-.25f);cual(d,k,vmin(disco(u,.075f,.06f,.015f),disco(u-v3(0,.07f,0),.045f,.035f,.01f)),64);return d;}
  vf dd(const V3&p,vf&id)const{vf d=co.dd(p,id);V3 q=p-v3(0,Y0,0);vf bo=vmax(largo2(q.x,q.z)-(ex?2.95f:1.6f),vabs(q.y-1.f)-1.35f);if(any(bo<.3f)){if(ex){vf k;vf x=expr(q,k)*.92f;id=x<d?k:id;d=vmin(d,x);}else cual(d,id,olla(q),60);}else cual(d,id,bo+.05f,60);M.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;return dd(p,i);} vf vidrio(V3 p)const{return co.vidrio(p);} V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{return co.pasaVidrio(c,p,n,rd,gr,fr,nv,sp);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=co.mat(p,n,rd);V3 q=p-v3(0,Y0,0);vf an=vatan2(q.x,q.z);Mat s=mate(rgb(.34f,.335f,.33f)*(.9f+.16f*noise(q.y*50.f,an*5.f)),.24f,.55f);m=elige((id>59.5f)&(id<60.5f),s,m);m=elige((id>60.5f)&(id<61.5f),mate(rgb(.40f,.40f,.40f)*(.93f+.12f*noise(largo2(q.x,q.z)*60.f,an*4.f)),.20f,.6f),m);m=elige((id>61.5f)&(id<62.5f),mate(rgb(.020f,.020f,.022f),.30f,.05f),m);m=elige((id>62.5f)&(id<63.5f),mate(rgb(.055f,.055f,.06f),.22f,.35f),m);m=elige((id>63.5f)&(id<65.f),mate(rgb(.45f,.04f,.02f),.35f,.05f),m);M.mat(p,n,nv,id,m);return m;}
  V3 fondo(V3 r)const{return co.fondo(r);} V3 reflejo(V3 r)const{return co.reflejo(r);}
};
// ---- LABORATORIO (1 = 1 cm): placa caliente, pantalla blanca de luz, cámara rápida y micrófono; el grano héroe puede agrietarse o sacar su patita
struct Lab:Base{Mont M;bool cam=false,mic=false,her=false;Ob k;float g1=0,g2=0,g3=0;float pa=0,pr=.2f;f3 pc{0,0,0};float ro=1,led=0,rec=0;f3 mc{2.3f,1.0f,.35f};
  Lab(){luz.L={-.50f,.80f,-.55f};luz.c={2.2f,2.1f,1.95f};luz.cielo={.34f,.37f,.42f};luz.suelo={.13f,.12f,.12f};luz.cL={.5f,.35f,.8f};luz.contra={.75f,.78f,.80f};luz.lsom=2.4f;luz.pen=7;luz.grosor=.14f;cerca=.3f;lejos=130;eps=.003f;paso=.82f;pasos=180;psom=22;}
  static vf gri(const V3&q,int i){vf n=(noise3(q*7.f+v3(3,1,2))-.5f)*.16f+(noise3(q*19.f)-.5f)*.045f;if(i==0)return vmax(vabs(q.x*.75f+q.y*.55f+n-.03f),vabs(q.y-.08f)-.20f);if(i==1)return vmax(vabs(q.x*.55f-q.y*.75f+n+.07f),vabs(q.x+.02f)-.19f);return vmax(vabs(q.x+q.y*.12f+n-.13f),vabs(q.y-.02f)-.19f);}
  vf heroe(const V3&p,vf&gr)const{V3 q=Mont::loc(k,p);vf a=kern(q)+kernB(q);vf fr=sst(.05f,-.05f,q.z);gr=F(9);const float g[3]={g1,g2,g3};for(int i=0;i<3;i++)if(g[i]>0)gr=vmin(gr,gri(q,i)-g[i]*.030f+(1.f-fr)*.2f);return a+sst(.016f,-.016f,gr)*.026f-sst(.05f,.012f,gr)*.006f*sst(-.0f,.02f,gr);}
  float py=0; vf patita(const V3&p0)const{if(pa<=0)return F(9);V3 p=p0-v3(0,py,0);vf d=smin(cono(p,pc,{pc.x-.12f,pr*.75f,pc.z},.12f*pa+.02f,pr),elip(p-v3(pc.x-.13f,pr*.62f,pc.z),pr*1.12f,pr*.66f,pr*1.05f),.10f);return d+(vabs(noise3(p*9.f)-.5f)-.25f)*.035f+(noise3(p*24.f)-.5f)*.008f;}
  vf dd(const V3&p,vf&id)const{vf d=p.y+9.f;id=F(0);cual(d,id,caja(p-v3(0,-.35f,0),9.f,.35f,9.f,.08f),1);cual(d,id,caja(p-v3(0,-4.8f,0),9.6f,3.9f,9.8f,.6f),2);cual(d,id,disco(yz(p-v3(4.2f,-4.6f,-9.9f)),1.5f,.6f,.12f),3);cual(d,id,len(p-v3(7.2f,-4.6f,-9.9f))-.34f,10);cual(d,id,caja(p-v3(0,9.f,17.f),20.f,16.f,.5f,.2f),4);
    if(cam){V3 q=ry(p-v3(-1.6f,2.6f,-17.f),.10f);vf bo=caja(q-v3(0,-3,-2),6,9,14,0);if(any(bo<1.f)){vf x=caja(q-v3(0,0,-4.f),4.3f,4.3f,7.0f,.5f);V3 u=yz(q);x=vmin(x,caja(q-v3(0,4.8f,-4.f),.8f,.5f,4.f,.3f));cual(d,id,x,5);cual(d,id,len(q-v3(3.0f,3.0f,3.0f))-.38f,11);vf l=vmin(disco(u-v3(0,4.5f,0),2.7f,1.8f,.15f),vmin(disco(u-v3(0,6.6f,0),3.05f,.9f,.12f),disco(u-v3(0,8.1f,0),2.75f,1.0f,.10f)));l=smax(l,-(disco(u-v3(0,9.2f,0),2.35f,.8f,.05f)),.05f);cual(d,id,l,6);cual(d,id,len(q-v3(0,0,6.2f))-2.5f,7);cual(d,id,vmin(cap(q,{0,-4.6f,-4},{0,-8.5f,-4},.8f),vmin(cap(q,{0,-6,-4},{3.5f,-11,-7},.35f),cap(q,{0,-6,-4},{-3.5f,-11,-1},.35f))),6);}else cual(d,id,bo+.3f,5);}
    if(mic){V3 q=p-v(mc);float a=.42f;V3 u=rz(q,-PI*.5f-a);u=v3(u.x,u.y,u.z);vf b=smax(cap(u,{0,-.02f,0},{0,-.02f,0},.36f),-9.f-u.y,.01f);cual(d,id,b,8);cual(d,id,vmin(disco(u-v3(0,-.40f,0),.40f,.09f,.03f),disco(u-v3(0,-2.4f,0),.33f,1.95f,.05f)),9);}
    M.dist(p,d,id);if(her){vf bo=len(p-v(k.c))-.46f*k.e;vf g;cual(d,id,any(bo<.5f)?heroe(p,g):bo+.03f,50);}if(pa>0){vf x=patita(p);id=x<d?F(51):id;d=smin(d,x,.07f);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return M.relieve(p,x,i);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=mate(rgb(.16f,.19f,.21f),.5f,.04f);V3 a=mix(rgb(.050f,.052f,.056f),rgb(.085f,.085f,.086f),noise(p.x*.9f,p.z*.9f)*.5f+noise(p.x*40.f,p.z*1.2f)*.5f);a=mixc(a,rgb(.075f,.035f,.014f),sst(.60f,.80f,noise(p.x*2.1f+5.f,p.z*2.1f))*.45f);Mat pl=mate(a,.34f,.20f);pl.emi=F(.02f*ro);pl.ce=rgb(1.f,.30f,.08f);m=elige((id>.5f)&(id<1.5f),pl,m);
    m=elige((id>1.5f)&(id<2.5f),mate(rgb(.58f,.59f,.58f),.35f,.05f),m);m=elige((id>2.5f)&(id<3.5f),mate(rgb(.03f,.03f,.032f),.35f,.05f),m);{Mat s=mate(rgb(.5f,.5f,.5f),.9f,.02f);vf r=vsqrt(p.x*p.x*.5f+(p.y-4.f)*(p.y-4.f)*.35f);s.a=rgb(.16f,.22f,.27f);s.emi=.015f+.34f*vexp(r*r*-.016f);s.ce=rgb(.62f,.82f,1.f);m=elige((id>3.5f)&(id<4.5f),s,m);}
    m=elige((id>4.5f)&(id<5.5f),mate(rgb(.045f,.060f,.085f),.40f,.06f),m);m=elige((id>5.5f)&(id<6.5f),mate(rgb(.022f,.022f,.024f)*(.8f+.4f*noise3(p*6.f)),.36f,.07f),m);m=elige((id>6.5f)&(id<7.5f),mate(rgb(.02f,.025f,.05f),.04f,.10f),m);
    {vf u=vsin(p.x*120.f)*vsin(p.y*120.f)*vsin(p.z*120.f);m=elige((id>7.5f)&(id<8.5f),mate(rgb(.15f,.15f,.155f)*(.55f+.45f*sst(-.4f,.4f,u)),.35f,.45f),m);m=elige((id>8.5f)&(id<9.5f),mate(rgb(.10f,.105f,.11f),.30f,.35f),m);}
    {Mat a=mate(rgb(.20f,.03f,.01f),.25f,.05f);a.emi=F(.1f+3.f*led);a.ce=rgb(1.f,.34f,.05f);m=elige((id>9.5f)&(id<10.5f),a,m);a.emi=F(.1f+3.f*rec);a.ce=rgb(1.f,.07f,.04f);m=elige((id>10.5f)&(id<11.5f),a,m);}M.mat(p,n,nv,id,m);if(her){vi h=(id>49.5f)&(id<50.5f);if(any(h)){V3 q=Mont::loc(k,p);vf g;heroe(p,g);Mat x=matKern(q,nv);V3 st=mix(rgb(.74f,.64f,.42f),rgb(.88f,.82f,.66f),noise3(q*30.f));x.a=mix(x.a,st,sst(.006f,-.006f,g));x.rug=mix(x.rug,F(.65f),sst(.006f,-.006f,g));m=elige(h,x,m);}}
    if(pa>0){V3 c=mix(rgb(.70f,.60f,.38f),rgb(.82f,.76f,.60f),noise3(p*5.f));m=elige(id>50.5f,mate(c,.6f,.035f,.26f),m);}return m;}
  V3 fondo(V3 r)const{return mix(rgb(.10f,.13f,.16f),rgb(.05f,.07f,.09f),sst(-.1f,.6f,r.y));} V3 reflejo(V3 r)const{vf a=vatan2(r.x,-r.z);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(3.f,3.1f,3.2f)*(sst(.5f,.38f,vabs(a+.75f))*sst(.2f,.33f,r.y)*sst(.95f,.85f,r.y))+rgb(.55f,.68f,.8f)*(sst(.55f,.80f,r.z)*sst(-.15f,.1f,r.y));}
};
// ---- HORNO (1 = 1 cm): charolas con 50 granos exactos y un termómetro de horno
struct Horno:Base{Mont M;float tem=170,yb=0;f3 tc{0,3.3f,13.4f};
  Horno(){luz.L={-.35f,.90f,-.35f};luz.c={2.1f,1.75f,1.30f};luz.cielo={.34f,.24f,.15f};luz.suelo={.16f,.08f,.04f};luz.cL={.5f,.6f,.6f};luz.contra={1.0f,.52f,.18f};luz.lsom=2.6f;luz.pen=7;luz.grosor=.14f;cerca=.4f;lejos=70;eps=.004f;paso=.84f;pasos=170;psom=22;}
  vf dd(const V3&p,vf&id)const{V3 q=p-v3(0,yb,0);vf ch=caja(q-v3(0,-.12f,0),6.4f,.12f,11.2f,.05f);vf bx=vabs(q.x)-6.4f,bz=vabs(q.z)-11.2f;vf e=vmax(bx,bz);ch=vmin(ch,vmax(vabs(e)-.10f,vabs(q.y-.45f)-.55f)-.05f);ch=vmin(ch,largo2(e,q.y-1.05f)-.17f);vf d=ch;id=F(0);cual(d,id,vmin(12.f-vabs(p.x),17.f-p.z),1);cual(d,id,p.y+yb*0.f+14.f,1);
    {vf z=p.z-vround(p.z*(1/3.4f))*3.4f;cual(d,id,vmin(largo2(z,q.y+.45f)-.16f,vmin(largo2(vabs(p.x)-9.f,q.y+.55f)-.22f,F(9))),2);}
    {vf y=vabs(p.y-11.6f)-1.1f,x=p.z-15.6f;cual(d,id,vmax(largo2(x,y)-.34f,vabs(p.x)-9.5f),3);}
    {V3 u=p-v(tc)-v3(0,yb,0);V3 w=rx(u,-.35f);cual(d,id,disco(yz(w),2.0f,.22f,.10f),4);cual(d,id,vmin(aro(yz(w-v3(0,0,-.22f)),1.98f,.13f),caja(w-v3(0,-2.05f,.3f),1.1f,.16f,.7f,.05f)),2);float a=(170-tem)*.060f+.45f;V3 g=rz(w,-a);cual(d,id,caja(g-v3(0,.55f,-.33f),.055f+0.f,.95f,.03f,.02f),5);cual(d,id,disco(yz(w-v3(0,0,-.32f)),.17f,.09f,.03f),2);}
    M.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return M.relieve(p,x,i);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));V3 a=mix(rgb(.12f,.115f,.11f),rgb(.20f,.19f,.18f),noise(p.x*.6f,p.z*.6f)*.6f+noise(p.x*30.f,p.z*.8f)*.4f);a=mixc(a,rgb(.13f,.060f,.02f),sst(.58f,.8f,fbm(p.x*.5f+3.f,p.z*.5f,3))*.7f);Mat m=mate(a,.36f,.40f);m=elige((id>.5f)&(id<1.5f),mate(rgb(.060f,.045f,.040f)*(.8f+.4f*noise3(p*2.f)),.45f,.05f),m);m=elige((id>1.5f)&(id<2.5f),mate(rgb(.38f,.37f,.36f),.25f,.55f),m);Mat r=mate(rgb(.2f,.05f,.02f),.6f,.04f);r.emi=F(3.2f);r.ce=rgb(1.f,.30f,.06f);m=elige((id>2.5f)&(id<3.5f),r,m);
    {V3 w=rx(p-v(tc)-v3(0,yb,0),-.35f);vf an=vatan2(w.x,w.y),rr=largo2(w.x,w.y);vf k=an*(1/.22f)+.5f;vf j=vabs(k-vfloor(k)-.5f)*rr*.22f;vi mk=(rr>1.35f)&(rr<1.75f)&(j<.035f)&(vabs(an)<2.35f);vi zo=(rr>1.05f)&(rr<1.22f)&(vabs(an)<2.35f);V3 c=sel(mk,rgb(.03f,.03f,.03f),rgb(.74f,.71f,.63f));c=sel(zo,mix(rgb(.55f,.40f,.10f),rgb(.62f,.07f,.02f),sst(-1.f,1.3f,an)),c);m=elige((id>3.5f)&(id<4.5f),mate(c,.35f,.05f),m);m=elige((id>4.5f)&(id<5.5f),mate(rgb(.62f,.03f,.015f),.35f,.05f),m);}
    M.mat(p,n,nv,id,m);return m;}
  V3 fondo(V3)const{return rgb(.05f,.025f,.012f);} V3 reflejo(V3 r)const{return refl(luz,r)*.7f+rgb(1.6f,.5f,.12f)*sst(.75f,.95f,r.y);}
};
// ---- TAZÓN casi vacío: los granos que no reventaron (1 = 1 cm)
struct Tazon:Base{Mont M;
  Tazon(){luzCal(luz);luz.lsom=2.4f;cerca=.3f;lejos=60;eps=.004f;paso=.8f;pasos=170;psom=24;}
  static vf taz(const V3&p){V3 q=p-v3(0,9.f,0);vf r=len(q);return smax(vabs(r-9.2f)-.22f,p.y-5.6f,.15f);}
  vf dd(const V3&p,vf&id)const{vf d=p.y+.45f;id=F(0);vf f=vmin(taz(p),disco(p-v3(0,-.1f,0),3.6f,.34f,.1f));cual(d,id,f*.95f,1);M.dist(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return M.relieve(p,x,i);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=mate(madera(v3(p.x*.17f+.3f,p.y,p.z*.17f)),.42f,.045f);vf r=largo2(p.x,p.z),an=vatan2(p.x,p.z);V3 c=mix(rgb(.030f,.125f,.15f),rgb(.050f,.185f,.21f),noise3(p*.9f));c=c*(.88f+.22f*noise(r*3.f,an*2.f));c=mixc(c,rgb(.38f,.20f,.09f),sst(5.35f,5.6f,p.y));c=mixc(c,rgb(.022f,.085f,.10f),sst(.60f,.95f,noise3(p*2.f))*.35f);m=elige((id>.5f)&(id<1.5f),mate(c,.16f,.055f),m);M.mat(p,n,nv,id,m);return m;}
  V3 fondo(V3 r)const{return mix(rgb(.045f,.030f,.020f),rgb(.13f,.10f,.075f),sst(-.1f,.6f,r.y));} V3 reflejo(V3 r)const{return refl(luz,r);}
};
