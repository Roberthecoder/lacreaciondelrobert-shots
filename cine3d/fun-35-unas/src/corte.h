#pragma once
#include "com.h"
// ================= DEDO GORDO EN CORTE (sagital). 1 = 1 mm. Punta hacia −x, cara cortada hacia la cámara (−z). Ref. Blausen «Nail anatomy» y StatPearls.
struct Tubo{std::vector<f3> p;float r=1,L=0;struct G{f3 c;float r;int a,b;float s;};std::vector<G> g;
  void arma(float lar){std::vector<f3> q;float s=0;for(size_t i=0;i+1<p.size();i++){float l=lg(p[i+1]-p[i]);q.push_back(p[i]);if(s+l>=lar){q.push_back(mx(p[i],p[i+1],(lar-s)/l));s=lar;break;}s+=l;if(i+2==p.size())q.push_back(p[i+1]);}p=q;L=s;g.clear();float s0=0;for(size_t a=0;a+1<p.size();a+=5){size_t b=std::min(a+5,p.size()-1);f3 c{0,0,0};for(size_t i=a;i<=b;i++)c=c+p[i];c=c*(1.f/(b-a+1));float R=0,l=0;for(size_t i=a;i<=b;i++)R=std::max(R,lg(p[i]-c));for(size_t i=a;i<b;i++)l+=lg(p[i+1]-p[i]);g.push_back({c,R+r,(int)a,(int)b,s0});s0+=l;}}
  f3 en(float s)const{for(size_t i=0;i+1<p.size();i++){float l=lg(p[i+1]-p[i]);if(s<=l)return mx(p[i],p[i+1],s/std::max(l,1e-5f));s-=l;}return p.back();}
  vf d(V3 q,vf&s,float mar=3)const{vf o=F(1e3f);s=F(0);for(auto&k:g){vf bb=len(q-v(k.c))-k.r;if(!any(bb<vmin(o,mar))){o=vmin(o,bb);continue;}float s0=k.s;for(int i=k.a;i<k.b;i++){f3 ba=p[i+1]-p[i];V3 pa=q-v(p[i]);float l=lg(ba);if(l<1e-4f)continue;vf h=sat((pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)/(l*l));vf e=len(pa-v(ba)*h)-r;s=e<o?h*l+s0:s;o=vmin(o,e);s0+=l;}}return o;}
};
static std::vector<f3> curva(f3 a,f3 b,f3 c,f3 d,int n){std::vector<f3> o;for(int i=0;i<=n;i++)o.push_back(bez(a,b,c,d,i/(float)n));return o;}
struct Corte:Base{std::vector<Tubo> hy;float hv=1/*vida del hongo*/,mz=0/*brillo de la raíz*/,nx=30/*x donde empieza la uña nueva*/,mal=20/*hasta qué x está amarilla*/,des=0;
  Corte(){cerca=8;lejos=190;eps=.020f;pasos=150;paso=.82f;psom=24;luz.L={-.45f,.72f,-.58f};luz.c={2.0f,1.85f,1.7f};luz.cielo={.20f,.24f,.33f};luz.suelo={.13f,.08f,.08f};luz.lsom=16;luz.pen=6;luz.grosor=1.6f;luz.contra={.6f,.8f,1.1f};luz.cL={.4f,.5f,.7f};}
  static float ynf(float x){return 20.5f+.16f*(x-10)-.006f*(x-10)*(x-10);} static vf yn(vf x,vf z){vf a=x-10.f;return 20.5f+.16f*a-.006f*a*a-z*z*.033f;}
  static vf cuerpo(V3 q){vf d=smin(cono(q,{9.2f,10.3f,0},{28,12.2f,0},9.7f,11.f),cono(q,{28,12.2f,0},{62,15.5f,0},11.f,12.4f),1.5f);d=smin(d,elip(q-v3(29.f,20.2f,0),11.5f,5.4f,9.5f)*.9f,1.6f);vf rem=vmax(yn(q.x,q.z)-q.y,q.x-18.2f);return smax(d,-rem,.5f);}
  static vf hueso(V3 q){vf d=smin(cono(q,{11.f,14.5f,0},{30,14.0f,0},2.35f,3.0f),elip(q-v3(33.2f,13.4f,0),3.6f,5.4f,5.4f),2.2f);return smin(d,elip(q-v3(9.9f,14.4f,0),2.6f,2.9f,3.6f),1.2f);}
  static vf hueso2(V3 q){return smin(len(q-v3(43.6f,14.0f,0))-5.5f,cono(q,{46,14.2f,0},{70,15.4f,0},3.6f,3.9f),2.f);}
  vf gro(vf x)const{vf e=sst(nx+.5f,nx-.5f,x)*sst(mal+3.f,mal-3.f,x);return(.95f+1.15f*e)*(.30f+.70f*sst(26.6f,20.f,x));}
  vf malo(V3 p)const{return sst(nx+.35f,nx-.35f,p.x+.5f*(noise(p.y*1.5f,p.z*.8f)-.5f))*sst(mal+1.5f,mal-2.5f,p.x+2.4f*(noise(p.y*.9f+p.x*.25f,F(3.f))-.5f));}
  NOI vf una(V3 p)const{vf y0=yn(p.x,p.z),h=gro(p.x);vf y=p.y-y0-h*.5f;vf e=vabs(y)-h*.5f;vf ro=malo(p)*sst(9.f,0.f,p.x)*noise(p.y*1.4f+2.f,p.z*1.1f+p.x*.3f)*1.9f;vf d=smax(e,vmax(-1.2f+ro-p.x,p.x-26.4f),.35f);d=smax(d,vabs(p.z)-8.4f,.3f);return smax(d,-p.z-.30f,.12f)*.85f;}
  // id: 1 carne, 2 uña, 3 hueso, 4 hongo
  NOI vf dd(V3 p,vf&id)const{vf d=smax(cuerpo(p),-p.z,.15f);id=F(1);cual(d,id,una(p),2);vf h=vmin(hueso(p),hueso2(p));cual(d,id,smax(h,-p.z-.28f,.25f)*.9f,3);if(hv>.02f){vf s,a=F(1e3f);for(auto&t:hy)a=vmin(a,t.d(p,s,1.5f));cual(d,id,a+(1.f-hv)*.16f,4);}return d*.93f;}
  NOI vf d(V3 p)const{vf i;return dd(p,i);}
  static vf grasa(V3 p,vf&k){Ce c=celdas(v3(p.x*.42f,p.y*.42f,F(.5f)));k=c.id;return c.d;}
  NOI vf df(V3 p)const{vf id;vf x=dd(p,id);vf k;vf g=grasa(p,k);vf prof=-cuerpo(p);vf ca=sst(.6f,.1f,p.z);vf r=(noise3(p*1.6f)-.5f)*.07f+(noise3(p*4.5f)-.5f)*.03f;vf gr=sst(.75f,.25f,g)*.28f*sst(2.2f,3.2f,prof)*ca*sst(14.6f,12.8f,p.y);vf tra=sst(.46f,.66f,noise3(p*2.1f))*.26f*ca;
    vf la=vsin((p.y-yn(p.x,p.z))*15.f)*.018f*ca+malo(p)*((noise3(p*1.6f)-.5f)*.22f+(noise3(p*4.f)-.5f)*.10f);vf fue=(noise3(p*2.5f)*.10f)*(1.f-ca);return x-(id==1.f?r+gr-fue:id==2.f?la:id==3.f?r-tra:F(0));}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd)),g=gran(p*.9f);vf ca=sst(.7f,.2f,p.z);vf prof=-cuerpo(v3(p.x,p.y,F(0)));vf k;vf gd=grasa(p,k);
    V3 pi=rgb(.60f,.37f,.26f)*(.8f+.4f*g);V3 de=mix(rgb(.66f,.30f,.27f),rgb(.78f,.44f,.38f),g);V3 fa=mix(rgb(.76f,.52f,.17f),rgb(.88f,.68f,.30f),k)*(.8f+.3f*g);fa=mixc(fa,rgb(.70f,.36f,.26f),sst(.60f,.78f,gd)*.7f);V3 c=mix(de,fa,sst(2.2f,3.1f,prof+(noise(p.x*.5f,p.y*.5f)-.5f)*1.2f)*sst(15.2f,13.4f,p.y+(noise(p.x*.6f,F(2.f))-.5f)*1.5f));c=mixc(c,rgb(.86f,.62f,.52f),sst(1.0f,.7f,prof));
    // tendones: arriba (extensor) y abajo (flexor)
    vf hu=vmin(hueso(v3(p.x,p.y,F(0))),hueso2(v3(p.x,p.y,F(0))));vf te=sst(1.9f,1.5f,hu)*sst(29.f,31.f,p.x);c=mixc(c,rgb(.80f,.77f,.72f)*(.85f+.25f*noise(p.x*.3f,p.y*5.f)),te);
    vf y=p.y-yn(p.x,F(0));vf le=sst(-1.7f,-1.2f,y)*sst(3.2f,5.f,p.x)*sst(19.f,17.f,p.x)*sst(.6f,.1f,y);c=mixc(c,rgb(.74f,.22f,.22f)*(.85f+.3f*noise(p.x*2.6f,p.y*.8f)),le);
    vf mx_=sat((p.x-15.5f)*(1/12.5f));vf mg=vsqrt(vmax(mx_*(1.f-mx_)*4.f,0.f))*(.7f+.6f*mx_);vf mz_=sst(-2.1f,-1.3f,y/vmax(mg,.05f))*sst(1.3f,.7f,y/vmax(mg*sst(20.f,25.f,p.x)+.15f,.05f))*sst(15.5f,17.5f,p.x)*sst(28.2f,27.f,p.x);mz_=mz_*sst(.55f,.8f,prof);c=mixc(c,mix(rgb(.50f,.12f,.36f),rgb(.68f,.24f,.48f),noise(p.x*2.2f,p.y*2.2f)),mz_);
    c=mix(pi,c,ca);Mat m=mate(c,.38f,.045f,.35f);m.emi=mz_*ca*mz*.75f+bor(nv,3.f)*.12f;m.ce=rgb(1.f,.38f,.66f);
    vf ma=malo(p);V3 un=mix(rgb(.80f,.62f,.52f),rgb(.90f,.77f,.66f),noise(p.x*.35f,(p.y-yn(p.x,p.z))*7.f));V3 am=mix(rgb(.56f,.37f,.10f),rgb(.80f,.66f,.36f),sat(gran(p*1.3f)*1.5f-.25f));Mat u=mate(mix(un,am,ma),.30f,.045f,.45f);u.rug=.28f+.35f*ma;u.ce=mix(rgb(1.f,.75f,.65f),rgb(1.f,.70f,.25f),ma);u.emi=.10f+(1.f-ma)*mz*.10f;m=elige(id==2.f,u,m);
    vf ho=sst(.46f,.66f,noise3(p*2.1f));V3 es=mix(rgb(.86f,.77f,.58f),rgb(.52f,.27f,.19f),ho*.8f);vf hb=-vmin(hueso(v3(p.x,p.y,F(0))),hueso2(v3(p.x,p.y,F(0))));es=mix(rgb(.90f,.85f,.72f),es,sst(.55f,.9f,hb));es=mixc(es,rgb(.48f,.62f,.74f),sst(.9f,.6f,hb)*sst(35.5f,36.2f,p.x)*sst(41.f,40.f,p.x));m=elige(id==3.f,mate(es,.45f,.04f,.25f),m);
    Mat h=mate(mix(rgb(.30f,.32f,.30f),rgb(.10f,.62f,.50f),F(hv)),.35f,.05f,.4f);h.emi=F(.75f*hv);h.ce=rgb(.25f,1.f,.78f);return elige(id==4.f,h,m);}
  NOI V3 fondo(V3 d)const{return mix(rgb(.012f,.018f,.034f),rgb(.055f,.080f,.135f),sst(-.45f,.5f,d.y))*(.7f+.6f*noise(d.x*4.f,d.y*4.f));}
  // hilos del hongo: entran bajo el borde libre y avanzan entre la uña y su lecho
  void hongo(float av){hy.clear();for(int i=0;i<13;i++){float x0=1.2f+2.2f*azar(i,1),z=-.36f-.10f*azar(i,2);float lar=av*(.55f+.45f*azar(i,3));if(i>8)x0+=av*.35f*azar(i,6);Tubo t;t.r=i<9?.13f:.10f;float of=-.95f+.85f*azar(i,4);for(int k=0;k<=44;k++){float x=x0+k*.42f;float y=ynf(x)+of*std::min(1.f,k*.12f)*.8f+-.10f+.22f*std::sin(k*.42f+i*2.f)+.12f*std::sin(k*.97f+i)-(k<5?(5-k)*.38f:0);if(i>8)y=ynf(x)+.05f+std::min(.45f,k*.05f)*(i%2?1:.7f)+.10f*std::sin(k*.8f+i);t.p.push_back({x,y,z});}if(lar>.3f){t.arma(lar);hy.push_back(t);}}}
};
