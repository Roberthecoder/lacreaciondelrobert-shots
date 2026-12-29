#pragma once
// Piezas del shot: bolsa de tela (manta cruda), bolsa de plástico (polietileno, asas de camiseta), tickets, madera. 1 unidad = 10 cm.
#include "comun.h"
static thread_local bool SOM=false; static inline vf lej(vf bo,float k){return vmax(bo,SOM?1.15f:k);} // en sombras, la cota de lejos no debe oscurecer
static Tex TB,TK; // letrero de la bolsa · ticket impreso
static inline vf cilY(V3 q,float r,float h,float k){vf a=vsqrt(q.x*q.x+q.z*q.z)-(r-k),b=vabs(q.y)-(h-k);vf A=vmax(a,0.f),B0=vmax(b,0.f);return vsqrt(A*A+B0*B0)+vmin(vmax(a,b),0.f)-k;}
static inline vf cilZ(V3 q,float r,float h,float k){return cilY(v3(q.x,q.z,q.y),r,h,k);}
static inline vf cilX(V3 q,float r,float h,float k){return cilY(v3(q.y,q.x,q.z),r,h,k);}
static inline vf cres(vf n){return 1.f-vabs(n*2.f-1.f);} // arista de ruido: pliegue marcado
struct BP{float lleno=.8f,abre=.35f,asa=2.1f,inc=.10f,fas=0;}; // relleno, boca abierta, alto del asa, inclinación, vaivén
struct Bol{vf d,k;}; // k: 0 tela, 1 asa
static constexpr float BH=4.0f;
static vf bfondo(V3 q,const BP&b,vf&dz){vf s=sat(q.y*(1/BH));dz=F(.07f)+(1.f-s*s*s)*(.80f*b.lleno)*sst(-.35f,.55f,q.y)+s*s*(b.abre);return dz;}
static Bol tote(V3 q,const BP&b){Bol o;vf dz;bfondo(q,b,dz);vf w=1.92f-dz*.34f;vf r=dz*.80f;
  vf pl=(noise(q.x*.95f+3.f+b.fas,q.y*.75f)-.5f)*.17f+(cres(noise(q.x*1.5f+q.y*.7f+9.f,q.y*1.3f-q.x*.5f))-.6f)*.085f*sst(4.1f,1.6f,q.y)+(cres(noise(q.x*2.9f-q.y*1.1f,q.y*2.3f+4.f))-.6f)*.035f;
  vf X=vabs(q.x)-(w-r),Z=vabs(q.z)-(dz-r);vf l=vsqrt(vmax(X,0.f)*vmax(X,0.f)+vmax(Z,0.f)*vmax(Z,0.f))+vmin(vmax(X,Z),0.f)-r+pl;
  vf to=q.y-BH-.05f*vsin(q.x*2.1f+1.f);vf d=smax(smax(l,-q.y,.22f),to,.03f);d=smax(d,-vmax(l+.055f,.35f-q.y),.02f);
  // asas: arco elíptico que nace cosido por fuera
  vf y=q.y-BH;V3 e=v3(q.x*(1/.86f),y*(1/b.asa),F(0));vf k0=vsqrt(e.x*e.x+e.y*e.y),k1=vsqrt(e.x*e.x*(1/(.86f*.86f))+e.y*e.y*(1/(b.asa*b.asa)));vf ar=k0*(k0-1.f)/vmax(k1,1e-4f);vf li=vabs(q.x)-.86f;vf c=y>0.f?(b.asa<.1f?F(9):ar):li;
  vf zc=vabs(q.z)-(dz-pl*sst(.1f,-.05f,y)+.028f+b.inc*vmax(y,0.f)*(q.z<0.f?F(1):F(.4f)));vf da=vmax(vmax(vabs(c)-.125f,vabs(zc)-.024f),-y-.62f)-.010f;
  o.k=da<d?F(1):F(0);o.d=vmin(d,da);return o;}
static inline vf urd(vf u,vf v){vf a=vcos(u*3.14159f),b=vcos(v*3.14159f);vf p=a*b;return .5f+.5f*p;} // tafetán: por encima y por debajo
static Mat matTote(V3 q,vf k,vf nv,float uso=0,bool letra=true){vf fr=vabs(q.z);(void)fr;vf w=urd(q.x*27.f,q.y*27.f);vf hil=noise(q.x*55.f,q.y*4.f)*.5f+noise(q.x*4.f,q.y*55.f)*.5f;V3 c=mix(rgb(.60f,.49f,.33f),rgb(.80f,.70f,.52f),w*.55f+hil*.5f);
  vf mo=sst(.80f,.84f,noise(q.x*19.f+3.f,q.y*19.f));c=mixc(c,rgb(.30f,.20f,.11f),mo*.55f); // motitas de semilla de la manta cruda
  vf cos1=sst(.020f,.010f,vabs(q.y-BH+.27f))*sst(.35f,.5f,fract(q.x*11.f))*(k<.5f?F(1):F(0));vf cx=vabs(vabs(q.x)-.86f),cy=q.y-BH+.36f;vf co=(sst(.016f,.008f,vabs(cx-.085f))*sst(.24f,.23f,vabs(cy))+sst(.016f,.008f,vabs(vabs(cy)-.21f))*sst(.10f,.09f,cx)+sst(.016f,.008f,vabs(vabs(cy)-cx*2.4f))*sst(.09f,.08f,cx))*(k>.5f?F(1):F(0));c=c*(1.f-.45f*sat(cos1+co));
  if(letra){vf u=q.x*(1/2.5f)+.5f,v0=.5f-(q.y-1.95f)*(1/1.8f);vf in=(u>.01f)&(u<.99f)&(v0>.01f)&(v0<.99f)&(q.z<0.f)&(k<.5f)?F(1):F(0);vf t=(1.f-TB.en(u,v0))*in;c=mixc(c,rgb(.030f,.15f,.075f)*(.8f+.5f*w),t*(.92f-uso*.35f));}
  if(uso>0)c=mixc(c,rgb(.42f,.32f,.20f),sst(.5f,.75f,noise(q.x*1.6f+7.f,q.y*1.4f))*uso*.35f);
  Mat m=mate(c,.88f,.03f,.22f);m.emi=borde(nv,3.f)*.10f;m.ce=c*1.2f;return m;}
static inline vf relTote(V3 q){return urd(q.x*27.f,q.y*27.f)*.0045f;}
// bolsa de plástico como película: silueta de camiseta con dos asas
static vf plast(V3 q,float lleno,float arr=1,float fas=0){vf s=sat(q.y*(1/2.7f));vf ax=vabs(q.x);vf dz=F(.05f)+(1.f-s*s)*(.78f*lleno)*sst(-.3f,.5f,q.y)+.10f*(1.f-sst(2.6f,3.9f,q.y));vf w=1.62f-dz*.30f-.42f*sst(2.3f,3.9f,q.y);vf r=dz*.8f;
  vf pl=(noise(q.x*1.2f+fas,q.y*.9f+5.f)-.5f)*.20f+(cres(noise(q.x*2.1f+q.y*.9f+fas*.6f,q.y*1.5f-q.x*.7f))-.6f)*.13f+(cres(noise(q.x*4.7f-q.y*2.f,q.y*3.7f+q.x))-.6f)*.05f;pl=pl*arr*sst(4.f,2.4f,q.y+0.f*s);
  vf X=ax-(w-r),Z=vabs(q.z)-(dz-r);vf l=vsqrt(vmax(X,0.f)*vmax(X,0.f)+vmax(Z,0.f)*vmax(Z,0.f))+vmin(vmax(X,Z),0.f)-r+pl*.8f;
  V3 e=v3(q.x*(1/.74f),(q.y-4.1f)*(1/1.65f),F(0));vf k0=vsqrt(e.x*e.x+e.y*e.y);vf esc=(k0-1.f)*.72f;vf d=smax(smax(l,-q.y,.2f),q.y-3.95f,.06f);return smax(d,-esc,.05f);}
static V3 peli(V3 c0,V3 n,vf fr,vf sp,V3 L,V3 Lc,V3 am,float op=.42f){vf nl=vabs(dot(n,L));V3 bl=rgb(.86f,.88f,.90f)*(Lc*(nl*.42f+.10f)+am*.8f);vf a=sat(F(op)+.42f*fr);return mix(c0,bl,a)+rgb(1,1,1)*(sp*.55f)+am*(fr*.5f);}
// ticket impreso: u,v en 0..1
static V3 tinta(vf u,vf v){return mix(rgb(.10f,.10f,.13f),rgb(.84f,.84f,.80f),TK.en(u,v));}
static constexpr float TX=.40f,TZ=.64f; // medio ancho y medio largo del ticket (8 x 13 cm)
static float alto(float n){return n*.0006f*1.0f;} // papel térmico de 0.06 mm: 7,100 tickets = 43 cm
struct Pila{f3 c;float h;int s;};
static vf pila(V3 q,float h,int s){if(h<=.0005f)return F(9);vf y=clamp(q.y,0,h);vf o=(noise(y*5.f+s*7.3f,F(1.f))-.5f)*.075f+.05f*vsin(y*1.3f+s*1.f),o2=(noise(y*4.f+s*3.1f,F(5.f))-.5f)*.07f;vf a=(noise(y*3.1f+s*5.f,F(9.f))-.5f)*.16f;vf X=q.x+o,Z=q.z+o2;return caja(v3(X-Z*a,q.y-h*.5f,Z+X*a),TX,h*.5f,TZ,std::min(.008f,h*.3f))*.86f;}
static Mat matPila(V3 q,float h,V3 n){vf l=noise(q.y*130.f,q.x*1.5f+q.z*1.5f)*.6f+noise(q.y*47.f,q.x*.9f+q.z)*.4f;V3 c=rgb(.80f,.79f,.74f)*(.42f+.72f*l);V3 t=tinta(q.x*(.5f/TX)+.5f,.5f-q.z*(.5f/TZ));return mate(sel(n.y>.7f,t,c),.72f,.04f,.12f);}
// tickets sobre la mesa en cuadrícula; caen uno por uno. n = cuántos ya salieron (con fracción), max = total
struct Rej{int cols=7,max=52;float n=0,cx=.98f,cz=1.46f;f3 o{0,0,0};};
static vf rejd(V3 p,const Rej&g,V3&loc){V3 q=p-v(g.o);vf ix=clamp(vround(q.x*(1/g.cx)+(g.cols-1)*.5f),0,g.cols-1.f);float filas=std::ceil(g.max/(float)g.cols);vf iz=clamp(vround(-q.z*(1/g.cz)),0,filas-1);vf id=iz*(float)g.cols+ix;vf cae=sat((g.n-id)*(1/3.f));vi h=hashi(toi(ix)+17,toi(iz)+5);vf a=(h2f(h)-.5f)*.16f,b=h2f(h*7+3)-.5f;vf hh=(1.f-cae)*(1.f-cae)*2.6f;
  vf X=q.x-(ix-(g.cols-1)*.5f)*g.cx-b*.06f,Z=q.z+iz*g.cz-a*.3f;vf gi=a+(1.f-cae)*1.4f*b;vf x2=X-Z*gi,z2=Z+X*gi;vf cur=.05f*(x2*x2*3.f+z2*z2*.8f)*(h2f(h*3+1)*.9f+.1f);loc=v3(x2,q.y-hh-cur-.012f+(1.f-cae)*x2*b*1.2f,z2);
  vf d=caja(loc,TX,.007f,TZ,.004f)*.72f;if(SOM)return (id>=(float)g.max)|(id>=g.n)?F(3):d;
  vf gb=vmax(vmax(vabs(q.x)-g.cols*g.cx*.5f,vabs(q.z+(filas-1)*g.cz*.5f)-filas*g.cz*.5f),q.y-3.f);vf bo=vmin(g.cx*.5f-vabs(q.x-(ix-(g.cols-1)*.5f)*g.cx),g.cz*.5f-vabs(q.z+iz*g.cz));bo=vmax(bo,0.f)+.10f;bo=vmax(bo,gb);d=vmin(d,bo);d=vmax(d,gb);vi no=(id>=(float)g.max)|(id>=g.n);return no?bo:d;}
static V3 madera(V3 p,float L=1.65f){vf k=vround(p.z*(1/L));vf f=p.z-k*L;vf s=h2f(hashi(toi(k)+3,toi(k)*0+11));vf x=p.x*.35f+s*31.f;vf g=fbm(x*.9f,f*3.1f+s*9.f,3);vf an=.5f+.5f*vsin((f*5.f+g*6.5f+s*4.f)*4.2f);vf po=noise(p.x*2.2f+s*50.f,f*62.f)*.6f+noise(p.x*5.f,f*140.f)*.4f;V3 c=mix(rgb(.19f,.088f,.036f),rgb(.42f,.225f,.105f),an*.45f+g*.55f);c=c*(.66f+.52f*po)*(.82f+.36f*s);
  vf nx=p.x+s*23.f;vf ck=vround(nx*(1/9.f));vf nd=vsqrt((nx-ck*9.f)*(nx-ck*9.f)*.35f+(f-.3f)*(f-.3f));c=mixc(c,rgb(.085f,.036f,.016f),sst(.19f,.05f,nd)*.8f);return c*(1.f-.80f*sst(.030f,.008f,vabs(vabs(f)-L*.5f)));}
static inline vf madRel(V3 p,float L=1.65f){vf k=vround(p.z*(1/L));vf f=p.z-k*L;return noise(p.x*2.2f,f*62.f)*.006f-.03f*sst(.035f,.0f,vabs(vabs(f)-L*.5f));}
// víveres
static vf naranja(V3 q,float r){return len(q)-r+.02f*sst(.16f,.0f,vsqrt(q.x*q.x+q.z*q.z))*(q.y>0.f?F(1):F(0));}
static vf baguete(V3 q){vf t=sat(q.y*(1/4.4f)+.5f);vf r=.36f*vsqrt(sat(1.f-(t*2.f-1.f)*(t*2.f-1.f)*.94f)+.02f);vf c=vabs(fract(q.y*.85f+q.x*.9f)-.5f);return (cap(q,{0,-1.95f,0},{0,1.95f,0},.0f)-r+.05f*sst(.14f,.02f,c)*(q.z<0.f?F(1):F(0)))*.8f;}
static Mat matPan(V3 q){vf c=vabs(fract(q.y*.85f+q.x*.9f)-.5f);vf n=noise3(q*7.f);V3 a=mix(rgb(.38f,.155f,.045f),rgb(.62f,.33f,.12f),n);a=mixc(a,rgb(.85f,.66f,.38f),sst(.15f,.04f,c)*(q.z<0.f?F(.9f):F(0)));return mate(a,.6f,.05f,.1f);}
static Mat matNar(V3 q){vf n=noise3(q*34.f);return mate(mixc(rgb(.88f,.29f,.022f)*(.88f+.2f*n),rgb(.12f,.22f,.04f),sst(.10f,.05f,vsqrt(q.x*q.x+q.z*q.z))*(q.y>0.f?F(1):F(0))),.38f,.06f,.2f);}
static vf acelga(V3 q){vf a=vatan2(q.z,q.x),r=vsqrt(q.x*q.x+q.z*q.z);vf hh=sat(q.y*(1/1.9f));vf R=.25f+1.0f*hh*hh*(3.f-2.f*hh)*.9f;vf ru=.12f*vsin(a*9.f+q.y*6.f)*hh+(noise3(q*4.5f)-.5f)*.34f*hh;return smax(smax(vabs(r-R*.8f+ru)-.05f,q.y-1.9f+.35f*vsin(a*5.f),.08f),-q.y,.05f)*.42f;}
static Mat matAce(V3 q,vf nv){vf r=vsqrt(q.x*q.x+q.z*q.z),a=vatan2(q.z,q.x);vf ve=sst(.86f,.99f,vabs(vcos(a*4.5f+q.y*.8f)));V3 c=mix(rgb(.045f,.17f,.022f),rgb(.13f,.32f,.05f),noise3(q*5.f));c=mixc(c,rgb(.42f,.55f,.25f),ve*.6f);Mat m=mate(c,.45f,.05f,.45f);m.emi=borde(nv,3.f)*.15f;m.ce=rgb(.3f,.6f,.12f);return m;}
