#pragma once
#include "sala.h"
#include "cocina.h"
// ---- CÁMARA de acrílico de la NASA (reporte de 1989): 0.76 × 0.76 × 0.76 m, tapa con tornillos y tuercas mariposa, focos alrededor, serpentín de cobre y ventilador
struct Camb{f3 c{0,0,0};float h=7.6f,tapa=0,gira=0;int tapaLado=0;};
static vf cambD(V3 p,const Camb&k,vf&id){V3 q=p-v(k.c);id=F(60);const float w=3.8f;vf bo=caja(q-v3(0,k.h*.5f+k.tapa*.5f,0),w+1.5f,k.h*.5f+k.tapa*.5f+.9f,w+1.5f,0);if(!any(bo<1.f))return vmax(bo,.3f);
  V3 a=v3(vabs(q.x),q.y,vabs(q.z));vf d=caja(a-v3(w,k.h*.5f,w),.07f,k.h*.5f,.07f,.01f);d=vmin(d,vmin(caja(v3(a.x-w,q.y-.06f,q.z),.07f,.07f,w,.01f),caja(v3(q.x,q.y-.06f,a.z-w),w,.07f,.07f,.01f)));
  {vf m=vmax(a.x,a.z);vf ri=vmax(vabs(m-w-.12f)-.24f,vabs(q.y-k.h+.06f)-.06f);cual(d,id,ri,60);vf y=q.y-k.h-k.tapa-.10f;cual(d,id,vmax(vabs(m-w-.12f)-.26f,vabs(y)-.07f),60);
   V3 t=v3(a.x,y,a.z);vi s=a.x>a.z;vf u=s?a.z:a.x,o=s?a.x:a.z;vf cu=vabs(u)-.0f;cu=cu-clamp(vround(cu/1.9f-.0f),0.f,2.f)*1.9f;V3 b=v3(o-w-.16f,t.y-.13f,cu);vf bl=vmin(disco(b,.085f,.10f,.01f),cap(b,{0,-.45f,0},{0,.26f,0},.045f));V3 g=ry(b-v3(0,.10f,0),k.gira);bl=vmin(bl,vmin(cap(g,{.05f,0,0},{.22f,.13f,0},.045f),cap(g,{-.05f,0,0},{-.22f,.13f,0},.045f)));cual(d,id,bl,61);}
  {vf yy=q.y-clamp(vround((q.y-1.4f)/.55f),0.f,std::floor((k.h-3.f)/.55f))*.55f-1.4f;V3 e=v3(vabs(q.x-1.2f)-1.6f,yy,q.z-w+.32f);cual(d,id,vmin(cap(v3(q.x-1.2f,yy,e.z),{-1.6f,0,0},{1.6f,0,0},.07f),F(9)),62);{float nm=std::floor((k.h-3.f)/.55f);vf fi=clamp(vfloor((q.y-1.4f)/.55f),0.f,nm-1);vf sg=fract(fi*.5f)>.25f?F(-1.6f):F(1.6f);V3 g=v3(q.x-1.2f-sg,q.y-1.4f-fi*.55f,q.z-w+.32f);float ul=std::fmod(nm,2.f)<.5f?1.6f:-1.6f;V3 z=v3(q.x-1.2f,q.y-1.4f,q.z-w+.32f);cual(d,id,vmin(cap(g,{0,0,0},{0,.55f,0},.07f),vmin(cap(z,{-1.6f,0,0},{-1.6f,0,1.2f},.07f),cap(z,{ul,nm*.55f,0},{ul,nm*.55f,1.2f},.07f))),62);}V3 f=v3(q.x+2.9f,q.y-1.0f,q.z-2.6f);cual(d,id,vmin(vmin(aro(rx(f,1.5708f),.62f,.05f),cap(f,{0,0,.1f},{0,-1.f,.1f},.05f)),len(f)-.16f),61);vf an=vatan2(f.y,f.x)+T*9.f;vf r=vsqrt(f.x*f.x+f.y*f.y);cual(d,id,vmax(vmax(r-.55f,vabs(f.z)-.03f),-vsin(an*3.f)*r*.33f)*.7f,63);}
  cual(d,id,caja(q-v3(0,-.10f,0),w+.35f,.10f,w+.35f,.02f),64); // base
  cual(d,id,disco(xy(q-v3(-w-.05f,k.h*.62f,-1.2f)),.16f,.14f,.02f),61); // puerto
  // focos de cultivo: tubos verticales por los cuatro lados
  {vi s=a.x>a.z;vf u=s?a.z:a.x,o=s?a.x:a.z;vi fr=(q.z<-3.9f)&~s;V3 b=v3(o-w-1.0f,q.y-k.h*.5f,vabs(u)-3.0f);vf tu=vmax(vsqrt(b.x*b.x+b.z*b.z)-.19f,vabs(b.y)-k.h*.5f+.35f);vf ta=vmax(vsqrt(b.x*b.x+b.z*b.z)-.25f,vabs(vabs(b.y)-k.h*.5f+.25f)-.14f);tu=fr?F(2):tu;ta=fr?F(2):ta;cual(d,id,tu,65);cual(d,id,ta,64);}
  return d;}
static vf cambV(V3 p,const Camb&k){V3 q=p-v(k.c);const float w=3.8f;return caja(q-v3(0,k.h*.5f+.05f,0),w,k.h*.5f,w,.03f);}
static Mat cambM(V3 p,vf id){Mat m=mate(rgb(.60f,.74f,.74f),.18f,.08f,.5f);m=elige(id>60.5f,mate(rgb(.50f,.50f,.48f),.28f,.5f),m);m=elige(id>61.5f,mate(rgb(.62f,.27f,.12f),.25f,.5f),m);m=elige(id>62.5f,mate(rgb(.10f,.22f,.35f),.4f,.05f),m);m=elige(id>63.5f,mate(rgb(.46f,.46f,.44f)*(.9f+.2f*noise3(p*5.f)),.45f,.05f),m);Mat t=mate(rgb(.8f,.7f,.8f),.4f,.04f);t.emi=F(2.6f);t.ce=rgb(1.05f,.86f,1.02f);return elige(id>64.5f,t,m);}
// ---- LABORATORIO: dos cámaras chicas y dos altas, cada una con su planta; reloj de pared
struct Lab:Base{ Planta pl[4]; Camb k[4]; int n=3; float hora=0; f3 je{0,-99,0}; float em=1; f3 rel{3.0f,19.6f,13.6f};
  Lab(){pl[0]=Planta(0);pl[1]=Planta(1);pl[2]=Planta(2);pl[3]=Planta(0);const float X[4]={0,-10.8f,10.8f,-25.f},H[4]={7.6f,15.3f,15.3f,7.6f};for(int i=0;i<4;i++){k[i].c={X[i],8.5f,i==1||i==2?3.f:0.f};k[i].h=H[i];k[i].gira=i*.7f;pl[i].pos=k[i].c+f3{0,0,0};}
    luz.L={-.40f,.80f,-.45f};luz.c={1.35f,1.30f,1.22f};luz.cielo={.26f,.29f,.33f};luz.suelo={.10f,.10f,.11f};luz.cL={.6f,.3f,.7f};luz.contra={.75f,.60f,.75f};luz.lsom=4;luz.pen=15;luz.grosor=.05f;cerca=.3f;lejos=120;eps=.0022f;paso=.85f;pasos=190;psom=48;hayVidrio=true;}
  vf dd(V3 p,vf&id,vf&sb)const{vf d=p.y;id=F(0);sb=F(0);cual(d,id,14.f-p.z,1);
    {vf x=p.x-clamp(vround(p.x/10.8f),-1.f,1.f)*10.8f;V3 q=v3(x,p.y,p.z-1.5f);cual(d,id,caja(q-v3(0,8.05f,0),5.35f,.22f,6.8f,.05f),2);cual(d,id,caja(v3(vabs(q.x)-5.1f,q.y-3.9f,vabs(q.z)-6.3f),.16f,4.f,.16f,.03f),61);}
    for(int i=0;i<n;i++){vf j;vf x=cambD(p,k[i],j);cual(d,id,x,0);id=x<=d?j:id;}
    for(int i=0;i<n;i++){vf j,s;V3 q=(p-v(pl[i].pos))*10.f;vf bo=len(p-v(pl[i].pos)-v3(0,2.5f,0))-4.6f;if(!any(bo<d))continue;vf x=pl[i].dist(q,j,s)*.1f;sb=x<d?s:sb;id=x<d?j+100.f+20.f*i:id;d=vmin(d,x);}
    {V3 q=p-v(rel);V3 w=v3(q.x,q.z,q.y);vf bo=disco(w,2.3f,.5f,0);if(any(bo<.6f)){cual(d,id,disco(w,2.0f,.16f,.05f),70);cual(d,id,vmax(vabs(vsqrt(q.x*q.x+q.y*q.y)-2.05f)-.14f,vabs(q.z)-.30f),71);auto ma=[&](float a,float L,float g){return caja(rz(q-v3(0,0,-.24f),a)-v3(0,L*.42f,0),g,L*.58f,.025f,.02f);};cual(d,id,vmin(ma(hora*PI/6,1.05f,.085f),ma(hora*2*PI,1.55f,.055f)),71);cual(d,id,disco(w-v3(0,-.26f,0),.13f,.05f,.02f),71);}else cual(d,id,vmax(bo,.3f),70);}
    if(je.y>-50){V3 q=p-v(je);vf bo=cap(q,{0,0,0},{-6.f,1.2f,0},.6f);if(any(bo<.6f)){q=rz(q,-.18f);vf x=vmin(cap(q,{0,0,0},{-1.7f,0,0},.022f),cap(q,{-1.7f,0,0},{-1.95f,0,0},.07f));cual(d,id,x,61);cual(d,id,vmax(vabs(vsqrt(q.y*q.y+q.z*q.z)-.17f)-.02f,vabs(q.x+3.0f)-1.05f),72);cual(d,id,cap(q,{-2.0f,0,0},{-3.2f,0,0},.145f),73);cual(d,id,vmin(cap(q,{-3.2f,0,0},{-4.9f,0,0},.05f),disco(xy(q+v3(4.95f,0,0)),.24f,.05f,.02f)),61);cual(d,id,disco(xy(q+v3(4.05f,0,0)),.32f,.05f,.02f),64);}else cual(d,id,vmax(bo,.3f),61);}
    return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf ds(V3 p)const{return d(p)*.55f;} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{vf d=F(1e3f);for(int i=0;i<n;i++)d=vmin(d,cambV(p,k[i]));return d;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));vf b=sst(.35f,.5f,noise(p.x*.35f+p.y*.18f+2.f,p.y*.10f));return c*rgb(.90f,.95f,.95f)+reflejo(rf)*(fr*.45f+.030f)+rgb(.05f,.06f,.065f)*(b*.5f)+rgb(1,1,1)*(sp*.25f);}
  Mat mat(V3 p,V3 nn,V3 rd)const{vf id,sb;dd(p,id,sb);vf X=p.x/3.f,Z=p.z/3.f;vf e=vmax(vabs(fract(X)-.5f),vabs(fract(Z)-.5f));vi pr=(fract((vfloor(X)+vfloor(Z))*.5f)>.25f);Mat m=mate(mix(sel(pr,rgb(.34f,.36f,.36f),rgb(.42f,.43f,.42f)),rgb(.15f,.15f,.15f),sst(.485f,.495f,e))*(.9f+.15f*noise3(p*5.f)),.25f,.05f);
    {vf lad=vmax(vabs(fract(p.x/4.f)-.5f),vabs(fract(p.y/2.f)-.5f));m=elige((id>.5f)&(id<1.5f),mate(rgb(.36f,.43f,.42f)*(.95f+.08f*noise3(p*3.f))*(.80f+.20f*sst(.497f,.480f,lad)),.6f,.04f),m);}
    m=elige((id>1.5f)&(id<2.5f),mate(rgb(.20f,.21f,.215f)*(.9f+.2f*noise3(p*6.f)),.35f,.05f),m);m=elige((id>59.5f)&(id<69.5f),cambM(p,id),m);
    {V3 q=p-v(rel);vf r=vsqrt(q.x*q.x+q.y*q.y),a=vatan2(q.x,q.y)*(12.f/6.28318f);vf mr=vabs(a-vround(a));vf l=sst(.09f,.06f,mr*r*.52f)*sst(1.42f,1.46f,r)*sst(1.86f,1.82f,r);m=elige((id>69.5f)&(id<70.5f),mate(mix(rgb(.78f,.77f,.72f),rgb(.03f,.03f,.03f),l),.4f,.04f),m);}
    m=elige((id>70.5f)&(id<71.5f),mate(rgb(.025f,.025f,.028f),.3f,.05f),m);m=elige((id>71.5f)&(id<72.5f),mate(rgb(.70f,.78f,.80f),.15f,.08f,.6f),m);m=elige((id>72.5f)&(id<73.5f),mate(rgb(.80f,.42f,.05f),.2f,.06f,.6f),m);
    vi e2=id>99.f;if(any(e2))for(int i=0;i<n;i++){vi q=(id>99.f+20*i)&(id<119.f+20*i);if(any(q))m=elige(q,pl[i].mat((p-v(pl[i].pos))*10.f,nn,rd,id-100.f-20.f*i,sb),m);}
    return m;}
  V3 fondo(V3)const{return rgb(.10f,.12f,.12f);}
};
// ---- BASE LUNAR imaginada: invernadero sellado, módulo y la Tierra en el cielo negro
struct Luna:Base{ Planta pl; Rack rk[2]; static constexpr float R=15.f;
  Luna(){pl.pos={0,1.6f,-2.f};for(int i=0;i<2;i++){rk[i].on=true;rk[i].n=3;rk[i].c={i?8.2f:-8.2f,1.f,4.5f};}luz.L={-.70f,.52f,-.45f};luz.c={3.1f,3.0f,2.85f};luz.cielo={.13f,.125f,.12f};luz.suelo={.12f,.115f,.11f};luz.cL={.7f,.2f,.6f};luz.contra={.15f,.22f,.34f};luz.lsom=8;luz.pen=25;luz.grosor=.05f;cerca=.5f;lejos=420;eps=.0035f;paso=.8f;pasos=220;psom=48;hayVidrio=true;}
  static vf suelo(vf x,vf z){vf h=fbm(x*.045f+3.f,z*.045f,4)*6.f-2.9f+fbm(x*.5f,z*.5f,3)*.5f;for(int i=0;i<9;i++){float a=azar(i,61)*6.28f,r=27+46*azar(i,62),q=2.5f+6*azar(i,63);float cx=r*std::cos(a),cz=r*std::sin(a);vf s=vsqrt((x-cx)*(x-cx)+(z-cz)*(z-cz))*(1/q);h=h+q*(-.30f*sst(1.f,.2f,s)+.13f*vexp((s-1.f)*(s-1.f)*-14.f));}vf r=vsqrt(x*x+z*z);return mix(F(.0f),h,sst(16.f,27.f,r));}
  vf dd(V3 p,vf&id,vf&sb)const{vf d=(p.y-suelo(p.x,p.z))*.75f;id=F(0);sb=F(0);vf r=len(p),rh=vsqrt(p.x*p.x+p.z*p.z);
    if(any(r<R+2.f)){vf ca=vabs(r-R);vf an=vatan2(p.z,p.x)*(14.f/6.28318f);vf me=vabs(an-vround(an))*(6.28318f/14.f)*rh;vf el=vatan2(p.y,rh);vf ek=el-clamp(vround(el/.36f),0.f,3.f)*.36f;vf pa=vabs(ek)*r;vf t=vsqrt(ca*ca+vmin(me,pa)*vmin(me,pa))-.13f;t=vmin(t,len(p-v3(0,R,0))-.8f);cual(d,id,vmax(t,-p.y)*.9f,80);cual(d,id,vmax(vabs(rh-R)-.55f,p.y-1.1f),81);cual(d,id,vmax(rh-R,p.y-1.f),82);cual(d,id,caja(p-v3(0,1.25f,-2.f),1.7f,.35f,1.7f,.08f),81);
      vf k,s;vf x=pl.dm(p,k,s);sb=x<d?s:sb;id=x<d?k+20.f:id;d=vmin(d,x);for(auto&q:rk){x=rackD(p,q,k);sb=x<d?F(q.c.x):sb;id=x<d?k:id;d=vmin(d,x);}}else cual(d,id,r-R-1.f,80);
    {V3 q=p-v3(0,4.2f,28.f);vf m=cap(q,{0,0,-13.f},{0,0,10.f},4.6f)-0.f;vf ri=vabs(fract(q.z/3.f)-.5f);m=m-sst(.44f,.5f,ri)*.16f;cual(d,id,vmax(m*.9f,R*R*.0f+(R-r)),81);V3 b=p-v3(17.f,4.f,31.f);cual(d,id,cap(b,{-13.f,0,0},{9.f,0,0},4.2f)*.95f,81);cual(d,id,vmax(vabs(b.x-6.f)-2.f,len(v3(F(0),b.y-1.f,b.z+4.1f))-.9f),83);V3 s=rx(p-v3(-20.f,8.f,26.f),.6f);cual(d,id,caja(s,7.f,4.f,.12f,.05f),84);cual(d,id,cap(p,{-20.f,-2.f,26.f},{-20.f,8.f,26.f},.25f),81);}
    return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf ds(V3 p)const{return d(p)*.55f;} vf df(V3 p)const{return d(p)-noise3(p*4.f)*.02f*(p.y<4.f?F(1):F(0))*sst(R,R+2.f,len(p));}
  vf vidrio(V3 p)const{return vmax(len(p)-R+.02f,1.f-p.y);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));vf an=vatan2(p.z,p.x)*(14.f/6.28318f),el=vatan2(p.y,vsqrt(p.x*p.x+p.z*p.z))/.36f;vf hp=h2f(hashi(toi(vfloor(an))+60,toi(vfloor(el))+20));vf fx=fract(an),fy=fract(el);vf ra=sst(.10f,.16f,vabs(fx*.8f+fy*.5f-.62f));ra=(1.f-ra)*sst(.0f,.15f,fy)*sst(1.f,.85f,fy);return c*rgb(.80f,.88f,.92f)+rgb(.030f,.050f,.066f)*(.6f+1.1f*hp)+rgb(.16f,.21f,.25f)*(ra*(.35f+.65f*hp))+rgb(.35f,.5f,.65f)*(fr*.45f)+reflejo(rf)*(fr*.2f)+rgb(1,1,1)*(sp*.12f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);vf g=gran(p*1.7f);Mat m=mate(mix(rgb(.17f,.165f,.16f),rgb(.33f,.32f,.31f),g*.7f+fbm(p.x*.08f,p.z*.08f,3)*.4f),.95f,.02f);m=elige((id>79.5f)&(id<80.5f),mate(rgb(.62f,.63f,.63f),.35f,.2f),m);m=elige((id>80.5f)&(id<81.5f),mate(rgb(.66f,.655f,.63f)*(.9f+.15f*noise3(p*3.f)),.6f,.04f),m);m=elige((id>81.5f)&(id<82.5f),mate(rgb(.25f,.27f,.28f)*(.8f+.3f*g),.6f,.04f),m);
    {Mat w=mate(rgb(.05f,.06f,.07f),.1f,.06f);w.emi=F(1.2f);w.ce=rgb(1.f,.72f,.35f);m=elige((id>82.5f)&(id<83.5f),w,m);vf l=vmax(vabs(fract(p.x*.7f)-.5f),vabs(fract(p.y*1.0f)-.5f));m=elige((id>83.5f)&(id<84.5f),mate(mix(rgb(.018f,.035f,.11f),rgb(.35f,.36f,.38f),sst(.455f,.475f,l)),.15f,.06f),m);}
    vi e=(id>8.5f)&(id<13.5f);if(any(e))m=elige(e,elige(sb>0.f,rackM(p,rk[1],id),rackM(p,rk[0],id)),m);e=(id>19.5f)&(id<40.f);if(any(e))m=elige(e,pl.mat((p-v(pl.pos))*10.f,n,rd,id-20.f,sb),m);
    return m;}
  V3 fondo(V3 r)const{V3 o=v(nrm(f3{.13f,.42f,1.f}));vf c=dot(r,o);V3 col=rgb(.0015f,.002f,.004f);{vf X=vatan2(r.x,r.z)*90.f,Y=r.y*90.f;vi h=hashi(toi(vfloor(X))+900,toi(vfloor(Y))+900);vf s=h2f(h),u=fract(X)-.5f,w=fract(Y)-.5f;col=col+rgb(.9f,.92f,1.f)*(sst(.985f,1.f,s)*sst(.18f,.03f,vsqrt(u*u+w*w))*1.4f);}
    const float R2=.115f;V3 s=(r-o*c)*(1/R2);vf q=dot(s,s);if(any(q<1.15f)){vf z=vsqrt(vmax(1.f-q,0.f));V3 n=s-o*z;vf la=n.y,lo=vatan2(n.x,-n.z);vf con=fbm(lo*2.2f+4.f,la*3.f+2.f,5),nu=fbm(lo*3.f+n.y*2.f,la*7.f+9.f,5);V3 t=mix(rgb(.015f,.075f,.26f),rgb(.12f,.16f,.055f),sst(.50f,.56f,con));t=mixc(t,rgb(.85f,.88f,.92f),sst(.47f,.66f,nu)+sst(.82f,.92f,vabs(la)));vf li=sat(dot(n,v(nrm(f3{-.70f,.45f,-.55f}))))+.02f;t=t*(li*1.7f)+rgb(.10f,.25f,.55f)*(vexp(z*-5.f)*li);col=sel(q<1.f,t,col+rgb(.05f,.12f,.28f)*sst(1.15f,1.f,q)*.6f);}return col;}
  V3 reflejo(V3 r)const{return mix(v(luz.suelo),rgb(.05f,.06f,.08f),sst(-.1f,.3f,r.y));}
};
// ---- ESCRITORIO: doce estudios y una charola con 196 resultados (14 × 14)
struct Mesa:Base{ Planta pl; f3 h[12]; float gi[12]; float cae=-9,oro=0; static constexpr float TZ=-4.7f,E=.40f;
  Mesa(){pl.pos={-4.5f,0,11.6f};luz.L={-.55f,.72f,.30f};luz.c={2.2f,1.95f,1.55f};luz.cielo={.25f,.28f,.33f};luz.suelo={.12f,.09f,.06f};luz.cL={.5f,.3f,.8f};luz.contra={.35f,.38f,.42f};luz.lsom=4;luz.pen=8;luz.grosor=.05f;cerca=.3f;lejos=80;eps=.0020f;paso=.85f;pasos=170;psom=26;hayVidrio=false;for(int i=0;i<12;i++){h[i]={0,0,0};gi[i]=0;}}
  vf dd(V3 p,vf&id,vf&sb)const{vf d=p.y;id=F(0);sb=F(0);
    if(any(p.y<4.f))for(int i=0;i<12;i++){V3 q=ry(p-v(h[i]),gi[i]);vf cu=vmax(q.x*.5f+q.z*.6f-.95f,0.f);vf x=caja(v3(q.x,q.y-.05f-cu*cu*.35f,q.z),1.05f,.045f,1.40f,.012f)*.8f;sb=x<d?F((float)i):sb;id=x<d?F(1):id;d=vmin(d,x);}
    {V3 q=p-v3(0,0,TZ);const float w=7*E+.12f;vf bo=caja(q-v3(0,1.f,0),w+.3f,1.4f,w+.3f,0);if(any(bo<.5f)){vf m=vmax(vabs(q.x),vabs(q.z));vf t=vmax(vabs(m-w-.10f)-.09f,vabs(q.y-.20f)-.20f);t=vmin(t,vmax(m-w,q.y-.06f));cual(d,id,t,2);
        if(cae>-1){vf ix=clamp(vfloor(q.x/E),-7.f,6.f),iz=clamp(vfloor(q.z/E),-7.f,6.f);vf l=h2f(hashi(toi(ix)+77,toi(iz)+33));vf u=vmax(F(cae)-l*.95f,0.f);vf y=2.4f-u*u*9.f;vf re=vmax(u-.51f,0.f);y=vmax(y,vabs(vsin(re*11.f))*.22f*vexp(re*-6.f));V3 b=v3(q.x-(ix+.5f)*E,q.y-.06f-.15f-y,q.z-(iz+.5f)*E);vf x=len(b)-.150f;x=u>0.f?x:F(.5f);vf ce=vmin(E*.5f-vabs(b.x),E*.5f-vabs(b.z));ce=vmax(ce,0.f)+.05f+vmax(m-w,0.f)+MARG*.03f;sb=x<d?(vabs(ix-1.f)<.5f&(vabs(iz+1.f)<.5f)?F(1):F(0))+l*.5f:sb;cual(d,id,x,3);d=vmin(d,ce);}}else cual(d,id,vmax(bo,.2f),2);}
    {vf j,s;vf x=pl.dm(p,j,s);sb=x<d?s:sb;id=x<d?j+20.f:id;d=vmin(d,x);}
    {V3 q=ry(p-v3(4.35f,.10f,-1.6f),.35f);cual(d,id,vmin(cap(q,{0,0,-1.f},{0,0,.65f},.055f),cono(q,{0,0,-1.f},{0,0,-1.22f},.055f,.012f)),4);}
    return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);Mat m=mate(madera(v3(p.x*.55f,p.y,p.z*.55f))*rgb(1.35f,1.25f,1.15f),.35f,.05f);
    vi e=(id>.5f)&(id<1.5f);if(any(e))for(int i=0;i<12;i++){vi g=e&(vabs(sb-(float)i)<.5f);if(!any(g))continue;V3 q=ry(p-v(h[i]),gi[i]);vf u=q.x+1.05f,w=1.40f-q.z;V3 c=rgb(.76f,.745f,.69f)*(.96f+.06f*noise3(p*6.f));auto ln=[&](vf y0,float pa,float gr){return sst(gr,gr*.6f,vabs(fract(y0/pa)-.5f)*pa);};
        vf co=(u<1.05f?F(0):F(1));vf cx=u-.18f-co*.90f;vi cu=(cx>0.f)&(cx<.80f)&(w>.85f)&(w<2.62f);vf pal=sst(.28f,.36f,noise(u*24.f+i*9.f,vfloor(w/.062f)*3.f+(float)i));vf t=ln(w-.85f,.062f,.017f)*pal*(cu?F(1):F(0));vi ti=(w>.20f)&(w<.55f)&(vabs(q.x)<.78f-.12f*vfloor((w-.2f)/.17f));t=ti?ln(w-.2f,.17f,.055f)*sst(.2f,.3f,noise(u*9.f+i*5.f,vfloor((w-.2f)/.17f)*5.f)):t;
        // figura de cada estudio: barras o caja con planta
        float fx=i%2?.18f:1.08f,fy=1.0f+.55f*azar(i,8);vf a=u-fx,b=w-fy;vi fi=(a>-.02f)&(a<.82f)&(b>0.f)&(b<.72f);vf ba=vfloor(a/.16f);vf al=.12f+.50f*h2f(hashi(toi(ba)+i*13+5,toi(ba)+7));V3 fc=sel((fract(a/.16f)>.25f)&(b>.68f-al),mix(rgb(.10f,.30f,.14f),rgb(.12f,.28f,.42f),F(i%3*.5f)),rgb(.80f,.79f,.74f));c=mix(c,rgb(.06f,.06f,.07f),t*.85f);c=sel(fi,fc,c);m=elige(g,mate(c,.85f,.03f,.15f),m);}
    m=elige((id>1.5f)&(id<2.5f),mate(rgb(.075f,.080f,.085f)*(.9f+.2f*noise3(p*9.f)),.5f,.05f),m);
    {vi o=sb>.99f;Mat b=mate(mix(rgb(.055f,.24f,.10f),rgb(.11f,.36f,.16f),sb*2.f),.12f,.06f,.5f);Mat g=mate(rgb(.95f,.60f,.06f),.15f,.08f,.5f);g.emi=F(oro*.8f);g.ce=rgb(1.f,.62f,.08f);if(oro<.01f)g=b;m=elige((id>2.5f)&(id<3.5f),elige(o,g,b),m);}
    m=elige((id>3.5f)&(id<4.5f),mate(rgb(.65f,.42f,.06f),.4f,.05f),m);e=id>19.5f;if(any(e))m=elige(e,pl.mat((p-v(pl.pos))*10.f,n,rd,id-20.f,sb),m);return m;}
  V3 fondo(V3)const{return rgb(.05f,.05f,.05f);}
};
// ---- COCINA con campana y un bote de solvente destapado
struct Coc2:Base{ Cocina co; float tap=0; f3 bo{-6.6f,.05f,-.3f}; bool bote=true; f3 mn{0,-90,0};
  Coc2(){luz=co.luz;luz.c={1.75f,1.60f,1.36f};luz.cielo={.22f,.26f,.31f};cerca=co.cerca;lejos=co.lejos;eps=co.eps;paso=.86f;pasos=180;psom=24;hayVidrio=true;}
  vf dd(V3 p,vf&id)const{vf d=co.dd(p,id);
    {V3 q=p-v3(1.8f,0,2.5f);vf b0=caja(q-v3(0,12.f,0),4.2f,5.6f,2.4f,0);if(any(b0<1.2f)){vf t=sat((q.y-7.5f)*(1/2.2f));vf wx=3.75f-2.75f*t,wz=2.05f-1.05f*t;vf zz=q.z-1.0f*t;vf c=vmax(vmax(vabs(q.x)-wx,vabs(zz)-wz)*.62f,vabs(q.y-8.35f)-1.35f);c=vmax(c,-vmax(vmax(vabs(q.x)-wx+.12f,vabs(zz)-wz+.12f)*.62f,q.y-9.4f));c=vmin(c,vmax(vmax(vabs(vmax(vabs(q.x)-3.75f,vabs(q.z)-2.05f)+.0f)-.07f,vabs(q.y-6.85f)-.35f),F(-9)));cual(d,id,c,50);cual(d,id,caja(q-v3(0,13.6f,1.0f),1.0f,4.f,1.0f,.05f),50);cual(d,id,vmax(vmax(vabs(q.x)-3.6f,vabs(q.z)-1.95f),vabs(q.y-7.35f)-.04f-.03f*vsin(q.x*14.f)),51);for(int s=-1;s<2;s+=2)cual(d,id,disco(q-v3(s*2.4f,7.27f,-1.2f),.32f,.06f,.02f),52);}else cual(d,id,vmax(b0,.3f),50);}
    if(bote){V3 q=p-v(bo);vf b0=disco(q-v3(0,1.4f+tap*.5f,0),1.3f,1.7f+tap*.5f,0);if(any(b0<.6f)){vf r=vsqrt(q.x*q.x+q.z*q.z);vf c=vmax(vabs(r-.92f)-.03f,vabs(q.y-1.05f)-1.05f);c=vmin(c,vmax(r-.92f,vabs(q.y-.05f)-.05f));V3 a=q-v3(0,2.08f,0);c=vmin(c,vmin(aro(a,.90f,.055f),aro(q-v3(0,.06f,0),.92f,.05f)));cual(d,id,c,53);cual(d,id,vmax(r-.90f,vabs(q.y-1.4f)-.05f),54);V3 l=q-v3(0,2.16f+tap,0);vf t=vmax(r-.90f,vabs(l.y)-.05f);t=smax(t,-disco(l-v3(0,.08f,0),.70f,.07f,.02f),.02f);cual(d,id,t,53);}else cual(d,id,vmax(b0,.25f),53);}
    if(mn.y>-50){V3 q=rx(ry(p-v(mn),-1.15f),-PI*.5f);vf k;vf x=manoG(q,.30f,k,7.f);id=x<d?k+30.f:id;d=vmin(d,x);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);} vf vidrio(V3 p)const{return co.vidrio(p);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf a,vf b,vf e,vf f)const{return co.pasaVidrio(c,p,n,rd,a,b,e,f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=co.mat(p,n,rd);vf ce=noise(p.x*.7f,p.y*31.f);Mat ac=mate(rgb(.44f,.445f,.45f)*(.85f+.25f*ce),.32f,.42f);m=elige((id>49.5f)&(id<50.5f),ac,m);m=elige((id>50.5f)&(id<51.5f),mate(rgb(.30f,.30f,.30f)*(.35f+.65f*sst(-.4f,.4f,vsin(p.x*14.f))),.4f,.4f),m);{Mat f=mate(rgb(.9f,.85f,.7f),.4f,.04f);f.emi=F(2.4f);f.ce=rgb(1.f,.82f,.52f);m=elige((id>51.5f)&(id<52.5f),f,m);}
    {V3 q=p-v(bo);vf an=vatan2(q.x,-q.z);vi et=(q.y>.45f)&(q.y<1.65f)&(vsqrt(q.x*q.x+q.z*q.z)>.93f);V3 c=rgb(.46f,.47f,.48f);V3 l=sel(q.y>1.25f,rgb(.70f,.08f,.04f),rgb(.74f,.71f,.62f));vf li=sst(.05f,.03f,vabs(fract(q.y*5.f)-.5f)*.2f)*sst(.62f,.6f,vabs(an))*(q.y<.95f?F(1):F(0))*sst(.35f,.4f,noise(an*16.f,vfloor(q.y*5.f)*3.f));l=mix(l,rgb(.08f,.08f,.08f),li);Mat b=mate(sel(et,l,c),.3f,.12f);b=elige(et,mate(l,.45f,.04f),b);m=elige((id>52.5f)&(id<53.5f),b,m);m=elige((id>53.5f)&(id<54.5f),mate(rgb(.50f,.40f,.20f),.08f,.06f),m);}
    if(mn.y>-50)m=elige((id>29.5f)&(id<40.f),matMano(rx(ry(p-v(mn),-1.15f),-PI*.5f),id-30.f),m);
    return m;}
  V3 fondo(V3 r)const{return co.fondo(r);} V3 reflejo(V3 r)const{return co.reflejo(r);}
};
// ---- FACHADA: la salida de la campana hacia la calle
struct Facha:Base{ float ab=0;
  Facha(){luz.L={-.55f,.70f,-.40f};luz.c={2.7f,2.45f,2.05f};luz.cielo={.38f,.46f,.56f};luz.suelo={.20f,.17f,.13f};luz.cL={-.8f,.3f,.3f};luz.contra={.3f,.34f,.4f};luz.lsom=5;luz.pen=9;cerca=.3f;lejos=160;eps=.003f;paso=.88f;pasos=170;}
  vf dd(V3 p,vf&id)const{vf d;id=F(1);vf ju=vmax(sst(.40f,.47f,vabs(fract(p.y/.75f)-.5f)),sst(.455f,.48f,vabs(fract(p.x/2.2f+.5f*vfloor(p.y/.75f))-.5f)));d=0.f-p.z+ju*.05f;d=vmax(d,-(vmax(vabs(p.x-9.f)-2.8f,vabs(p.y-3.f)-3.6f)));cual(d,id,p.y+22.f,0);
    V3 q=p;cual(d,id,vmax(vmax(vabs(vmax(vabs(q.x),vabs(q.y))-1.45f)-.16f,q.z),-1.1f-q.z),2);for(int i=0;i<4;i++){V3 l=rx(q-v3(0,1.05f-.70f*i,-.75f),ab*1.15f);cual(d,id,caja(l-v3(0,-.32f,0),1.30f,.34f,.035f,.02f),3);}
    cual(d,id,vmax(vmax(vabs(vmax(vabs(p.x-9.f)-2.8f,vabs(p.y-3.f)-3.6f))-.22f,p.z),-.3f-p.z),4);cual(d,id,caja(p-v3(0,13.2f,-1.6f),40.f,.45f,2.6f,.08f),5);
    {V3 w=v3(p.x+2.f-clamp(vround((p.x+2.f)/14.f),-3.f,3.f)*14.f,p.y,p.z+64.f);cual(d,id,(p.z<-30.f?F(0):F(60))+vmax(vabs(w.x)-6.f,vmax(p.y-3.f,vabs(w.z)-6.f)),6);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3,V3)const{vf id;dd(p,id);Mat m=mate(rgb(.20f,.20f,.21f),.9f,.03f);vf fy=vfloor(p.y/.75f);vf u=p.x/2.2f+.5f*fy;vf e=vmax(sst(.40f,.45f,vabs(fract(p.y/.75f)-.5f)),sst(.455f,.475f,vabs(fract(u)-.5f)));V3 la=mix(rgb(.33f,.115f,.060f),rgb(.52f,.22f,.12f),h2f(hashi(toi(vfloor(u))+70,toi(fy)+90)))*(.8f+.35f*gran(p*5.f));m=elige((id>.5f)&(id<1.5f),mate(mix(la,rgb(.44f,.41f,.36f)*(.8f+.3f*noise3(p*9.f)),e),.92f,.03f),m);m=elige((id>1.5f)&(id<3.5f),mate(rgb(.56f,.57f,.57f)*(.85f+.2f*noise3(p*4.f)),.35f,.3f),m);m=elige((id>3.5f)&(id<4.5f),mate(rgb(.085f,.23f,.24f),.4f,.05f),m);m=elige(id>4.5f,mate(rgb(.50f,.47f,.42f)*(.9f+.15f*noise3(p*3.f)),.9f,.03f),m);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+1.f,r.y*6.f,4);V3 c=mix(rgb(.85f,1.0f,1.15f),rgb(.30f,.56f,.98f),sst(.0f,.7f,r.y));c=mixc(c,rgb(1.3f,1.3f,1.28f),sst(.48f,.68f,n)*.8f);vf h=fbm(r.z*9.f+3.f,r.y*9.f,4);return mix(mix(rgb(.05f,.14f,.03f),rgb(.20f,.36f,.08f),h),c,sst(-.03f,.02f,r.y+.02f-h*.14f));}
};
