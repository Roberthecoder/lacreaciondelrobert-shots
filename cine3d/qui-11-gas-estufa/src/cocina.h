#pragma once
#include "com.h"
// ---- COCINA (1 = 10 cm). Origen: quemador de enfrente a la izquierda; cubierta de la estufa en y=0; piso y=-9; muro z=4.6
struct Cocina:Base{ float per=1.4f,val=0,ven=0,amb=1;f3 ma{0,-90,0};float mr=0,mc=.5f,mp=0,lm=5.4f;bool lejosC=true;static constexpr float VX=7.7f,VY=-3.6f,WX=13.3f,WY=5.4f;
  Cocina(){luz.L={-.45f,.85f,-.55f};luz.c={1.55f,1.42f,1.22f};luz.cielo={.17f,.205f,.25f};luz.suelo={.09f,.068f,.050f};luz.cL={.8f,.3f,.55f};luz.contra={.30f,.36f,.42f};luz.lsom=3.4f;luz.pen=8;luz.grosor=.2f;cerca=.2f;lejos=60;eps=.0022f;paso=.9f;pasos=170;psom=24;hayVidrio=true;}
  static V3 fol(V3 p){return v3(vabs(p.x-1.8f)-1.8f,p.y,vabs(p.z-1.5f)-1.5f);}
  vf est(V3 p,vf&id)const{vf d,x;vf r;V3 l=fol(p);r=vsqrt(l.x*l.x+l.z*l.z);id=F(2);
    V3 b=p-v3(1.8f,-4.60f,1.3f);d=caja(b,3.78f,4.40f,2.98f,.10f);d=smax(d,-caja(p-v3(1.8f,-8.9f,-1.7f),3.9f,.45f,.45f,.05f),.03f); // zoclo
    {vf h=.13f*sst(1.35f,.80f,r);V3 q=p-v3(1.8f,-.10f,1.3f);q.y=q.y+h;x=caja(q,3.84f,.10f,3.05f,.06f)*.85f;cual(d,id,x,3);}
    {x=disco(l-v3(0,-.02f,0),.40f,.13f,.03f);vf an=vatan2(l.z,l.x);V3 q=l-v3(0,.13f,0);vf ra=vcos(an*26.f);vf y=disco(q,.50f,.085f,.02f)+sst(.2f,.7f,ra)*.045f*sst(.34f,.44f,r)*sst(-.055f,-.03f,q.y);cual(d,id,vmin(x,y*.8f),4);cual(d,id,disco(l-v3(0,.250f,0),.455f,.038f,.030f),5);}
    cual(d,id,vmin(cap(l,{.60f,-.05f,.30f},{.60f,.17f,.30f},.035f),disco(l-v3(.60f,-.02f,.30f),.07f,.06f,.02f)),6);
    {vf a=vabs(l.x),c=vabs(l.z);vf m=vmax(a,c),n=vmin(a,c);V3 q=v3(m,l.y,n);x=caja(q-v3(1.42f,.56f,0),.062f,.062f,1.44f,.025f);vf y=caja(q-v3(.90f,.585f,0),.52f,.070f,.052f,.025f);y=vmin(y,cap(q,{1.42f,.56f,1.42f},{1.44f,.0f,1.44f},.060f));cual(d,id,vmin(x,y),7);}
    {vf i=clamp(vround((p.x+.0f)/1.0f),0.f,4.f);(void)i;vf k=clamp(vround((p.x-.0f)/.90f),0.f,4.f);V3 q=p-v3(F(0),F(-.72f),F(-1.80f));q.x=p.x-k*.90f;vf y=disco(yz(q-v3(0,0,.02f)),.30f,.045f,.02f);V3 g=q;float cc=std::cos(per),sn=std::sin(per);vi pr=k<.5f;vf gx_=pr?q.x*cc-q.y*sn:q.x,gy_=pr?q.y*cc+q.x*sn:q.y;g=v3(gx_,gy_,q.z);y=smin(y,disco(yz(q-v3(0,0,-.10f)),.235f,.12f,.03f),.03f);y=smin(y,caja(g-v3(0,0,-.22f),.060f,.225f,.10f,.03f),.03f);cual(d,id,y,8);}
    {V3 q=p-v3(1.8f,-4.9f,-1.72f);x=caja(q,3.35f,2.35f,.10f,.06f);cual(d,id,x,9);vf y=cap(q,{-2.7f,1.85f,-.32f},{2.7f,1.85f,-.32f},.085f);y=vmin(y,vmin(cap(q,{-2.6f,1.85f,-.32f},{-2.6f,1.85f,0},.06f),cap(q,{2.6f,1.85f,-.32f},{2.6f,1.85f,0},.06f)));cual(d,id,y,10);cual(d,id,caja(p-v3(1.8f,-7.95f,-1.72f),3.35f,.52f,.08f,.05f),2);}
    return d;}
  static vf hoja(V3 q){vf x=vabs(q.x-1.40f),y=vabs(q.y);return vmax(vmax(vmax(x-1.38f,y-3.5f),vabs(q.z)-.10f),-vmax(vmax(x-1.18f,y-3.3f),-(vabs(q.y-.0f)-.06f)));} // marco con travesaño, bisagra en x=0
  void hojas(V3 p,V3&a,V3&b)const{V3 w=p-v3(WX,WY,4.95f);a=ry(w-v3(-2.8f,0,0),-ven);b=v3(-(w.x-2.8f),w.y,w.z);b=ry(b,-ven);}
  V3 locM(V3 p)const{return rx(rz(p-v(ma),-mr),mp);}
  vf dd(V3 p,vf&id)const{vf d=p.y+9.f;id=F(0);{vf m=vabs(p.z-5.2f)-.6f;V3 w=p-v3(WX,WY,0);vf h=vmax(vabs(w.x)-2.8f,vabs(w.y)-3.5f);m=vmax(m,-h);cual(d,id,m,1);}
    {V3 q=p-v3(1.8f,-4.2f,1.2f);vf bo=caja(q,4.0f,5.0f,3.5f,.1f);if(any(bo<1.2f)){vf k;vf x=est(p,k);id=x<d?k:id;d=vmin(d,x);}else cual(d,id,vmax(bo,.3f),2);}
    {vf x=caja(p-v3(-7.2f,-4.7f,1.6f),5.0f,4.3f,2.9f,.06f);cual(d,id,x,11);cual(d,id,caja(p-v3(-7.2f,-.17f,1.45f),5.08f,.20f,3.12f,.08f),12);V3 q=p-v3(-7.15f,-4.9f,-1.33f);q.x=vabs(vabs(q.x)-2.4f)-.30f;cual(d,id,cap(q,{0,1.2f,-.18f},{0,2.4f,-.18f},.05f),10);}
    {V3 w=p-v3(VX,VY,4.05f);vf bo=caja(w,3.2f,1.3f,.9f,0);if(any(bo<1.2f)){vf x=vmin(cap(w,{-3.0f,-.9f,-.02f},{-1.2f,0,0},.11f),cap(w,{-1.2f,0,0},{9.f,0,0},.10f));cual(d,id,x,13);vf b=disco(xy(w),.21f,.42f,.04f);V3 h=v3(w.x,w.y,w.z);b=vmin(b,vmin(disco(xy(w-v3(-.40f,0,0)),.26f,.09f,.03f),disco(xy(w-v3(.40f,0,0)),.26f,.09f,.03f)));b=smin(b,len(w)-.25f,.05f);b=smin(b,disco(yz(w-v3(0,0,-.24f)),.10f,.16f,.02f),.03f);(void)h;cual(d,id,b,14);
       V3 q=rz(w-v3(0,0,-.40f),-val*PI*.5f);vf l=caja(q-v3(-.60f,0,-.06f*0.f),.70f,.115f,.045f,.04f);cual(d,id,l,15);cual(d,id,disco(yz(q-v3(0,0,-.06f)),.085f,.05f,.02f),13);}else cual(d,id,vmax(bo,.3f),13);
      cual(d,id,vmax(cap(w,{-1.2f,0,0},{12.f,0,0},.10f),1.2f-w.x),13);}
    {V3 w=p-v3(8.2f,2.4f,4.56f);cual(d,id,caja(w,.36f,.58f,.05f,.04f),16);V3 q=rx(w-v3(0,0,-.05f),.16f);cual(d,id,caja(q,.16f,.33f,.055f,.03f),17);}
    {V3 w=p-v3(WX,WY,5.0f);vf bo=caja(w,3.2f,4.f,3.4f,0);if(any(bo<1.2f)){V3 a,b;hojas(p,a,b);cual(d,id,vmin(hoja(a),hoja(b)),18);vf m=vmax(vabs(w.z+.30f)-.18f,vabs(vmax(vabs(w.x)-2.95f,vabs(w.y)-3.65f))-.16f);cual(d,id,m,18);V3 h=a-v3(2.62f,-.15f,-.16f);cual(d,id,cap(h,{0,-.3f,-.06f},{0,.25f,-.06f},.05f),10);}else cual(d,id,vmax(bo,.3f),18);}
    if(ma.y>-50){V3 q=locM(p);vf bo=cap(q,{0,.8f,.1f},{0,-lm,-.5f},1.15f);if(any(bo<1.2f)){vf k;vf x=manoG(q,mc,k,lm);id=x<d?k+30.f:id;d=vmin(d,x);}else cual(d,id,vmax(bo,.3f),30);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{V3 w=p-v3(WX,WY,5.0f);vf bo=caja(w,3.2f,4.f,3.4f,0);if(!any(bo<1.2f))return bo+.1f;V3 a,b;hojas(p,a,b);auto g=[](V3 q){return caja(q-v3(1.4f,0,0),1.2f,3.32f,.02f,.01f);};return vmin(g(a),g(b));}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));return c*rgb(.86f,.92f,.92f)+reflejo(rf)*(fr*.6f+.05f)+rgb(1,1,1)*(sp*.4f);}
  static V3 azul(V3 p){vf X=p.x/1.5f,Y=p.y/1.5f;vf ix=vfloor(X),iy=vfloor(Y),u=X-ix-.5f,w=Y-iy-.5f;vf e=vmax(vabs(u),vabs(w));vf t=h2f(hashi(toi(ix)+40,toi(iy)+9));V3 c=mix(rgb(.60f,.58f,.51f),rgb(.68f,.665f,.60f),t);vf r=vsqrt(u*u+w*w),an=vatan2(w,u);vf fl=sst(.02f,-.02f,r-.20f-.10f*vcos(an*4.f));vf ce=sst(.02f,-.02f,r-.07f);vi da=(t>.62f);V3 cc=mix(c,rgb(.035f,.10f,.30f),fl);cc=mix(cc,rgb(.70f,.42f,.05f),ce);c=sel(da,cc,c);return mix(c,rgb(.36f,.34f,.30f),sst(.465f,.485f,e));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;
    vf X=p.x/3.f+.3f,Z=p.z/3.f;vf ix=vfloor(X),iz=vfloor(Z);vf e=vmax(vabs(X-ix-.5f),vabs(Z-iz-.5f));V3 b=mix(rgb(.30f,.115f,.060f),rgb(.42f,.19f,.105f),h2f(hashi(toi(ix)+50,toi(iz)+50))*.5f+gran(p*.9f)*.5f);b=b*(.85f+.3f*noise3(p*14.f));Mat m=mate(mix(b,rgb(.20f,.17f,.14f),sst(.482f,.49f,e)),.30f,.05f);
    V3 pa=rgb(.50f,.47f,.38f)*(.93f+.12f*noise(p.x*3.f,p.y*3.f));V3 mu=sel((p.y<4.5f)&(p.y>0.f)&(p.x<6.2f),azul(p),pa);m=elige((id>.5f)&(id<1.5f),mate(mu,.30f,.045f),m);
    Mat es=mate(rgb(.66f,.655f,.62f)*(.95f+.08f*noise3(p*5.f)),.16f,.05f);m=elige((id>1.5f)&(id<2.5f),es,m);
    {V3 l=fol(p);vf r=vsqrt(l.x*l.x+l.z*l.z);vf su=noise3(p*7.f)*noise3(p*19.f);V3 a=mixc(rgb(.67f,.665f,.63f),rgb(.33f,.24f,.15f),sst(.18f,.42f,su)*sst(1.15f,.55f,r)*.55f);m=elige((id>2.5f)&(id<3.5f),mate(a,.15f,.05f),m);
     vf an=vatan2(l.z,l.x);V3 al=rgb(.20f,.195f,.185f)*(.75f+.4f*noise3(p*26.f));al=mixc(al,rgb(.012f,.012f,.012f),sst(.25f,.65f,vcos(an*26.f))*sst(.45f,.47f,r)*sst(.03f,.06f,p.y)*sst(.19f,.17f,p.y));m=elige((id>3.5f)&(id<4.5f),mate(al,.40f,.35f),m);}
    m=elige((id>4.5f)&(id<5.5f),mate(rgb(.020f,.020f,.022f)*(1.f+.6f*noise3(p*31.f)),.30f,.05f),m);m=elige((id>5.5f)&(id<6.5f),mate(rgb(.75f,.73f,.66f),.4f,.05f),m);
    m=elige((id>6.5f)&(id<7.5f),mate(rgb(.026f,.026f,.027f)*(.7f+.8f*noise3(p*40.f)),.55f,.06f),m);
    {vf k=clamp(vround(p.x/.90f),0.f,4.f);vf qx=p.x-k*.90f,qy=p.y+.72f;float cc=std::cos(per),sn=std::sin(per);vi pr=k<.5f;vf gx_=pr?qx*cc-qy*sn:qx,gy_=pr?qy*cc+qx*sn:qy;vi li=(vabs(gx_)<.018f)&(gy_>.05f)&(p.z<-1.95f);m=elige((id>7.5f)&(id<8.5f),mate(sel(li,rgb(.9f,.88f,.8f),rgb(.030f,.030f,.032f)),.30f,.05f),m);}
    {vf w=vmax(vabs(p.x-1.8f)-2.4f,vabs(p.y+5.3f)-1.2f);m=elige((id>8.5f)&(id<9.5f),elige(w<0.f,mate(rgb(.012f,.013f,.015f),.08f,.06f),es),m);}
    Mat ac=mate(rgb(.42f,.42f,.42f),.25f,.55f);m=elige((id>9.5f)&(id<10.5f),ac,m);
    {vf u=vabs(vabs(p.x+7.15f)-2.4f);vf g=vmin(vabs(vabs(p.x+7.15f)-.02f),u*9.f+9.f);vf in=vmax(vabs(vabs(p.x+7.15f)-2.4f)-1.75f,vabs(p.y+4.9f)-3.0f);V3 c=madera(v3(p.x*.6f+p.y*.02f,p.z,p.y*.5f))*rgb(1.9f,1.7f,1.4f);c=c*(.35f+.65f*sst(.02f,.05f,g))*(.55f+.45f*sst(.02f,.06f,vabs(in)));m=elige((id>10.5f)&(id<11.5f),mate(c,.42f,.05f),m);}
    {vf g=gran(p*5.f),h=noise3(p*22.f);V3 c=mix(rgb(.045f,.050f,.052f),rgb(.17f,.17f,.165f),sst(.35f,.7f,g));c=mixc(c,rgb(.40f,.38f,.34f),sst(.78f,.86f,h));m=elige((id>11.5f)&(id<12.5f),mate(c,.12f,.05f),m);}
    m=elige((id>12.5f)&(id<13.5f),mate(rgb(.52f,.23f,.105f)*(.75f+.4f*noise3(p*6.f)),.30f,.5f),m);m=elige((id>13.5f)&(id<14.5f),mate(rgb(.56f,.40f,.13f)*(.85f+.25f*noise3(p*14.f)),.25f,.5f),m);m=elige((id>14.5f)&(id<15.5f),mate(rgb(.80f,.44f,.015f),.35f,.05f),m);
    m=elige((id>15.5f)&(id<17.5f),mate(rgb(.74f,.73f,.69f),.25f,.05f),m);m=elige((id>17.5f)&(id<18.5f),mate(rgb(.085f,.23f,.24f)*(.9f+.2f*noise3(p*8.f)),.35f,.05f),m);
    if(ma.y>-50)m=elige(id>29.5f,matMano(locM(p),id-30.f),m);
    (void)n;m.a=m.a*F(amb);return m;}
  V3 fondo(V3 r)const{vf h=fbm(r.x*7.f+3.f,r.y*7.f,4);V3 c=mix(rgb(.75f,.95f,1.15f),rgb(.35f,.62f,1.05f),sst(.0f,.6f,r.y));vf n=fbm(r.x*3.f,r.y*6.f,4);c=mixc(c,rgb(1.3f,1.3f,1.28f),sst(.50f,.68f,n)*.7f);V3 v_=mix(rgb(.05f,.13f,.03f),rgb(.18f,.33f,.07f),h);return mix(v_,c,sst(-.03f,.02f,r.y-.10f-h*.16f));}
  V3 reflejo(V3 r)const{vf a=vatan2(r.x,-r.z);vf ve=sst(.55f,.40f,vabs(a+.75f))*sst(.15f,.28f,r.y)*sst(.95f,.85f,r.y);vf v2=sst(.7f,.3f,vabs(a-1.7f))*sst(.0f,.3f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(3.0f,2.9f,2.6f)*ve+rgb(.4f,.45f,.5f)*v2;}
};
// ---- CILINDRO de gas LP en la azotea, con una ventana cortada para ver el líquido y el vapor (1 = 10 cm; 30 kg: 37 cm de diámetro)
struct Tanque:Base{ Cocina co;
  Tanque(){luz=co.luz;luz.c={2.7f,2.45f,2.05f};luz.cielo={.36f,.44f,.55f};luz.lsom=4;cerca=.2f;lejos=60;eps=.0025f;paso=.86f;pasos=190;hayVidrio=true;}
  static vf per(V3 p,float R){vf r=vsqrt(p.x*p.x+p.z*p.z);vf y=vabs(p.y-5.3f)-3.35f;vf Y=vmax(y,0.f)*(1.85f/1.05f);vf q=vsqrt(r*r+Y*Y);return (sel(y>0.f,v3(q,q,q),v3(r,r,r)).x-R)*.75f;}
  static vf vent(V3 p){return smax(vabs(p.x+.0f)-1.05f,vmax(vabs(p.y-6.2f)-2.35f,p.z+.2f),.12f);}
  vf niv(V3 p)const{return p.y-7.1f-.007f*vsin(p.x*4.f+T*3.f)-.006f*vsin(p.z*5.f-T*2.3f);}
  vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,5.5f-p.z,1);vf bo=vsqrt(p.x*p.x+p.z*p.z)-2.1f;if(any(bo<1.2f)){vf c=per(p,1.85f);vf ad=per(p,1.77f);c=smax(c,-ad,.01f);c=smax(c,-vent(p),.03f);cual(d,id,c,2);vf r=vsqrt(p.x*p.x+p.z*p.z);
      vf pi=vmax(vabs(r-1.45f)-.05f,vabs(p.y-.55f)-.55f);cual(d,id,pi*.9f,2);vf an=vatan2(p.z,p.x);vf co_=vmax(vabs(r-1.05f)-.05f,vabs(p.y-10.35f)-1.0f);co_=smax(co_,-smax(vabs(vabs(an)-1.57f)*1.05f-.72f,vabs(p.y-10.60f)-.48f,.1f),.04f);cual(d,id,co_*.85f,2);
      vf va=vmin(disco(p-v3(0,10.35f,0),.16f,.45f,.03f),disco(p-v3(0,10.98f,0),.24f,.09f,.04f));va=vmin(va,cap(p,{0,10.45f,0},{.55f,10.45f,-.05f},.11f));cual(d,id,va,3);cual(d,id,vmin(cap(p,{.55f,10.45f,-.05f},{1.6f,11.9f,.6f},.085f),cap(p,{1.6f,11.9f,.6f},{2.6f,12.0f,5.4f},.085f)),4);}else cual(d,id,vmax(bo,.3f),2);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{vf bo=vsqrt(p.x*p.x+p.z*p.z)-2.1f;if(!any(bo<.4f))return bo;return vmax(vmax(per(p,1.75f),niv(p)),-(p.z+1.45f)*1.f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));gr=gr+.3f;return c*v3(vexp(gr*-.24f),vexp(gr*-.12f),vexp(gr*-.08f))+rgb(.045f,.085f,.10f)*(1.f-vexp(gr*-.5f))+reflejo(rf)*(fr*.7f+.05f)+rgb(1,1,1)*sp;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;(void)n;Mat m=mate(mix(rgb(.30f,.27f,.23f),rgb(.44f,.40f,.34f),gran(p*1.5f))*(.9f+.2f*noise3(p*20.f)),.8f,.04f);
    {vf u=p.x/2.4f+.5f*vfloor(p.y/1.2f),w=p.y/1.2f;vf e=vmin(vabs(fract(u)-.5f)*-2.4f+1.2f,vabs(fract(w)-.5f)*-1.2f+.6f);V3 c=mix(rgb(.36f,.33f,.29f),rgb(.48f,.45f,.40f),noise3(p*4.f))*(.6f+.4f*sst(.02f,.07f,e));m=elige((id>.5f)&(id<1.5f),mate(c,.85f,.04f),m);}
    {vf r=vsqrt(p.x*p.x+p.z*p.z);vf ox=sst(.52f,.72f,gran(p*1.1f)+sst(2.0f,.3f,p.y)*.22f);V3 c=mix(rgb(.42f,.46f,.47f),rgb(.24f,.105f,.045f),ox*.32f);c=sel((r<1.80f)&(p.y>1.2f)&(p.y<9.7f),rgb(.16f,.18f,.19f),c);vf co=vabs(vent(p));c=mixc(c,rgb(.75f,.72f,.66f),sst(.05f,.03f,co)*sst(-.1f,-.3f,p.z));m=elige((id>1.5f)&(id<2.5f),mate(c,.38f,.10f),m);}
    m=elige((id>2.5f)&(id<3.5f),mate(rgb(.56f,.40f,.13f),.25f,.5f),m);m=elige(id>3.5f,mate(rgb(.50f,.10f,.03f),.4f,.05f),m);return m;}
  V3 fondo(V3 r)const{return co.fondo(r);} V3 reflejo(V3 r)const{return mix(v(luz.suelo),rgb(.6f,.75f,.95f),sst(-.1f,.4f,r.y));}
};
