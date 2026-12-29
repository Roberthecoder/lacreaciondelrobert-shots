#pragma once
#include "env.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline void cual(vf&d,vf&id,vf e,float i){id=e<d?F(i):id;d=vmin(d,e);}
static inline vf rho2(vf a,vf b){return vsqrt(a*a+b*b);}
static inline V3 lum3(V3 c){vf l=c.x*.30f+c.y*.58f+c.z*.12f;return v3(l,l,l);}
static vf gran(V3 p){return noise3(p*3.1f)*.45f+noise3(p*8.7f)*.33f+noise3(p*23.f)*.22f;}
// ---- fotos: se calculan al arrancar con el mismo callejón 3D (no hay imágenes externas)
struct Tex3{Tex c[3];int w=0,h=0;void de(const Buf&B){w=WD;h=HT;for(int k=0;k<3;k++){c[k].w=w;c[k].h=h;c[k].d.resize((size_t)w*h);for(size_t i=0;i<c[k].d.size();i++)c[k].d[i]=B.c[i*3+k];}}
  void borra(int R){for(int k=0;k<3;k++)for(int it=0;it<4;it++){std::vector<float> o(c[k].d.size());for(int y=0;y<h;y++)for(int x=0;x<w;x++){float s=0;for(int j=-R;j<=R;j++){int X=it&1?x:std::min(w-1,std::max(0,x+j)),Y=it&1?std::min(h-1,std::max(0,y+j)):y;s+=c[k].d[(size_t)Y*w+X];}o[(size_t)y*w+x]=s/(2*R+1);}c[k].d.swap(o);}}
  void chica(const Tex3&o,int f){w=o.w/f;h=o.h/f;for(int k=0;k<3;k++){c[k].w=w;c[k].h=h;c[k].d.assign((size_t)w*h,0);for(int y=0;y<h*f;y++)for(int x=0;x<w*f;x++)c[k].d[(size_t)(y/f)*w+x/f]+=o.c[k].d[(size_t)y*o.w+x]/(f*f);}}
  V3 en(vf u,vf v)const{return v3(c[0].en(u,v),c[1].en(u,v),c[2].en(u,v));}};
static Tex3 FOT,GAT,PANO,VIS[5],VIC[5]; // VIC: las mismas en chico, para el muro de lejos
// una toma: semilla = su propio grano; n = cuántas tomas van promediadas (el grano baja con la raíz de n)
static V3 grano(V3 c,vf u,vf v,vi s,vf n,float cel=230){vi a=toi(vfloor(u*cel))+s*917,b=toi(vfloor(v*(cel*1.333f)))+s*131;vf l=lum3(c).x;vf k=(.13f+.42f*vsqrt(vmax(l,0.f)))/vsqrt(n);
  auto h=[&](int j){return h2f(hashi(a+j*7919,b+j*104))+h2f(hashi(a+j*331,b+j*2711))-1.f;};vf m=h(1)*.7f;vf q=(noise(u*46.f+tof(s)*3.7f,v*60.f)-.5f)*.55f,q2=(noise(u*46.f,v*60.f+tof(s)*5.1f)-.5f)*.55f;
  return v3(vmax(c.x+k*(h(2)*.75f+m+q),0.f),vmax(c.y+k*(h(3)*.55f+m-q*.6f),0.f),vmax(c.z+k*(h(4)*.9f+m+q2),0.f));}
static inline V3 toma(const Tex3&X,vf u,vf v,vi s,vf n,float bri=1){return grano(X.en(clamp(u,.002f,.998f),clamp(v,.002f,.998f))*F(bri),u,v,s,n);}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD+30*std::sin(t*.3f+i)*U(),Y=std::fmod(azar(i,2)*HT-t*(8+16*azar(i,3))*U()+40*HT,(float)HT);mancha(B,X,Y,(1.2f+2.8f*azar(i,4))*U(),col*(.4f+azar(i,5)),2.f+5.f*azar(i,6));}}
static inline V3 pielc(V3 p,float esc){vf n=fbm(p.x*(7/esc)+p.z*(4/esc),p.y*(7/esc),4),f=noise3(p*(95/esc)),l=noise(p.x*(26/esc)+5.f,p.y*(26/esc)+p.z*(14/esc));V3 c=mix(rgb(.270f,.132f,.080f),rgb(.360f,.195f,.122f),n);c=c*(.93f+.12f*f);return mixc(c,c*v3(1.12f,.88f,.85f),sst(.55f,.8f,l)*.6f);}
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
    else{vf ra=noise(q.x*14.f,q.z*60.f)*.10f;V3 c=rgb(.52f,.56f,.60f)*(.92f+ra);m=mate(c,.30f,.07f);m=elige(id>.5f,mate(rgb(.055f,.062f,.075f),.34f,.10f),m);Mat t=mate(rgb(.44f,.48f,.53f)*(.92f+ra),.30f,.07f);vf an=vabs(q.x-1.9f+.55f);t.emi=sst(.034f,.020f,an)*2.6f;t.ce=rgb(.16f,.62f,1.f);m=elige((id>1.5f)&(id<2.5f),t,m);}
    m=elige(id>2.5f,mate(rgb(.030f,.034f,.042f),.36f,.06f),m);(void)nv;return m;}
  vf mic(V3 q,vf id)const{if(rob)return F(0);vf po=noise3(q*34.f)*.0022f+noise3(v3(q.x*60.f,q.y*20.f,q.z*20.f))*.0012f;vf nud=vabs(vsin(q.x*75.f))*sst(.05f,.0f,vabs(q.x+1.24f))*.004f;return id<.5f?po-nud:F(0);}
};
