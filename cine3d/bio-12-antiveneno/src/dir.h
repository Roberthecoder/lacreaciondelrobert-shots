#pragma once
// Dirección: qué pasa y dónde está la cámara en cada segundo (t = segundo del video)
#include "lugares.h"
template<class E> static void ver(Buf&B,E&e,Cam&c,const Ll&k,float ap){c=mira(k.C,k.A,k.fov,0,ap);traza3(B,e,c);dof(B,c);}
static void pon(Caballo&h,f3 cabeza,f3 donde){h.pos={0,0,0};h.pos=donde-h.cabM(cabeza);}
// ---- 1. alacrán, frasco y caballo en la cerca
static void base1(Rancho&e,float t){e.ala=true;e.a.esc=.1f;e.a.giro=.42f;e.a.pos={-.07f,0,-.16f};e.f.c={.27f,0,.20f};e.f.giro=-.12f;e.f.s=.115f;e.h.giro=1.02f;e.h.ca=-.10f;e.h.resp=std::sin(t*2.1f);e.h.par=.0f;}
static void esc_gancho(Buf&B,float t,Cam&c){Rancho e;base1(e,t);Alacran&a=e.a;a.cola=.95f*pul(t,.12f,.22f,.75f)+.55f*pul(t,1.55f,.18f,2.05f)+.08f*std::sin(t*2.f);a.abre=.35f+.35f*std::sin(t*2.7f);a.lat=.10f*std::sin(t*1.1f);a.fase=t*5;a.paso=.5f*pul(t,2.3f,.2f,3.1f);a.arma();
  float en=eo(2.9f,4.75f,t);e.h.cu=mx(.05f,.52f,en);e.h.cl=mx(.35f,-.06f,en);e.h.ore=.12f*std::sin(t*1.7f)+.15f*pul(t,4.6f,.2f,5.4f);e.h.par=pul(t,5.0f,.09f,5.22f);Caballo z=e.h;z.cu=.52f;z.cl=-.06f;pon(z,{5.4f,-.7f,0},{-.35f,1.15f,2.5f});e.h.pos=z.pos;
  Ll k=llave({{0,{-.40f,.62f,-1.84f},{.022f,.235f,.02f},35},{2.4f,{-.18f,.46f,-1.62f},{.045f,.25f,.05f},34},{3.3f,{-.55f,.70f,-2.6f},{.05f,.45f,.2f},35},{4.75f,{-1.5f,2.3f,-9.6f},{.20f,2.05f,1.6f},38},{5.8f,{-1.35f,2.2f,-9.0f},{.15f,2.10f,1.6f},38}},t);ver(B,e,c,k,.0042f);}
// ---- 2. poquito veneno, cada vez más
static void esc_dosis(Buf&B,float t,Cam&c){Rancho e;e.luz.L={-.42f,.50f,-.80f};e.luz.pen=4;e.luz.cielo={.56f,.60f,.64f};e.luz.suelo={.26f,.22f,.13f};e.h.giro=.30f;e.h.pos={2.6f,Rancho::SU,10.f};e.h.cu=.10f;e.h.ca=.05f;e.h.ore=.10f*std::sin(t*2.f)+.2f*pul(t,6.9f,.15f,7.6f);e.h.col=.35f*std::sin(t*2.4f);e.h.resp=std::sin(t*2.f);e.h.par=pul(t,7.1f,.09f,7.3f);e.cerca_=true;
  f3 N=e.h.piel({-1.75f,1.55f,0});f3 di=nrm(f3{.80f,-.05f,.62f});float en=eo(6.0f,6.75f,t)*(1-ss(8.05f,8.6f,t));f3 P=N-di*(1.20f+3.4f*(1-en));Jer g;g.s=1.7f;g.c=P+f3{0,0,0};g.gir=PI+std::atan2(-di.z,-di.x)*0+(PI-0.f)*0;g.gir=std::atan2(-di.z,-di.x);g.inc=0;g.niv=mx(.42f,.02f,ss(6.95f,7.75f,t));e.j.push_back(g);e.mano=t<8.7f;e.mn.yaw=PI-std::atan2(di.z,di.x);{f3 off=gy(f3{-1.62f,-.17f,-.19f},-e.mn.yaw)*e.ms;e.mn.b=P-off-f3{0,.42f*e.ms,0};}e.mn.pr[0]=.35f;e.mn.pr[1]=.35f;e.mn.pr[2]=1.2f;e.mn.pr[3]=1.4f;
  const float nv[5]={.10f,.26f,.45f,.66f,.92f};e.rack=true;for(int i=0;i<5;i++){Jer q;q.vert=true;q.s=.78f;q.c={-.76f+.38f*i,.62f,0};q.niv=nv[i]*eo(8.35f+.24f*i,8.80f+.24f*i,t)+.02f;e.j.push_back(q);}
  Ll k=llave({{5.35f,{-15.f,6.5f,-27.f},{-1.6f,.6f,9.f},40},{5.75f,{-13.8f,6.0f,-24.6f},{-1.6f,.6f,9.f},40},{6.7f,N+f3{-3.0f,1.6f,-9.4f},N+f3{-.75f,.35f,-.4f},38},{7.8f,N+f3{-2.4f,1.3f,-8.0f},N+f3{-.6f,.25f,-.4f},37},{8.9f,{-.55f,1.65f,-4.9f},{.0f,.72f,0},40},{10.2f,{.35f,1.45f,-4.6f},{.0f,.76f,0},40}},t);ver(B,e,c,k,.0036f);}
// ---- 3. la sangre se llena de anticuerpos
static void esc_sangre(Buf&B,float t,Cam&c){Mole e;e.A=rgb(.035f,.006f,.008f);e.Bf=rgb(.26f,.035f,.030f);e.luz.contra={1.0f,.45f,.40f};e.luz.niebla=.030f;e.cel={.15f,-.3f,1.6f};e.rc=1.75f;e.late=.5f+.5f*std::sin(t*5.f);
  for(int i=0;i<13;i++){float u=std::fmod(azar(i,2)+t*.085f,1.f);e.gl.push_back({{(azar(i,1)-.5f)*7.5f+(azar(i,1)<.5f?-1.2f:1.2f),-7.f+14.f*u,2.5f+6.5f*azar(i,3)},.95f,azar(i,4)*6+t*.5f,azar(i,5)*6+t*.35f});}
  for(int i=0;i<4;i++){float q=eo(9.6f,10.9f+.15f*i,t);f3 a={i%2?3.4f:-3.4f,3.4f-2.2f*i,-2.5f},b=e.cel+nrm(f3{i%2?.75f:-.75f,.65f-.42f*i,-.62f})*2.05f;Tx x;x.E.c=mx(a,b,q);x.E.s=.034f;x.E.y=t*.6f+i*2;x.E.x=i*1.3f;x.E.s*=1-ss(11.0f,11.35f,t)*.98f;if(x.E.s>.004f)e.tx.push_back(x);}
  for(int i=0;i<15;i++){float q=t-10.95f-.115f*i;if(q<=0)continue;f3 d=nrm(f3{(azar(i,11)-.5f)*1.5f,(azar(i,12)-.5f)*2.5f,-.35f-.5f*azar(i,13)});float r=1.2f+(1.5f+2.9f*azar(i,14))*eo(0,1.8f,q);Ac a;a.E.c=e.cel+d*r+f3{.1f*std::sin(t*1.3f+i),.1f*std::sin(t*1.1f+i*2),0};a.E.s=.0165f*ss(0,.35f,q);a.E.y=i*1.7f+.35f*t;a.E.x=.5f*std::sin(i*2.f);a.E.z=i*2.4f+.25f*t*(i%2?1:-1);e.ac.push_back(a);}
  Ll k=llave({{9.8f,{.6f,.6f,-12.6f},{0,.1f,0},36},{11.2f,{.2f,.2f,-10.8f},{.05f,-.1f,0},36},{13.3f,{-.7f,-.2f,-12.4f},{0,-.1f,0},36}},t);ver(B,e,c,k,.0040f);motas(B,t,40,{.16f,.04f,.03f});}
// ---- 4. la bolsa: sale sangre, se separa el plasma, regresa lo rojo
static void esc_plasma(Buf&B,float t,Cam&c){Rancho e;e.cerca_=true;e.h.giro=.42f;e.h.pos={8.6f,Rancho::SU-.6f,6.6f};e.h.cu=.16f;e.h.ca=.02f;e.h.resp=std::sin(t*2.f);e.h.ore=.12f*std::sin(t*2.2f);e.h.par=pul(t,15.9f,.09f,16.1f);e.h.col=.3f*std::sin(t*2);
  e.bolsa=true;e.bc={-.95f,.55f,-1.7f};e.n1=e.h.piel({-2.3f,2.1f,0});e.n2=e.h.piel({-1.5f,.7f,0});e.lleno=mx(.12f,1.f,ss(13.1f,14.3f,t));e.sep=ss(14.35f,15.15f,t);e.dren=ss(15.45f,16.55f,t);e.flu=t;e.tubos();
  Ll k=llave({{12.85f,{-2.2f,3.4f,-15.0f},{.55f,2.3f,1.f},40},{14.3f,{-1.6f,2.4f,-12.0f},{.10f,1.5f,0},39},{15.3f,{-1.4f,1.9f,-9.2f},{-.35f,.95f,0},38},{17.0f,{-.8f,2.4f,-12.8f},{.35f,1.6f,.5f},39}},t);ver(B,e,c,k,.0036f);}
// ---- 5. la Y atrapa toxinas
static Pose poseY(float t){Pose E;E.s=.0412f;E.c={.10f,.15f,0};E.y=.14f*std::sin(t*.7f);E.z=.04f*std::sin(t*.9f);return E;}
static void esc_anti(Buf&B,float t,Cam&c){Mole e;Ac a;a.E=poseY(t);e.ac.push_back(a);const float te[2]={20.12f,20.62f};for(int k=0;k<2;k++){float q=.75f*ss(17.2f,te[k]+.1f,t)+.25f*ei(18.6f,te[k],t);q=t>=te[k]-.02f?1:q;Tx x;f3 en=a.E.a(k?TX1:TX0);f3 de=en+f3{k?.9f:-.7f,5.4f,-2.2f};if(t>=te[k]){e.ac[0].tx|=1<<k;continue;}x.E=a.E;x.E.c=mx(de,en,q);
      // misma orientación que al quedar pegada: se suma un giro que se apaga
      x.E.y=a.E.y+(1-q)*2.2f+(k?0.f:0.f);x.E.z=a.E.z+(1-q)*1.4f;e.tx.push_back(x);}
  // toxinas de lejos
  for(int i=0;i<3;i++){Tx x;x.E.c={(i%2?-3.4f:3.4f)+.3f*std::sin(t*.6f+i),-6.6f+2.6f*i+.3f*std::cos(t*.5f+i),6.5f+3.f*azar(i,5)};x.E.s=.0412f;x.E.y=t*.3f+i;x.E.x=i;e.tx.push_back(x);}
  e.punta=.55f*pul(t,18.7f,.4f,20.1f)+1.2f*std::max(pul(t,te[0],.08f,te[0]+.7f),pul(t,te[1],.08f,te[1]+.7f));
  Ll k=llave({{16.55f,{2.2f,-1.0f,-17.f},{.0f,-.5f,0},36},{18.4f,{.4f,.6f,-22.5f},{-.1f,.0f,0},36},{19.8f,{-.3f,1.4f,-20.4f},{-.15f,.55f,0},36},{21.6f,{-.7f,1.2f,-22.5f},{-.15f,.35f,0},36}},t);c=mira(k.C,k.A,k.fov,0,.0036f);barra(c,2.06f,pul(t,17.4f,.3f,21.2f));traza3(B,e,c);dof(B,c);motas(B,t,60,{.10f,.09f,.14f});}
// ---- 6. la pepsina corta la base
static void esc_pepsina(Buf&B,float t,Cam&c){Mole e;e.A=rgb(.006f,.016f,.022f);e.Bf=rgb(.030f,.095f,.10f);Pose E=poseY(t);E.c.y+=.35f+.55f*ss(24.f,25.6f,t);Ac a;a.E=E;const float TC=23.55f;a.base=t<TC;e.ac.push_back(a);
  f3 bi=E.a({-1.f,-7.f,8.f});Pose p;p.s=.0412f;float ll=eo(21.5f,23.1f,t),mo=pul(t,23.2f,.2f,23.75f);f3 de{5.2f,-5.6f,-2.2f};p.c=mx(de,bi+f3{1.15f-.18f*mo,-.08f,-.45f},ll);p.z=-.25f*(1-ll)+.10f*mo;p.y=.5f*(1-ll);p.c=mx(p.c,{2.7f,-4.6f,-1.0f},ss(23.95f,25.4f,t));e.pe.push_back(p);e.sitio=pul(t,22.9f,.3f,24.0f);
  if(t>=TC){e.hayRoto=true;e.Eb=E;e.roto=lin(TC,26.4f,t);}
  for(int i=0;i<3;i++){Pose q;q.s=.0415f;q.c={i==1?3.6f:-3.4f+.5f*i,4.6f-4.8f*i,7.5f+2*i};q.y=t*.3f+i;q.x=i*1.4f;e.pe.push_back(q);}
  Ll k=llave({{21.1f,{-.5f,.9f,-22.f},{.0f,-.1f,0},36},{23.0f,{.5f,-.5f,-15.2f},{.20f,-.25f,0},36},{23.9f,{.6f,-.6f,-15.0f},{.20f,-.45f,0},36},{26.2f,{-.2f,.4f,-22.6f},{.0f,-.35f,0},36}},t);c=mira(k.C,k.A,k.fov,0,.0036f);barra(c,2.06f,pul(t,21.7f,.3f,25.9f));traza3(B,e,c);if(t>TC&&t<TC+.5f){float x,y,z;proy(c,bi,x,y,z);mancha(B,x,y,120*U(),f3{.5f,1.1f,.7f}*std::exp(-7*(t-TC)),0);}dof(B,c);motas(B,t,60,{.05f,.12f,.10f});}
// ---- 7 y 8. el estudio de Tucson
static void esc_hosp(Buf&B,float t,Cam&c){Hosp e;if(t<29.5f)e.eps=.003f;const float su[8]={35.85f,36.05f,36.3f,36.45f,36.6f,36.75f,36.9f,37.05f};const int or_[8]={13,8,15,10,12,11,9,14};for(int i=0;i<8;i++){float q=ss(su[i],su[i]+.45f,t);e.est[or_[i]]=q;e.amp[or_[i]]=1-q;}{float q=ss(39.15f,39.6f,t);e.est[5]=q;e.amp[5]=1-q;}
  e.f.c={-1.25f,2.82f,-7.5f};e.f.s=.24f;e.f.giro=-.15f;e.f.bri=.25f*pul(t,26.4f,.5f,28.6f);float so=ss(35.9f,37.3f,t);e.luz.L=nrm(f3{mx(.55f,-.40f,so),.72f,-.38f});
  Ll k=llave({{25.75f,{-1.9f,4.2f,-11.4f},{-1.10f,3.45f,-7.0f},34},{28.6f,{-.9f,4.0f,-11.8f},{-.95f,3.5f,-7.f},34},{30.6f,{.2f,8.6f,-16.f},{0,5.2f,8.f},44},{33.9f,{0,13.2f,-17.5f},{0,3.2f,10.f},46},{35.5f,{0,42.f,-12.f},{0,.5f,16.8f},49},{37.6f,{0,43.f,-9.5f},{0,.5f,17.2f},48},{40.6f,{0,42.f,-12.5f},{0,.5f,16.4f},48}},t);ver(B,e,c,k,t<29.5f?.0040f:.0016f);}
// ---- 9 y 10. de México a Estados Unidos, y el mapa de 2025
static void esc_mapa(Buf&B,float t,Cam&c){Mex e;f3 T0=Mex::en(-99.65f,19.29f,.07f),T1=Mex::en(-110.9f,32.2f,.05f);float su=ss(44.0f,45.1f,t);e.f.c=T0+f3{0,7.f*su*su,0};e.f.s=.19f;e.f.bri=.35f*pul(t,42.8f,.3f,44.2f);e.usa=ss(41.75f,43.2f,t);float vi_=ss(40.75f,41.85f,t);if(t>40.75f&&su<.99f){e.g=e.f;e.g.c=mx(T0,T1,vi_)+f3{0,1.9f*std::sin(PI*vi_)+7.f*su*su,0};e.g.giro=.0f+.4f*std::sin(PI*vi_);}else if(su>=.99f){e.f.c.y=-99;}
  {float q=lin(45.1f,48.6f,t);e.sube=q*q*(3-2*q);e.sube=1-(1-e.sube)*(1-e.sube);}e.jal=ss(50.6f,51.2f,t);
  // estela del viaje
  Ll k=llave({{40.15f,T0+f3{-.9f,2.3f,-4.3f},T0+f3{.0f,.45f,0},38},{40.9f,T0+f3{.7f,2.9f,-4.9f},T0+f3{-.15f,.55f,.3f},39},{42.1f,{2.6f,5.6f,-6.2f},{-.85f,.55f,.75f},42},{43.3f,{2.3f,5.5f,-6.4f},{-.80f,.55f,.65f},42},{45.2f,{-.9f,7.0f,-8.2f},{-.2f,.1f,-.35f},42},{48.9f,{-.4f,7.2f,-7.4f},{-.1f,.25f,-.5f},41},{50.3f,{-.7f,6.0f,-6.6f},{-.2f,.35f,-.75f},38},{52.95f,{-.9f,3.6f,-5.0f},{-.35f,.60f,-.95f},36}},t);c=mira(k.C,k.A,k.fov,0,.0030f);traza3(B,e,c);
  if(vi_>0&&su<.9f){std::vector<f3> p;for(int i=0;i<=40;i++){float u=i/40.f*vi_;p.push_back(mx(T0,T1,u)+f3{0,1.9f*std::sin(PI*u)+.35f,0});}linea3(B,c,p,.016f,.030f,f3{1.5f,.95f,.30f}*(1-su),.8f,true);}dof(B,c);}
// ---- 11. de 500 velas a menos de 50
static bool queda(int i){float a=azar(i,77);int m=0;for(int j=0;j<500;j++)m+=azar(j,77)<a;return m<46;} // quedan 46: menos de 50
static void esc_velas(Buf&B,float t,Cam&c){Velas e;for(int z=0;z<25;z++)for(int x=0;x<20;x++){int i=z*20+x;bool q=queda(i);float ta=56.80f+.055f*(24-z)*.95f+.35f*azar(i,9);float en=ss(52.3f+.0f,52.6f,t);e.viva[i]=q?1:en*(1-ss(ta,ta+.22f,t));}
  Ll k=llave({{52.45f,{1.0f,1.9f,-3.2f},{.2f,.55f,2.6f},38},{54.4f,{.5f,5.2f,-6.4f},{0,.2f,5.2f},42},{56.4f,{-.2f,12.5f,-8.6f},{0,0,9.6f},46},{59.7f,{-.8f,13.5f,-6.6f},{0,0,10.2f},44}},t);c=mira(k.C,k.A,k.fov,0,.0026f);traza3(B,e,c);
  for(int i=0;i<500;i+=3){int x=i%20,z=i/20;float ta=56.80f+.055f*(24-z)*.95f+.35f*azar(i,9);bool q=queda(i);float u=t-ta-.1f;if(q||u<=0||u>1.3f)continue;float a,b,zz;f3 p{x-9.5f+.12f*std::sin(u*5+i),.9f+.9f*u,(float)z};if(proy(c,p,a,b,zz))mancha(B,a,b,(.10f+.22f*u)/zz/c.tv*HT*.5f,f3{.050f,.055f,.070f}*(ss(0,.15f,u)*(1-ss(.4f,1.3f,u))),zz);}dof(B,c);}
static int velasVivas(){int n=0;for(int z=0;z<25;z++)for(int x=0;x<20;x++)n+=queda(z*20+x);return n;}
// ---- 12. centro de salud
static void esc_centro(Buf&B,float t,Cam&c){Centro e;e.a.pos={.05f,.0f,-19.2f};e.a.giro=.5f;e.a.cola=.9f*pul(t,59.75f,.15f,60.25f);e.a.abre=.4f+.3f*std::sin(t*3);e.a.arma();float co=ss(60.4f,60.8f,t);Ll k=llave({{59.2f,{-.14f,.19f,-19.66f},{.045f,.075f,-19.18f},36},{60.2f,{-.10f,.20f,-19.68f},{.05f,.085f,-19.1f},37},{61.05f,{-.1f,4.0f,-27.f},{0,5.6f,0},47},{62.4f,{0,4.9f,-23.5f},{0,6.1f,0},50}},t);k.C.y+=.10f*std::fabs(std::sin(t*9.f))*co;ver(B,e,c,k,.0032f);}
// ---- 13. regreso
static void esc_cierre(Buf&B,float t,Cam&c){Rancho e;base1(e,t);e.ala=true;float s=ss(61.9f,65.4f,t);e.a.pos=f3{-.07f,0,-.16f}+f3{-1.05f,0,-.25f}*s;e.a.giro=.10f;e.a.fase=t*9;e.a.paso=1-ss(65.f,65.4f,t);e.a.cola=.05f*std::sin(t*3);e.a.arma();e.f.bri=ss(62.2f,63.4f,t)*(.85f+.15f*std::sin(t*3.f));
  float en=ss(62.4f,64.2f,t);e.h.cu=mx(.40f,.60f,en)+.012f*std::sin(t*1.4f);e.h.cl=-.06f+.05f*std::sin(t*.9f);e.h.ore=.14f*std::sin(t*1.5f);e.h.par=pul(t,63.0f,.09f,63.2f)+pul(t,65.0f,.09f,65.2f);Caballo z=e.h;z.cu=.60f;z.cl=-.06f;pon(z,{5.4f,-.7f,0},{-.10f,.95f,1.75f});e.h.pos=z.pos;
  Ll k=llave({{61.95f,{-.5f,.80f,-2.6f},{.12f,.42f,.2f},35},{63.6f,{-1.1f,1.75f,-7.4f},{.10f,1.70f,1.2f},38},{65.3f,{-1.1f,1.9f,-7.6f},{.12f,1.9f,1.4f},38},{68.6f,{-1.0f,2.0f,-7.0f},{.12f,1.95f,1.4f},38}},t);ver(B,e,c,k,.0042f);
  // los anticuerpos salen del cuello del caballo y entran al frasco
  f3 bo=e.f.c+f3{0,5.1f*e.f.s,0},ori=e.h.piel({-1.6f,1.2f,0});for(int i=0;i<16;i++){float q=(t-61.75f-.17f*i)/1.9f;if(q<=0||q>=1)continue;float u=q*q*(3-2*q);f3 p=bez(ori,ori+f3{.9f+.5f*azar(i,2),-.4f,-3.2f},bo+f3{1.0f+.35f*azar(i,3),1.25f,-.35f},bo,u);float a=ss(0,.15f,q)*(1-ss(.96f,1.f,q)),es=mx(.24f,.06f,ss(.72f,1.f,q)),g=i*1.3f+q*3.f;auto M=[&](f3 w){return p+gz(gy(w*es,.6f*std::sin(i*2.f+q*4)),.7f*std::sin(g));};float r=.17f*es;f3 col{1.05f,.60f,.13f};linea3(B,c,{M({0,-.95f+.72f*ss(.34f,.50f,q),0}),M({0,0,0})},r,r,col,a);linea3(B,c,{M({0,0,0}),M({-.68f,.80f,0})},r,r,col,a);linea3(B,c,{M({0,0,0}),M({.68f,.80f,0})},r,r,col,a);}}

struct Avisa{Avisa(){if(getenv("CUENTA"))fprintf(stderr,"velas vivas %d\n",velasVivas());}};static Avisa AV;
