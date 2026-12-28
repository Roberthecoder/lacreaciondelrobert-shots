#pragma once
#include "esc2.h"
// ================= 3. REBANADAS, PLATOS Y BRAZOS. 1 unidad = 10 cm
// Antebrazo y mano sobre la mesa, palma abajo. La mano apunta a -x; la muñeca en el origen, el codo hacia +x
struct Brazo{
  static vf d(V3 p,vf&una,float se=0){V3 q=v3(p.x,p.y-.36f,p.z);vf a=cono(q,{-.05f,-.02f,0},{1.25f,.10f,.02f},.265f,.40f);V3 e=v3(q.x,q.y*1.22f,q.z);a=cono(e,{-.05f,-.03f,0},{1.25f,.12f,.03f},.275f,.43f);a=smin(a,cono(e,{1.25f,.12f,.03f},{3.4f,.30f,.0f},.43f,.47f),.25f);
    vf ma=caja(rz(q-v3(-.48f,-.05f,.0f),-.10f),.44f,.125f,.385f,.12f);a=smin(a,ma,.22f);una=F(9);
    static const float fz[4]={-.285f,-.095f,.095f,.275f},L[4]={.78f,.90f,.84f,.66f},ab[4]={-.20f,-.05f,.07f,.24f};
    for(int i=0;i<4;i++){f3 n={-.86f+.05f*std::fabs(i-1.2f),.035f,fz[i]};float l=L[i],c=std::cos(ab[i]+se*.05f),s=std::sin(ab[i]+se*.05f);auto P=[&](float u,float h){return f3{n.x-u*l*c,n.y+h,n.z+u*l*s};};f3 k1=P(.46f,.025f),k2=P(.76f,-.080f),k3=P(1.0f,-.175f);float r=i==3?.078f:.092f;vf f=smin(cono(q,n,k1,r*1.13f,r),smin(cono(q,k1,k2,r,r*.90f),cono(q,k2,k3,r*.90f,r*.78f),.03f),.03f);f=smin(f,len(q-v(n+f3{.02f,.020f,0}))-r*1.12f,.05f);a=smin(a,f,.045f);
      f3 u0=mx(k2,k3,.62f)+f3{0,.045f,0};V3 w=q-v(u0);vf x=w.x*c-w.z*s,z=w.z*c+w.x*s;vf y=w.y-x*.42f;vf un=elip(v3(x,y,z),.115f,.040f,.066f);una=vmin(una,un);}
    f3 p0={-.22f,-.06f,-.30f},p1={-.56f,-.06f,-.60f},p2={-.85f,-.13f,-.72f};vf pu=smin(cono(q,p0,p1,.135f,.105f),cono(q,p1,p2,.105f,.080f),.04f);a=smin(a,pu,.12f);{f3 u0=mx(p1,p2,.80f)+f3{0,.066f,0};V3 w=ry(q-v(u0),-.39f);vf un=elip(v3(w.x,w.y-w.x*.2f,w.z),.120f,.032f,.075f);una=vmin(una,un);}
    // tendones y nudillos
    vf te=F(0);for(int i=0;i<4;i++)te=te+vexp(-(q.z-fz[i]*(.55f+q.x*-.5f))*(q.z-fz[i]*(.55f+q.x*-.5f))*900.f);a=a-te*.010f*sst(-.86f,-.70f,q.x)*sst(-.15f,-.35f,q.x)*(q.y>0.f?F(1):F(0));a=vmin(a,una);return a*.86f;}
};
static Rayas brazos(){Rayas R;auto A=[&](float x0,float y0,float x1,float y1,float c,float t,float w){R.r.push_back({x0,y0,x1,y1,c,t,w});};A(.10f,-.24f,.95f,.05f,.05f,0,.045f);A(.45f,-.33f,1.45f,-.06f,-.05f,.12f,.048f);A(.25f,.05f,1.05f,.27f,.05f,.24f,.038f);A(1.0f,.02f,1.95f,.26f,.06f,.36f,.046f);A(1.55f,-.34f,2.35f,-.05f,-.05f,.48f,.044f);A(-.70f,-.12f,-.25f,.06f,.06f,.60f,.030f);A(1.9f,.05f,2.7f,.30f,.05f,.70f,.040f);return R;}
static const Rayas RB=brazos();
struct Per{f3 b;float yaw,esp;float tono,sana;f3 pl;float R;float se;}; // brazo (muñeca), giro, espejo, tono de piel, rayas 0..1, plato
struct Mesa:Base{ std::vector<Per> g; Rebs R; int tipo=0; f3 sol{0,0,0}; // tipo 0 mesa sobria, 1 mantel de comida
  Mesa(){luz.L={-.55f,.80f,.30f};luz.c={2.6f,2.3f,1.95f};luz.cielo={.20f,.22f,.27f};luz.suelo={.09f,.07f,.055f};luz.cL={.6f,.4f,.7f};luz.contra={.4f,.36f,.3f};luz.lsom=2.6f;luz.pen=7;luz.grosor=.14f;cerca=1.f;lejos=40;eps=.0022f;paso=.88f;pasos=150;}
  static V3 lb(V3 p,const Per&a){V3 q=ry(p-v(a.b),a.yaw);return v3(q.x,q.y,q.z*a.esp);}
  struct O{vf d,k,un;};
  O todo(V3 p,float pad)const{O o;o.d=p.y;o.k=F(0);o.un=F(9);for(size_t i=0;i<g.size();i++){auto&a=g[i];V3 q=lb(p,a);vf bo=vmax(vmax(vabs(q.x-.85f)-2.75f,vabs(q.z)-1.0f),q.y-.95f);if(any(bo<pad)){vf u;vf x=Brazo::d(q,u,a.se);x=bo<pad?vmax(x,bo):bo;vi m=x<o.d;o.d=m?x:o.d;o.k=m?F(1.f+i):o.k;o.un=m?u:o.un;}else o.d=vmin(o.d,vmax(bo,pad));V3 w=p-v(a.pl);vf bp=vmax(vsqrt(w.x*w.x+w.z*w.z)-a.R,w.y-.4f);if(any(bp<pad)){vf x=platoDi(w,a.R);x=bp<pad?x:bp;vi m=x<o.d;o.d=m?x:o.d;o.k=m?F(11.f+i):o.k;}else o.d=vmin(o.d,vmax(bp,pad));}
    vf al=p.y-.75f;if(any(al<pad)){vf k;vf x=R.d(p,k,pad*2);vi m=x<o.d;o.d=m?x:o.d;o.k=m?21.f+k:o.k;}return o;}
  vf d(V3 p)const{return todo(p,.14f).d;} vf ds(V3 p)const{return todo(p,.6f).d;}
  vf df(V3 p)const{O o=todo(p,.14f);vf x=F(0);for(size_t i=0;i<g.size();i++){vi m=(o.k>i+.5f)&(o.k<i+1.5f);if(!any(m))continue;V3 q=lb(p,g[i]);vf rel;RB.en(q.x,q.z,g[i].sana>0?1.f:0.f,1.f,rel);vf po=noise3(q*34.f)*.0022f+noise3(v3(q.x*60.f,q.y*20.f,q.z*20.f))*.0012f;vf nud=vabs(vsin(q.x*75.f))*sst(.05f,.0f,vabs(q.x+1.24f))*.004f;x=m?(q.y>.25f?rel*g[i].sana*.0075f:F(0))+po-nud:x;}if(tipo==1)x=o.k<.5f?vsin(p.x*70.f)*vsin(p.z*70.f)*.0025f:x;return o.d-x;}
  Mat mat(V3 p,V3 n,V3)const{O o=todo(p,.14f);V3 cm=madera(p.z*.42f+2.f,p.x*.5f,rgb(.080f,.045f,.028f),rgb(.185f,.110f,.066f));vf ju=vabs(fract(p.z/2.6f+.5f)-.5f);cm=cm*(.35f+.65f*sst(.002f,.010f,ju));Mat m=mate(cm,.46f,.045f);
    if(tipo==1){vf ta=sst(.40f,.43f,vabs(fract(p.x*.55f)-.5f))+sst(.40f,.43f,vabs(fract(p.z*.55f)-.5f));V3 ct=mixc(rgb(.42f,.40f,.35f),rgb(.12f,.21f,.20f),ta*.45f)*(.92f+.10f*noise(p.x*40.f,p.z*40.f));m=mate(ct,.85f,.03f,.05f);}
    for(size_t i=0;i<g.size();i++){vi e=(o.k>i+.5f)&(o.k<i+1.5f);if(any(e)){V3 q=lb(p,g[i]);vf rel;vf mk=RB.en(q.x,q.z,g[i].sana>0?1.f:0.f,1.f,rel)*(q.y>.18f?F(1):F(0))*g[i].sana;V3 c=pielc(q,5.f,g[i].tono);vf nu=sst(.10f,.02f,vabs(q.x+.86f))*.25f+sst(.09f,.02f,vabs(q.x+1.24f))*.22f;c=mixc(c,c*v3(.95f,.68f,.60f),nu*(q.y>.3f?F(1):F(0)));c=mixc(c,rgb(.43f,.070f,.052f),mk*.88f);c=sel(o.un<.004f,mix(c,rgb(.62f,.40f,.31f),F(.55f)),c);Mat P=mate(c,.44f,.035f,.40f);P.rug=o.un<.004f?F(.22f):F(.44f);m=elige(e,P,m);}
      vi f=(o.k>i+10.5f)&(o.k<i+11.5f);if(any(f))m=elige(f,platoM(p-v(g[i].pl),g[i].R),m);}
    vi s=o.k>20.5f;if(any(s))m=elige(s,R.mat(p,o.k-21.f),m);return m;}
  V3 fondo(V3 r)const{return rgb(.02f,.018f,.016f);}
  void sirve(int i,int n,float e,int sem){for(int j=0;j<n;j++){float a=j*2.39996f+sem,ra=g[i].R*.62f*std::sqrt((j+.35f)/std::max(n,3));R.r.push_back({{g[i].pl.x+ra*std::cos(a),.13f+.055f*(j/4)+.012f*j,g[i].pl.z+ra*std::sin(a)},a*1.7f+sem,(azar(j,sem)-.5f)*.35f,e,(float)(1+sem*3+j)*1.37f});}}
};
// ================= 4. SARTÉN. 1 unidad = 3 cm
struct Sarten:Base{ Rebs R; float cal=0;
  Sarten(){luz.L={-.50f,.85f,.35f};luz.c={2.15f,1.95f,1.65f};luz.cielo={.18f,.20f,.24f};luz.suelo={.10f,.07f,.05f};luz.cL={.5f,.4f,.8f};luz.contra={.6f,.55f,.45f};luz.lsom=3.f;luz.pen=7;luz.grosor=.20f;cerca=.8f;lejos=40;eps=.0035f;paso=.86f;pasos=170;R.gr=.15f;
    static const float P[9][4]={{-1.55f,-1.75f,.4f,1.f},{1.15f,-1.95f,2.0f,.98f},{-.25f,-.05f,3.6f,1.06f},{2.55f,-.15f,5.0f,.95f},{-2.75f,.35f,1.2f,.96f},{1.30f,1.75f,.2f,1.03f},{-1.25f,2.05f,2.7f,1.f},{-.1f,-3.35f,4.3f,.9f},{.15f,3.65f,5.8f,.92f}};for(int i=0;i<9;i++)R.r.push_back({{P[i][0],.34f,P[i][1]},P[i][2],(azar(i,4)-.5f)*.14f,P[i][3],i*1.71f+.9f});}
  static vf pan(V3 p){vf r=vsqrt(p.x*p.x+p.z*p.z);vf y=p.y;vf par=4.75f+y*.28f;vf fu=vmax(r-4.95f,vabs(y+.05f)-.09f);vf bo=vmax(vabs(r-par)-.10f,vmax(-y-.05f,y-1.35f));vf d=smin(fu,bo,.35f);V3 m=rz(ry(p-v3(3.3f,1.2f,-3.9f),-.87f),.10f);vf ma=caja(m-v3(4.0f,.1f,0),4.0f,.16f,.42f,.14f);return smin(d,ma,.2f)*.8f;}
  struct O{vf d,k;};O todo(V3 p,float pad)const{O o;o.d=p.y+.75f;o.k=F(0);vf a=pan(p);vi m=a<o.d;o.d=m?a:o.d;o.k=m?F(1):o.k;vf te=p.y-10.6f;if(!any(te<.3f))o.d=vmin(o.d,te);else{vf k;vf x=R.d(p,k,pad);vi e=x<o.d;o.d=e?x:o.d;o.k=e?10.f+k:o.k;}return o;}
  vf d(V3 p)const{return todo(p,.14f).d;} vf ds(V3 p)const{return todo(p,.7f).d;}
  vf aceite(V3 p)const{return sst(.375f,.40f,fbm(p.x*.55f+4.f,p.z*.55f+T*.03f,3));}
  vf df(V3 p)const{O o=todo(p,.14f);vf x=F(0);vf ac=aceite(p);vf bu=F(0);for(int k=0;k<2;k++){float S=k?6.5f:3.6f;vf bx=p.x*S+k*.37f,bz=p.z*S;vf ix=vfloor(bx),iz=vfloor(bz);vi h=hashi(toi(ix)+k*71,toi(iz)+5);vf a=h2f(h),b=h2f(h*5+7),fa=fract(h2f(h*11+3)+T*(k?1.7f:1.1f));vf dx=bx-ix-.35f-.3f*a,dz=bz-iz-.35f-.3f*b;vf r=.30f*vsin(fa*3.14159f)*(a>.45f?F(1):F(0));bu=vmax(bu,vsqrt(vmax(r*r-dx*dx-dz*dz,0.f))*(1/S));}vf cu=vabs(vsin(p.x*0.f+vsqrt(p.x*p.x+p.z*p.z)*22.f))*.0025f;x=o.k<.5f?F(0):(o.k<9.f?mix(cu+noise(p.x*30.f,p.z*30.f)*.003f,ac*.030f+bu*.75f*cal,ac):noise3(p*16.f)*.010f);return o.d-x;}
  Mat mat(V3 p,V3 n,V3)const{O o=todo(p,.14f);vf ac=aceite(p)*(p.y<.12f?F(1):F(0));Mat m=mate(madera(p.x*.20f,p.z*.25f,rgb(.050f,.034f,.026f),rgb(.115f,.075f,.050f)),.5f,.04f);Mat P=mate(rgb(.026f,.025f,.026f)*(.8f+.5f*noise(p.x*9.f,p.z*9.f)),.40f,.10f);P.rug=mix(F(.42f),F(.10f),ac);P.esp=mix(F(.09f),F(.06f),ac);P.a=mixc(P.a,rgb(.120f,.062f,.012f),ac*.75f);m=elige(o.k>.5f,P,m);vi e=o.k>9.f;if(any(e))m=elige(e,R.mat(p,o.k-10.f),m);return m;}
  V3 fondo(V3 r)const{return rgb(.02f,.018f,.016f);}
  V3 reflejo(V3 r)const{vf ve=sst(.75f,.45f,vabs(vatan2(r.x,r.z)+.95f))*sst(.35f,.5f,r.y)*sst(.98f,.90f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(3.0f,2.8f,2.4f)*ve;}
};
static void vapor(Buf&B,const Cam&c,float t,float k,f3 cen,float ra,float alto,int n=26){if(k<=0)return;for(int i=0;i<n;i++){float vi_=.30f+.18f*azar(i,3),u=std::fmod(t*vi_+azar(i,1),1.f);float an=azar(i,2)*6.28f,r=ra*std::sqrt(azar(i,4));f3 p=cen+f3{r*std::cos(an)+std::sin(t*.8f+i+u*4)*.25f*u*ra*.5f,u*alto,r*std::sin(an)};float x,y,z;if(!proy(c,p,x,y,z))continue;float s=ra*(.16f+.42f*u)/z/c.tv*HT*.5f;float a=k*std::sin(PI*u)*.022f;mancha(B,x,y,s,f3{1.f,.97f,.92f}*a,z*.9f);}}
