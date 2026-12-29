#pragma once
#include "nucleo.h"
#define NOI __attribute__((noinline))
static thread_local bool SB=false; // sombra: distancias exactas, sin esferas de aproximación
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf bor(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);}
static inline vf gran(V3 p,float f){vf a=noise3(p*f),b=noise3(p*(f*2.3f)),c=noise3(p*(f*4.7f));return sst(.22f,.80f,a*.34f+b*.38f+c*.28f);}
static inline void cual(vf&d,vf&id,vf x,float k){id=x<d?F(k):id;d=vmin(d,x);}
// metal: reflejo teñido por su propio color
template<class E> static inline void metal(const E&e,Mat&m,V3 n,V3 rd,f3 f0,float k){V3 rf=rd-n*(2.f*dot(n,rd));vf nv=sat(-dot(n,rd));m.ce=e.reflejo(rf)*mix(v(f0),v3(1,1,1),bor(nv,5.f));m.emi=F(k);}
static inline vf disco(V3 q,float R,float h,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-(R-r),y=vabs(q.y)-(h-r);vf X=vmax(x,0.f),Y=vmax(y,0.f);return vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-r;}
static inline vf aro(V3 q,float R,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-R;return vsqrt(x*x+q.y*q.y)-r;}
static NOI V3 madera(V3 p){vf tb=vfloor(p.x/1.35f+.5f);vf gx=p.x*9.f+fbm(p.x*2.2f+tb*7.f,p.z*.55f,4)*7.f;vf ve=fbm(gx,p.z*.9f+tb*3.f,4),fi=noise(p.x*90.f,p.z*3.5f);V3 c=mix(rgb(.120f,.056f,.027f),rgb(.34f,.185f,.090f),ve*.85f+fi*.22f);vf nu=noise(p.x*1.7f+tb*5.f,p.z*.8f);c=c*(1.f-.45f*sst(.80f,.92f,nu));vf ju=vabs(p.x/1.35f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);return c*(.22f+.78f*sst(.003f,.014f,ju));}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
static void barra(const Cam&c,float largo,float a){BARpx=largo/c.foco/c.tv*HT*.5f;BARa=a;}
// ================= BIZNAGA DE DULCE, Echinocactus platyacanthus (fotos iNaturalist 119765723, 24822965, 28274789, 42180282): barril de muchas costillas,
// espinas gruesas oscuras, corona ancha de lana amarillenta con flores amarillas. Radio 1, alto ≈ 1.95
struct Bz{f3 c{0,0,0};float s=1,gy=0,rz_=0,rx_=0;float fl=0,mu=0,raiz=0,N=30;bool esp=true;float ef=1;int corte=0;/* 1 = queda z>0, -1 = queda z<0 */};
static inline V3 locB(V3 p,const Bz&b){V3 q=p-v(b.c);if(b.rz_!=0)q=rz(q,-b.rz_);if(b.rx_!=0)q=rx(q,-b.rx_);q=q*(1/b.s);return q;}
static inline vf bzE(V3 q){V3 g=v3(q.x,(q.y-.95f)*(1.f/.98f),q.z);vf r2=g.x*g.x+g.z*g.z;vf y4=g.y*g.y;(void)y4;return vsqrt(r2+g.y*g.y)-1.f+.05f*sst(.45f,0.f,vsqrt(r2))*sst(.1f,.7f,g.y);}
struct BI{vf an,r,f,k,s,am;}; // costilla
static inline BI bzI(V3 q,const Bz&b){BI i;i.r=vsqrt(q.x*q.x+q.z*q.z)+1e-5f;i.an=vatan2(q.z,q.x)+b.gy+.045f*vsin(q.y*2.7f+1.f)+.02f*vsin(q.y*6.1f);vf u=i.an*(b.N/6.2831853f);i.k=vround(u);i.f=u-i.k;i.s=vatan2(i.r,q.y-.95f);i.am=(.105f+.05f*b.mu)*sst(.16f,.62f,i.r)*sst(-.10f,.30f,q.y);return i;}
static const f3 FLO[8]={{.24f,1.97f,-.14f},{-.02f,1.975f,-.27f},{-.26f,1.965f,-.10f},{.10f,2.00f,.06f},{.30f,1.95f,.14f},{-.12f,1.985f,.24f},{-.30f,1.95f,.20f},{.13f,1.96f,.32f}};
static NOI vf flor(V3 q,float R,float ab){vf r=vsqrt(q.x*q.x+q.z*q.z)+1e-5f,a=vatan2(q.z,q.x);vf d=F(9);for(int k=0;k<3;k++){float n=8.f,W=(1.f-.17f*k);vf pe=vabs(fract(a*(n/6.2831853f)+k*.5f)-.5f)*2.f;vf rr=R*W*(1.f-.26f*pe*pe);float cu=(.55f+.85f*k)*(2.0f-1.25f*ab)/R;vf h=q.y-r*r*cu-.006f*k+.012f*pe*r/R;vf x=vmax(r-rr,vabs(h)*.5f-.004f);d=vmin(d,x);}
  vf es=vmax(vsqrt(r*r+(q.y-R*.30f)*(q.y-R*.30f))-R*.30f+.010f*vsin(a*17.f)*vsin(q.y*160.f),-q.y);return vmin(d,es)*.7f;}
static NOI vf bzD(V3 p,const Bz&b,vf*id=nullptr){V3 q=locB(p,b);float Rb=b.raiz>0?1.75f:1.26f;vf bo=len(q-v3(0,b.raiz>0?.55f:.97f,0))-Rb;if(id)*id=F(1);if(!SB&&!any(bo<.6f))return bo*b.s;
  vf e=bzE(q);BI i=bzI(q,b);vf a=vabs(i.f)*2.f;vf pr=vsqrt(vmax(1.f-a*a,0.f))*.72f+(1.f-a)*.28f;vf d=(e+i.am*(1.f-pr))*.78f;d=smax(d,-q.y-.02f,.06f);vf I=F(1);
  if(b.esp&&!SB&&any(e<.30f)){const float DS=.118f;vf s=i.s*(1.f/DS);vf ks=vround(s);vf ls=(s-ks)*DS;vi h=hashi(toi(i.k)*7+31,toi(ks)*13+17);vf az=h2f(h),az2=h2f(h*5+7);vf w=i.f*(6.2831853f/b.N)*i.r;vf en=sst(.27f,.34f,i.r)*sst(.02f,.12f,q.y);vf vis=(i.s<2.55f)&(q.y>.05f)&(i.r>.25f)?F(0):F(.5f);V3 L=v3(w,ls,e);V3 A=v3(vabs(w),ls,e);
    float lc=.17f;vf ts=clamp(e*(1.f/lc),0.f,1.f);vf cx=w-(az-.5f)*.07f*ts,cy=ls+(.018f+.05f*(az2-.5f))*ts;vf c=vsqrt(cx*cx+cy*cy+vmax(e-lc*(.75f+.3f*az),0.f)*vmax(e-lc*(.75f+.3f*az),0.f))-(.0085f-.0062f*ts);
    vf l=cono(A,{0,0,-.005f},{.072f,.030f,.068f},.0066f,.0020f);vf up=cono(L,{0,0,-.005f},{.006f,-.075f,.080f},.0070f,.0022f);vf ar=len(v3(w*1.1f,ls*.8f,e+.004f))-.017f;vf sp=vmin(c,vmin(l,up));sp=sp+(1.f-b.ef)*.0062f;vf bx=(.5f-vabs(i.f))*(6.2831853f/b.N)*i.r,by=.5f*DS-vabs(ls);vf lim=vmax(vmin(bx,by),0.f)+.10f;sp=vmin(sp,lim)+vis+(1.f-en)*.05f;ar=ar+vis;vi ce=e<.30f;ar=ce?ar:F(9);sp=ce?sp:F(9);I=ar<d?F(3):I;d=vmin(d,ar);I=sp<d?F(2):I;d=vmin(d,sp*.85f);}
  // corona de lana
  if(any((q.y>1.6f)&(i.r<.6f))){vf m=noise3(q*26.f)*.6f+noise3(q*60.f)*.4f;vf la=smax(e-.030f-.050f*m*sst(.44f,.20f,i.r),i.r-.40f-.03f*m,.05f)*.7f;I=la<d?F(3.5f):I;d=vmin(d,la);if(b.fl>.02f)for(int k=0;k<8;k++){float o=ss(k*.05f,k*.05f+.6f,b.fl);if(o<.03f||(b.corte&&FLO[k].z*b.corte<.12f))continue;V3 g=q-v(FLO[k])+v3(0,.065f,0);vf bb=len(g)-.21f;if(!any(bb<.03f)){continue;}g=rz(rx(g,FLO[k].z*-.9f),FLO[k].x*.9f);vf fl=flor(g,.05f+.105f*o,o);fl=bb>.04f?vmax(bb,.03f):fl;I=fl<d?F(4):I;d=vmin(d,fl);}}
  if(b.raiz>0){for(int k=0;k<9;k++){float an=k*.70f+.3f,L=.55f+.45f*azar(k,5);f3 a={.35f*std::cos(an),.06f,.35f*std::sin(an)},m={(.35f+.5f*L)*std::cos(an+.2f),-.18f-.12f*azar(k,6),(.35f+.5f*L)*std::sin(an+.2f)},z={(.35f+.95f*L)*std::cos(an-.1f),-.30f-.35f*azar(k,7),(.35f+.95f*L)*std::sin(an-.1f)};vf r=smin(cono(q,a,m,.085f,.040f),cono(q,m,z,.040f,.010f),.03f);vf t=len(q-v(mx(a,m,.6f)))-(.10f+.07f*noise3(q*9.f+v3(k*3.f,0,0)));I=r<d?F(5):I;d=vmin(d,r);I=t<d?F(6):I;d=vmin(d,t*.7f);}
    vf bt=elip(q-v3(0,.02f,0),.62f,.30f,.62f)-.10f*noise3(q*6.f);I=bt*.7f<d?F(6):I;d=vmin(d,bt*.7f);}
  if(!SB)d=bo<.6f?d:bo;
  if(b.corte){vf pl=q.z*(-(float)b.corte);I=pl>d?F(7):I;d=vmax(d,pl);}
  if(id)*id=I;return d*b.s;}
// pulpa vista en el corte: piel verde, clorénquima, corteza que guarda agua, anillo de haces y médula
static NOI V3 pulpaC(V3 q,vf&hum){vf dep=-bzE(q);vf n=gran(q,9.f),n2=noise(q.x*5.f,q.y*5.f);V3 c=mix(rgb(.30f,.37f,.17f),rgb(.50f,.54f,.32f),n*.7f+n2*.4f);c=mixc(c,rgb(.20f,.33f,.075f),sst(.26f,.09f,dep+.03f*n2));c=mixc(c,rgb(.035f,.085f,.018f),sst(.10f,.035f,dep));vf dy=q.y-1.02f;vf es=vsqrt(q.x*q.x*1.9f+dy*dy*(q.y>1.02f?F(.60f):F(.035f)));vf an=vatan2(q.x,q.y-.55f);vf ani=vexp(-(es-.42f)*(es-.42f)*2600.f);vf pun=sst(.25f,.75f,noise(an*26.f,es*8.f));c=mixc(c,rgb(.40f,.27f,.07f),ani*(.35f+.65f*pun)*.8f);c=mixc(c,rgb(.62f,.62f,.42f),sst(.42f,.34f,es)*.6f);vf ra=vabs(fract(an*7.f+.06f*vsin(es*9.f))-.5f);vf ve=vexp(-ra*ra*900.f)*sst(.42f,.50f,es)*sst(.10f,.2f,dep);c=mixc(c,rgb(.24f,.27f,.08f),ve*.6f);hum=sst(.5f,.8f,noise(q.x*13.f,q.y*13.f));return c;}
static NOI Mat bzM(V3 p,V3 n,const Bz&b){vf id;bzD(p,b,&id);V3 q=locB(p,b);BI i=bzI(q,b);vf a=vabs(i.f)*2.f;vf nn=noise(i.k*3.7f,i.s*5.f),fi=noise3(q*38.f),m2=noise3(q*7.f);V3 c=mix(rgb(.060f,.120f,.030f),rgb(.165f,.250f,.068f),nn*.55f+m2*.5f);c=c*(.80f+.35f*fi);c=mixc(c,rgb(.030f,.062f,.022f),sst(.55f,1.f,a)*.75f);c=mixc(c,rgb(.24f,.22f,.12f),sst(.16f,.02f,a)*.75f);vf vj=sst(.50f,.05f,q.y+.25f*(m2-.5f));c=mixc(c,rgb(.26f,.19f,.10f)*(.6f+.7f*fi),vj*.85f);c=mixc(c,rgb(.23f,.17f,.085f)*(.55f+.8f*m2),F(b.mu)*(.65f+.35f*fi));
  Mat C=mate(c,.46f,.045f,.22f);vf h=fract(h2f(hashi(toi(i.k)*5+3,toi(vround(i.s*(1.f/.118f)))*11+1)));vf ob=bzE(q);V3 es=mix(rgb(.105f,.058f,.045f),rgb(.40f,.27f,.19f),h*.55f);es=mixc(es,rgb(.50f,.42f,.34f),sst(.09f,.0f,ob)*.45f);es=mixc(es,rgb(.30f,.24f,.17f),F(b.mu*.6f));Mat E=mate(es,.42f,.05f,.10f);Mat A=mate(rgb(.36f,.31f,.22f),.9f,.03f,.2f);
  Mat W=mate(mix(rgb(.36f,.24f,.09f),rgb(.74f,.58f,.30f),noise3(v3(q.x*70.f,q.y*22.f,q.z*70.f))*.75f+fi*.3f)*(1.f-.45f*b.mu),.95f,.02f,.45f);vf fr=vmin(len(q-v(FLO[0])),vmin(len(q-v(FLO[1])),vmin(len(q-v(FLO[2])),vmin(len(q-v(FLO[3])),vmin(len(q-v(FLO[4])),vmin(len(q-v(FLO[5])),vmin(len(q-v(FLO[6])),len(q-v(FLO[7])))))))));Mat Fl=mate(mix(rgb(.62f,.26f,.006f),rgb(.86f,.56f,.020f),sst(.03f,.13f,fr))*(.70f+.45f*noise3(q*45.f)),.5f,.04f,.38f);
  Mat R=mate(mix(rgb(.22f,.13f,.065f),rgb(.40f,.27f,.15f),fi),.85f,.03f,.1f);Mat Ti=mate(mix(rgb(.14f,.080f,.045f),rgb(.27f,.165f,.095f),fi),.95f,.02f);vf hu;V3 pu=pulpaC(q,hu);Mat P=mate(pu,.24f,.05f,.25f);P.rug=mix(F(.40f),F(.10f),hu);
  Mat m=elige(id<1.5f,C,elige(id<2.5f,E,elige(id<3.2f,A,elige(id<3.8f,W,Fl))));m=elige(id>4.5f,elige(id<5.5f,R,Ti),m);return elige(id>6.5f,P,m);}
