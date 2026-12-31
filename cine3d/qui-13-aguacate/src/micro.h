#pragma once
#include "mesa.h"
#include "moles13.h"
// ---- superficie real de la enzima (rot/ppo): distancia con signo en Å
struct Vol{Tex t;float L=70;void lee(const char*a,const char*b,float l){L=l;t.lee(a,96,9216);Tex q;q.lee(b,96,9216);for(size_t i=0;i<t.d.size();i++)t.d[i]=((t.d[i]*65280+q.d[i]*255)-32768.f)*(12.f/32767.f);}
  NOI vf en(V3 q)const{const float h=L/96;V3 a=v3(clamp(q.x/h+47.5f,0,94.99f),clamp(q.y/h+47.5f,0,94.99f),clamp(q.z/h+47.5f,0,94.99f));vf iz=vfloor(a.z),fz=a.z-iz,ix=vfloor(a.x),iy=vfloor(a.y),fx=a.x-ix,fy=a.y-iy;vi i=(toi(iz)*96+toi(iy))*96+toi(ix);auto G=[&](vi j){return recoge(t.d.data(),j);};auto S=[&](vi k){return mix(mix(G(k),G(k+1),fx),mix(G(k+96),G(k+97),fx),fy);};vf d=mix(S(i),S(i+9216),fz);V3 o=v3(vmax(vabs(q.x)-L/2+.7f,0.f),vmax(vabs(q.y)-L/2+.7f,0.f),vmax(vabs(q.z)-L/2+.7f,0.f));return d+len(o);}};
static Vol VP;
struct Pose{f3 c{0,0,0};float s=.05f;float y=0,x=0,z=0;f3 a(f3 q)const{return c+gz(gx(gy(q*s,y),x),z);}V3 l(V3 p)const{V3 q=p-v(c);if(z!=0)q=rz(q,-z);if(x!=0)q=rx(q,-x);if(y!=0)q=ry(q,-y);return q*(1/s);}};
static const f3 CUM=(CU0+CU1)*.5f;
struct Pf_:Pose{float ox=0,ca=0;}; // polifenol: ox 0→1 quinona, ca 0→1 café
struct Enc:Base{std::vector<Pose> en;std::vector<Pf_> mo;struct W{f3 p[40];};std::vector<W> w;std::vector<int> une;float corte=-60,hue=0,bri=0;V3 A=rgb(.006f,.020f,.008f),Bf=rgb(.045f,.115f,.030f);
  Enc(){luz.L={-.55f,.70f,-.75f};luz.c={2.7f,2.6f,2.4f};luz.cielo={.30f,.34f,.36f};luz.suelo={.10f,.12f,.07f};luz.cL={.6f,.35f,.7f};luz.contra={.7f,.8f,.45f};luz.lsom=4.f;luz.pen=6;luz.grosor=.2f;cerca=.3f;lejos=40;eps=.012f;paso=.85f;pasos=160;psom=18;luz.niebla=.018f;}
  void arma(){w.resize(mo.size());for(size_t i=0;i<mo.size();i++)for(int k=0;k<NEPI;k++)w[i].p[k]=mo[i].a(EPI[k].p);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.10f)*(r.y-.10f)*1.4f));return mix(A,Bf,sat(c*.95f+n*.4f-.16f));} V3 reflejo(V3 r)const{return fondo(r)*1.7f+rgb(.24f,.25f,.22f)*sst(.2f,.8f,r.y);}
  // 0 enzima · 1 C · 2 H · 3 O · 4 varilla · 5 cobre · 6 C de histidina · 7 N · 8 varilla de histidina · 9 unión
  NOI vf dd(V3 p,vf&id,vf&qu)const{vf d=F(8);id=F(-1);qu=F(0);for(size_t i=0;i<en.size();i++){V3 q=en[i].l(p);vf b=len(q)-38.f;vf x=b;if(any(b<6.f)){x=VP.en(q);if(i==0&&corte>-55){V3 r=q-v(CUM);x=smax(x,corte-q.z,.5f);x=smax(x,-(len(v3(r.x*.72f,r.y*.8f,r.z))-7.0f*hue),1.f);}x=b>6.f?b:x;}cual(d,id,x*en[i].s*.84f,0);}
    if(corte>-55){const Pose&e=en[0];V3 q=e.l(p)-v(CUM);vf b=len(q)-14.f;vf dl=F(99),il=F(0);if(any(b<4.f)){V3 g=e.l(p);cual(dl,il,len(g-v(CU0))-1.45f,5);cual(dl,il,len(g-v(CU1))-1.45f,5);for(int i=0;i<NHIS;i++)cual(dl,il,len(g-v(HIS[i].p))-.42f,6+HIS[i].e);for(int i=0;i<NHIB;i++)cual(dl,il,cap(g,HIS[HIB[i][0]].p,HIS[HIB[i][1]].p,.24f),8);}else dl=vmax(b,F(3.f));dl=dl*e.s*.9f;vi m=dl<d;id=m?il:id;d=vmin(d,dl);}
    static const float R[4]={.62f,.40f,.66f,.40f};for(size_t i=0;i<mo.size();i++){const Pf_&e=mo[i];vf bo=len(p-v(e.c))-REPI*e.s;if(!any(bo<d))continue;if(!any(bo<.09f)){d=vmin(d,bo);continue;}vf d0=d;for(int k=0;k<NEPI;k++){float r=R[EPI[k].e];if(EPI[k].e==3)r*=1-e.ox;if(r<.02f)continue;cual(d,id,len(p-v(w[i].p[k]))-r*e.s,EPI[k].e==0?1:EPI[k].e==2?3:2);}for(int k=0;k<NEPB;k++){if((EPI[EPB[k][0]].e==3||EPI[EPB[k][1]].e==3)&&e.ox>.5f)continue;cual(d,id,cap(p,w[i].p[EPB[k][0]],w[i].p[EPB[k][1]],.22f*e.s),4);}qu=d<d0?F((float)i):qu;}
    for(size_t i=0;i+1<une.size();i+=2){const Pf_&a=mo[une[i]],&b=mo[une[i+1]];vf bo=len(p-v((a.c+b.c)*.5f))-lg(a.c-b.c)*.55f-.1f;if(!any(bo<d))continue;if(!any(bo<.09f)){d=vmin(d,bo);continue;}vf d0=d;cual(d,id,cap(p,a.c,b.c,.34f*a.s),9);qu=d<d0?F((float)une[i]):qu;}
    return d;}
  vf d(V3 p)const{vf i,q;return dd(p,i,q);} vf df(V3 p)const{return d(p);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id,qu;dd(p,id,qu);vf nv=sat(-dot(n,rd));Mat m=mate(rgb(.3f,.3f,.3f));
    {V3 q=en.empty()?p:en[0].l(p);vf no=gran(q*.12f+v3(2,1,0));vf hon=sst(26.f,9.f,len(q));V3 c=mix(rgb(.075f,.030f,.23f),rgb(.18f,.090f,.38f),no);c=c*(.45f+.55f*(1.f-hon*.6f));Mat w=mate(c,.36f,.055f,.35f);w.emi=bor(nv,2.f)*.45f+.02f;w.ce=rgb(.62f,.45f,1.f);
      if(corte>-55){vi ca=(q.z<corte+.35f)&(dot(n,rd)<-.6f);w.a=sel(ca,mix(rgb(.050f,.024f,.125f),rgb(.095f,.050f,.20f),noise3(q*.35f)),w.a);w.emi=ca?F(.02f):w.emi;}
      if(bri>0&&!en.empty()){V3 r=q-v(CUM);vf g=vexp(-dot(r,r)*(1/70.f))*bri;w.emi=w.emi+g*.9f;w.ce=mix(w.ce,rgb(1.5f,.75f,.20f),sat(g*2.f));}m=elige(id<.5f,w,m);}
    if(!mo.empty()){vf ox=F(0),ca=F(0);for(size_t i=0;i<mo.size();i++){vi k=(qu>i-.5f)&(qu<i+.5f);ox=k?F(mo[i].ox):ox;ca=k?F(mo[i].ca):ca;}
      V3 c=mix(rgb(.12f,.40f,.30f),rgb(.92f,.60f,.03f),ox);c=mix(c,rgb(.115f,.045f,.015f),ca);Mat C=mate(c,.30f,.055f,.2f);C.emi=bor(nv,2.2f)*.45f+.10f*ox*(1.f-ca);C.ce=mix(mix(rgb(.35f,1.f,.75f),rgb(1.f,.75f,.15f),ox),rgb(.85f,.42f,.14f),ca);m=elige(((id>.5f)&(id<1.5f))|(id>3.5f)&(id<4.5f)|(id>8.5f),C,m);
      m=elige((id>1.5f)&(id<2.5f),mate(mix(rgb(.74f,.77f,.78f),rgb(.30f,.18f,.10f),ca),.32f,.05f,.2f),m);m=elige((id>2.5f)&(id<3.5f),mate(mix(mix(rgb(.74f,.05f,.04f),rgb(.95f,.28f,.02f),ox),rgb(.24f,.045f,.015f),ca),.30f,.055f,.2f),m);}
    {Mat w=mate(rgb(.62f,.17f,.045f),.24f,.45f);w.emi=bor(nv,1.8f)*.40f+.03f;w.ce=rgb(1.5f,.55f,.16f);m=elige((id>4.5f)&(id<5.5f),w,m);m=elige((id>5.5f)&(id<6.5f),mate(rgb(.42f,.42f,.40f),.3f,.05f),m);m=elige((id>6.5f)&(id<7.5f),mate(rgb(.05f,.16f,.72f),.3f,.055f),m);m=elige((id>7.5f)&(id<8.5f),mate(rgb(.48f,.48f,.46f),.3f,.05f),m);}
    return m;}
};
// ---- CÉLULAS de la pulpa en corte (1 = 30 µm; una célula ≈ 60 µm). Dos bolsitas por célula: esquema
struct Cel:Base{static constexpr int NC=23;f3 c[NC];float ro=0;struct Bo{f3 p;float r;int k;};std::vector<Bo> b;
  Cel(){luz.L={-.55f,.55f,-.80f};luz.c={2.5f,2.45f,2.1f};luz.cielo={.32f,.38f,.30f};luz.suelo={.10f,.14f,.06f};luz.cL={.6f,.3f,.7f};luz.contra={.6f,.8f,.35f};luz.lsom=2.2f;luz.pen=6;luz.grosor=.25f;cerca=.5f;lejos=40;eps=.006f;paso=.8f;pasos=150;psom=18;luz.niebla=.008f;
    int k=0;for(int j=-3;j<=3;j++)for(int i=-1;i<=2;i++){if(k>=NC)break;float x=(i-.5f)*2.0f+((j&1)?1.0f:0)-.5f,y=j*1.74f;if(std::fabs(x)>3.8f)continue;c[k]={x+.42f*(azar(k,41)-.5f),y+.42f*(azar(k,42)-.5f),0};k++;}for(;k<NC;k++)c[k]={90.f+k*3,90,0};}
  void arma(){for(int i=0;i<NC;i++){if(c[i].x>50)continue;float g=azar(i,43)*6.28f;f3 d={std::cos(g)*.40f,std::sin(g)*.40f,0};float q=1-ss(.15f+.35f*azar(i,44),.35f+.45f*azar(i,44),ro);if(q>.02f){b.push_back({c[i]+d+f3{0,0,.34f},.36f*q,1});b.push_back({c[i]-d+f3{0,0,.36f},.30f*q,2});}for(int j=0;j<4;j++){float h=azar(i*7+j,45)*6.28f,r=.55f+.12f*azar(i*7+j,46);b.push_back({c[i]+f3{r*std::cos(h),r*std::sin(h),.62f},.085f+.07f*azar(i*7+j,47),3});}}}
  NOI vf pared(V3 p,vf&ce)const{V3 q=p;q.x=q.x+ro*.55f*(noise(p.x*.8f+3.f,p.y*.8f)-.5f)+.05f*vsin(p.y*3.f+p.x*2.f);q.y=q.y+ro*.55f*(noise(p.x*.8f+9.f,p.y*.8f+5.f)-.5f);vf a=F(1e4f),b_=F(1e4f);ce=F(0);for(int i=0;i<NC;i++){vf x=q.x-c[i].x,y=q.y-c[i].y;vf r=x*x+y*y;vi m=r<a;b_=m?a:vmin(b_,r);ce=m?F((float)i):ce;a=vmin(a,r);}return (vsqrt(b_)-vsqrt(a))*.5f;}
  NOI vf dd(V3 p,vf&id)const{vf ce;vf w=pared(p,ce);vf gr=.055f+.012f*noise(p.x*5.f,p.y*5.f);vf z=vabs(p.z-.55f)-.55f-.05f*noise(p.x*2.f,p.y*2.f);vf d=smax(w-gr,z,.07f);if(ro>0){vf n=noise(p.x*1.15f+11.f,p.y*1.15f+4.f)*.7f+noise(p.x*3.1f,p.y*3.1f)*.3f;d=smax(d,(ro*.52f-n)*.55f,.06f);}id=F(0);vf f=.98f-p.z-.05f*gran(p*2.f);cual(d,id,f*.9f,4);
    for(auto&x:b)cual(d,id,len(p-v(x.p))-x.r*(1.f+.0f),x.k);return d*.86f;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  V3 fondo(V3)const{return rgb(.02f,.05f,.012f);} V3 reflejo(V3 r)const{return mix(rgb(.06f,.10f,.03f),rgb(.5f,.55f,.45f),sst(.0f,.7f,r.y));}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf no=gran(p*4.f);Mat m=mate(mix(rgb(.26f,.44f,.07f),rgb(.52f,.66f,.20f),no),.36f,.05f,.6f);m.emi=bor(nv,2.f)*.22f;m.ce=rgb(.75f,1.f,.35f);
    Mat f=mate(mix(rgb(.075f,.19f,.024f),rgb(.17f,.31f,.045f),gran(p*2.f)),.5f,.045f,.3f);f.a=mixc(f.a,rgb(.17f,.085f,.028f),F(ro)*sst(.40f,.75f,gran(p*1.1f+v3(5,0,0)))*.0f);m=elige(id>3.5f,f,m);
    Mat a=mate(rgb(.05f,.42f,.36f),.20f,.06f,.5f);a.emi=bor(nv,1.6f)*.7f+.05f;a.ce=rgb(.35f,1.2f,.95f);m=elige((id>.5f)&(id<1.5f),a,m);Mat e=mate(rgb(.36f,.18f,.68f),.20f,.06f,.5f);e.emi=bor(nv,1.6f)*.7f+.05f;e.ce=rgb(.75f,.5f,1.4f);m=elige((id>1.5f)&(id<2.5f),e,m);
    Mat o=mate(rgb(.52f,.66f,.30f),.14f,.06f,.6f);o.emi=bor(nv,2.f)*.3f;o.ce=rgb(.8f,1.f,.55f);return elige((id>2.5f)&(id<3.5f),o,m);}
};
// ---- ESTUDIO de 1975: tres variedades, tubo con la enzima que tenía cada una y reloj
static Tex NOM;
struct Est:Base{std::vector<Ag> a;float lle[3]={0,0,0};float ho=0;static constexpr float ZF[3]={2.75f,0.f,-2.75f},XT=1.42f;
  Est(){luz.L={-.50f,.85f,-.15f};luz.c={2.4f,2.35f,2.25f};luz.cielo={.42f,.46f,.50f};luz.suelo={.16f,.16f,.15f};luz.cL={.6f,.3f,.7f};luz.contra={.35f,.38f,.42f};luz.lsom=3.f;luz.pen=8;luz.grosor=.18f;cerca=.5f;lejos=40;eps=.0028f;paso=.9f;pasos=160;psom=26;hayVidrio=true;}
  V3 reloj(V3 p)const{return rx(p-v3(.35f,1.05f,4.95f),.35f);}
  NOI vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,6.9f-p.z,1);vf j;for(size_t i=0;i<a.size();i++){vf x=agD(p,a[i],j);id=x<d?j+40.f+(float)i*2.f:id;d=vmin(d,x);}
    for(int i=0;i<3;i++){V3 q=p-v3(XT,0,ZF[i]);cual(d,id,smax(caja(q-v3(0,.16f,0),.36f,.16f,.32f,.04f),-(vsqrt(q.x*q.x+q.z*q.z)-.21f),.01f),2);float y=.10f+1.35f*lle[i];if(lle[i]>.01f)cual(d,id,smax(vsqrt(q.x*q.x+q.z*q.z)-.165f,vmax(q.y-y,.05f-q.y),.03f),3);
      V3 t=rx(p-v3(-.42f,.20f,ZF[i]-1.06f),-1.02f);cual(d,id,caja(t,.92f,.29f,.018f,.012f),4);}
    {V3 q=reloj(p);cual(d,id,disco(yz(q),1.0f,.12f,.05f),5);cual(d,id,vmax(disco(yz(q-v3(0,0,-.10f)),.90f,.05f,.01f),F(-1)),6);auto man=[&](float g,float l,float w){f3 e={l*std::sin(g),l*std::cos(g),-.19f};return cap(q,{0,0,-.19f},e,w);};cual(d,id,man(ho*2*PI,.72f,.030f),7);cual(d,id,man(ho*2*PI/12+1.0f,.46f,.042f),7);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{vf d=F(1e3f);for(int i=0;i<3;i++){V3 q=p-v3(XT,0,ZF[i]);vf r=vsqrt(q.x*q.x+q.z*q.z);d=vmin(d,smax(vabs(r-.20f)-.018f,vabs(q.y-.95f)-.85f,.01f));}return d;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;V3 rf=rd-n*(2.f*dot(n,rd));return c*rgb(.90f,.94f,.94f)*(.55f+.45f*nv)+reflejo(rf)*(fr*.7f+.05f)+rgb(1,1,1)*(sp*.5f);}
  V3 fondo(V3)const{return rgb(.3f,.33f,.35f);} V3 reflejo(V3 r)const{vf ve=sst(.5f,.4f,vabs(r.x+.3f))*sst(.5f,.6f,r.y);return mix(rgb(.25f,.25f,.24f),rgb(.55f,.6f,.65f),sst(-.2f,.5f,r.y))+rgb(1.8f,1.8f,1.7f)*ve;}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;Mat m=mate(rgb(.40f,.43f,.42f)*(.92f+.16f*noise3(p*31.f)),.30f,.05f);{vf X=p.x/1.2f,Y=p.y/1.2f;vf e=vmax(vabs(X-vfloor(X)-.5f),vabs(Y-vfloor(Y)-.5f));m=elige((id>.5f)&(id<1.5f),mate(mix(rgb(.42f,.50f,.48f),rgb(.22f,.25f,.24f),sst(.47f,.485f,e)),.2f,.05f),m);}
    m=elige((id>1.5f)&(id<2.5f),mate(madera(p*1.3f+v3(3,0,1))*F(1.8f),.5f,.04f),m);Mat li=mate(rgb(.46f,.24f,.72f),.15f,.05f,.5f);li.emi=F(.16f);li.ce=rgb(.55f,.32f,1.0f);m=elige((id>2.5f)&(id<3.5f),li,m);
    if(any((id>3.5f)&(id<4.5f))){V3 c=rgb(.78f,.76f,.70f);for(int i=0;i<3;i++){V3 t=rx(p-v3(-.42f,.20f,ZF[i]-1.06f),-1.02f);vi q=(vabs(t.x)<.90f)&(vabs(t.y)<.28f)&(vabs(t.z)<.1f);vf k=NOM.en(t.x/1.84f+.5f,(F(.5f)-t.y*(1/.58f)+(float)i)*(1/3.f));c=sel(q,mix(c,rgb(.03f,.05f,.04f),k),c);}m=elige((id>3.5f)&(id<4.5f),mate(c,.6f,.04f),m);}
    m=elige((id>4.5f)&(id<5.5f),mate(rgb(.05f,.10f,.13f),.25f,.055f),m);if(any((id>5.5f)&(id<6.5f))){V3 q=reloj(p);vf r=vsqrt(q.x*q.x+q.y*q.y),an=vatan2(q.x,q.y)*(12/(2*PI));vf e=vabs(an-vround(an))*r*.5236f;vf k=sst(.030f,.018f,e)*sst(.66f,.68f,r)*sst(.84f,.82f,r);m=elige((id>5.5f)&(id<6.5f),mate(mix(rgb(.80f,.78f,.72f),rgb(.03f,.03f,.03f),k),.35f,.045f),m);}m=elige((id>6.5f)&(id<7.5f),mate(rgb(.35f,.03f,.02f),.3f,.05f),m);
    for(size_t i=0;i<a.size();i++){float b=40+2*i;vi q=(id>b-.5f)&(id<b+1.5f);if(any(q))m=elige(q,agM(p,n,a[i],id-b),m);}return m;}
};
