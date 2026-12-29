#pragma once
#include "bolsas.h"
// ===== piezas del shot. En tubos, bote y botellas 1 unidad = 1 cm.
static inline vf sst(vf a,vf b,vf x){vf t=sat((x-a)/(b-a));return t*t*(3.f-2.f*t);}
static inline void cual(vf&d,vf&id,vf e,float i){id=e<d?F(i):id;d=vmin(d,e);}
static inline vf rho(V3 q){return vsqrt(q.x*q.x+q.z*q.z);}
static vf gran(V3 p){return noise3(p*3.1f)*.45f+noise3(p*8.7f)*.33f+noise3(p*23.f)*.22f;}
static void barra(const Cam&c,float u,float dist,float a){BARpx=u/dist/c.tv*HT*.5f;BARa=a;}
static void motas(Buf&B,const Cam&c,float t,int N,f3 ce,float R,f3 col,float r){for(int i=0;i<N;i++){f3 p=ce+f3{(azar(i,91)-.5f)*2*R+std::sin(t*.3f+i)*R*.03f,(azar(i,92)-.5f)*2*R+std::sin(t*.23f+i*2)*R*.05f,(azar(i,93)-.5f)*2*R};float x,y,z;if(!proy(c,p,x,y,z)||z<.5f)continue;mancha(B,x,y,std::max(1.f,r/z/c.tv*HT*.5f*(.5f+azar(i,94))),col*(.25f+.5f*azar(i,95)),z);}}
static inline V3 gir(V3 q,f3 a){return rz(rx(ry(q,a.y),a.x),a.z);}
// botella de PET: 22 cm, cintura y costillas
static vf botella(V3 q){vf r=rho(q),y=q.y;vf R=3.2f-1.95f*sst(13.f,19.f,y)-.32f*sst(1.6f,0.f,vabs(y-8.f))+.07f*vsin(y*5.2f)*sst(12.5f,11.f,y);vf a=vatan2(q.z,q.x);R=R-.28f*sst(1.4f,0.f,y)*(.5f+.5f*vcos(a*5.f));vf b=smax((r-R)*.8f,vmax(-y,y-20.6f),.35f);return vmin(b,cilY(v3(q.x,q.y-20.6f,q.z),1.45f,.95f,.15f));}
static Mat matBot(V3 q,vf nv,f3 tapa,f3 tono){vf ta=(q.y>19.6f)?F(1):F(0);vf et=sst(4.6f,4.7f,q.y)*sst(11.4f,11.3f,q.y);V3 c=mix(v(tono),rgb(.75f,.78f,.76f),borde(nv,1.6f)*.7f);c=mixc(c,v(tapa)*(.75f+.4f*sst(.1f,.0f,vabs(q.y-8.f)-1.2f)),et*.92f);c=mixc(c,v(tapa),ta);Mat m=mate(c,.20f,.06f,.35f);m.emi=borde(nv,2.2f)*.35f*(1.f-ta)*(1.f-et);m.ce=rgb(.6f,.72f,.75f);return m;}
// bolsa de basura anudada: radio ~ 7
static vf saco(V3 q,float s){vf a=vatan2(q.z,q.x),r=rho(q);vf y=q.y;vf pl=(cres(noise(a*2.4f+s*7.f+20.f,y*.22f+s))-.55f)*1.05f+(cres(noise3(q*.42f+v3(s*3.f,1.f,2.f)))-.55f)*.95f+(cres(noise3(q*1.1f+v3(s,4.f,2.f)))-.5f)*.28f;vf b=elip(v3(q.x,y*(y>0.f?F(.92f):F(1.15f)),q.z),7.f,6.f,6.6f)+pl;vf k=len(v3(q.x,(q.y-6.7f)*.8f,q.z))-1.f;vf co=vabs(r-(q.y-6.9f)*.95f+.5f*vsin(a*7.f))*.6f-.10f;co=vmax(co,vabs(q.y-8.6f)-1.5f);return smin(smin(b,k,1.8f),co,.5f)*.62f;}
static Mat matSaco(V3 q,f3 c,vf nv){vf g=noise3(q*2.f);Mat m=mate(v(c)*(.8f+.4f*g),.30f,.07f,.12f);m.emi=borde(nv,3.f)*.10f;m.ce=rgb(.6f,.65f,.7f);return m;}
// bote de basura lleno: base en y=0, alto 30, radio 14. id 0 bote, 1 saco negro, 2 saco blanco, 3.. botellas
struct Bote{f3 o{0,0,0};
  static constexpr int NB=4;static f3 bp(int i){static const f3 P[4]={{-8.f,34.f,-4.f},{7.5f,35.f,-3.5f},{0.f,38.5f,-1.f},{-1.f,33.5f,-7.5f}};return P[i];} static f3 ba(int i){static const f3 A[4]={{0.f,0.f,.42f},{0.f,0.f,-.50f},{.15f,.4f,-1.25f},{-.45f,0.f,.08f}};return A[i];}
  V3 lb(V3 q,int i)const{V3 u=gir(q-v(bp(i)),ba(i));u.y=u.y+9.f;return u;}
  vf d(V3 p,vf&id)const{V3 q=p-v(o);id=F(0);vf bo=len(q-v3(0,24.f,0))-32.f;if(!any(bo<4.f))return bo+2.f;vf r=rho(q);vf R=12.2f+q.y*.06f;vf a=vatan2(q.z,q.x);vf d=smax(vabs(r-R+.12f*vcos(a*36.f))-.35f,vabs(q.y-15.f)-15.f,.1f);d=vmin(d,vmax(r-12.5f,vabs(q.y-.5f)-.5f));vf ar=vsqrt((r-14.1f)*(r-14.1f)+(q.y-30.f)*(q.y-30.f))-.75f;d=vmin(d*.85f,ar);
    vf den=q.y<30.3f?r-R+.95f:F(-9);cual(d,id,vmax(saco(q-v3(-4.8f,31.f,2.f),1.f),den),1);cual(d,id,vmax(saco(ry(q-v3(6.f,30.f,1.5f),1.1f),2.f),den),2);cual(d,id,saco(ry(q-v3(.5f,25.f,-3.f),2.f),3.f),1);for(int i=0;i<NB;i++)cual(d,id,vmax(botella(lb(q,i)),den),3.f+i);return vmax(d,bo);}
  Mat mat(V3 p,vf id,vf nv)const{V3 q=p-v(o);Mat m=mate(rgb(.10f,.12f,.13f)*(.9f+.2f*noise3(q*.7f)),.85f,.04f);m=elige(id>.5f,matSaco(q,{.020f,.021f,.024f},nv),m);m=elige(id>1.5f,matSaco(q,{.62f,.63f,.62f},nv),m);static const f3 tp[4]={{.65f,.06f,.04f},{.05f,.22f,.62f},{.75f,.42f,.03f},{.06f,.40f,.16f}};for(int i=0;i<NB;i++)m=elige(id>2.5f+i,matBot(lb(q,i),nv,tp[i],{.30f,.38f,.40f}),m);return m;}};
static V3 lab(V3 r){vf x=r.x,y=r.y;V3 c=mix(rgb(.030f,.045f,.055f),rgb(.085f,.125f,.145f),sst(-.3f,.6f,y));vf v1=sst(.17f,.14f,vabs(x+.42f))*sst(.20f,.16f,vabs(y-.42f));c=c+rgb(.75f,.90f,1.0f)*(v1*(.75f+.25f*noise(x*3.f,y*3.f))*(1.f-sst(.012f,.006f,vabs(x+.42f))*.8f));vf es=sst(.012f,.006f,vabs(y+.02f))+sst(.012f,.006f,vabs(y-.20f));c=c+rgb(.05f,.045f,.035f)*(es*sst(-.1f,.0f,x));vf fr=sst(.62f,.66f,noise(x*16.f,F(3.f)))*sst(.0f,.01f,y-.01f)*sst(.16f,.12f,y)*sst(.0f,.05f,x);return c+mix(rgb(.10f,.05f,.02f),rgb(.03f,.09f,.10f),noise(vfloor(x*16.f),F(7.f)))*(fr*.9f);}
// ===== tubos de ensayo con líquido lechoso (poliuretano en agua) y un tapón de hongo que crece
struct Tu{float x,z,tur,ho,niv=6.f;int s=0;};
static constexpr float RT=.85f,HTU=14.f;
static vf pelota(V3 q,float r,int s){vf n=noise3(q*2.6f+v3(s*3.f,1.f,0.f))*.55f+noise3(q*6.5f)*.30f+noise3(q*17.f)*.15f;return (len(v3(q.x,q.y*1.12f,q.z))-r-(n-.5f)*r*.95f)*.55f;}
struct Tubos:Base{ std::vector<Tu> tu; bool conBote=true,rej=true,solido=false,frasco=false,bloque=false; Bote bt; float bx=9; float mesaZ=11; float nub=0;
  Tubos(){luz.L={-.55f,.72f,-.42f};luz.c={2.6f,2.5f,2.35f};luz.cielo={.42f,.50f,.56f};luz.suelo={.16f,.16f,.16f};luz.cL={.6f,.3f,.7f};luz.contra={.5f,.6f,.7f};luz.lsom=9.f;luz.pen=7;luz.grosor=.25f;cerca=1.f;lejos=170;eps=.006f;paso=.85f;pasos=170;psom=34;hayVidrio=true;bt.o={13,-22,46};}
  void cer(V3 p,vf&d2,vf&x,vf&z,vf&tb,vf&nv)const{d2=F(1e9f);x=z=tb=nv=F(0);
    if(bloque){static thread_local float gt[60];for(int i=0;i<60;i++)gt[i]=i<(int)tu.size()?tu[i].tur:0;vf f0=vfloor((p.z+6.f)*(1/3.f));for(int g=0;g<2;g++){vf f=clamp(f0+(float)g,0,5);vf im=f-2.f*vfloor(f*.5f);vf ox=-4.5f*2.5f-.6f+im*1.25f;vf j=clamp(vround((p.x-ox)*(1/2.5f)),0,9);j=(f>4.5f)?vmin(j,8.f):j;vf a=p.x-ox-j*2.5f,b=p.z-f*3.f+6.f,q=a*a+b*b;vi m=q<d2;d2=m?q:d2;x=m?a:x;z=m?b:z;tb=m?recoge(gt,toi(f*10.f+j)):tb;}nv=F(6);d2=vsqrt(d2);return;}
    for(auto&k:tu){vf a=p.x-k.x,b=p.z-k.z,q=a*a+b*b;vi m=q<d2;d2=m?q:d2;x=m?a:x;z=m?b:z;tb=m?F(k.tur):tb;nv=m?F(k.niv):nv;}d2=vsqrt(d2);}
  vf dd(V3 p,vf&id)const{vf d=F(1e3f);id=F(0);vf r,x,z,tb,nv;cer(p,r,x,z,tb,nv);
    cual(d,id,caja(v3(p.x,p.y+1.6f,p.z+30.f-mesaZ),60.f,1.f,30.f,.25f),0);cual(d,id,p.y+22.f,1);
    if(rej){float w=bx;vf pl=caja(v3(p.x,p.y-10.2f,p.z),w,.14f,2.1f,.08f);vf hu=r-RT-.13f;pl=vmax(pl,-hu);vf b=caja(v3(p.x,p.y+.38f,p.z),w,.20f,2.1f,.08f);vf px=vabs(p.x)-w+.22f,pz=vabs(p.z)-1.85f;vf po=vmax(vsqrt(px*px+pz*pz)-.16f,vabs(p.y-4.9f)-5.4f);cual(d,id,vmin(vmin(pl,b),po),2);}
    if(bloque){vf b=caja(v3(p.x,p.y-1.f,p.z-1.5f),13.6f,1.5f,9.6f,.18f);cual(d,id,vmax(b,-(r-RT-.13f)),2);}
    // tapas de metal
    vf ta=vmax(vabs(r-RT-.12f)-.07f,vabs(p.y-13.6f)-1.5f);ta=vmin(ta,vmax(r-RT-.19f,vabs(p.y-15.05f)-.08f));cual(d,id,ta*.95f,3);
    if(solido){vf l=vmax(cap(v3(x,p.y,z),{0,RT,0},{0,9.f,0},RT-.10f),p.y-nv+z*.0f);cual(d,id,l,5);vf ca=vabs(p.y-6.05f)-1.1f;if(!any(ca<.3f))d=vmin(d,ca+.2f);else for(size_t i=0;i<tu.size();i++){auto&k=tu[i];if(k.ho<=0)continue;V3 q=v3(p.x-k.x,p.y-k.niv-.05f,p.z-k.z);vf bo=len(q)-1.1f;if(!any(bo<.3f)){d=vmin(d,bo+.2f);continue;}cual(d,id,vmax(pelota(v3(q.x,q.y*1.5f,q.z),k.ho,k.s),rho(q)-RT+.12f),4);}}
    else for(auto&k:tu){if(k.ho<=0)continue;V3 q=v3(p.x-k.x,p.y-2.35f-.12f*std::sin(T*.8f+k.s),p.z-k.z);vf bo=len(q)-k.ho*1.9f;if(!any(bo<.4f)){d=vmin(d,bo+.2f);continue;}cual(d,id,pelota(ry(q,T*.12f),k.ho,k.s),4);}
    if(frasco){cual(d,id,vmax(vmax(r-1.5f,vabs(p.y-.25f)-.80f),-(r-RT-.12f)),2);vf q=vsqrt((p.x-3.1f)*(p.x-3.1f)+p.z*p.z);vf t=smax(q-3.1f,vabs(p.y-17.6f)-.7f,.25f);t=vmin(t,smax(q-3.0f,vabs(p.y+.35f)-.35f,.15f));t=vmin(t,caja(v3(p.x-3.1f,p.y-18.7f,p.z),3.5f,.22f,.5f,.1f));t=vmin(t,cilY(v3(p.x-3.1f,p.y-19.4f,p.z),.45f,.8f,.1f));cual(d,id,t,6);V3 s=rx(v3(p.x-4.7f,p.y-2.2f,p.z-.9f),.12f);cual(d,id,caja(s,.95f,2.0f,.16f,.12f),7);}
    if(conBote){vf ib;vf b=bt.d(p,ib);vi m=b<d;id=m?ib+20.f:id;d=vmin(d,b);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{vf r,x,z,a,b;cer(p,r,x,z,a,b);V3 q=v3(x,p.y,z);vf c=cap(q,{0,RT,0},{0,HTU,0},RT);return vmax(c,p.y-HTU);}
  V3 reflejo(V3 r)const{vf ve=sst(.30f,.22f,vabs(r.x+.45f))*sst(.05f,.12f,r.y)*sst(.75f,.65f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(1.6f,1.8f,2.0f)*ve;}
  V3 fondo(V3 r)const{return lab(r);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf r,x,z,tb,ni;cer(p,r,x,z,tb,ni);V3 L=v(nrm(luz.L));V3 rf=reflejo(rd-n*(2.f*dot(n,rd)));vf bo=vpow(1.f-nv,2.2f);
    vf nu=(fbm(x*2.6f+T*.10f,p.y*1.9f-T*.22f+z,3)-.45f);vf k=1.f-vexp(-gr*tb*(1.f+nu*.55f));vf li=sst(ni+.03f,ni-.03f,p.y);if(solido)li=F(0);vf di=sat(dot(n,L)*.6f+.45f);V3 le=rgb(.78f,.775f,.73f)*(v(luz.c)*(di*.42f)+v(luz.cielo)*.52f);V3 a=mix(c*rgb(.95f,.96f,.92f),le,k);a=sel(li>.5f,a,c);vf me=vexp(-(p.y-ni)*(p.y-ni)*260.f)*(solido?0.f:1.f);
    return a*(1.f-.30f*bo)+rf*(fr*.55f+.035f)+rgb(.45f,.55f,.60f)*(bo*(solido?1.0f:.32f)+me*.30f)+rgb(1,1,1)*(sp*.7f);}
  __attribute__((noinline)) Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf g=noise3(p*1.3f),h=noise(p.x*9.f,p.z*9.f);
    V3 ms=rgb(.085f,.105f,.115f)*(.82f+.22f*g)+rgb(.05f,.05f,.05f)*sst(.70f,.78f,h);
    if(rej){}Mat M=mate(ms,.28f,.05f);M=elige(id>.5f,mate(rgb(.05f,.055f,.06f)*(.8f+.4f*g),.6f,.04f),M);
    M=elige(id>1.5f,mate(rgb(.62f,.65f,.66f)*(.92f+.1f*noise(p.x*2.f,p.z*40.f+p.y*30.f)),.32f,.25f),M);M=elige(id>2.5f,mate(rgb(.40f,.42f,.44f)*(.85f+.25f*noise(p.x*30.f,p.y*2.f)),.25f,.45f),M);
    if(any((id>3.5f)&(id<4.5f))){vf f=noise3(p*11.f),o=sst(.74f,.80f,noise3(p*4.3f+v3(3.f,0.f,1.f)));V3 c=mix(rgb(.66f,.60f,.48f),rgb(.92f,.89f,.80f),f);c=mixc(c,rgb(.03f,.026f,.022f),o*.9f);Mat k=mate(c,.95f,.02f,.45f);k.emi=borde(nv,1.6f)*.50f;k.ce=rgb(.8f,.78f,.7f);M=elige((id>3.5f)&(id<4.5f),k,M);}
    if(solido){vf r,x,z,tb,ni;cer(p,r,x,z,tb,ni);vf cl=sst(ni-tb,ni-tb+.5f,p.y+.25f*noise(x*3.f+ni,z*3.f));V3 c=mix(rgb(.80f,.79f,.74f),rgb(.30f,.25f,.13f),cl);M=elige((id>4.5f)&(id<5.5f),mate(c,.3f,.05f,.25f),M);}
    if(frasco){M=elige((id>5.5f)&(id<6.5f),mate(rgb(.55f,.58f,.60f),.35f,.2f),M);V3 so=mix(rgb(.75f,.76f,.74f),rgb(.10f,.34f,.55f),sst(3.3f,3.4f,p.y)+sst(1.5f,1.4f,p.y)*.6f);M=elige((id>6.5f)&(id<7.5f),mate(so,.4f,.06f),M);}
    if(conBote&&any(id>19.f))M=elige(id>19.f,bt.mat(p,id-20.f,nv),M);return M;}
};
static float dias(float t){return 5*ss(.35f,3.75f,t);} // el líquido se aclara a la mitad en 5 días (absorbancia: 1 → 0.5)
static constexpr float TUR=1.35f;
static float turb(float dia){return TUR*std::pow(.5f,std::pow(dia/5,1.35f));}
static void esc_gancho(Buf&B,float t,Cam&c){Tubos e;float d=dias(t);e.tu={{0,0,turb(d),.36f+.24f*d/5,6.f,1},{-3.1f,0,TUR,0,6.f,2}};e.bx=10.f;
  float k=ss(0,4.1f,t),j=ss(4.15f,5.4f,t),q=ss(5.55f,6.6f,t);f3 C=mx(f3{-1.6f,5.6f,-14.2f},f3{-1.0f,4.6f,-10.6f},k),A=mx(f3{-.75f,4.1f,0},f3{-.35f,3.5f,0},k);C=mx(C,f3{-3.6f,7.6f,-16.5f},j);A=mx(A,f3{2.5f,5.6f,0},j);C=mx(C,f3{-1.2f,3.6f,-8.4f},q);A=mx(A,f3{0,2.7f,0},q);float D=std::sqrt(dot(A-C,A-C));float fo=mx(D,60.f,j*(1-q));c=mira(C,A,46,fo,.0105f*(1-.45f*j*(1-q)));traza3(B,e,c);dof(B,c);}
static void esc_yale(Buf&B,float t,Cam&c){Tubos e;e.conBote=false;e.solido=true;e.rej=false;e.bloque=true;e.luz.lsom=6;float g=ss(12.5f,13.2f,t);(void)g;int n=0;for(int f=0;f<6;f++)for(int j=0;j<10&&n<59;j++,n++){float x=(j-4.5f)*2.5f+(f%2?1.25f:0)-.6f,z=f*3.0f-6;bool el=(f==0&&j==4);float cl=el?.3f+3.6f*ss(12.45f,14.9f,t):.15f+.35f*azar(n,3);e.tu.push_back({x,z,cl,.42f+.25f*azar(n,5)+(el?.12f*ss(12.4f,14,t):0),6.f,n});}
  float k=ss(11.1f,12.7f,t),q=ss(12.5f,14.6f,t);f3 el={-1.85f,4.9f,-6};f3 C=mx(f3{-9.f,24.f,-25.f},f3{1.f,21.f,-24.f},k),A=mx(f3{-2.f,4.f,-1},f3{0,4.5f,0},k);C=mx(C,el+f3{1.6f,6.2f,-12.5f},q);A=mx(A,el+f3{0,.2f,0},q);c=mira(C,A,48,0,.0050f);e.mesaZ=60;traza3(B,e,c);dof(B,c);}
static void esc_oxi(Buf&B,float t,Cam&c){Tubos e;e.conBote=false;e.rej=false;e.frasco=true;float d=5*ss(18.95f,21.0f,t);e.tu={{-3.1f,0,turb(d*1.9f),.40f+.18f*d/5,6.f,1},{3.1f,0,turb(d*1.9f),.40f+.18f*d/5,6.f,1}};float k=ss(18.4f,21.4f,t);f3 C=mx(f3{-2.4f,12.f,-32.f},f3{2.6f,10.5f,-29.f},k),A={.95f,8.6f,0};c=mira(C,A,46,0,.007f);traza3(B,e,c);
  // frasco transparente cerrado: brillos de la pared
  auto aro=[&](float y,float al){std::vector<f3> p;for(int i=0;i<=48;i++){float a=i*2*PI/48;p.push_back({3.1f+3.0f*std::cos(a),y,3.0f*std::sin(a)});}linea3(B,c,p,.035f,.035f,{.55f,.68f,.75f},al,true);};aro(16.8f,.35f);aro(.35f,.35f);f3 r=c.r;for(int s=0;s<2;s++){float g=s?1:-1;for(int k=0;k<4;k++){float a=(k==0?1.f:.985f-.035f*k*k);f3 o={3.1f+r.x*3.0f*g*a,0,r.z*3.0f*g*a-3.f*std::sqrt(1-std::min(1.f,a*a))};linea3(B,c,{o+f3{0,.35f,0},o+f3{0,16.8f,0}},.05f-.008f*k,.05f-.008f*k,{.55f,.70f,.78f},.42f-.09f*k,true);}}
  linea3(B,c,{{1.35f,3.f,-2.45f},{1.35f,15.5f,-2.45f}},.16f,.16f,{.5f,.58f,.62f},.22f,true);dof(B,c);}
static void esc_zoom(Buf&B,float t,Cam&c){Tubos e;e.conBote=false;e.tu={{0,0,TUR,0,6.f,1},{-3.1f,0,TUR,0,6.f,2}};e.bx=5.2f;float k=ss(23.7f,25.9f,t);k=k*k;f3 C=mx(f3{1.5f,5.4f,-14.f},f3{.1f,3.7f,-2.4f},k),A=mx(f3{0,4.3f,0},f3{0,3.6f,0},k);c=mira(C,A,46,0,.006f);traza3(B,e,c);dof(B,c);}
static void esc_cierre(Buf&B,float t,Cam&c){Tubos e;float d=5*ss(58.4f,60.9f,t);e.tu={{0,0,turb(d),.36f+.24f*d/5,6.f,1},{-3.1f,0,TUR,0,6.f,2}};e.bx=11.f;float k=ss(57.9f,61.4f,t),j=ss(61.5f,63.5f,t),z=lin(63.5f,67.7f,t);f3 C=mx(f3{-1.0f,3.9f,-9.6f},f3{-1.2f,4.6f,-11.5f},k),A=mx(f3{-.2f,3.0f,0},f3{-.4f,3.7f,0},k);C=mx(C,f3{-4.4f,8.8f,-19.f},j);A=mx(A,f3{2.9f,6.0f,0},j);C=C+f3{-.6f*z,.3f*z,-.9f*z};float D=std::sqrt(dot(A-C,A-C));c=mira(C,A,46,mx(D,34.f,j),mx(.0100f,.0042f,j));traza3(B,e,c);dof(B,c);}
