#pragma once
#include "hongo.h"
// ---- sustrato de maceta: migas oscuras, corteza y perlita (fotos de iNaturalist del hongo en macetas)
struct Tie{vf h,id,k;};
static Tie tierra(vf x,vf z){Cd a=cel2(x*1.15f+noise(x*3.f,z*3.f)*.35f,z*1.5f+noise(x*3.f+9.f,z*3.f)*.35f),b=cel2(x*3.4f+3.f,z*3.9f+7.f);vf A=sat(1.f-a.d*1.55f),B=sat(1.f-b.d*1.6f);A=A*(2.f-A);B=B*(2.f-B);vf ha=A*(.16f+.34f*a.id),hb=B*(.06f+.12f*b.id)+.07f;vi m=ha>hb;Tie o;o.h=vmax(ha,hb)+(noise(x*.45f,z*.45f)-.5f)*.55f+(noise(x*13.f,z*13.f)-.5f)*.07f;o.id=m?a.id:b.id;o.k=m?F(1):F(0);return o;}
static Mat matTierra(vf x,vf z,const Tie&t,vf hum,vf y=F(0),float per_=.09f){vf n=noise3(v3(x*17.f,y*17.f,z*17.f)),n2=noise3(v3(x*34.f,y*30.f,z*7.f));V3 mig=mix(rgb(.016f,.010f,.007f),rgb(.085f,.050f,.030f),n*.7f+t.id*.35f),cor=mix(rgb(.075f,.034f,.018f),rgb(.23f,.115f,.060f),n2*.8f+n*.2f),per=rgb(.62f,.60f,.56f)*(.75f+.35f*n);vi pe=t.id>(1.f-per_*(t.k*.7f+.55f));vi co=(t.id<.34f)&(t.k>.5f);V3 c=sel(pe,per,sel(co,cor,mig));Mat M=mate(c*(1.f-.35f*hum),.85f,.035f,.02f);M.rug=.85f-hum*.42f;return M;}
// ---- hoja de potos (Epipremnum aureum): acorazonada, brillante, con vetas crema
struct Hj{f3 c,d,n;float L,cur=.10f,ple=.28f;float id=0;bool seca=false;float come=0;f3 l;float cc=.03f;};
static Hj hoja(f3 c,f3 d,f3 n,float L,int id,float cur=.05f,float ple=.28f){Hj h;h.c=c;h.d=nrm(d);h.n=nrm(n-h.d*dot(n,h.d));h.l=cruz(h.n,h.d);h.L=L;h.id=id;h.cur=cur;h.ple=ple;return h;}
struct HR{vf d,u,w,ot,h,an;};
static HR hojaD(V3 p,const Hj&h,float gro){V3 q=p-v(h.c);HR o;vf bo=len(q-v(h.d*(h.L*.5f)))-h.L*.66f;if(!any(bo<1.05f)){o.d=bo;o.u=o.w=o.ot=o.h=o.an=F(0);return o;}
  vf u=q.x*h.d.x+q.y*h.d.y+q.z*h.d.z,w=q.x*h.l.x+q.y*h.l.y+q.z*h.l.z,z=q.x*h.n.x+q.y*h.n.y+q.z*h.n.z;float L=h.L;u=u+.07f*L;vf t=clamp(u*(1/L),0,1);vf aw=vabs(w);vf an=vsqrt(t)*(1.f-t)*(1.f-.18f*t)*(1.02f*L)+.0f;vf nt=sst(.13f,.0f,aw*(1/L))*sst(.10f,.02f,t);
  vf aro=noise(u*(5.f/L)+h.id*7.f,F(h.id*3.1f));an=an*(.95f+.10f*aro);vf sup=F(-h.cur)*u*u*(1/L)*1.6f+aw*h.ple+(noise(u*(3.2f/L)+h.id*5.f,w*(3.2f/L))-.5f)*(h.seca?.26f*L:.085f*L);
  // nervaduras
  vf fa=(u-aw*(1.05f-.45f*aw/vmax(an,.05f*L)))*(8.f/L);vf fr=fa-vround(fa);sup=sup-vcos(fr*6.2831f)*(-.0045f*L)*sst(.0f,.14f,aw*(1/L));
  o.h=z-sup;vf ot=vmax(aw-an,vmax(-u,u-L));ot=vmax(ot,nt*.12f*L-.02f*L-0.f*aw-(1.f-nt)*9.f);
  if(h.come>0){vf ner=vmax(sst(.16f,.05f,vabs(fr))*.8f,sst(.045f,.015f,aw*(1/L)));vf g=fbm(u*(5.5f/L)+3.f+h.id,w*(5.5f/L)+9.f,3);vf ag=(F(h.come*1.25f)-g-ner*.34f+.0f)*(.35f*L);ot=vmax(ot,ag*.5f);}
  o.d=smax(ot*.70f,vabs(o.h)-gro,.03f)*.70f;o.u=u;o.w=w;o.ot=ot;o.an=an;return o;}
static Mat matHoja(V3 p,V3 n,V3 rd,const Hj&h,vf mice){HR r=hojaD(p,h,.03f);float L=h.L;vf aw=vabs(r.w),fa=(r.u-aw*(1.05f-.45f*aw/vmax(r.an,.05f*L)))*(8.f/L),fr=fa-vround(fa);vf ven=vexp(-fr*fr*90.f)*sst(1.f,.5f,aw/vmax(r.an,.01f))*.55f+vexp(-aw*aw*(2600.f/(L*L)));vf red=noise(r.u*(38.f/L),r.w*(38.f/L));
  if(h.seca){V3 c=mix(rgb(.115f,.052f,.022f),rgb(.34f,.185f,.085f),fbm(r.u*(6.f/L)+h.id,r.w*(6.f/L),4));c=mixc(c,rgb(.40f,.26f,.14f),ven*.5f);c=c*(.75f+.4f*red);c=mixc(c,rgb(.80f,.77f,.52f),mice);return mate(c,.75f,.035f,.22f);}
  V3 g=mix(rgb(.022f,.105f,.014f),rgb(.060f,.215f,.030f),fbm(r.u*(3.f/L)+h.id*3.f,r.w*(3.f/L),3)*.9f+red*.15f);vf s=fbm(fa*1.7f+h.id*11.f,aw*(1.6f/L)+(r.w>0.f?F(5.f):F(1.f))+h.id*3.f,4);vf cre=sst(.56f,.68f,s*.62f+.40f*fbm(r.u*(9.f/L)+h.id*5.f,r.w*(9.f/L),3)+(.05f*std::fmod(h.id,3.f)-.06f));g=mixc(g,mix(rgb(.42f,.50f,.10f),rgb(.68f,.68f,.30f),red),cre*.9f);g=mixc(g,rgb(.20f,.36f,.09f),ven*.5f);vf env=r.h*0.f+(dot(n,v(h.n))<0.f?F(1):F(0));g=mixc(g,rgb(.13f,.25f,.07f),env*.6f);Mat M=mate(g,.32f,.05f,.45f);M.rug=.30f+.12f*red+env*.25f;(void)rd;return M;}
// ---- mano adulta que pellizca (pinza en el origen; llega desde arriba a la derecha)
struct Mano{f3 P{0,0,0};float a=0;bool on=false;float ab=0;float gz=0;};
static V3 aMano(V3 p,const Mano&m){return rz(ry(p-v(m.P),m.a),m.gz);}
static vf mano(V3 p,const Mano&m,vf*parte=nullptr){V3 q=aMano(p,m);vf bo=cap(q,{1.5f,1.2f,.6f},{22.f,11.f,1.5f},5.6f);if(!any(bo<1.1f)){if(parte)*parte=F(0);return bo;}float A=m.ab;
  auto dedo=[&](f3 a,f3 b,f3 c,f3 d,float r0,float r1,float r2,float r3){vf x=cono(q,a,b,r0,r1);x=smin(x,cono(q,b,c,r1,r2),.14f);x=smin(x,cono(q,c,d,r2,r3),.12f);return x;};
  f3 pt={.30f,.12f,-.62f-A},ip={.30f,.16f,.66f+A};
  vf pul=dedo({7.2f,2.3f,-.9f},{4.3f,1.9f,-1.75f},{1.95f,1.05f,-1.20f-A*.6f},pt,1.25f,.98f,.86f,.62f);
  vf ind=dedo({7.6f,4.6f,.6f},{4.1f,4.5f,1.35f},{1.75f,2.25f,1.10f+A*.5f},ip,1.0f,.86f,.72f,.58f);
  vf med=dedo({7.9f,4.0f,1.9f},{4.4f,3.2f,2.75f},{2.9f,1.1f,2.55f},{3.6f,-.35f,1.9f},1.0f,.88f,.78f,.62f);
  vf anu=dedo({8.4f,3.0f,2.7f},{5.4f,1.7f,3.6f},{4.2f,-.25f,3.1f},{5.1f,-1.2f,2.3f},.98f,.84f,.74f,.60f);
  vf men=dedo({9.0f,1.9f,3.0f},{6.8f,.4f,3.7f},{5.9f,-1.1f,3.1f},{6.6f,-1.7f,2.3f},.88f,.72f,.64f,.52f);
  vf pal=smin(cono(q,{8.0f,3.6f,.7f},{12.2f,5.2f,1.2f},1.75f,1.55f),cono(q,{8.4f,2.4f,1.6f},{12.f,4.8f,1.6f},1.75f,1.5f),.8f);pal=smin(pal,cono(q,{12.f,5.0f,1.3f},{18.f,8.4f,1.5f},1.62f,1.95f),.8f);
  vf d=smin(pal,pul,.55f);d=smin(d,ind,.35f);d=smin(d,med,.30f);d=smin(d,anu,.28f);d=smin(d,men,.28f);
  // uña del pulgar
  V3 u=q-v3(.62f,.34f,-1.06f-A);u=rz(u,.42f);vf una=elip(v3(u.x,u.y,u.z*1.f),.46f,.34f,.20f);d=smin(d,una,.03f);
  vf man=vmax(cono(q,{14.6f,6.45f,1.4f},{26.f,13.0f,1.5f},2.35f,2.9f),-(q.x*.87f+q.y*.49f-16.f));man=man+vsin(q.x*3.1f+q.y*2.f)*.05f;
  if(parte){vf t=una<.012f?F(1):F(0);t=man<d?F(2):t;*parte=t;}return vmin(d,man)*.88f;}
static Mat matMano(V3 p,const Mano&m){vf pt;mano(p,m,&pt);V3 q=aMano(p,m);vf n=fbm(q.x*1.2f,q.y*1.2f+q.z,3),f=noise3(q*22.f),li=noise3(v3(q.x*9.f,q.y*28.f,q.z*9.f));V3 c=mix(rgb(.40f,.205f,.120f),rgb(.56f,.315f,.200f),n);vf pun=vexp(-(q.x*q.x+q.y*q.y)*.35f);c=mixc(c,rgb(.60f,.27f,.18f),pun*.6f);c=c*(.90f+.14f*f*li*2.f);V3 u=rgb(.62f,.39f,.30f);Mat S=mate(c,.50f,.040f,.38f),U=mate(u,.24f,.05f,.3f);vf te=vsin(q.x*17.f)*vsin((q.y+q.z)*17.f);Mat K=mate(rgb(.055f,.10f,.17f)*(.8f+.25f*te),.9f,.03f,.05f);return elige(pt<.5f,S,elige(pt<1.5f,U,K));}
