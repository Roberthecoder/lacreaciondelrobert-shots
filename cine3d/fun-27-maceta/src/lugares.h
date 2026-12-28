#pragma once
#include "micro.h"
// ================= ESTÓMAGO humano en corte, visto de frente. 1 unidad = 1 cm
struct Estom:Base{ std::vector<Gt> ped; float irr=0,cal=0,abre=1;
  Estom(){luz.L={-.40f,.70f,-.75f};luz.c={2.35f,2.15f,2.0f};luz.cielo={.28f,.25f,.27f};luz.suelo={.14f,.07f,.06f};luz.cL={.6f,.4f,.7f};luz.contra={.8f,.45f,.38f};luz.lsom=5.f;luz.pen=6;luz.grosor=.7f;cerca=4.f;lejos=90;eps=.012f;paso=.78f;pasos=170;}
  V3 def(V3 p)const{vf w=vsin(p.y*.85f+T*5.2f)*cal;return v3(p.x*(1.f+.09f*w),p.y,p.z*(1.f+.06f*w));}
  static vf bolsa(V3 p){vf d=cono(p,{-.3f,24.f,.3f},{.55f,5.6f,0},.95f,1.05f);vf b=cono(p,{2.7f,6.2f,0},{2.9f,2.6f,0},2.75f,2.85f);b=smin(b,cono(p,{2.9f,2.6f,0},{1.5f,-1.4f,0},2.85f,2.35f),1.2f);b=smin(b,cono(p,{1.5f,-1.4f,0},{-1.6f,-3.0f,0},2.35f,1.45f),1.0f);b=smin(b,cono(p,{-1.6f,-3.0f,0},{-3.9f,-2.6f,0},1.45f,.85f),.7f);vf du=cono(p,{-3.9f,-2.6f,0},{-5.4f,-2.9f,.2f},.95f,1.25f);du=smin(du,cono(p,{-5.4f,-2.9f,.2f},{-6.6f,-20.f,.5f},1.25f,1.15f),.6f);return smin(smin(b,d,.55f),du,.25f);}
  vf plie(V3 p)const{vf a=p.x*.9f+p.y*.55f;vf n=noise3(p*.55f)*4.f;vf s=vsin(a*3.1f+n+vsin(p.y*.9f)*1.6f);return s*s*.34f+noise3(p*2.2f)*.10f;}
  vf dd(V3 p,vf&id,vf&sb)const{V3 q=def(p);vf o=bolsa(q);id=F(0);sb=F(0);vf in=o+.50f;if(any(in<.8f)){vf db=vmin(cono(q,{2.7f,6.2f,0},{2.9f,2.6f,0},2.75f,2.85f),cono(q,{2.9f,2.6f,0},{1.5f,-1.4f,0},2.85f,2.35f));in=in+(plie(q)*sst(.1f,-.9f,db)+.10f*noise3(q*1.9f))*sst(1.0f,-.2f,vabs(in));}vf d=smax(o,-in,.12f);d=smax(d,-(p.z+.15f),.10f);
    // jugo gástrico
    vf ju=vmax(vmax(in+.02f,p.y-(-.75f)-.05f*vsin(p.x*2.f+T*4.f)-.03f*vsin(p.z*5.f-T*3.f)),-(p.z+.10f));id=ju<d?F(1):id;d=vmin(d,ju);
    for(size_t i=0;i<ped.size();i++){V3 u=p-v(ped[i].p);u=rz(ry(u,(float)i*1.7f+T*.6f),i*.9f+T*.8f);float r=ped[i].r;vf e=caja(v3(u.x,u.y+u.x*u.x*(.35f/r),u.z),r,r*.24f,r*.72f,r*.12f)-(noise3(u*(3.2f/r))-.5f)*r*.16f;id=e<d?F(2):id;sb=e<d?u.y/r:sb;d=vmin(d,e*.8f);}return d*.92f;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf df(V3 p)const{return d(p)-noise3(p*5.f)*.03f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);V3 q=def(p);vf o=bolsa(q);vf nn=fbm(q.x*1.4f,q.y*1.4f+q.z,4);vi den=o<-.42f;V3 af=mix(rgb(.40f,.15f,.11f),rgb(.60f,.27f,.20f),nn);vf vas=sst(.10f,.02f,vabs(noise3(q*.8f)-.5f))*.5f;af=mixc(af,rgb(.36f,.05f,.05f),vas);V3 dn=mix(rgb(.56f,.25f,.19f),rgb(.74f,.42f,.32f),nn);
    vf ro=F(irr)*sst(.30f,.62f,fbm(q.x*.8f+3.f,q.y*.8f,3)+.28f*sst(3.f,-3.f,q.y));dn=mixc(dn,mix(rgb(.52f,.030f,.022f),rgb(.70f,.075f,.045f),noise3(q*4.f)),ro);vi pc=(n.z<-.85f)&(p.z<.05f)&(o>-.60f);V3 mu=mix(rgb(.52f,.17f,.13f),rgb(.70f,.33f,.26f),vabs(vsin(o*26.f+nn*3.f)));V3 c=sel(den,dn,af);c=sel(pc,mu,c);Mat M=mate(c,.30f,.045f,.30f);M.emi=ro*(den?F(1):F(0))*.10f;M.ce=rgb(1.f,.10f,.05f);vf esp=noise3(p*3.f+v3(F(T*.7f),F(0),F(0)));Mat J=mate(mix(rgb(.34f,.27f,.06f),rgb(.52f,.44f,.14f),esp),.10f,.06f,.5f);Mat H=mate(mix(rgb(.76f,.60f,.13f),rgb(.70f,.46f,.05f),noise3(p*5.f)*.6f+sst(.05f,.25f,sb)*.4f),.55f,.04f,.35f);return elige(id>1.5f,H,elige(id>.5f,J,M));}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f,r.y*3.f+2.f,3);return mix(rgb(.018f,.008f,.010f),rgb(.115f,.040f,.038f),sat(n*.9f-.1f));}
};
// ================= MÚNICH: Frauenkirche (fotos de muenchen.de): dos torres de ladrillo, cúpulas verdes, techo rojo. 1 unidad = 10 m
struct Munich:Base{
  Munich(){luz.L={-.62f,.55f,-.45f};luz.c={2.9f,2.55f,2.0f};luz.cielo={.36f,.45f,.60f};luz.suelo={.14f,.11f,.09f};luz.cL={.6f,.3f,.7f};luz.contra={.3f,.3f,.35f};luz.lsom=6.f;luz.pen=9;luz.grosor=.3f;cerca=3.f;lejos=420;eps=.008f;paso=.80f;pasos=230;luz.niebla=.0125f;}
  static vf octo(vf x,vf z,float a){vf X=vabs(x),Z=vabs(z);return vmax(vmax(X,Z)-a,(X+Z)*.70710678f-a);}
  static vf torre(V3 q,vf&id){id=F(0);vf bo=vmax(vmax(vabs(q.x),vabs(q.z))-1.5f,vabs(q.y-5.f)-5.4f);if(!any(bo<1.2f))return bo;vf X=vabs(q.x),Z=vabs(q.z);vf cu=vmax(vmax(X,Z)-1.0f,vabs(q.y-2.9f)-2.9f);for(int i=0;i<5;i++){float y=1.2f+i*1.12f;cu=vmin(cu,vmax(vmax(X,Z)-1.05f,vabs(q.y-y)-.045f));}
    vf oc=vmax(octo(q.x,q.z,.93f),vabs(q.y-6.7f)-1.05f);vf co=vmin(vmax(octo(q.x,q.z,1.0f),vabs(q.y-5.85f)-.07f),vmin(vmax(octo(q.x,q.z,1.02f),vabs(q.y-7.72f)-.08f),vmax(octo(q.x,q.z,.98f),vabs(q.y-7.05f)-.035f)));vf d=vmin(vmin(cu,oc),co);
    // ventanas: arcos en el tambor y en el cuerpo
    vf a=vatan2(q.z,q.x),s=F(.78539816f);vf aa=a-vround(a/s)*s;vf r=vsqrt(q.x*q.x+q.z*q.z);vf lx=r*vsin(aa),lz=r*vcos(aa);auto arco=[&](vf u,vf y,float w,float h){vf t=vsqrt(u*u+vmax(y-h,0.f)*vmax(y-h,0.f))-w;return vmax(t,-h-y);};vf v1=vmax(arco(lx,q.y-6.42f,.16f,.30f),.80f-lz);vf v2=vmax(arco(vabs(lx)-.17f,q.y-7.36f,.085f,.12f),.80f-lz);d=vmax(d,-vmin(v1,v2));vf fx=X>Z?q.z:q.x;vf fz=vmax(X,Z);vf v3_=vmax(arco(fx,q.y-3.0f,.17f,.62f),.88f-fz);d=vmax(d,-v3_);
    // reloj
    vf rl=vmax(vsqrt(fx*fx+(q.y-4.85f)*(q.y-4.85f))-.40f,vabs(fz-1.03f)-.04f);id=rl<d?F(3):id;d=vmin(d,rl);
    // cúpula bulbosa con costillas y bola dorada
    vf cy=q.y-8.10f;vf cos_=vcos(a*16.f)*.018f;vf cp=elip(v3(q.x,cy,q.z),1.12f,.98f,1.12f)-cos_;cp=vmax(cp,-cy-.36f);cp=smin(cp,cono(q,{0,8.9f,0},{0,9.45f,0},.42f,.10f),.25f);id=cp<d?F(1):id;d=vmin(d,cp);vf li=vmin(vmax(r-.16f,vabs(q.y-9.35f)-.25f),len(v3(q.x,q.y-9.85f,q.z))-.17f);li=vmin(li,cap(q,{0,9.9f,0},{0,10.3f,0},.025f));id=li<d?F(2):id;return vmin(d,li);}
  static vf casas(V3 p,vf&id,vf&te){const float C=2.35f;vf qx=p.x*.94f+p.z*.34f,qz=p.z*.94f-p.x*.34f;vf ix=vround(qx/C),iz=vround(qz/C);vi h=hashi(toi(ix)*7+3,toi(iz)*13+5);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);vf x=qx-ix*C,z=qz-iz*C;vi g=a>.5f;vf u=g?x:z,w=g?z:x;vf al=1.05f+.75f*b;const float hu=.95f,hw=.80f;vf caj=vmax(vmax(vabs(u)-hu,vabs(w)-hw),p.y-al);vf tz=vmax(vmax((p.y-al-.95f+vabs(w)*1.05f)*.69f,al-.08f-p.y),vmax(vabs(u)-hu-.05f,vabs(w)-hw-.10f));vf ch=vmax(vmax(vabs(u-.45f)-.09f,vabs(w-.25f)-.09f),vabs(p.y-al-.55f)-.45f);id=c;te=tz<caj?F(1):F(0);vf d=vmin(vmin(caj,tz),ch);vf bx=C*.5f-vabs(x),bz=C*.5f-vabs(z);return vmin(d,vmax(vmin(bx,bz),0.f)+.16f);}
  vf dd(V3 p,vf&id,vf&sb)const{sb=F(0);vf d=p.y;id=F(0);// iglesia
    vf k;vf t0=torre(p-v3(0,0,-1.45f),k);id=t0<d?10.f+k:id;d=vmin(d,t0);vf t1_=torre(p-v3(0,0,1.45f),k);id=t1_<d?10.f+k:id;d=vmin(d,t1_);
    vf Z=vabs(p.z);vf px=p.x-6.4f;vf na=vmax(vmax(vabs(px)-5.8f,Z-2.0f),p.y-3.1f);vf fx=px-vround(px/1.45f)*1.45f;vf con=vmax(vmax(vabs(fx)-.13f,vabs(Z-2.1f)-.16f),vmax(p.y-3.0f,vabs(px)-5.9f));vf ap=vmax((vsqrt(vmax(px-5.8f,0.f)*vmax(px-5.8f,0.f)+Z*Z)-2.0f),vmax(p.y-3.1f,5.7f-px));na=vmin(vmin(na,con),ap);vf wx=px-(vround(px/1.45f-.5f)+.5f)*1.45f;vf ve=vmax(vmax(vabs(wx)-.24f,vabs(p.y-1.75f)-.95f),1.90f-Z);na=vmax(na,-ve);id=na<d?F(13):id;d=vmin(d,na);
    vf te=vmax((p.y-5.85f+Z*1.22f)*.63f,vmax(3.0f-p.y,vabs(px)-5.9f));vf cz=vsqrt(vmax(px-5.8f,0.f)*vmax(px-5.8f,0.f)+Z*Z);te=vmin(te,vmax((p.y-5.85f+cz*1.22f)*.63f,vmax(3.0f-p.y,5.7f-px)));id=te<d?F(14):id;d=vmin(d,te);
    // casas alrededor (no dentro de la plaza de la iglesia)
    vf pl=vmax(vabs(p.x-5.6f)-8.2f,Z-3.7f);vf i2,t2;vf ca=casas(p,i2,t2);ca=vmax(ca,-pl);ca=vmax(ca,vsqrt(p.x*p.x+p.z*p.z)-85.f);id=ca<d?20.f+t2:id;sb=ca<d?i2:sb;return vmin(d,ca);}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);vf f=fbm(p.x*2.f+p.z*1.3f,p.y*2.f,4),fi=noise(p.x*14.f+p.z*14.f,p.y*30.f);V3 la=mix(rgb(.36f,.25f,.19f),rgb(.54f,.41f,.32f),f*.7f+fi*.3f);V3 ve=mix(rgb(.075f,.23f,.175f),rgb(.17f,.38f,.30f),f);V3 te=mix(rgb(.28f,.075f,.040f),rgb(.38f,.115f,.060f),f*.35f+fi*.6f);
    V3 c=mix(rgb(.12f,.11f,.10f),rgb(.17f,.155f,.14f),f);c=sel((id>9.5f)&(id<10.5f),la,c);c=sel((id>10.5f)&(id<11.5f),ve,c);c=sel((id>11.5f)&(id<12.5f),rgb(.80f,.52f,.10f),c);c=sel((id>12.5f)&(id<13.5f)&(p.y>4.f)&(p.x<1.5f),sel((vmin(vabs(p.x*0.f+fract(p.y*0.f)+(vabs(p.x)>vabs(vabs(p.z)-1.45f)?vabs(p.z)-1.45f:p.x))+vmax(4.85f-p.y,0.f)*4.f,vabs(p.y-4.85f)+vabs((vabs(p.x)>vabs(vabs(p.z)-1.45f)?vabs(p.z)-1.45f:p.x)-.12f)*.35f)<.05f),rgb(.05f,.045f,.04f),rgb(.70f,.68f,.62f)),c);vi nav=(id>12.5f)&(id<13.5f)&((p.x>1.5f)|(p.y<4.f));c=sel(nav,la*v3(F(1.05f),F(.85f),F(.78f)),c);c=sel((id>13.5f)&(id<14.5f),te,c);
    // vidrios oscuros dentro de los huecos
    V3 mu=mix(rgb(.42f,.36f,.27f),rgb(.58f,.53f,.44f),sb);vf vx=vabs(fract((p.x+p.z)*2.1f)-.5f),vy=vabs(fract(p.y*2.2f)-.5f);mu=mixc(mu,rgb(.06f,.07f,.09f),sst(.22f,.16f,vx)*sst(.30f,.24f,vy)*(vabs(n.y)<.3f?F(1):F(0)));V3 tj=mix(rgb(.32f,.095f,.045f),rgb(.52f,.20f,.09f),sb)*(.75f+.4f*fi);c=sel((id>19.5f)&(id<20.5f),mu,c);c=sel(id>20.5f,tj,c);Mat M=mate(c,.78f,.035f);M.rug=((id>11.5f)&(id<12.5f))?F(.25f):F(.78f);M.esp=((id>11.5f)&(id<12.5f))?F(.5f):F(.035f);return M;}
  V3 fondo(V3 r)const{vf y=vmax(r.y,.004f);vf u=r.x/(y+.25f)*1.6f,w=1.f/(y+.25f)*1.6f;vf n=fbm(u+T*.02f+3.f,w,5);V3 c=mix(rgb(.52f,.62f,.72f),rgb(.13f,.27f,.52f),sst(0.f,.55f,y));return mixc(c,rgb(.88f,.86f,.82f),sst(.50f,.74f,n)*.75f*sst(.0f,.10f,y));}
};
// ================= HUELLA de esporas: sombrero sobre papel negro, de noche a día. 1 unidad = 1 cm
struct Huella:Base{ Hg s; HP k; Mano m; float hue=0; float dia=0; f3 c0{0,0,0};
  Huella(){luz.lsom=5.f;luz.pen=7;luz.grosor=.4f;luz.cL={.6f,.4f,.7f};luz.contra={.3f,.35f,.45f};cerca=1.f;lejos=90;eps=.005f;paso=.80f;pasos=230;s.s=3;}
  vf dd(V3 p,vf&id)const{vf me=p.y+.03f;id=F(0);V3 q=ry(p,.16f);vf pa=caja(q-v3(.2f,-.012f,.4f),4.9f,.020f,5.9f,.01f);id=pa<me?F(1):id;vf d=vmin(me,pa);vf o=hongo(p,s,k);// sin pie: se corta bajo las laminillas
    V3 u=aHongo(p,s);o=vmax(o,-(u.y-k.ym+.03f)*s.e);id=o<d?F(2):id;d=vmin(d,o);if(m.on){vf x=mano(p,m);id=x<d?F(3):id;d=vmin(d,x);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf tb=vfloor(p.x/7.f+.5f);vf ve=fbm(p.x*1.6f+tb*7.f,p.z*.16f+tb*3.f,4),fi=noise(p.x*22.f,p.z*.9f);V3 cm=mix(rgb(.16f,.080f,.038f),rgb(.38f,.215f,.110f),ve*.85f+fi*.22f);Mat M=mate(cm,.45f,.045f);
    vf X=p.x-c0.x,Z=p.z-c0.z;vf r=vsqrt(X*X+Z*Z),an=vatan2(Z,X);const float N=76,R=2.3f;auto li=[&](float des,float r0){vf fa=an*(N/6.2831853f)+des+(noise(X*1.1f+des*9.f,Z*1.1f+4.f)-.5f)*.10f;fa=vabs(fa-vround(fa));/* el polvo cae ENTRE laminillas */return sst(.10f,.38f,fa)*sst(r0-.04f,r0+.12f,r);};
    vf a=li(0,.52f);a=a*(1.f-.55f*(1.f-li(.5f,R*.46f))*sst(R*.42f,R*.5f,r))*(1.f-.4f*(1.f-li(.25f,R*.7f))*sst(R*.66f,R*.74f,r));vf bo=sst(R*1.0f,R*.90f,r+(noise(X*(3.f/vmax(r,.1f))+9.f,Z*(3.f/vmax(r,.1f)))-.5f)*.22f);vf pol=noise(p.x*60.f,p.z*60.f);vf hz=a*bo*(.72f+.4f*pol)+.10f*sst(R*1.35f,R*.9f,r)*pol*sst(.30f,.45f,r);hz=sat(hz*hue);
    V3 np=rgb(.0085f,.0085f,.0100f)*(.8f+.5f*noise(p.x*30.f,p.z*30.f));Mat P=mate(mix(np,rgb(.72f,.72f,.69f),hz),.88f,.03f);M=elige((id>.5f)&(id<1.5f),P,M);vi e=(id>1.5f)&(id<2.5f);if(any(e))M=elige(e,matHongo(p,n,rd,s,k),M);e=id>2.5f;if(any(e))M=elige(e,matMano(p,m),M);return M;}
  V3 fondo(V3 r)const{return mix(rgb(.012f,.018f,.035f),rgb(.24f,.20f,.15f),F(dia))*(.7f+.6f*sst(-.4f,.5f,r.y));}
};
