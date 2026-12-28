#pragma once
#include "esc3.h"
static Tex TJ,TI,SI;
static void esc_irl(Buf&B,float t,Cam&c){Irl e;e.R=mx(-4.f,96.f,ss(36.3f,40.3f,t));e.osc=ss(36.8f,40.6f,t)*.9f;e.luzv=1-ss(40.7f,41.4f,t);e.barco=lin(34.f,44.f,t);float o=e.osc;e.luz.c=mx(e.luz.c,{.95f,.88f,.82f},o);e.luz.cielo=mx(e.luz.cielo,{.20f,.22f,.27f},o);
  float k=ss(34.5f,39.5f,t),k2=ss(41.3f,43.9f,t);c=mira(mx(mx(f3{-4.0f,3.4f,-3.f},f3{-2.2f,4.4f,4.f},k),f3{-3.f,7.5f,9.f},k2),mx(mx(f3{0,.6f,24.f},f3{1.6f,.9f,30.f},k),f3{-13.f,-2.5f,90.f},k2),44,0,.0012f);c.foco=mx(30.f,90.f,k2);traza(B,e,c);
  // humo de la chimenea: se apaga con el fuego
  for(int i=0;i<46;i++){float v0=std::fmod(t*.32f+azar(i,1),1.f);float na=t-v0/.32f;if(na>40.9f)continue;f3 p=f3{Irl::CX+3.1f,Irl::cy()+5.5f,Irl::CZ+1.4f}+f3{-3.4f*v0*v0+.3f*std::sin(i+t),5.2f*v0,.4f*v0};float x,y,z;if(proy(c,p,x,y,z)){float r=(.22f+1.5f*v0)/z/c.tv*HT*.5f;float a=.050f*(1-v0)*std::min(1.f,v0*6)*(1-ss(40.9f,41.7f,t));mancha(B,x,y,r,f3{1,1,1.05f}*a,z);}}
  dof(B,c);}
static void esc_herb(Buf&B,float t,Cam&c){Herb e;e.tj=&TJ;e.h.c={-.06f,.05f,2.02f};e.h.ej=nrm(f3{.10f,1.f,-.32f});e.h.largo=1.95f;e.h.R=.24f;e.h.cre=ss(44.9f,46.6f,t)*(1-ss(50.50f,50.98f,t));e.h.fas=-t*.9f;e.viva=1-ss(49.8f,50.8f,t)*1.f;float k=ss(43.5f,46.2f,t),k2=ss(46.7f,48.f,t),k3=ss(48.6f,50.9f,t);f3 C=mx(mx(mx(f3{.1f,6.3f,-2.3f},f3{.50f,2.8f,-1.7f},k),f3{.75f,3.0f,-4.1f},k2),f3{.2f,3.2f,-1.5f},k3);f3 A=mx(mx(mx(f3{.05f,0,.75f},f3{0,1.0f,2.0f},k),f3{.36f,.15f,-.75f},k2),f3{0,1.45f,2.0f},k3);c=mira(C,A,42,0,.0060f);traza(B,e,c);dof(B,c);}
static void esc_mapa(Buf&B,float t,Cam&c){Mapa e;e.ti=&TI;e.si=&SI;f3 M=Mapa::en(-99.5f,19.3f,.10f),A=Mapa::en(-78.5f,-1.f,.20f);float v1=ss(54.2f,54.7f,t),v2=ss(54.85f,55.3f,t);float g1=ss(58.9f,59.7f,t),g2=ss(60.8f,61.3f,t);float p=.5f+.5f*std::sin((t-61.7f)*5.2f);float du=ss(61.5f,61.9f,t);
  float d1=ss(56.f,57.0f,t);e.h.resize(2);for(int i=0;i<2;i++){Helice&h=e.h[i];h.R=.165f;h.largo=1.75f;h.ej=nrm(f3{.06f,1,-.18f});h.fas=-t*1.1f+i;h.c=i?A:M;}
  float cae=ss(50.6f,53.4f,t);f3 ini={-.2f,2.6f,.2f};e.h[0].c=mx(ini,M,cae);e.h[0].cre=1;e.h[1].cre=ss(54.6f,55.4f,t);e.viva[0]=v1;e.viva[1]=v2;
  float a1=mx(mx(v1,.35f,ss(56.f,57.f,t)),1.25f,g1),a2=mx(mx(v2,.35f,ss(56.f,57.f,t)),.18f,g1);a2=mx(a2,1.25f,g2);a1=mx(a1,.35f,g2);a1=mx(a1,.35f+1.0f*p,du);a2=mx(a2,1.35f-1.0f*p,du);e.lm=a1;e.la=a2;(void)d1;for(int i=0;i<2;i++)e.viva[i]=std::min(e.viva[i],std::min(1.f,.25f+(i?a2:a1)));
  float w1=ss(57.4f,59.2f,t)*(1-ss(60.2f,61.1f,t)),w2=ss(60.2f,61.1f,t)*(1-ss(61.5f,62.6f,t));f3 cen={-.12f,0,.0f};f3 at=mx(mx(cen,M,.62f*w1),A,.62f*w2);float D=mx(mx(9.0f,11.2f,ss(50.6f,53.5f,t)),6.9f,std::max(w1,w2));c=mira(at+f3{0,D*.86f,-D*.52f},at,44,0,.0032f);traza(B,e,c);dof(B,c);}
