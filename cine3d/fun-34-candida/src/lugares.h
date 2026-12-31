#pragma once
#include "micro.h"
#define mx1(a,b,k) mix(a,b,F(k))
#include "cuerpo.h"
// ================= CUERPO DE VIDRIO, de frente, con boca, esófago, estómago e intestinos. 1 = 1 cm. Se mira desde +z
struct Vid:Base{Cuerpo K;Tubo col,del,eso,duo;float lb=0,li=0;
  Vid(){cerca=8;lejos=600;eps=.05f;pasos=130;psom=16;paso=.9f;hayVidrio=true;luz.L={.45f,.65f,.62f};luz.c={1.7f,1.45f,1.3f};luz.cielo={.18f,.24f,.36f};luz.suelo={.14f,.07f,.09f};luz.lsom=16;luz.grosor=2;luz.contra={.6f,.9f,1.3f};luz.cL={-.6f,.4f,-.4f};
    col.r=1.75f;col.p={{7.2f,92.5f,2.5f},{7.7f,96,3},{7.8f,101,3},{7.6f,106,2.6f},{6.8f,109,2.8f},{4,108.2f,4.2f},{0,106.2f,5},{-4,107.8f,4.4f},{-7.2f,110.8f,2.6f},{-7.9f,107,2},{-7.9f,101,2.2f},{-7.7f,95.5f,2.4f},{-5.5f,92,3},{-2.2f,92.6f,3.2f},{-.4f,90,2},{0,86.5f,1}};col.arma(1e4f);
    del.r=1.0f;for(int i=0;i<=96;i++){float u=i/96.f,f=u*8.5f;int k=(int)f;float w=f-k,s=k%2?1-w:w;float y=104.2f-1.32f*f,an=4.9f*(1-.10f*std::fabs(f-4.f));float x=(s*2-1)*an;y+=.55f*std::sin(x*1.5f+k*2.1f);del.p.push_back({x,y,4.2f+1.0f*std::sin(x*.8f+k*1.7f)});}del.arma(1e4f);
    eso.r=.75f;eso.p={{0,159.8f,7.2f},{0,159.6f,4.6f},{0,157.5f,2.2f},{0,150,1},{.2f,138,.5f},{-.8f,126,.8f},{-2.4f,122,1.6f}};eso.arma(1e4f);duo.r=1.0f;duo.p={{-2.0f,113.8f,2.8f},{1.0f,113.4f,3},{3.4f,112.6f,2.6f},{4.2f,110.4f,2.2f},{3.0f,107.6f,2.4f},{-.5f,106.6f,3.2f},{-4.0f,105.8f,3.6f},{-4.9f,104.2f,4.2f}};duo.arma(1e4f);}
  NOI vf dd(V3 p,vf&id)const{vf s;id=F(1);vf bb=len(p-v3(0,99.f,3.f))-16.f;vf d=vmax(bb,1.f);if(any(bb<1.f)){vf a=col.d(p,s)-.22f*vsin(s*2.3f);vf b=del.d(p,s)-.05f*vsin(s*5.f);d=smin(a,b,.2f);id=b<a?F(2):F(1);d=bb<1.f?vmin(d,vmax(bb,1.f)+3.f):vmax(bb,1.f);}vf e=eso.d(p,s);e=smin(e,smin(cono(p,{-5.0f,121.8f,1.8f},{-4.9f,117.2f,2.2f},2.6f,2.2f),cono(p,{-4.9f,117.0f,2.2f},{-2.0f,113.8f,2.8f},2.1f,1.1f),1.4f),1.0f);e=smin(e,duo.d(p,s),.5f);cual(d,id,e*.9f,3);cual(d,id,elip(rx(p-v3(0,159.7f,7.4f),.12f),1.9f,.60f,3.0f),4);return d;}
  NOI vf d(V3 p)const{vf i;return dd(p,i);} NOI vf df(V3 p)const{return d(p)-(noise3(p*2.f)-.5f)*.12f;}
  NOI vf vidrio(V3 p)const{vf i;vf d=K.d(p*.01f,i,0,false)*100.f;vf bb=len(p-v3(0,164.f,11.f))-7.f;if(any(bb<2.f)){V3 a=v3(vabs(p.x),p.y,p.z);d=smin(d,cono(p,{0,168.2f,11.6f},{0,164.2f,13.4f},.55f,1.15f),1.1f);d=smax(d,-elip(a-v3(3.1f,167.6f,13.4f),1.9f,1.2f,1.5f),1.0f);d=smin(d,elip(a-v3(3.1f,167.4f,10.9f),1.5f,.95f,1.1f),.5f);d=smin(d,elip(p-v3(0,160.9f,11.2f),2.3f,.55f,1.1f),.6f);d=smin(d,elip(p-v3(0,159.7f,11.0f),2.0f,.6f,1.1f),.6f);}return d;}
  NOI V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf ab=vexp(-gr*.012f);V3 a=c*v3(ab*.75f+.17f,ab*.80f+.17f,ab*.80f+.20f);vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);return a+rgb(.20f,.46f,.66f)*(bo*.95f)+rgb(.018f,.045f,.07f)*(.5f+.5f*n.y)+rgb(1.f,1.f,1.f)*(sp*.28f);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd)),g=gran(p*.9f);auto M=[&](V3 a,float em){Mat m=mate(a*(.8f+.4f*g),.36f,.05f,.4f);m.emi=.10f+bor(nv,2.f)*.4f+em;m.ce=a*1.5f;return m;};Mat m=M(rgb(.72f,.32f,.26f),li*.45f);m=elige(id==2.f,M(rgb(.80f,.42f,.34f),li*.45f),m);m=elige(id==3.f,M(rgb(.46f,.20f,.20f),0),m);return elige(id==4.f,M(rgb(.72f,.20f,.19f),lb*.6f),m);}
  NOI V3 fondo(V3 d)const{return mix(rgb(.010f,.016f,.030f),rgb(.040f,.070f,.12f),sst(-.4f,.5f,d.y))*(.8f+.4f*noise(d.x*4.f,d.y*4.f));}
};
// puntos sobre la piel vistos desde +z
static std::vector<f3> PIEL_;static void hacePiel(){Cuerpo K;for(int j=0;j<14;j++){alignas(64) float X[16],Y[16],Z[16],D[16];for(int i=0;i<16;i++){X[i]=(azar(i+j*16,61)-.5f)*.62f;Y[i]=.12f+1.56f*azar(i+j*16,62);}V3 p=v3(carga(X),carga(Y),F(.40f));vf d,id;for(int s=0;s<60;s++){d=K.d(p,id,0,false);p.z=p.z-d;}guarda16(Z,p.z);guarda16(D,d);for(int i=0;i<16;i++)if(std::fabs(D[i])<.004f&&Z[i]>-.2f)PIEL_.push_back({X[i]*100,Y[i]*100,Z[i]*100});}}
// ================= LABORATORIO: microscopio con cámara y monitor (microscopio de fun-28-gota-buller). Ref. Londres y Jena, 2016
static vf pantalla(vf x,vf y,float t){vf X=x*17.f,Y=y*17.f;vf bo;Mic::cel_(X*(1/9.f)+3.f,Y*(1/9.f)+5.f,bo);vf g=.10f+.05f*noise(x*9.f,y*9.f)+(1.f-bo)*.26f;auto hf=[&](f3 a,f3 b,f3 c,f3 d,float l){vf e=F(9e2f);for(int i=0;i<14;i++){float u=l*i/14.f,w=l*(i+1)/14.f;e=vmin(e,cap(v3(X,Y,F(0)),bez(a,b,c,d,u),bez(a,b,c,d,w),1.0f));}g=vmax(g,sst(.35f,-.45f,e)*(.72f+.28f*sst(.0f,-.9f,e)));};float l=ss(29.8f,33.2f,t);hf({-19,-9,0},{-8,-12,0},{-2,6,0},{8,3,0},.3f+.7f*l);hf({-14,10,0},{-6,13,0},{4,12,0},{17,10,0},.2f+.75f*l);hf({14,-13,0},{8,-9,0},{12,-4,0},{19,-2,0},.2f+.8f*l);
  auto ov=[&](float a,float b,float r){vf u=(X-a)*(1/2.6f),w=(Y-b)*(1/2.1f);vf q=u*u+w*w;g=vmax(g,sst(1.15f,.8f,q)*.95f);};ov(-19,-9,1);ov(-14,10,1);ov(14,-13,1);ov(-3,-13,1);ov(0.2f,-14.5f,1);return g;}
struct Lab:Base{float alerta=0;Lab(){cerca=2;lejos=220;eps=.012f;pasos=130;luz.L={-.62f,.66f,-.42f};luz.c={2.5f,2.35f,2.1f};luz.cielo={.30f,.40f,.52f};luz.suelo={.10f,.09f,.09f};luz.lsom=22;luz.contra={.4f,.9f,1.3f};luz.cL={.8f,.3f,.6f};luz.pen=6;}
  V3 mo(V3 p)const{return ry(p-v3(9.f,24.5f,13.f),-.22f);}
  vf partes(V3 p,vf&k)const{k=F(0);vf d=p.y;auto U=[&](vf x,float i){k=x<d?F(i):k;d=vmin(d,x);};V3 q=p-v3(-5.f,0.f,0.f);
    vf bl=vmin(caja(q-v3(0.f,1.6f,1.5f),6.f,1.6f,9.f,.7f),caja(q-v3(0.f,13.f,8.2f),2.4f,12.f,2.2f,.9f));bl=smin(bl,caja(q-v3(0.f,24.f,3.8f),2.3f,2.0f,6.5f,1.0f),1.2f);U(bl,1);
    U(vmin(caja(q-v3(0.f,11.3f,-1.2f),6.6f,.55f,5.6f,.25f),disco(q-v3(0.f,8.6f,-1.2f),1.9f,2.0f,.3f)),2);
    U(caja(q-v3(0.f,11.98f,-1.2f),3.8f,.06f,1.3f,.03f),5);
    vf tur=disco(rx(q-v3(0.f,20.6f,-1.2f),.0f),2.5f,.9f,.3f);U(tur,3);
    for(int i=0;i<3;i++){f3 a[3]={{0,20,-1.2f},{1.3f,20.2f,.2f},{-1.3f,20.2f,.2f}},b[3]={{0,13.6f,-1.2f},{3.6f,14.9f,2.6f},{-3.6f,14.9f,2.6f}};vf o=cono(q,a[i],b[i],1.25f,.82f);o=vmax(o,-(q.y-b[i].y));U(o,3);f3 m0=mx(a[i],b[i],.45f),m1=mx(a[i],b[i],.52f);U(cap(q,m0,m1,1.12f),i==0?6.f:i==1?7.f:8.f);}
    U(disco(q-v3(0.f,27.6f,-.4f),1.9f,2.2f,.2f),3);U(caja(q-v3(0.f,33.6f,-.4f),4.1f,4.0f,3.6f,.5f),4);U(disco(q-v3(0.f,37.7f,-.4f),2.7f,.25f,.1f),3);U(len(q-v3(2.7f,36.1f,-4.0f))-.32f,9);
    U(disco(rz(q-v3(3.0f,5.4f,7.8f),1.5708f),2.2f,.9f,.2f),3);U(disco(rz(q-v3(-3.0f,5.4f,7.8f),1.5708f),2.2f,.9f,.2f),3);
    V3 m=mo(p);vf mk=caja(m,12.2f,8.8f,.8f,.5f);U(mk,4);U(caja(m-v3(0.f,0.f,-.78f),11.3f,7.8f,.06f,.02f),10);U(caja(m-v3(0.f,-14.f,1.6f),1.3f,7.f,.8f,.3f),4);U(disco(m-v3(0.f,-23.8f,1.f),6.f,.5f,.2f),4);
    U(cap(q,{0,37.9f,-.4f},{2,42,6},.35f),4);return d;}
  NOI vf d(V3 p)const{vf k;return partes(p,k)*.92f;}NOI vf df(V3 p)const{return d(p);}
  NOI V3 fondo(V3 d)const{V3 a=mix(rgb(.020f,.032f,.050f),rgb(.075f,.115f,.16f),sst(-.2f,.6f,d.y));vf l=sst(.05f,.0f,vabs(fract(d.x*2.2f+.2f)-.5f)-.33f)*sst(.03f,.0f,vabs(d.y-.33f)-.10f);return a+rgb(.16f,.22f,.28f)*(l*(.5f+.5f*noise(d.x*9.f,d.y*9.f)));}
  NOI Mat mat(V3 p,V3,V3)const{vf k;partes(p,k);auto es=[&](float i){return (k>i-.5f)&(k<i+.5f);};vf g=gran(p*.8f);Mat M=mate(mix(rgb(.16f,.085f,.045f),rgb(.27f,.15f,.08f),noise(p.x*.25f+noise(p.x*.1f,p.z*.4f)*2.f,p.z*2.2f)),.42f,.05f);
    M=elige(es(1),mate(rgb(.72f,.73f,.72f)*(.94f+.1f*g),.34f,.05f),M);M=elige(es(2),mate(rgb(.045f,.048f,.055f),.4f,.05f),M);M=elige(es(3),mate(rgb(.42f,.43f,.45f),.25f,.55f),M);M=elige(es(4),mate(rgb(.050f,.055f,.065f)*(.9f+.2f*g),.45f,.05f),M);M=elige(es(5),mate(rgb(.50f,.68f,.70f),.12f,.08f,.4f),M);M=elige(es(6),mate(rgb(.80f,.55f,.05f),.35f,.05f),M);M=elige(es(7),mate(rgb(.75f,.08f,.05f),.35f,.05f),M);M=elige(es(8),mate(rgb(.06f,.25f,.70f),.35f,.05f),M);
    Mat L=mate(rgb(.4f,.02f,.02f),.3f);L.emi=F(4.f);L.ce=rgb(1.f,.08f,.04f);M=elige(es(9),L,M);V3 m=mo(p);vf c=pantalla(m.x*(1/8.f),m.y*(1/8.f),T);vf ro=sst(.50f,.12f,rho2(m.x-3.95f,m.y-1.5f)*.25f)*alerta;Mat S=mate(rgb(.02f,.02f,.02f),.25f,.05f);S.emi=F(1.05f);S.ce=mixc(mix(rgb(.03f,.10f,.22f),rgb(.45f,1.15f,.55f),c)*(.35f+c),rgb(1.6f,.12f,.16f),ro*c);return elige(es(10),S,M);}};
// tira de la grabación: cinco cuadros que aparecen uno tras otro
