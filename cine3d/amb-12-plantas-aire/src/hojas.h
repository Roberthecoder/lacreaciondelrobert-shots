#pragma once
#include <array>
#include "com.h"
static inline void cel3(V3 p,vf&d,vf&id){vf X=vfloor(p.x-.5f),Y=vfloor(p.y-.5f),Z=vfloor(p.z-.5f);d=F(9);id=F(0);for(int i=0;i<8;i++){vf cx=X+(float)(i&1),cy=Y+(float)((i>>1)&1),cz=Z+(float)(i>>2);vi h=hashi(toi(cx)*3+toi(cz)*57+5,toi(cy)*7+toi(cz)*131+9);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);vf x=p.x-cx-.5f-(a-.5f)*.6f,y=p.y-cy-.5f-(b-.5f)*.6f,z=p.z-cz-.5f-(c-.5f)*.6f;vf q=x*x+y*y+z*z;vi m=q<d;d=m?q:d;id=m?h2f(h*17+11):id;}d=vsqrt(d);}
struct Cd{vf d,id,x,y;}; static inline Cd cel2(vf px,vf py){vf X=vfloor(px-.5f),Y=vfloor(py-.5f);Cd o{F(9),F(0),F(0),F(0)};for(int i=0;i<4;i++){vf cx=X+(float)(i&1),cy=Y+(float)(i>>1);vi h=hashi(toi(cx)*3+5,toi(cy)*7+9);vf a=h2f(h),b=h2f(h*5+7);vf x=px-cx-.5f-(a-.5f)*.6f,y=py-cy-.5f-(b-.5f)*.6f;vf q=x*x+y*y;vi m=q<o.d;o.d=m?q:o.d;o.id=m?h2f(h*17+11):o.id;o.x=m?x:o.x;o.y=m?y:o.y;}o.d=vsqrt(o.d);return o;}
struct Tie{vf h,id,k;};
static Tie tierra(vf x,vf z){Cd a=cel2(x*1.15f+noise(x*3.f,z*3.f)*.35f,z*1.5f+noise(x*3.f+9.f,z*3.f)*.35f),b=cel2(x*3.4f+3.f,z*3.9f+7.f);vf A=sat(1.f-a.d*1.55f),B=sat(1.f-b.d*1.6f);A=A*(2.f-A);B=B*(2.f-B);vf ha=A*(.16f+.34f*a.id),hb=B*(.06f+.12f*b.id)+.07f;vi m=ha>hb;Tie o;o.h=vmax(ha,hb)+(noise(x*.45f,z*.45f)-.5f)*.55f+(noise(x*13.f,z*13.f)-.5f)*.07f;o.id=m?a.id:b.id;o.k=m?F(1):F(0);return o;}
static Mat matTierra(vf x,vf z,const Tie&t,vf hum,vf y=F(0),float per_=.09f){vf n=noise3(v3(x*17.f,y*17.f,z*17.f)),n2=noise3(v3(x*34.f,y*30.f,z*7.f));V3 mig=mix(rgb(.016f,.010f,.007f),rgb(.085f,.050f,.030f),n*.7f+t.id*.35f),cor=mix(rgb(.075f,.034f,.018f),rgb(.23f,.115f,.060f),n2*.8f+n*.2f),per=rgb(.62f,.60f,.56f)*(.75f+.35f*n);vi pe=t.id>(1.f-per_*(t.k*.7f+.55f));vi co=(t.id<.34f)&(t.k>.5f);V3 c=sel(pe,per,sel(co,cor,mig));Mat M=mate(c*(1.f-.35f*hum),.85f,.035f,.02f);M.rug=.85f-hum*.42f;return M;}
// ---- hoja de potos (Epipremnum aureum): acorazonada, brillante, con vetas crema
struct Hj{f3 c,d,n;float L,cur=.10f,ple=.28f;float id=0;bool seca=false;float come=0;f3 l;float cc=.03f;};
static Hj hoja(f3 c,f3 d,f3 n,float L,int id,float cur=.05f,float ple=.28f){Hj h;h.c=c;h.d=nrm(d);h.n=nrm(n-h.d*dot(n,h.d));h.l=cruz(h.n,h.d);h.L=L;h.id=id;h.cur=cur;h.ple=ple;return h;}
struct HR{vf d,u,w,ot,h,an;};
static HR hojaD(V3 p,const Hj&h,float gro){V3 q=p-v(h.c);HR o;vf bo=len(q-v(h.d*(h.L*.5f)))-h.L*.66f;if(!any(bo<1.05f+MARG)){o.d=bo;o.u=o.w=o.ot=o.h=o.an=F(0);return o;}
  vf u=q.x*h.d.x+q.y*h.d.y+q.z*h.d.z,w=q.x*h.l.x+q.y*h.l.y+q.z*h.l.z,z=q.x*h.n.x+q.y*h.n.y+q.z*h.n.z;float L=h.L;u=u+.07f*L;vf t=clamp(u*(1/L),0,1);vf aw=vabs(w);vf an=vsqrt(t)*(1.f-t)*(1.f-.18f*t)*(1.02f*L)+.0f;vf nt=sst(.17f,.0f,aw*(1/L))*sst(.13f,.03f,t);
  vf aro=noise(u*(5.f/L)+h.id*7.f,F(h.id*3.1f));an=an*(.95f+.10f*aro);vf sup=F(-h.cur)*u*u*(1/L)*1.6f+aw*h.ple+(noise(u*(3.2f/L)+h.id*5.f,w*(3.2f/L))-.5f)*(h.seca?.26f*L:.085f*L);
  // nervaduras
  vf fa=(u-aw*(1.05f-.45f*aw/vmax(an,.05f*L)))*(8.f/L);vf fr=fa-vround(fa);sup=sup-vcos(fr*6.2831f)*(-.0022f*L)*sst(.0f,.14f,aw*(1/L));
  o.h=z-sup;vf ot=vmax(aw-an,vmax(-u,u-L));ot=vmax(ot,nt*.12f*L-.02f*L-0.f*aw-(1.f-nt)*9.f);
  if(h.come>0){vf ner=vmax(sst(.16f,.05f,vabs(fr))*.8f,sst(.045f,.015f,aw*(1/L)));vf g=fbm(u*(5.5f/L)+3.f+h.id,w*(5.5f/L)+9.f,3);vf ag=(F(h.come*1.25f)-g-ner*.34f+.0f)*(.35f*L);ot=vmax(ot,ag*.5f);}
  o.d=smax(ot*.70f,vabs(o.h)-gro,.03f)*.70f;o.u=u;o.w=w;o.ot=ot;o.an=an;return o;}
static Mat matHoja(V3 p,V3 n,V3 rd,const Hj&h,vf mice){HR r=hojaD(p,h,.03f);float L=h.L;vf aw=vabs(r.w),fa=(r.u-aw*(1.05f-.45f*aw/vmax(r.an,.05f*L)))*(8.f/L),fr=fa-vround(fa);vf ven=vexp(-fr*fr*90.f)*sst(1.f,.5f,aw/vmax(r.an,.01f))*.55f+vexp(-aw*aw*(2600.f/(L*L)));vf red=noise(r.u*(38.f/L),r.w*(38.f/L));
  if(h.seca){V3 c=mix(rgb(.115f,.052f,.022f),rgb(.34f,.185f,.085f),fbm(r.u*(6.f/L)+h.id,r.w*(6.f/L),4));c=mixc(c,rgb(.40f,.26f,.14f),ven*.5f);c=c*(.75f+.4f*red);c=mixc(c,rgb(.80f,.77f,.52f),mice);return mate(c,.75f,.035f,.22f);}
  V3 g=mix(rgb(.022f,.105f,.014f),rgb(.060f,.215f,.030f),fbm(r.u*(3.f/L)+h.id*3.f,r.w*(3.f/L),3)*.9f+red*.15f);vf s=fbm(fa*1.7f+h.id*11.f,aw*(1.6f/L)+(r.w>0.f?F(5.f):F(1.f))+h.id*3.f,4);vf cre=sst(.56f,.68f,s*.62f+.40f*fbm(r.u*(9.f/L)+h.id*5.f,r.w*(9.f/L),3)+(.05f*std::fmod(h.id,3.f)-.06f));g=mixc(g,mix(rgb(.42f,.50f,.10f),rgb(.68f,.68f,.30f),red),cre*.9f);g=mixc(g,rgb(.20f,.36f,.09f),ven*.5f);vf env=r.h*0.f+(dot(n,v(h.n))<0.f?F(1):F(0));g=mixc(g,rgb(.13f,.25f,.07f),env*.6f);Mat M=mate(g,.32f,.05f,.45f);M.rug=.30f+.12f*red+env*.25f;(void)rd;return M;}
