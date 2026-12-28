#pragma once
#include "hongo.h"
// Rebanadas (perfil en T) y plato
struct Re{f3 c;float yaw,til,e,se;};
struct Rebs{std::vector<Re> r;float gr=.13f; float coc=0;std::vector<float> cc; // grosor relativo, cocción 0..1
  static V3 loc(V3 p,const Re&a){V3 q=rx(ry(p-v(a.c),a.yaw),a.til);q=q*(1/a.e);return v3(q.x,q.z+.28f,q.y);} // acostada: el perfil queda en el piso
  static Shi sh(const Re&a){Shi S;S.se=a.se;S.ab=.80f+.2f*azar((int)(a.se*100),3);S.alto=.62f+.35f*azar((int)(a.se*100),5);return S;}
  vf uno(V3 p,const Re&a,V3&q)const{q=loc(p,a);Shi S=sh(a);vf id;vf com=(q.x*q.x+q.y*q.y)*.05f*(1.f+3.2f*coc);vf z=q.z-com+(noise(q.x*2.f+a.se*7.f,q.y*2.f)-.5f)*.10f*(1.f+1.8f*coc);vf d=S.d(v3(q.x,q.y,F(0)),id);return smax(d,vabs(z)-gr,.05f)*a.e*.9f;}
  vf d(V3 p,vf&k,float pad=.12f)const{vf m=F(9);k=F(-1);for(size_t i=0;i<r.size();i++){auto&a=r[i];vf bo=len(p-v(a.c))-1.55f*a.e;if(!any(bo<pad*a.e)){m=vmin(m,vmax(bo,pad*a.e));continue;}V3 q;vf x=uno(p,a,q);x=bo<pad*a.e?vmax(x,bo):bo;k=x<m?F((float)i):k;m=vmin(m,x);}return m;}
  Mat mat(V3 p,vf k)const{Mat M=mate(rgb(.6f,.5f,.4f));for(size_t i=0;i<r.size();i++){vi e=(k>i-.5f)&(k<i+.5f);if(!any(e))continue;auto&a=r[i];V3 q;vf dd=uno(p,a,q);(void)dd;Shi S=sh(a);V3 c=S.corte(v3(q.x,q.y,F(0)));float co=i<cc.size()?cc[i]:coc;vf n=fbm(q.x*3.f+a.se*5.f,q.y*3.f,4),n2=noise(q.x*9.f+a.se,q.y*9.f)*.6f+noise(q.x*23.f,q.y*23.f)*.4f;vf orilla=sst(.14f,.0f,-S.fuera(S.def(v3(q.x,q.y,F(0)))));vf t=sat(co*(.55f+1.1f*n)+orilla*co*.45f);V3 lum=c*v3(1.02f,.74f,.42f);V3 dor=mix(lum,c*v3(.52f,.27f,.105f)*(.75f+.5f*n2),sst(.22f,.95f,t)*.86f);dor=mixc(dor,rgb(.075f,.026f,.012f),sst(.72f,1.15f,t+(n2-.5f)*.8f)*.65f);c=mixc(c,dor,sst(.0f,.30f,t));
      Mat m=mate(c,.52f,.045f,.55f);m.rug=mix(F(mx(.50f,.46f,co)),F(.26f),sst(.52f,.66f,fbm(q.x*2.2f+a.se,q.y*2.2f,3))*F(std::min(1.f,co)));m.sss=F(mx(.55f,.22f,co));M=elige(e,m,M);}return M;}
};
static inline vf platoDi(V3 p,float R){vf r=vsqrt(p.x*p.x+p.z*p.z);vf y=p.y-.05f-sst(R*.58f,R,r)*R*.13f;return vmax(vabs(y)-.030f,r-R)*.75f-.012f;}
static inline Mat platoM(V3 p,float R){vf r=vsqrt(p.x*p.x+p.z*p.z);V3 c=mix(rgb(.50f,.49f,.46f),rgb(.58f,.57f,.54f),noise(p.x*7.f,p.z*7.f));c=mixc(c,rgb(.10f,.17f,.24f),sst(.93f,.95f,r/R)*sst(1.0f,.985f,r/R));return mate(c,.20f,.05f);}
