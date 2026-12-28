#pragma once
#include "robert.h"
static float T=0;
struct Prueba:Base{Robert3D r;Prueba(){luz.L={-.55f,.75f,-.70f};luz.c={2.9f,2.7f,2.4f};luz.cielo={.34f,.38f,.44f};luz.suelo={.13f,.10f,.09f};luz.cL={.7f,.45f,.65f};luz.contra={.55f,.62f,.70f};luz.lsom=2.6f;luz.pen=7;luz.grosor=.16f;cerca=1.f;lejos=30;eps=.0022f;paso=.82f;pasos=170;hayVidrio=true;}
  vf d(V3 p)const{vf i;return r.d(p,i);}vf df(V3 p)const{return d(p);}Mat mat(V3 p,V3 n,V3 rd)const{vf i;r.d(p,i);return r.mat(p,n,rd,i);}vf vidrio(V3 p)const{return r.cristal(p);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf,vf fr,vf,vf sp)const{V3 q=r.cab(r.loc(p));vf b=sst(.03f,.0f,vabs(q.y-.10f+.55f*(vabs(q.x)-.36f))-.030f)*(q.y>-.08f?F(1):F(0));(void)n;(void)rd;return c*.97f+rgb(.75f,.85f,.95f)*(b*.10f+fr*.10f)+rgb(1,1,1)*(sp*.35f);}
  V3 fondo(V3 q)const{vf u=q.y*1.4f+.45f;return mix(rgb(.030f,.045f,.060f),rgb(.13f,.19f,.22f),sat(u));}};
static void actua(Robert3D&r,float t){float b=std::fmod(t,2.6f);r.cierra=std::max(0.f,1-std::fabs(b-2.3f)/.075f);r.giro=.45f*std::sin(t*.9f);r.lado=.07f*std::sin(t*1.7f);r.incl=.05f*std::sin(t*2.1f+1);r.mirax=std::sin(t*.9f)*-.6f;}
static void esc_p(Buf&B,float t,Cam&c){Prueba e;Robert3D&r=e.r;actua(r,t);r.brazo=ss(1.0f,1.6f,t);r.saluda=.28f*std::sin(t*9)*ss(1.4f,1.8f,t)*(1-ss(3.6f,3.9f,t));r.rie=.35f+.6f*ss(.6f,1.2f,t);r.abre=.62f*ss(1.2f,1.5f,t)*(1-ss(3.0f,3.4f,t));r.ceja=ss(1.0f,1.4f,t)*(1-ss(3,4,t));r.dedo=ss(4.0f,4.5f,t);if(t>4){float k=ss(4,4.6f,t);r.rie=mx(.95f,.25f,k);r.giro*=1-k;r.ceja=k;r.abre=.55f*ss(5.4f,5.6f,t);}
  c=mira({0,-.25f,-10.f},{0,-.65f,0},32);traza(B,e,c);}
