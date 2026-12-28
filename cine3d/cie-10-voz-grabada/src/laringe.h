#pragma once
#include "oido.h"
// ================= LARINGE en corte frontal, vista desde atrás (ref. PMC5505612 fig. 6 y Gray 953). 1 unidad = 1 cm
struct Laringe:Base{ float ab=.05f,fa=0; std::vector<Tren> oro;
  Laringe(){luz.L={-.35f,.85f,-.70f};luz.c={1.25f,1.12f,1.05f};luz.cielo={.22f,.20f,.23f};luz.suelo={.14f,.07f,.07f};luz.cL={.4f,.6f,.7f};luz.contra={.6f,.5f,.5f};luz.lsom=1.3f;luz.pen=7;luz.grosor=.16f;cerca=.5f;lejos=22;eps=.0025f;paso=.42f;pasos=300;}
  vf ancho(V3 p)const{vf y=p.y;vf ond=.045f*vsin(y*9.f-fa)*vexp(-y*y*14.f);vf pr=sst(1.55f,.35f,p.z); // las cuerdas se juntan al frente
    float g=ab*.5f;vf cv=vexp(-vpow(vabs(y+.10f)*(1.f/.30f),2.4f));cv=y>.0f?vexp(-y*y*52.f)*1.f:vexp(-y*y*2.3f);vf cf=vexp(-(y-.78f)*(y-.78f)*(1.f/.075f));vf base=.80f+.34f*sst(.5f,2.4f,y)+.04f*sst(-.8f,-1.6f,y);vf w=base-(base-.02f-g*(.35f+.65f*pr)-ond*.5f*g*8.f)*cv-(base-.33f)*cf;return vmax(w,.012f);}
  vf d(V3 p)const{vf ax=vabs(p.x);vf w=ancho(p);vf t=(w-ax)*.62f;t=smax(t,1.75f-p.z-.0f>0.f?t:t,.01f);vf fo=1.55f-p.z+(vabs(p.x)*vabs(p.x))*-.35f;vf ani=.030f*vcos((p.y+2.f)*16.f)*sst(-1.75f,-2.0f,p.y);vf q=vmin(t+ani*0.f,fo);q=smin(t-ani,fo-ani,.35f);
    // epiglotis al fondo, arriba
    V3 e=p-v3(0,2.15f,1.05f);V3 e2=rx(e,.30f);vf tu=sat((e2.y+.05f)*(1.f/.95f));vf an2=.60f*sst(-1.05f,.25f,e2.y)*vsqrt(vmax(1.f-tu*tu,.0f))+.07f;vf ep=smax(vabs(e2.x)-an2,smax(vabs(e2.z+e2.x*e2.x*.45f)-.055f,vabs(e2.y+.15f)-1.05f,.12f),.10f)*.6f;q=smin(q,ep,.16f);return smax(q,-p.z,.09f);}
  vf df(V3 p)const{return d(p)-noise3(p*9.f)*.008f;} vf ds(V3 p)const{return d(p)+.045f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf ax=vabs(p.x);vf w=ancho(p);vf in=ax-w;vi corte=p.z<.085f;vf f=fbm(p.x*2.5f,p.y*2.5f+3.f,4);vf fib=noise(p.x*26.f+p.y*7.f,p.y*3.5f);vf bo=vexp(vlog(vmax(1.f+dot(n,rd),1e-4f))*2.3f);
    V3 mu=mix(rgb(.72f,.30f,.28f),rgb(.88f,.50f,.45f),noise3(p*5.f));vf ve=venas(p,3.2f);mu=mixc(mu,rgb(.60f,.06f,.07f),ve*.40f);vf fv=vexp(-(p.y+.02f)*(p.y+.02f)*22.f);mu=mixc(mu,rgb(.94f,.86f,.80f),fv*.9f); // cuerda vocal: casi blanca
    V3 c=mix(rgb(.52f,.15f,.13f),rgb(.70f,.27f,.23f),f);c=mixc(c,rgb(.84f,.62f,.30f),sst(.25f,.10f,vsqrt((ax-.98f)*(ax-.98f)*.7f+(p.y-.95f)*(p.y-.95f)*.55f)-.12f)*(.75f+.25f*noise3(p*9.f))); // grasa del pliegue
    vf m1=vsqrt((ax-.74f)*(ax-.74f)*.62f+(p.y+.20f+.12f*(ax-.74f))*(p.y+.20f+.12f*(ax-.74f))*2.1f)-.34f;V3 cm=mix(rgb(.40f,.045f,.045f),rgb(.66f,.13f,.11f),fib);c=mixc(c,cm,sst(.03f,-.03f,m1)); // músculo tiroaritenoideo
    vf li=cap(v3(ax,p.y,F(0)),{.17f,-.06f,0},{.34f,-.10f,0},.050f);c=mixc(c,rgb(.72f,.80f,.86f),sst(.03f,-.02f,li)); // ligamento vocal
    auto car=[&](vf q){vf k=sst(.03f,-.02f,q);V3 cc=mix(rgb(.46f,.60f,.68f),rgb(.66f,.78f,.82f),noise3(p*6.f));c=mixc(c,cc,k);c=mixc(c,rgb(.86f,.80f,.72f),vexp(-q*q*900.f)*.6f);};
    car(cap(v3(ax,p.y,F(0)),{1.50f,-.55f,0},{1.72f,1.75f,0},.135f)); // tiroides
    car(cap(v3(ax,p.y,F(0)),{1.22f,-1.45f,0},{1.32f,-.95f,0},.150f)); // cricoides
    {vf iy=vmin(vround((p.y+2.15f)/.392f),0.f);vf yy=p.y+2.15f-iy*.392f;car(cap(v3(ax,yy,F(0)),{1.10f,-.08f,0},{1.10f,.08f,0},.075f));}
    vf lim=sst(.085f,.055f,in);c=mixc(c,rgb(.90f,.52f,.47f),lim);vf ext=sst(1.95f,2.15f,ax);c=mixc(c,mix(rgb(.36f,.07f,.06f),rgb(.60f,.17f,.13f),noise(p.y*2.f+p.x*1.2f,p.x*16.f)),ext);
    Mat C=mate(c,.55f,.045f,.25f),M=mate(mu,.20f,.06f,.55f);Mat m=elige(corte,C,M);V3 og=v3(0,0,0);for(auto&o:oro)og=og+v(o.col)*enTren(p,o,1);m.emi=F(1);m.ce=og*(corte?F(.60f):F(.28f))+rgb(.9f,.55f,.5f)*(bo*.05f)+mu*(corte?F(0):F(.20f));return m;}
  V3 fondo(V3 r)const{(void)r;return rgb(.05f,.018f,.020f);}
};
// ================= PARED DEL CRÁNEO en corte: tabla externa, hueso esponjoso y tabla interna. La voz pasa y pierde parte de lo fino (esquema)
struct Pared:Base{ float fase=0,ent=1,ant=0; 
  Pared(){luz.L={-.45f,.80f,-.65f};luz.c={1.7f,1.58f,1.42f};luz.cielo={.28f,.32f,.40f};luz.suelo={.10f,.08f,.07f};luz.cL={.6f,.4f,.7f};luz.contra={.6f,.7f,.9f};luz.lsom=1.6f;luz.pen=7;luz.grosor=.12f;cerca=.5f;lejos=26;eps=.0026f;paso=.72f;pasos=200;}
  static constexpr float XA=-1.05f,XB=1.05f;
  vf curva(V3 p)const{vf k=sst(XA-.15f,XB+.05f,p.x);vf am=1.f-.72f*k;return .34f*vsin(p.x*2.15f-fase)+.120f*am*vsin(p.x*13.5f-fase*3.2f);}
  vf pend(V3 p)const{vf k=sst(XA-.15f,XB+.05f,p.x);vf am=1.f-.72f*k;return .731f*vcos(p.x*2.15f-fase)+1.62f*am*vcos(p.x*13.5f-fase*3.2f);}
  vf hilo(V3 p)const{vf s=pend(p);vf dy=(p.y-curva(p))/vsqrt(1.f+s*s);vf d=vsqrt(dy*dy+(p.z+.13f)*(p.z+.13f))-.062f;d=vmax(d,p.x-ent);return d*.55f;}
  static vf esp(V3 p){vf b=vmin(burb(p,1.45f,5),burb(p+v3(.2f,.1f,.05f),2.7f,17));return sst(.020f,-.045f,b)*sst(.45f,.80f,vabs(p.y));}
  static vf medio(V3 p){vf b=.06f*vsin(p.y*1.7f)+.05f*vsin(p.y*3.9f+1.f);return sst(XA+.28f+0.f,XA+.42f,p.x+b)*sst(XB-.24f,XB-.38f,p.x+b*.6f);}
  vf hueso(V3 p)const{vf b=.03f*vsin(p.y*1.3f+p.z);vf d=vabs(p.x+b)-XB;d=smax(d,-(p.z),.03f);vf po=esp(p)*medio(p);d=d+po*.045f;return d*.75f;}
  vf dd(V3 p,vf&id)const{vf h=hueso(p),l=hilo(p);id=l<h?F(1):F(0);return vmin(h,l);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-noise3(p*15.f)*.007f*(1.f-i);} vf ds(V3 p)const{return d(p)+.02f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf f=fbm(p.x*3.f,p.y*3.f,4),g=noise3(p*24.f);vf po=esp(p)*medio(p);V3 c=mix(rgb(.56f,.46f,.31f),rgb(.86f,.78f,.62f),f*.9f+.15f)*(.86f+.22f*g);c=mixc(c,rgb(.36f,.115f,.075f),po*.95f);Mat H=mate(c,.5f,.045f,.25f);vf dl=vabs(p.y-curva(p));H.emi=F(1);H.ce=v(HUESO)*(vexp(-dl*dl*5.f)*.11f*sst(ent+.1f,ent-.4f,p.x));vf nv=sat(-dot(n,rd));vf k=sst(XA-.15f,XB+.05f,p.x);Mat L=mate(rgb(.75f,.40f,.09f),.25f,.06f,.5f);L.emi=.42f+.55f*nv;L.ce=mix(rgb(1.25f,.80f,.28f),rgb(1.45f,.62f,.10f),k);return elige(id>.5f,L,H);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+1.f,r.y*3.f,3);return mix(rgb(.008f,.012f,.024f),rgb(.034f,.052f,.085f),n);}
};
