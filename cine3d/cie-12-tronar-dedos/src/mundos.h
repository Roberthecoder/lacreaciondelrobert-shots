#pragma once
#include "corte.h"
static const f3 TONO{.50f,.265f,.165f},VIEJO{.55f,.315f,.220f};static Tex DIP;
// puño que agarra el dedo: palma hacia la cámara, dedos cerrados sobre el dedo, pulgar encima
static void puno(Man&b){for(int i=0;i<4;i++){b.mcp[i]=1.06f+.03f*i;b.pip[i]=1.76f;b.dip[i]=.98f;b.ab[i]=-.02f+.03f*i;}b.Th[1]={-3.7f,4.9f,2.3f};b.Th[2]={-3.1f,7.0f,4.6f};b.Th[3]={-1.0f,8.0f,5.9f};b.Tn={-.3f,.2f,1.f};}
// ================= DOS MANOS: la derecha jala el índice de la izquierda (vista en primera persona)
struct Dos:Base{Man a,b;V3 tono,tela;int fon=0;float hora=1,glow=0;f3 jo;
  Dos(){cerca=6;lejos=170;eps=.012f;pasos=130;paso=.85f;psom=22;luz.L={-.50f,.62f,-.62f};luz.c={2.5f,2.25f,2.0f};luz.cielo={.26f,.33f,.44f};luz.suelo={.10f,.075f,.07f};luz.lsom=9;luz.grosor=.8f;luz.contra={.6f,.9f,1.3f};luz.cL={.7f,.2f,.6f};tono=v(TONO);tela=rgb(.035f,.13f,.17f);}
  void posa(float sep,float ten,float t){a=Man();b=Man();a.lado=-1;a.P={-2.4f,-10.2f,0};a.sep=sep;a.mcp[0]=.04f;a.pip[0]=.10f*(1-ten);a.dip[0]=.05f;a.ab[0]=-.06f;float o=.02f*std::sin(t*1.7f);for(int i=1;i<4;i++){a.mcp[i]=.92f+.07f*i+o;a.pip[i]=.80f+.06f*i+o;a.dip[i]=.40f;a.ab[i]=-.02f+.08f*i;}
    a.Th[1]={-4.1f,4.7f,1.7f};a.Th[2]={-5.0f,7.5f,2.7f};a.Th[3]={-4.95f,9.9f,3.5f};a.Tn={-.75f,-.1f,-.65f};a.yManga=-3.2f;
    puno(b);float an=.16f;b.ey={-std::cos(an),std::sin(an),0};b.ez={0,0,-1};b.ex=cruz(b.ey,b.ez);b.P={0,0,0};b.yManga=-3.2f;a.arma();b.arma();f3 g=b.mundo({-.1f,8.35f,2.45f});f3 m=a.mundo(mx(a.J[0][1],a.J[0][2],1.05f));b.P=m-g+f3{0,.5f,0};b.arma();jo=a.mundo(a.J[0][0]+f3{0,sep*.5f+.02f,.05f});}
  vf dd(V3 p,vf&id)const{vf i;vf x=a.d(p,id);vf y=b.d(p,i);id=y<x?i+10.f:id;return vmin(x,y);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x+(i<9.f?a.relieve(p,i):b.relieve(p,i-10.f));}
  Mat mat(V3 p,V3 n,V3)const{vf i;dd(p,i);Mat m=elige(i<9.f,a.mat(p,n,i,tono,tela),b.mat(p,n,i-10.f,tono,tela));if(glow>0){vf r=len(p-v(jo));m.ce=rgb(1.6f,.55f,.28f);m.emi=vexp(-r*r*.9f)*(i<9.f?F(glow):F(0));}return m;}
  V3 fondo(V3 d)const{V3 c=mix(rgb(.006f,.014f,.030f),rgb(.020f,.042f,.075f),sat(d.y*1.4f+.5f));
    if(fon==0){for(int k=0;k<13;k++){float x=(azar(k,51)-.5f)*.9f,y=-.42f+azar(k,52)*1.0f,r=.018f+.03f*azar(k,53);vf q=rho2(d.x-x,d.y-y);V3 l=k%3==0?rgb(.50f,.72f,1.0f):rgb(1.25f,.62f,.22f);c=c+l*(sst(r,r*.6f,q)*(.10f+.30f*azar(k,54)));}return c+rgb(.035f,.022f,.014f)*sst(.9f,.1f,rho2(d.x-.25f,d.y+.05f));}
    // consultorio en California: ventana con palmeras, la luz va del día a la noche
    V3 pa=mix(rgb(.055f,.060f,.070f),rgb(.30f,.29f,.26f),F(hora));vf vx=d.x+.02f,vy=d.y-.10f;V3 ci=mix(mix(rgb(.012f,.022f,.060f),rgb(.030f,.045f,.11f),sat(.6f-d.y)),mix(rgb(1.0f,.92f,.75f),rgb(.35f,.65f,1.1f),sat(vy*2.2f+.55f)),F(hora));V3 si=mix(rgb(.004f,.008f,.014f),rgb(.05f,.14f,.07f),F(hora));
    for(int k=0;k<3;k++){float px=-.16f+.17f*k,py=.05f+.07f*((k*2)%3);vf x=vx-px-.02f*vsin(vy*6.f+(float)k),y=vy-py;vf tr=sst(.010f,.006f,vabs(x))*(y<0.f?F(1):F(0));vf yy=y+x*x*7.f-.012f,r=rho2(x,yy),an=vatan2(yy,x);vf lo=vabs(vsin(an*4.f+.5f+(float)k*.6f));vf ho=sst(.004f,-.004f,r-.125f)*sst(.20f,.62f,lo-r*3.2f)*sst(-.055f,-.035f,yy);ho=vmax(ho,sst(.020f,.012f,rho2(x,y)));c=si;ci=mixc(ci,si,vmax(tr,ho));}
    ci=mixc(ci,si*1.3f,sst(-.115f,-.135f,vy+.02f*noise(vx*30.f,F(1))));vf ma=vmax(vabs(vx)-.255f,vabs(vy-.05f)-.30f);c=mixc(pa,ci,sst(.004f,-.004f,ma));c=mixc(c,rgb(.70f,.68f,.62f)*(.10f+.8f*hora),sst(.016f,.010f,vabs(ma+.0f)));c=mixc(c,rgb(.70f,.68f,.62f)*(.08f+.7f*hora),sst(.008f,.005f,vabs(vx))*sst(0.f,-.01f,ma));return c;}
};
// la misma escena con la mano izquierda transparente: se ven sus huesos enteros y, en el nudillo, la burbuja
struct DosV:Dos{float bub=0;DosV(){hayVidrio=true;}
  vf hh(V3 p)const{return a.huesos(p);} vf bu(V3 p)const{if(bub<=0)return F(99);return elip(p-v(jo),.62f*bub,.17f*bub+.02f,.55f*bub);}
  vf manga_(V3 p)const{V3 q=a.loc(p);vf i;vf x=a.d(p,i);return i>1.5f?x:vmax(x,F(.35f));}
  vf dd2(V3 p,vf&id)const{vf i;id=F(0);vf d=hh(p);vf y=b.d(p,i);id=y<d?i+10.f:id;d=vmin(d,y);cual(d,id,bu(p),5);V3 q=a.loc(p);if(any(q.y<a.yManga+1.f)){vf x=a.d(p,i);x=i>1.5f?x:vmax(x+.0f,(q.y-a.yManga)*.8f+.0f);x=vmax(x,(q.y-a.yManga)*.8f-.1f);cual(d,id,x,2);}return d;}
  vf d(V3 p)const{vf i;return dd2(p,i);} vf df(V3 p)const{vf i;vf x=dd2(p,i);return x+(i>9.f?b.relieve(p,i-10.f):i==2.f?a.relieve(p,i):F(0));}
  vf ds(V3 p)const{vf i;return vmin(b.d(p,i),hh(p));}
  vf vidrio(V3 p)const{vf i;vf x=a.d(p,i);return vmax(x,a.yManga-a.loc(p).y);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*1.7f);vf di=sat(dot(n,v(nrm(luz.L)))*.6f+.4f);return c*(1.f-.45f*bo)*v3(vexp(-gr*.05f),vexp(-gr*.09f),vexp(-gr*.10f))+rgb(.10f,.030f,.018f)*(di*.55f)+rgb(.80f,.36f,.24f)*(bo*(.20f+.42f*di))+rgb(1,1,1)*(vmin(sp,.4f)*.30f);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf i;dd2(p,i);Mat m=mate(colHueso(p),.50f,.04f,.2f);m.ce=m.a;m.emi=F(.14f);m=elige(i==2.f,a.mat(p,n,F(2),tono,tela),m);m=elige(i>9.f,b.mat(p,n,i-10.f,tono,tela),m);vf ri=vexp(vlog(vmax(1.f-sat(-dot(n,rd)),1e-4f))*1.5f);Mat u=mate(rgb(.02f,.05f,.07f),.1f,.1f);u.ce=rgb(.22f,.80f,1.10f)*(.10f+ri*2.3f);u.emi=F(1);return elige(i==5.f,u,m);}
};
// ================= RESONANCIA: el túnel, la mano sobre la tabla y el tubo que aprieta el índice, amarrado a una cuerda (figura 1 del estudio)
struct Reso:Base{Man m;float tira=0,flo=1,luzR=0;f3 tip,tdir;
  Reso(){cerca=5;lejos=420;eps=.020f;pasos=170;paso=.86f;psom=26;luz.L={-.35f,.75f,-.60f};luz.c={2.0f,2.05f,2.1f};luz.cielo={.42f,.50f,.60f};luz.suelo={.12f,.12f,.14f};luz.lsom=22;luz.grosor=.8f;luz.contra={.5f,.7f,.9f};luz.cL={.5f,.4f,-.3f};}
  void posa(float z,float sep,float ti){m=Man();m.edad=.15f;m.manga=0;m.sep=sep;tira=ti;m.ey={0,0,-1};m.ez={0,-1,0};m.ex={-1,0,0};m.P={-2.6f,-6.35f,z-ti};for(int i=0;i<4;i++){m.mcp[i]=.03f;m.pip[i]=.10f;m.dip[i]=.06f;}m.ab[0]=-.10f;m.ab[1]=.03f;m.ab[2]=.18f;m.ab[3]=.36f;m.Th[1]={-4.7f,4.3f,.6f};m.Th[2]={-6.9f,6.6f,.7f};m.Th[3]={-8.5f,8.6f,.8f};m.Tn={-.35f,-.25f,-.90f};m.arma();tip=m.mundo(m.J[0][3]);tdir=nrm(tip-m.mundo(m.J[0][1]));}
  vf cuerda(V3 p,vf&u)const{f3 a=tip+tdir*2.4f,b=f3{a.x+.9f,-5.2f,-75};vf h=sat((a.z-p.z)/(a.z-b.z));vf y=a.y+(b.y-a.y)*h-vsin(h*PI)*F(flo*3.4f);y=vmax(y,F(-7.9f)-vmax(-3.5f-p.z,0.f)*2.5f);vf x=a.x+(b.x-a.x)*h+vsin(h*PI*2.f)*F(flo*1.6f);u=p.z;return vmax(rho2(p.x-x,p.y-y)-.40f,p.z-a.z)*.80f;}
  vf dd(V3 p,vf&id)const{id=F(0);vf r=rho2(p.x,p.y);vf d=smax(-p.z,30.f-r,9.f);d=smax(d,r-86.f,10.f);{vf x=vmax(vabs(p.z-15.f)-30.f,F(-9));(void)x;}
    vf an=vabs(rho2(r-39.5f,p.z-.2f))-.35f;cual(d,id,an,1); // aro de luz
    V3 q=p-v3(0,-9.3f,38.f);cual(d,id,caja(q,15.f,.9f,42.f,.25f),2);cual(d,id,caja(p-v3(0,-13.6f,40.f),19.f,3.2f,46.f,1.4f),3); // tabla de acrílico y camilla
    vf ax=vabs(p.x+1.f);cual(d,id,vmax(caja(v3(ax-11.6f,p.y+7.3f,p.z-16.f),1.5f,1.2f,13.f,.35f),F(-9)),4); // cojines
    vf i;vf x=m.d(p,i);id=x<d?i+10.f:id;d=vmin(d,x);
    f3 t0=m.mundo(mx(m.J[0][0],m.J[0][1],.55f)),t1=tip+tdir*1.6f,t2=tip+tdir*2.9f;vf tu=smin(cono(p,t0,t1,1.30f,.98f),cono(p,t1,t2,.90f,.42f),.3f);tu=vmax(tu,-dot(p-v(t0),v(nrm(t1-t0))));cual(d,id,tu,5);vf u;cual(d,id,cuerda(p,u),6);
    cual(d,id,p.y+88.f,7);{f3 w=m.P;vf g=cono(v3(p.x,p.y*1.15f,p.z),{w.x+1.5f,-6.4f*1.15f,w.z+19.f},{w.x+5.f,-3.f,w.z+52.f},5.0f,8.2f)*.85f;g=smin(g,elip(p-v3(w.x+13.f,-3.f,w.z+62.f),21.f,9.f,16.f),5.f);g=g+vsin(p.z*.55f+noise3(p*.22f)*7.f)*.22f;cual(d,id,g*.85f,8);cual(d,id,elip(p-v3(w.x+17.f,2.5f,w.z+46.f),7.6f,8.6f,10.f),9);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);vf w=i==5.f?(vsin(p.z*7.f+vatan2(p.y-tip.y,p.x-tip.x)*4.f)*vsin(p.z*7.f-vatan2(p.y-tip.y,p.x-tip.x)*4.f))*.045f:F(0);w=i==6.f?vsin(p.z*5.f+vatan2(p.y,p.x)*2.f)*.05f:w;return x+(i>9.f?m.relieve(p,i-10.f):w);}
  Mat mat(V3 p,V3 n,V3)const{vf i;dd(p,i);vf r=rho2(p.x,p.y);V3 bl=mix(rgb(.62f,.65f,.68f),rgb(.74f,.77f,.79f),noise3(p*.05f));bl=bl*(p.z>14.f?vexp((14.f-p.z)*.012f):F(1));bl=bl*(1.f-.35f*sst(.35f,.15f,vabs(r-58.f)));Mat a=mate(bl,.30f,.05f);Mat l=mate(rgb(.2f,.4f,.5f),.3f,.05f);l.ce=rgb(.30f,1.0f,1.5f);l.emi=F(.9f+luzR);a=elige(i==1.f,l,a);
    a=elige(i==2.f,mate(mix(rgb(.38f,.47f,.46f),rgb(.52f,.60f,.58f),noise(p.x*.6f,p.z*.4f)),.12f,.08f,.2f),a);a=elige(i==3.f,mate(rgb(.70f,.72f,.73f),.5f,.04f),a);a=elige(i==4.f,mate(rgb(.80f,.80f,.76f)*(.9f+.1f*noise3(p*3.f)),.9f,.02f),a);a=elige(i==5.f,mate(rgb(.016f,.016f,.020f),.45f,.05f),a);
    vf f=fract(p.z*.16f+vatan2(p.y+6.f,p.x)*.08f);V3 cu=sel(f<.5f,rgb(.72f,.72f,.70f),sel(f<.75f,rgb(.02f,.02f,.025f),rgb(.05f,.12f,.42f)));a=elige(i==6.f,mate(cu,.75f,.03f),a);a=elige(i==8.f,mate(mix(rgb(.16f,.30f,.42f),rgb(.24f,.40f,.52f),noise3(p*.5f)),.9f,.02f),a);a=elige(i==9.f,mate(rgb(.045f,.028f,.020f)*(.5f+noise(vatan2(p.y-2.5f,p.x-m.P.x-17.f)*22.f,p.z*.35f)),.45f,.05f),a);a=elige(i==7.f,mate(rgb(.20f,.23f,.26f),.4f,.05f),a);return elige(i>9.f,m.mat(p,n,i-10.f,rgb(.56f,.31f,.21f),v3(0,0,0)),a);}
  V3 fondo(V3 d)const{return mix(rgb(.05f,.065f,.085f),rgb(.10f,.13f,.16f),sat(d.y+.5f));}
};
// ================= MONITOR VERTICAL de radiología con el video de la resonancia. 1 = 1 cm
struct Moni:Base{float s=0,hue=0,tm=0,marca=0;
  Moni(){cerca=5;lejos=300;eps=.02f;pasos=120;paso=.9f;psom=20;luz.L={-.3f,.8f,-.5f};luz.c={.55f,.62f,.75f};luz.cielo={.10f,.13f,.18f};luz.suelo={.03f,.035f,.045f};luz.lsom=12;}
  vf dd(V3 p,vf&id)const{id=F(0);vf d=caja(p-v3(0,2.f,1.6f),14.6f,19.0f,1.5f,.7f);cual(d,id,vmax(caja(p-v3(0,2.4f,.2f),13.6f,17.5f,.20f,.05f),F(-9)),1);cual(d,id,caja(p-v3(0,-21.f,5.f),2.6f,6.f,1.2f,.5f),0);cual(d,id,caja(p-v3(0,-26.6f,4.f),10.f,.5f,7.f,.4f),0);cual(d,id,p.y+27.1f,2);
    V3 k=p-v3(0,-26.4f,-17.f);cual(d,id,caja(k,15.f,.6f,5.f,.4f),0);vf kx=vabs(fract(k.x*.5f)-.5f),kz=vabs(fract(k.z*.5f)-.5f);cual(d,id,vmax(caja(k-v3(0,.7f,0),14.f,.35f,4.f,.15f),-(vmin(.45f-vmax(kx,kz),F(.2f))-.05f)),3);
    V3 q=ry(p-v3(33.f,2.f,-3.f),-.42f);cual(d,id,caja(q,14.6f,19.f,1.5f,.7f),0);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3,V3)const{vf i;dd(p,i);Mat m=mate(rgb(.030f,.033f,.040f),.38f,.06f);vf ve;V3 w=madera(v3(p.x*.05f,F(0),p.z*.05f),ve);m=elige(i==2.f,mate(w*.6f,.45f,.04f),m);m=elige(i==3.f,mate(rgb(.075f,.08f,.09f),.5f,.05f),m);Mat s_=mate(rgb(.004f,.004f,.005f),.12f,.05f);vf x=p.x*(2.75f/13.6f),y=(p.y-2.4f)*(2.75f/13.6f);V3 g=mri(x,y,s,hue,tm);g=g*g*1.0f+g*.55f;
    // flecha amarilla, como en la figura del estudio
    if(marca>0){vf ax=x-.62f,ay=(y-s*.5f+.02f)+ax*-.10f;vf li=vmax(vabs(ay)-.028f,vmax(-ax+.12f,ax-1.25f));vf pu=vmax(vabs(ay)-(ax)*.55f,vmax(ax-.24f,-ax));g=mixc(g,rgb(1.9f,1.45f,.05f),sst(.012f,-.004f,vmin(li,pu))*marca);}
    s_.ce=g*1.35f;s_.emi=F(1);return elige(i==1.f,s_,m);}
  V3 fondo(V3 d)const{V3 c=mix(rgb(.010f,.014f,.022f),rgb(.030f,.042f,.062f),sat(d.y+.4f));vf w=vmax(vabs(d.x+.05f)-.30f,vabs(d.y-.33f)-.10f);return c+rgb(.10f,.22f,.30f)*sst(.02f,-.02f,w)*.35f;}
};
// ================= MESA: manos en reposo con la palma abajo; reloj o diploma. 1 = 1 cm
struct Mesa:Base{Man a,b;bool dosM=false,reloj=false;V3 tono,tela;float mins=0,dip=0;f3 pr{2.6f,0,14.5f},pd{0,.25f,20.f};
  Mesa(){cerca=8;lejos=170;eps=.012f;pasos=130;paso=.85f;psom=24;luz.L={-.55f,.72f,.10f};luz.c={2.6f,2.35f,2.05f};luz.cielo={.24f,.30f,.40f};luz.suelo={.11f,.08f,.07f};luz.lsom=10;luz.grosor=.8f;luz.contra={.4f,.55f,.8f};luz.cL={.6f,.4f,.5f};tono=v(TONO);tela=rgb(.035f,.13f,.17f);}
  void posa(float x,int lado,Man&m,float o){m=Man();m.lado=lado;m.ey={0,0,1};m.ez={0,-1,0};m.ex={1,0,0};float g=.10f*lado;m.ey=nrm({g*-1.f,0,1});m.ex=cruz(m.ey,m.ez);m.P={x,1.75f,-10};for(int i=0;i<4;i++){m.mcp[i]=.02f+o;m.pip[i]=.16f+o;m.dip[i]=.12f;}m.ab[0]=-.15f;m.ab[1]=-.02f;m.ab[2]=.11f;m.ab[3]=.27f;m.Th[1]={-4.3f,4.5f,.9f};m.Th[2]={-5.9f,7.2f,1.1f};m.Th[3]={-6.9f,9.7f,1.1f};m.Tn={-.55f,-.35f,-.75f};m.yManga=-2.6f;}
  vf relo(V3 p,vf&id)const{V3 q=p-v3(pr.x,pr.y+5.4f,pr.z);q=rx(q,.38f);vf bo=len(q)-7.5f;id=F(20);if(!any(bo<.4f))return bo+.2f;vf r=rho2(q.x,q.y);vf d=smax(r-5.1f,vabs(q.z)-1.2f,.35f);d=smax(d,-vmax(r-4.65f,q.z+.85f),.08f);cual(d,id,vmax(r-4.68f,vabs(q.z+.82f)-.1f),21);
    auto man=[&](float an,float L,float w){vf x=q.x*std::cos(an)-q.y*std::sin(an),y=q.y*std::cos(an)+q.x*std::sin(an);return vmax(vmax(vabs(x)-w,vabs(y-L*.45f)-L*.55f),vabs(q.z+1.0f)-.05f);};float m=mins/60*2*PI;cual(d,id,man(m,4.0f,.13f),22);cual(d,id,man(10*2*PI/12+m/12,2.5f,.20f),22);cual(d,id,len(q-v3(0,0,-1.0f))-.28f,22);V3 z=v3(vabs(q.x),q.y,q.z);cual(d,id,cap(z,{2.6f,-4.2f,.3f},{3.5f,-5.8f,.3f},.35f),20);return d;}
  vf dd(V3 p,vf&id)const{id=F(30);vf d=p.y;vf i;vf x=a.d(p,i);id=x<d?i:id;d=vmin(d,x);if(dosM){x=b.d(p,i);id=x<d?i+10.f:id;d=vmin(d,x);}if(reloj){x=relo(p,i);id=x<d?i:id;d=vmin(d,x);}if(dip>0){V3 q=ry(p-v(pd),-.05f);cual(d,id,caja(q,8.9f,.10f,6.3f,.04f),25);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);vf e=i<9.f?a.relieve(p,i):F(0);if(dosM)e=(i>9.f)&(i<19.f)?b.relieve(p,i-10.f):e;return x+e;}
  Mat mat(V3 p,V3 n,V3)const{vf i;dd(p,i);vf ve;V3 w=madera(v3(p.z*.075f,F(0),p.x*.075f),ve);Mat m=mate(w*1.05f,.38f,.045f);m.rug=.34f+.25f*ve;m=elige(i<9.f,a.mat(p,n,i,tono,tela),m);if(dosM)m=elige((i>9.f)&(i<19.f),b.mat(p,n,i-10.f,tono,tela),m);
    if(reloj){V3 q=rx(p-v3(pr.x,pr.y+5.4f,pr.z),.38f);m=elige(i==20.f,mate(rgb(.50f,.055f,.040f),.22f,.07f),m);vf r=rho2(q.x,q.y),an=vatan2(q.x,q.y)*(float)(6/PI);vf fa=vabs(an-vround(an));vf mi=vabs(an*5.f-vround(an*5.f));V3 c=rgb(.86f,.84f,.78f);c=mixc(c,rgb(.03f,.03f,.04f),vmax(sst(.09f,.06f,fa*r*.5236f)*sst(3.3f,3.35f,r)*sst(4.25f,4.2f,r),sst(.05f,.03f,mi*r*.1047f)*sst(3.95f,4.0f,r)*sst(4.25f,4.2f,r)));
      float m0=mins/60*12;vi arc=(an>0.f)&(an<m0)&(r<3.15f);c=sel(arc,mix(c,rgb(.95f,.42f,.12f),F(.62f)),c);{Mat f=mate(c,.5f,.04f);f.ce=c;f.emi=F(.30f);m=elige(i==21.f,f,m);}m=elige(i==22.f,mate(rgb(.02f,.02f,.03f),.3f,.06f),m);}
    if(dip>0){V3 q=ry(p-v(pd),-.05f);vf g=DIP.en(sat(q.x/17.8f+.5f),sat(.5f-q.z/12.6f));m=elige(i==25.f,mate(mix(rgb(.015f,.012f,.010f),rgb(.80f,.75f,.63f),g*g),.7f,.03f),m);}return m;}
  V3 fondo(V3)const{return rgb(.02f,.025f,.035f);}
};
