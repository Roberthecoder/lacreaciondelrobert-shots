#pragma once
#include "plantas.h"
// ---- SALA (1 = 10 cm): x -13..13, z -10..12, alto 25. La misma casa se ve por dentro y en corte (se le quita el muro de enfrente, z=-10).
static const f3 HER{-4.f,0,-6.2f};
struct Sala:Base{ Planta pl; Rack rk[3]; bool puri=false,casa=false,cinta=false,sofa=true,cubo=false; float ven=0,cor=0,sol=1; f3 cu{0,0,0};
  static constexpr float PX=-1.15f,VX=-7.f,VY=12.5f; // ventana del fondo: 7 × 11
  Sala(){pl.pos=HER;luz.L={-.55f,.66f,-.50f};luz.c={2.15f,1.92f,1.55f};luz.cielo={.36f,.41f,.47f};luz.suelo={.17f,.125f,.085f};luz.cL={.35f,.35f,.85f};luz.contra={.70f,.66f,.50f};luz.lsom=6.f;luz.pen=7;luz.grosor=.05f;cerca=.3f;lejos=220;eps=.0022f;paso=.85f;pasos=200;psom=40;hayVidrio=true;}
  static vf hoja1(V3 q){vf x=vabs(q.x-1.75f),y=vabs(q.y);return vmax(vmax(vmax(x-1.73f,y-5.45f),vabs(q.z)-.13f),-vmax(vmax(x-1.45f,y-5.15f),-(vabs(vabs(q.y)-1.8f)-.07f)));}
  void hojas2(V3 p,V3&a,V3&b)const{V3 w=p-v3(VX,VY,12.15f);a=ry(w-v3(-3.5f,0,0),-ven);b=v3(-(w.x-3.5f),w.y,w.z);b=ry(b,-ven);}
  // muros laterales con vano: izquierda ventana, derecha puerta
  vf cort(V3 p,vf&pz)const{vf s=vabs(p.x-VX)-4.6f;pz=(vabs(s)-1.15f);vf on=vsin(p.x*4.4f+p.y*.05f)*.17f+vsin(p.x*7.3f+1.f)*.07f;float mv=cor;vf inf=sst(20.f,3.f,p.y);vf z0=11.25f-inf*(mv*(2.1f+.9f*vsin(p.x*1.3f+T*2.1f+p.y*.25f))) ;return vmax(vmax(pz,vabs(p.z-z0-on)-.05f),vmax(p.y-19.6f,1.0f-p.y))*(mv>.05f?.55f:.7f);}
  vf dd(V3 p,vf&id,vf&sb,bool som=false)const{vf d=F(1e3f);id=F(0);sb=F(0);
    if(!som){d=p.y;{V3 w=p-v3(VX,VY,0);vf m=vmax(12.f-p.z,p.z-13.5f);m=vmax(m,-vmax(vabs(w.x)-3.5f,vabs(w.y)-5.5f));
        vf li=vmax(-13.f-p.x*1.f,F(-99));(void)li;vf iz=vabs(p.x+13.75f)-.75f;vf de=vabs(p.x-13.75f)-.75f;
        iz=vmax(iz,-vmax(vabs(p.y-13.f)-5.f,vabs(p.z+7.f)-7.f));de=vmax(de,-vmax(p.y-20.f,vabs(p.z+7.f)-7.f));de=vmax(de,-(cap(v3(p.x,p.y+.12f*vsin(p.x*5.f),p.z),{12.f,23.9f,-9.f},{15.f,24.4f,-9.f},.16f)-.0f*p.x)); 
        vf tz=vmax(-10.f-p.z,p.z-13.5f);m=vmin(m,vmin(vmax(iz,tz),vmax(de,tz)));vf al=vmax(p.y-25.f,F(-1.f));m=vmax(m,al);cual(d,id,m,1);
        vf te=vmax(vmax(25.f-p.y,p.y-26.2f),vmax(vabs(p.x)-14.5f,tz));cual(d,id,te,2);}
      if(casa){vf tz=vmax(-10.f-p.z,p.z-14.5f);vf h=(p.y-26.2f)*.80f+(vabs(p.x)-15.6f)*.60f;vf tj=vabs(h+.35f)-.35f;tj=tj-vabs(vsin(vabs(p.x)*2.2f))*.10f;cual(d,id,vmax(vmax(tj,26.1f-p.y),tz-.8f)*.85f,16);d=vmax(d,F(-1e3f));
        vf su=vmax(p.y+.0f,vmax(vabs(p.x)-14.9f,tz));vf bd=caja(p-v3(0,-1.10f,2.f),14.9f,1.0f,12.12f,.05f);(void)su;cual(d,id,bd,2);vf g=p.y+1.1f-.14f*noise(p.x*2.f,p.z*2.f)-.10f*noise(p.x*9.f,p.z*9.f);vf d0=vmax(vabs(p.y+.15f)-.15f,vmax(vabs(p.x)-14.5f,tz));vf dg=vmax(g*.7f,-10.6f-p.z);id=dg<vmin(d,F(1e3f))?F(17):id;d=vmin(vmin(dg,bd),d0);
        {vf m,k;m=p.y;(void)m;(void)k;}
        // rehacer muros y techo encima del suelo recortado
        V3 w=p-v3(VX,VY,0);vf m=vmax(vmax(12.f-p.z,p.z-13.5f),vabs(p.x)-14.5f);m=vmax(m,-vmax(vabs(w.x)-3.5f,vabs(w.y)-5.5f));vf iz=vabs(p.x+13.75f)-.75f,de=vabs(p.x-13.75f)-.75f;iz=vmax(iz,-vmax(vabs(p.y-13.f)-5.f,vabs(p.z+7.f)-7.f));de=vmax(de,-vmax(p.y-20.f,vabs(p.z+7.f)-7.f));de=vmax(de,-cap(v3(p.x,p.y+.12f*vsin(p.x*5.f),p.z),{12.f,23.4f,-10.f},{15.f,24.1f,-10.f},.20f));m=vmin(m,vmin(vmax(iz,tz),vmax(de,tz)));m=vmax(m,vmax(p.y-25.f,-p.y));
        id=d0<vmin(dg,bd)?F(0):(bd<dg?F(2):F(17));cual(d,id,m,1);cual(d,id,vmax(vmax(25.f-p.y,p.y-26.2f),vmax(vabs(p.x)-14.5f,tz)),2);cual(d,id,vmax(vmax(tj,26.1f-p.y),tz-.8f)*.85f,16);cual(d,id,vmax(vmax(h+.6f,26.1f-p.y),vabs(p.z-12.9f)-.5f)*.85f,1);
        // ventana y puerta de los lados: cerradas, con una rendija
        vf vz=vmax(vabs(p.z+5.f)-5.f,F(-9));vf ma=vmax(vmax(vabs(p.x+13.75f)-.16f,vabs(p.y-13.05f)-4.80f),vz);ma=vmax(ma,-vmax(vabs(vabs(p.y-13.05f)-2.4f)-2.05f,vabs(p.z+5.f)-4.6f));cual(d,id,ma,3);
        cual(d,id,vmax(vmax(vabs(p.x-13.75f)-.22f,vabs(p.y-10.2f)-9.70f),vz),15);}
      }
    // ventana del fondo y cortinas
    {vf bo=caja(p-v3(VX,VY,11.6f),7.f,7.8f,4.2f,0);if(any(bo<1.2f+MARG*.13f)){V3 a,b;hojas2(p,a,b);cual(d,id,vmin(hoja1(a),hoja1(b)),3);V3 w=p-v3(VX,VY,12.f);cual(d,id,vmax(vabs(w.z+.12f)-.22f,vabs(vmax(vabs(w.x)-3.68f,vabs(w.y)-5.68f))-.2f),3);vf z;cual(d,id,cort(p,z),4);cual(d,id,cap(p,{VX-6.4f,19.9f,11.2f},{VX+6.4f,19.9f,11.2f},.12f),3);}else cual(d,id,vmax(bo,.4f),3);}
    if(!som){vf z=vmax(vabs(p.y-.55f)-.55f,vmax(11.8f-p.z,p.z-12.f));cual(d,id,vmax(z,vabs(p.x)-13.f),3);}
    {vf k,s;vf x=pl.dm(p,k,s);sb=x<d?s:sb;id=x<d?k+20.f:id;d=vmin(d,x);}
    if(sofa){V3 q=p-v3(5.4f,0,9.3f);vf bo=caja(q-v3(0,2.6f,0),6.2f,2.8f,2.6f,.1f);if(any(bo<1.2f+MARG*.13f)){V3 s=v3(vabs(q.x),q.y,q.z);vf x=caja(q-v3(0,1.6f,0),5.6f,.9f,2.2f,.25f);x=vmin(x,caja(v3(s.x-2.45f,q.y-2.75f,q.z+.25f),2.38f,.55f,2.0f,.32f));x=smin(x,caja(rx(q-v3(0,3.6f,1.75f),-.12f),5.5f,1.9f,.55f,.40f),.1f);x=vmin(x,caja(s-v3(5.55f,2.2f,0),.55f,1.5f,2.3f,.35f));cual(d,id,x,18);cual(d,id,vmin(cap(v3(s.x,q.y,vabs(q.z)),{5.1f,0,1.7f},{5.1f,.8f,1.7f},.14f),F(9)),9);{V3 c=rz(rx(q-v3(-3.6f,4.1f,.55f),-.25f),.35f);vf e=caja(c,1.15f,1.15f,.42f,.36f);cual(d,id,e,19);}}else cual(d,id,vmax(bo,.4f),18);}
    {V3 q=p-v3(5.4f,14.f,11.85f);cual(d,id,vmax(vmax(vabs(q.x)-3.2f,vabs(q.y)-2.3f),vabs(q.z)-.14f),14);}
    if(puri){V3 q=p-v3(PX,0,-5.8f);vf r=vsqrt(q.x*q.x+q.z*q.z);vf bo=vmax(r-1.4f,vabs(q.y-2.8f)-3.1f);if(any(bo<.5f)){vf x=disco(q-v3(0,2.75f,0),1.18f,2.70f,.22f);x=smax(x,-disco(q-v3(0,5.6f,0),.86f,.45f,.08f),.05f);x=vmin(x,vmax(vabs(vabs(r-.45f)-.18f)-.03f,vabs(q.y-5.22f)-.08f));cual(d,id,x,13);}else cual(d,id,vmax(bo,.2f),13);}
    for(auto&r:rk)if(r.on){vf k;vf x=rackD(p,r,k);sb=x<d?F(r.c.x*.01f):sb;id=x<d?k:id;d=vmin(d,x);}
    if(cinta)for(int i=0;i<3;i++)if(i==0||rk[i].on){vf x=vabs(vmax(vabs(p.x-rk[i].c.x),vabs(p.z-rk[i].c.z))-5.35f)-.09f;cual(d,id,vmax(x,p.y-.025f),8);}
    if(cubo){V3 q=p-v(cu);const float h=1.42f;V3 a=v3(vabs(q.x),vabs(q.y-h),vabs(q.z));vf e=vmin(vmin(caja(a-v3(h,h,0),.03f,.03f,h,.01f),caja(a-v3(h,0,h),.03f,h,.03f,.01f)),caja(a-v3(0,h,h),h,.03f,.03f,.01f));cual(d,id,e,7);}
    return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf ds(V3 p)const{vf i,s;return dd(p,i,s,true);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{V3 w=p-v3(VX,VY,12.f);vf bo=caja(w,3.8f,5.8f,4.f,0);vf r=F(1e3f);if(any(bo<1.2f)){V3 a,b;hojas2(p,a,b);auto g=[](V3 q){return caja(q-v3(1.75f,0,0),1.5f,5.2f,.02f,.01f);};r=vmin(g(a),g(b));}else r=bo+.1f;
    if(cubo){V3 q=p-v(cu)-v3(0,1.42f,0);r=vmin(r,caja(q,1.42f,1.42f,1.42f,.02f));}
    if(casa){r=vmin(r,caja(p-v3(-13.75f,13.05f,-5.f),.03f,4.5f,4.7f,.01f));}return r;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));return c*rgb(.93f,.96f,.96f)+reflejo(rf)*(fr*.35f+.025f)+rgb(1,1,1)*(sp*.2f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);
    vf tb=vfloor(p.x/1.4f+.5f);vf ve=fbm(p.x*1.6f+tb*7.f,p.z*.16f+tb*3.f,4),fi=noise(p.x*17.f,p.z*.9f);V3 cm=mix(rgb(.22f,.120f,.060f),rgb(.46f,.285f,.160f),ve*.8f+fi*.25f+(h2f(hashi(toi(tb)+99,toi(tb)+5))-.5f)*.25f);vf ju=vabs(p.x/1.4f+.5f-tb-.5f);ju=.5f-vabs(p.x/1.4f-tb);vf tr=p.z/13.f+h2f(hashi(toi(tb)+31,toi(tb)+17));vf jt=vabs(fract(tr)-.5f);cm=cm*(.35f+.65f*sst(.003f,.018f,ju))*(.5f+.5f*sst(.0005f,.003f,jt));Mat m=mate(cm,.38f,.045f);
    {V3 c=rgb(.60f,.535f,.42f)*(.95f+.08f*gran(v3(p.x,p.y,p.z)*2.5f));vi cr=(casa?F(1):F(0))>.5f&(p.z<-9.9f);{vf q=p.y*.9f+(vabs(p.x)<13.2f?F(0):F(0));vf fr=vabs(fract(q)-.5f);V3 la=mix(rgb(.42f,.15f,.075f),rgb(.52f,.215f,.115f),noise3(p*3.f))*(.85f+.3f*noise3(p*17.f));la=mixc(la,rgb(.40f,.37f,.33f),sst(.42f,.46f,fr));c=sel(cr,la,c);}m=elige((id>.5f)&(id<1.5f),mate(c,.9f,.03f),m);}
    m=elige((id>1.5f)&(id<2.5f),mate(mix(rgb(.34f,.33f,.31f),rgb(.47f,.455f,.43f),gran(p*3.f)),.9f,.03f),m);
    m=elige((id>2.5f)&(id<3.5f),mate(rgb(.70f,.68f,.62f)*(.95f+.07f*noise3(p*8.f)),.4f,.045f),m);
    {vf te=vsin(p.x*70.f)*vsin(p.y*70.f)*.04f;m=elige((id>3.5f)&(id<4.5f),mate(rgb(.70f,.66f,.55f)*(.96f+te),.9f,.03f,.75f),m);}
    m=elige((id>6.5f)&(id<7.5f),mate(rgb(.70f,.80f,.82f),.2f,.08f,.5f),m);m=elige((id>7.5f)&(id<8.5f),mate(rgb(.86f,.80f,.62f)*(.9f+.15f*noise3(p*7.f)),.7f,.03f),m);
    if(any((id>8.5f)&(id<13.5f))){Mat r=rackM(p,rk[0],id);for(int i=1;i<3;i++)if(rk[i].on)r=elige(vabs(sb-rk[i].c.x*.01f)<.001f&(i==1?p.z>-3.1f:p.z<-3.f),rackM(p,rk[i],id),r);m=elige((id>8.5f)&(id<13.5f),r,m);
      if(puri){V3 q=p-v3(PX,0,-5.8f);vf an=vatan2(q.x,q.z);vf hx=fract(an*7.f)-.5f,hy=fract(q.y*6.5f+.5f*vfloor(an*7.f))-.5f;vf ho=sst(.32f,.24f,vsqrt(hx*hx+hy*hy))*sst(.45f,.55f,q.y)*sst(2.7f,2.6f,q.y);V3 c=mix(rgb(.72f,.72f,.70f),rgb(.03f,.03f,.035f),ho);c=sel(q.y>5.12f&(vsqrt(q.x*q.x+q.z*q.z)<.84f),rgb(.05f,.05f,.055f),c);Mat a=mate(c,.3f,.05f);vf le=sst(.075f,.05f,len(q-v3(0,4.3f,-1.16f)));a.emi=le*2.2f;a.ce=rgb(.1f,1.f,.35f);m=elige(id>12.5f&(vsqrt(q.x*q.x+q.z*q.z)<1.4f)&(q.y<5.7f),a,m);}}
    {V3 q=p-v3(5.4f,14.f,11.85f);vf b=vmax(vabs(q.x)-2.9f,vabs(q.y)-2.0f);vf mo=fbm(q.x*.8f+3.f,F(1.f),4);V3 c=mix(rgb(.70f,.52f,.30f),rgb(.35f,.50f,.55f),sst(-1.5f,1.8f,q.y));c=sel(q.y<mo*2.2f-1.4f,rgb(.10f,.20f,.19f),c);c=sel(q.y<mo*-1.3f-.4f,rgb(.20f,.24f,.10f),c);c=mixc(c,rgb(.90f,.62f,.25f),sst(.36f,.32f,vsqrt((q.x-1.2f)*(q.x-1.2f)+(q.y-1.1f)*(q.y-1.1f))));m=elige((id>13.5f)&(id<14.5f),mate(sel(b<0.f,c,rgb(.16f,.09f,.045f)),.5f,.04f),m);}
    m=elige((id>14.5f)&(id<15.5f),mate(mix(rgb(.075f,.20f,.21f),rgb(.10f,.25f,.26f),noise3(p*4.f)),.45f,.045f),m);
    {vf u=vabs(p.x)*2.2f/3.14159f;V3 c=mix(rgb(.40f,.130f,.060f),rgb(.58f,.23f,.11f),h2f(hashi(toi(vfloor(u))+7,toi(vfloor(p.z*.5f))+3)))*(.8f+.35f*noise3(p*5.f));m=elige((id>15.5f)&(id<16.5f),mate(c,.8f,.035f),m);}
    m=elige((id>16.5f)&(id<17.5f),mate(sel(p.y<-1.35f,mix(rgb(.075f,.042f,.024f),rgb(.17f,.10f,.058f),gran(p*2.f)),mix(rgb(.045f,.12f,.020f),rgb(.13f,.25f,.045f),noise3(p*7.f))),.95f,.03f),m);
    m=elige((id>17.5f)&(id<18.5f),mate(rgb(.12f,.21f,.24f)*(.85f+.3f*noise3(p*24.f)),.95f,.03f),m);m=elige((id>18.5f)&(id<19.5f),mate(rgb(.66f,.36f,.085f)*(.85f+.3f*noise3(p*24.f)),.95f,.03f),m);
    vi e=id>19.5f;if(any(e))m=elige(e,pl.mat((p-v(pl.pos))*10.f,n,rd,id-20.f,sb),m);
    return m;}
  V3 fondo(V3 r)const{vf h=fbm(r.x*7.f+3.f,r.y*7.f,4);V3 c=mix(rgb(.90f,1.05f,1.18f),rgb(.38f,.64f,1.02f),sst(.0f,.6f,r.y));vf n=fbm(r.x*3.f,r.y*6.f,4);c=mixc(c,rgb(1.3f,1.3f,1.28f),sst(.50f,.68f,n)*.7f);V3 a=mix(rgb(.06f,.15f,.035f),rgb(.22f,.38f,.09f),h);c=mix(a,c,sst(-.03f,.02f,r.y-.02f-h*.12f));return c*F(sol);}
  V3 reflejo(V3 r)const{vf ve=sst(.45f,.30f,vabs(vatan2(r.x,r.z)+.6f))*sst(.05f,.2f,r.y)*sst(.8f,.7f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(1.7f,1.7f,1.6f)*ve;}
};
