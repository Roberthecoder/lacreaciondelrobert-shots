#pragma once
#include "nucleo.h"
#include "env.h"
static float T=0; // segundo del video
static Tex AT,PG,PB; // letras (distancia), página, cajas de palabras
static const f3 HUM{1.f,.56f,.16f},BOT{.16f,.62f,1.f},OKV{.12f,.95f,.45f}; // persona = ámbar · bot = azul · acierto = verde (en todo el shot)
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf bor(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);}
static inline void cual(vf&d,vf&id,vf x,float k){id=x<d?F(k):id;d=vmin(d,x);}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline float pulso(float a,float b,float t){return t>a&&t<b?std::sin(PI*(t-a)/(b-a)):0;}
static V3 madera(V3 p){vf tb=vfloor(p.x/1.15f+.5f);vf gx=p.x*9.f+fbm(p.x*2.2f+tb*7.f,p.z*.55f,4)*7.f;vf ve=fbm(gx,p.z*.9f+tb*3.f,4),fi=noise(p.x*90.f,p.z*3.5f);V3 c=mix(rgb(.075f,.040f,.024f),rgb(.205f,.115f,.062f),ve*.85f+fi*.22f);vf ju=vabs(p.x/1.15f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);return c*(.22f+.78f*sst(.003f,.014f,ju));}
static inline V3 pielc(V3 p,float esc){vf n=fbm(p.x*(7/esc)+p.z*(4/esc),p.y*(7/esc),4),f=noise3(p*(95/esc)),l=noise(p.x*(26/esc)+5.f,p.y*(26/esc)+p.z*(14/esc));V3 c=mix(rgb(.270f,.132f,.080f),rgb(.360f,.195f,.122f),n);c=c*(.93f+.12f*f);return mixc(c,c*v3(1.12f,.88f,.85f),sst(.55f,.8f,l)*.6f);}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
// ---- letras en relieve: fila r del atlas (0-3 captchas, 4 «853», 5 «hidalgo», 6 «no soy un robot», 7 flecha), alto al, ancho 3·al
static vf txt2(vf x,vf y,vf r,float al){vf u=x/(3*al)+.5f,w=.5f-y/al;vf ou=vmax(vabs(u-.5f)-.49f,0.f)*(3*al),ov=vmax(vabs(w-.5f)-.47f,0.f)*al;vf s=AT.en(clamp(u,.01f,.99f),(r+clamp(w,.03f,.97f))*(1/12.f));return (.5f-s)*(2*48/256.f)*al+vmax(ou,ov);}
static inline vf extr(vf d2,vf z,float g,float r){vf x=d2+r,y=vabs(z)-g+r;vf X=vmax(x,0.f),Y=vmax(y,0.f);return vmin(vmax(x,y),0.f)+vsqrt(X*X+Y*Y)-r;}
static inline void ond(vf&x,vf&y,float al,float k,float ph){if(k==0)return;vf a=x*(1/al),b=y*(1/al);y=y+vsin(a*3.1f+ph)*(k*al*.20f);x=x+vsin(b*4.6f+ph*1.7f+a*1.3f)*(k*al*.11f);}
// palabra chueca (k = qué tan chueca) con raya encima; se escribe hasta x<lim
static vf palabra(V3 q,float r,float al,float g,float k,float ph,float lim=9e3f,bool raya=true,float rl=1.3f){vf b=caja(q,1.55f*al,.72f*al,g+.02f,.01f);if(!any(b<.25f*al))return b+.02f;vf x=q.x,y=q.y;ond(x,y,al,k,ph);vf d2=txt2(x,y,F(r),al);if(lim<9e2f)d2=vmax(d2,q.x-lim);vf d=extr(d2,q.z,g,g*.45f);if(raya&&k>0){vf yy=q.y-vsin(q.x*(2.3f/al)+ph*2.f)*(.20f*al)-.04f*al;vf rr=F(.030f*al*std::min(1.f,k*2))-vmax(vabs(q.x)-rl*al,0.f)*.5f;d=vmin(d,(vsqrt(yy*yy+q.z*q.z)-rr)*.75f);}d=d*(k>0?.74f:.92f);return b>.25f*al?b+.02f:d;}
// ---- MANO DERECHA, palma abajo; apunta a -x local. pr[i] = dedo i que baja (0..1). robot = la misma mano en metal
struct Mano{float pr[4]={0,0,0,0};bool rob=false,raton=false;f3 b;float yaw=PI/2;
  static constexpr float fz[4]={-.285f,-.095f,.095f,.275f},L[4]={.78f,.90f,.84f,.66f},ab[4]={-.20f,-.05f,.07f,.24f};
  V3 loc(V3 p)const{V3 q=ry(p-v(b),yaw);return v3(q.x,q.y-.42f,q.z);}
  // id: 0 piel/cascarón, 1 uña/articulación, 2 manga/antebrazo metálico, 3 ratón
  vf dd(V3 q,vf&id)const{id=F(0);vf a;
    auto pt=[&](int i,float u,float h){f3 n={-.86f+.05f*std::fabs(i-1.2f),.035f,fz[i]};float l=L[i]*(raton?.93f:1),c=std::cos(ab[i]*(raton?.6f:1)),s=std::sin(ab[i]*(raton?.6f:1));return f3{n.x-u*l*c,n.y+h-pr[i]*.13f*u,n.z+u*l*s};};
    if(!rob){a=cono(v3(q.x,q.y*1.1f,q.z),{-.05f,-.02f,0},{1.25f,.10f,.02f},.265f,.38f);a=smin(a,caja(rz(q-v3(-.48f,-.05f,.0f),-.10f),.44f,.125f,.385f,.12f),.22f);vf una=F(9);
      for(int i=0;i<4;i++){f3 n=pt(i,0,0),k1=pt(i,.46f,.045f),k2=pt(i,.76f,-.06f),k3=pt(i,1.f,-.17f);float r=i==3?.078f:.092f;vf f=smin(cono(q,n,k1,r*1.13f,r),smin(cono(q,k1,k2,r,r*.90f),cono(q,k2,k3,r*.90f,r*.78f),.03f),.03f);f=smin(f,len(q-v(n+f3{.02f,.020f,0}))-r*1.12f,.05f);a=smin(a,f,.045f);float c=std::cos(ab[i]),s=std::sin(ab[i]);f3 u0=mx(k2,k3,.62f)+f3{0,.045f,0};V3 w=q-v(u0);vf x=w.x*c-w.z*s,z=w.z*c+w.x*s;vf y=w.y-x*.42f;una=vmin(una,elip(v3(x,y,z),.115f,.040f,.066f));}
      f3 p0={-.22f,-.06f,-.30f},p1={-.56f,-.06f,-.60f},p2={-.85f,-.13f,-.72f};vf pu=smin(cono(q,p0,p1,.135f,.105f),cono(q,p1,p2,.105f,.080f),.04f);a=smin(a,pu,.12f);{f3 u0=mx(p1,p2,.80f)+f3{0,.066f,0};V3 w=ry(q-v(u0),-.39f);una=vmin(una,elip(v3(w.x,w.y-w.x*.2f,w.z),.120f,.032f,.075f));}
      vf te=F(0);for(int i=0;i<4;i++){vf e=q.z-fz[i]*(.55f+q.x*-.5f);te=te+vexp(-e*e*900.f);}a=a-te*.010f*sst(-.86f,-.70f,q.x)*sst(-.15f,-.35f,q.x)*(q.y>0.f?F(1):F(0));cual(a,id,una,1);
      vf ma=cono(q,{.62f,.03f,0},{3.6f,.30f,.05f},.41f,.56f);ma=vmax(ma-vsin(q.x*9.f+q.z*3.f+noise3(q*3.f)*5.f)*.016f,.58f-q.x+vabs(q.z)*.05f);ma=vmin(ma,cono(v3(q.x*1.6f,q.y,q.z),{1.0f,.03f,0},{1.12f,.04f,0},.42f,.42f));cual(a,id,ma*.8f,2);}
    else{a=caja(rz(q-v3(-.46f,.02f,0),-.08f),.42f,.115f,.37f,.07f);a=smax(a,-caja(rz(q-v3(-.46f,.17f,0),-.08f),.22f,.06f,.20f,.03f),.02f);vf jo=F(9);
      for(int i=0;i<4;i++){f3 n=pt(i,0,.02f),k1=pt(i,.46f,.075f),k2=pt(i,.76f,-.05f),k3=pt(i,1.f,-.17f);auto s=[&](f3 A,f3 B,float r0,float r1){f3 u=B-A;float l=std::sqrt(dot(u,u));u=u*(1/l);return cono(q,A+u*.085f,B-u*.075f,r0,r1);};a=vmin(a,vmin(s(n,k1,.078f,.070f),vmin(s(k1,k2,.068f,.060f),s(k2,k3+(k3-k2)*.25f,.058f,.046f))));for(f3 w:{n,k1,k2}){V3 z=q-v(w);vf r=vsqrt(z.x*z.x+z.y*z.y)-.068f,h=vabs(z.z)-.075f;jo=vmin(jo,vmax(r,h));}jo=vmin(jo,cono(q,n,k1,.035f,.035f));jo=vmin(jo,cono(q,k1,k3,.030f,.028f));}
      f3 p0={-.20f,-.04f,-.33f},p1={-.52f,-.03f,-.60f},p2={-.84f,-.13f,-.72f};a=vmin(a,vmin(cono(q,mx(p0,p1,.18f),mx(p0,p1,.80f),.085f,.075f),cono(q,mx(p1,p2,.2f),p2,.070f,.052f)));jo=vmin(jo,vmin(len(q-v(p0))-.085f,len(q-v(p1))-.080f));jo=vmin(jo,cap(q,p0,p1,.04f));
      jo=vmin(jo,cap(q,{-.05f,.0f,0},{.42f,.03f,0},.13f));for(int k=-1;k<2;k+=2)jo=vmin(jo,cap(q,{-.05f,.0f,k*.2f},{.62f,.06f,k*.24f},.036f));
      V3 z=q-v3(1.9f,.16f,0);vf rr=vsqrt(z.y*z.y+z.z*z.z);vf cu=vmax(rr-.36f-.03f*sst(-1.2f,1.f,z.x),vabs(z.x)-1.55f);vf an=vmin(vabs(z.x+1.20f),vabs(z.x+.55f));cu=cu+sst(.035f,.015f,an)*.035f;cual(a,id,jo,1);cual(a,id,cu*.9f,2);}
    if(raton){V3 w=q-v3(-1.38f,-.36f,.0f);vf m=elip(v3(w.x,w.y,w.z),.78f,.24f,.43f);m=smax(m,-(w.y+.13f),.04f);m=smax(m,-(vabs(w.z)-.006f)*(w.x<-.2f?F(1):F(-9)),.01f);cual(a,id,m*.8f,3);}
    return a*.84f;}
  vf caj(V3 q)const{return vmax(vmax(vabs(q.x-.85f)-2.85f,vabs(q.z)-1.0f),vabs(q.y)-.95f);}
  vf d(V3 q,vf&id)const{vf bo=caj(q);if(!any(bo<.14f)){id=F(0);return bo+.02f;}vf x=dd(q,id);return bo<.14f?vmax(x,bo):bo+.02f;}
  Mat mat(V3 q,V3 n,V3 rd,vf id)const{vf nv=sat(-dot(n,rd));Mat m;if(!rob){V3 c=pielc(q,5.f);vf nu=sst(.10f,.02f,vabs(q.x+.86f))*.25f+sst(.09f,.02f,vabs(q.x+1.24f))*.22f;c=mixc(c,c*v3(.95f,.68f,.60f),nu*(q.y>-.1f?F(1):F(0)));m=mate(c,.44f,.035f,.40f);m=elige(id>.5f,mate(rgb(.50f,.30f,.22f),.22f,.045f,.3f),m);vf te=vsin(q.x*120.f)*vsin((q.y+q.z)*90.f)*.5f+.5f;m=elige((id>1.5f)&(id<2.5f),mate(mix(rgb(.30f,.105f,.030f),rgb(.42f,.16f,.045f),te),.85f,.03f,.1f),m);}
    else{vf ra=noise(q.x*14.f,q.z*60.f)*.10f;V3 c=rgb(.52f,.56f,.60f)*(.92f+ra);m=mate(c,.30f,.07f);m=elige(id>.5f,mate(rgb(.055f,.062f,.075f),.34f,.10f),m);Mat t=mate(rgb(.44f,.48f,.53f)*(.92f+ra),.30f,.07f);vf an=vabs(q.x-1.9f+.55f);t.emi=sst(.034f,.020f,an)*2.6f;t.ce=v(BOT);m=elige((id>1.5f)&(id<2.5f),t,m);}
    m=elige(id>2.5f,mate(rgb(.030f,.034f,.042f),.36f,.06f),m);(void)nv;return m;}
  vf mic(V3 q,vf id)const{if(rob)return F(0);vf po=noise3(q*34.f)*.0022f+noise3(v3(q.x*60.f,q.y*20.f,q.z*20.f))*.0012f;vf nud=vabs(vsin(q.x*75.f))*sst(.05f,.0f,vabs(q.x+1.24f))*.004f;return id<.5f?po-nud:F(0);}
};
