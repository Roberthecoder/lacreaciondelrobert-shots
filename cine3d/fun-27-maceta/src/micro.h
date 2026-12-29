#pragma once
#include "suelo.h"
#include "molec.h"
// ================= ESPORAS: 1 unidad = 1 µm. Elípticas a almendradas, lisas, pared gruesa y poro en la punta, 8–12 × 5–7 µm (Kuo 2016)
struct Es{f3 c,ej;float L=10,k=.62f;};
struct Esporas:Base{ std::vector<Es> e; float aire=0;
  Esporas(){luz.L={-.45f,.8f,-.45f};luz.c={2.2f,2.2f,2.15f};luz.cielo={.32f,.36f,.42f};luz.suelo={.10f,.10f,.12f};luz.cL={.5f,.4f,.8f};luz.contra={.6f,.65f,.75f};luz.lsom=14.f;luz.pen=6;luz.grosor=4.f;cerca=3.f;lejos=260;eps=.03f;paso=.85f;pasos=130;}
  vf dd(V3 p,vf&w,vf&ax)const{vf d=F(99);w=ax=F(0);for(auto&s:e){V3 q=p-v(s.c);vf bo=len(q)-s.L*.62f;if(!any(bo<3.f)){d=vmin(d,bo);continue;}vf a=(q.x*s.ej.x+q.y*s.ej.y+q.z*s.ej.z)*(1/s.L);vf r=vsqrt(vmax(dot(q,q)*(1/(s.L*s.L))-a*a,0.f));vf an=.5f*s.k*(1.f-.42f*a-.10f*a*a);vf k0=vsqrt(a*a*4.f+(r/an)*(r/an)),k1=vsqrt(a*a*16.f+(r/(an*an))*(r/(an*an)));vf x=k0*(k0-1.f)/vmax(k1,1e-4f);x=smax(x,-(vsqrt((a-.520f)*(a-.520f)+r*r)-.072f),.018f);x=x*s.L*.85f;w=x<d?r/an:w;ax=x<d?a:ax;d=vmin(d,x);}return d;}
  vf d(V3 p)const{vf a,b;return dd(p,a,b);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf w,a;dd(p,w,a);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*1.8f);vf li=vexp(-(nv-.42f)*(nv-.42f)*90.f);vf go=sst(.50f,.40f,vsqrt((a+.06f)*(a+.06f)*5.f+(1.f-nv)*(1.f-nv)*.8f));V3 c=mix(rgb(.17f,.18f,.18f),rgb(.40f,.40f,.36f),noise3(p*.55f)*.45f+go*.45f);c=c*(1.f-.75f*sst(.425f,.455f,a)*sst(.30f,.10f,w*0.f+(a<.40f?F(1):F(0))));Mat m=mate(c,.14f,.05f,.75f);m.emi=bo*.80f+.05f;m.emi=m.emi*(1.f-.7f*sst(.43f,.46f,a));m.ce=rgb(.92f,.95f,.95f);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+1.f,r.y*3.f,3);V3 os=mix(rgb(.010f,.014f,.022f),rgb(.055f,.070f,.090f),n);V3 c=os;if(aire>0){vf ve=sst(.52f,.10f,vabs(r.x+.16f))*sst(-.42f,.1f,r.y);V3 a=mix(rgb(.10f,.085f,.06f),rgb(.62f,.66f,.54f),ve);vf ho=sst(.02f,-.25f,r.y+.12f*vsin(r.x*7.f)+n*.2f);a=mix(a,rgb(.055f,.13f,.035f),ho*.8f);for(int i=0;i<12;i++){float bx=azar(i,1)*1.0f-.5f,by=azar(i,2)*1.3f-.55f,br=.035f+.06f*azar(i,3);vf d=vsqrt((r.x-bx)*(r.x-bx)+(r.y-by)*(r.y-by));a=a+rgb(.22f,.24f,.13f)*(sst(br,br*.75f,d)*(.15f+.5f*azar(i,4)));}c=mix(c,a,F(aire));}return c;}
};
// ================= MATRAZ con tapón esmerilado (foto original: Bartsch, tesis LMU, fig. 58: extracto amarillo en metanol, hongos ya descoloridos al fondo). 1 unidad = 1 cm
struct Matraz:Base{ std::vector<Hg> h; std::vector<HP> k; float am=0; static constexpr float NIV=4.6f;
  Matraz(){luz.L={-.55f,.75f,-.55f};luz.c={2.3f,2.25f,2.15f};luz.cielo={.34f,.38f,.44f};luz.suelo={.10f,.105f,.12f};luz.cL={.6f,.4f,.7f};luz.contra={.6f,.65f,.7f};luz.lsom=8.f;luz.pen=6;luz.grosor=.5f;cerca=2.f;lejos=90;eps=.005f;paso=.82f;pasos=190;hayVidrio=true;}
  void pon(){k.clear();for(auto&x:h)k.push_back(forma(x.s));}
  vf dd(V3 p,vf&id,vf&sb)const{id=F(0);sb=F(0);vf d=p.y;for(size_t i=0;i<h.size();i++){vf o=hongo(p,h[i],k[i]);sb=o<d?F((float)i):sb;id=o<d?F(1):id;d=vmin(d,o);}return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf df(V3 p)const{return d(p);}
  static vf perfil(vf y){vf c=5.0f-(y-.9f)*.52f;return vmin(vmax(c,1.55f),4.95f-vmax(.9f-y,0.f)*.55f);}
  vf vidrio(V3 p)const{vf r=vsqrt(p.x*p.x+p.z*p.z);vf bo=vmax(r-5.4f,p.y-15.2f);if(!any(bo<.8f))return bo;vf cu=vmax((r-perfil(p.y))*.86f,vmax(.12f-p.y,p.y-10.4f));vf cue=vmax(vabs(r-1.62f)-.20f,vabs(p.y-9.6f)-.95f);vf bor=vsqrt((r-1.70f)*(r-1.70f)+(p.y-10.45f)*(p.y-10.45f))-.16f;vf ta=vmin(vmax(r-1.30f+(p.y-10.f)*-.03f,vabs(p.y-10.2f)-1.f),vmax(r-.75f,vabs(p.y-11.5f)-.7f));vf a=vatan2(p.z,p.x);vf s=F(1.0471975f);vf aa=a-vround(a/s)*s;vf hx=vmax(r*vcos(aa)-1.75f-.0f*r,vabs(p.y-12.9f)-.72f);hx=smax(hx,(r+vabs(p.y-12.9f)*.8f-2.22f)*.75f,.08f);return smin(vmin(smin(cu,cue,.3f),bor),smin(ta,hx,.25f),.05f);}
  // noinline: metida en el bucle de traza, g++ 13 no devuelve la pila de esta función y a 1080x1920 se agota (tronaba el tramo 12)
  __attribute__((noinline)) Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);vf hz=sst(3.f,12.f,p.z);vf r=vsqrt(p.x*p.x+p.z*p.z);Mat M=mate(mix(rgb(.105f,.120f,.155f),rgb(.070f,.080f,.105f),hz)*(.92f+.12f*noise(p.x*7.f,p.z*7.f)),.55f,.04f);vf ca=.45f*vexp(-((p.x-2.6f)*(p.x-2.6f)*.05f+(p.z-3.4f)*(p.z-3.4f)*.06f))*F(am);M.emi=ca*.40f;M.ce=rgb(.85f,.72f,.05f);(void)r;vi e=id>.5f;if(any(e))for(size_t i=0;i<h.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHongo(p,n,rd,h[i],k[i]),M);}return M;}
  V3 fondo(V3 r)const{return mix(rgb(.10f,.115f,.15f),rgb(.045f,.055f,.080f),sst(-.15f,.5f,r.y));}
  V3 reflejo(V3 r)const{vf ve=sst(.42f,.34f,vabs(r.x+.55f))*sst(.15f,.25f,r.y)*sst(.85f,.75f,r.y);vf v2=sst(.16f,.10f,vabs(r.x-.75f))*sst(-.1f,.1f,r.y)*sst(.75f,.6f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(1,1,1)*(ve*2.4f+v2*1.1f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{ // absorción del líquido por el tramo que cruza bajo el nivel
    vf y0=p.y,y1=p.y+rd.y*gr;vf lo=vmin(y0,y1),hi=vmax(y0,y1);vf fra=sat((F(NIV)-lo)/vmax(hi-lo,1e-3f));fra=(hi<NIV)?F(1):fra;fra=(lo>NIV)?F(0):fra;vf L=gr*fra*(p.y<9.f?F(1):F(0));float A=am;V3 ab=v3(vexp(L*(-.012f*A-.004f)),vexp(L*(-.060f*A-.002f)),vexp(L*(-.42f*A-.003f)));V3 k=c*ab;k=k+rgb(.52f,.41f,.012f)*((1.f-vexp(L*-.16f))*A*.42f);
    // superficie del líquido vista desde afuera
    vf su=vexp(-(p.y-NIV)*(p.y-NIV)*160.f)*(p.y<9.f?F(1):F(0));k=k+mix(rgb(.35f,.38f,.42f),rgb(.95f,.80f,.18f),F(A))*(su*.40f);vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);V3 rf=reflejo(rd-n*(2.f*dot(n,rd)));k=k*(1.f-.30f*bo)+rf*(fr*.55f+.045f)+rgb(.45f,.52f,.58f)*(bo*.30f)+rgb(1,1,1)*(sp*.6f);return k;}
};
// ================= BIRNBAUMINAS A y B: posiciones reales de los átomos. 1 unidad = 1 Å
struct Molec:Base{ float ka=1,kb=1,ga=0,gb=0,br=0; f3 ca{0,6.4f,0},cb{0,-8.0f,0}; struct Gr{f3 c;float r;int i0,i1;}; 
  Molec(){luz.L={-.45f,.8f,-.5f};luz.c={2.6f,2.5f,2.2f};luz.cielo={.32f,.32f,.26f};luz.suelo={.14f,.115f,.03f};luz.cL={.5f,.4f,.8f};luz.contra={.9f,.75f,.25f};luz.lsom=5.f;luz.pen=6;luz.grosor=.8f;cerca=8.f;lejos=140;eps=.02f;paso=.92f;pasos=110;psom=16;}
  template<int N,int M> static vf una(V3 q,const At(&A)[N],const int(&B)[M][2],float k,vf&id){vf bo=caja(q,11.6f,4.2f,3.f,.5f);id=F(0);if(!any(bo<1.2f))return bo;vf d=F(99);static const float R[4]={.62f,.60f,.60f,.34f};
    for(int i=0;i<N;i++){float s=k*1.0f;if(s<=0)continue;V3 u=q-v3(A[i].x,A[i].y,A[i].z);vf e=len(u)-R[A[i].e%10]*s;vi m=e<d;id=m?F((float)A[i].e+1):id;d=m?e:d;}
    for(int i=0;i<M;i++){const At&a=A[B[i][0]],&b=A[B[i][1]];vf e=cap(q,{a.x,a.y,a.z},{b.x,b.y,b.z},.17f*k);id=e<d?F(0):id;d=vmin(d,e);}return d;}
  V3 la(V3 p)const{return rx(rz(p-v(ca),.52f+.04f*std::sin(T)),ga);} V3 lb(V3 p)const{return rx(rz(p-v(cb),.52f+.04f*std::sin(T+1)),gb);}
  vf dd(V3 p,vf&id)const{vf a,b;vf d0=ka>.02f?una(la(p),MA,LA,ka,a):F(99),d1=kb>.02f?una(lb(p),MB,LB,kb,b):F(99);id=d0<d1?a:b;return vmin(d0,d1);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  __attribute__((noinline)) Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);vi ex=id>10.5f;id=ex?id-10.f:id;V3 c=sel(id<.5f,rgb(.62f,.50f,.16f),sel(id<1.5f,rgb(.80f,.55f,.035f),sel(id<2.5f,rgb(.05f,.20f,.70f),sel(id<3.5f,rgb(.70f,.05f,.03f),rgb(.72f,.72f,.70f)))));Mat m=mate(c,.22f,.05f,.25f);m.emi=bo*.45f+(ex?F(br):F(0));m.ce=c*1.1f+rgb(.12f,.10f,.03f);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.04f,4);vf c=vexp(-(r.x*r.x*4.f+r.y*r.y*2.f));return mix(rgb(.006f,.009f,.018f),rgb(.060f,.062f,.045f),sat(c*.65f+n*.55f-.15f));}
};
