#pragma once
#include "olla.h"
#include "cocina.h"
struct Tex3{Tex r,g,b;void lee(const char*n,int W,int H){std::string s=std::string("rot/")+n;r.lee((s+"r.raw").c_str(),W,H);g.lee((s+"g.raw").c_str(),W,H);b.lee((s+"b.raw").c_str(),W,H);}V3 en(vf u,vf w)const{u=clamp(u,.001f,.999f);w=clamp(w,.001f,.999f);V3 c=v3(r.en(u,w),g.en(u,w),b.en(u,w));return v3(vpow(c.x,2.2f),vpow(c.y,2.2f),vpow(c.z,2.2f));}};
static Tex3 DF,CI;
// ---- OLLA EXPRÉS de aluminio con contrapeso, cortada por el frente (esquema)
struct Expres{ f3 c{0,.66f,0};float te=92,pr=0,bai=0;Olla t; // t: su termómetro, a escala
  static constexpr float R=1.45f;
  V3 lt(V3 q)const{return q*(1/.50f)-v3(-.52f,.50f,.55f);} // el eje de Olla::lt queda al centro
  static vf vent(V3 q){return smax(smax(vabs(q.x+.02f)-1.0f,vabs(q.y-1.30f)-1.02f,.12f),q.z+.35f,.05f);}
  static vf cuerpo(V3 q,float e){vf r=vsqrt(q.x*q.x+q.z*q.z);vf x=r-(R-e-.16f),y=vabs(q.y-1.32f)-(1.28f-e-.16f);vf X=vmax(x,0.f),Y=vmax(y,0.f);vf d=vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-.16f;return smin(d,elip(q-v3(0,2.45f,0),1.32f-e,.40f-e,1.32f-e),.08f);}
  void sol(V3 p,vf&d,vf&id)const{V3 q=p-v(c);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-2.6f,vabs(q.y-1.8f)-2.0f);if(!any(bo<.3f)){cual(d,id,bo+.05f,60);return;}vf r=vsqrt(q.x*q.x+q.z*q.z);
    vf a=smax(cuerpo(q,0),-cuerpo(q,.09f),.01f);a=smax(a,-vent(q),.03f);a=vmin(a,smax(vmax(r-R-.09f,vabs(q.y-2.36f)-.07f),-(r-R+.05f),.02f));cual(d,id,a*.9f,60);
    {vf b=caja(q-v3(1.95f,2.36f,0),.55f,.13f,.20f,.08f);b=vmin(b,caja(q-v3(-1.72f,2.36f,0),.27f,.12f,.24f,.08f));b=vmin(b,caja(v3(vabs(q.x)-1.60f,q.y-1.75f,q.z),.16f,.08f,.26f,.05f));cual(d,id,b,61);}
    cual(d,id,disco(q-v3(0,2.92f,0),.10f,.12f,.02f),62);{V3 w=q-v3(0,3.12f+bai*.05f,0);w=rz(w,bai*.10f);vf k=disco(w,.25f,.17f,.04f);k=vmin(k,disco(w-v3(0,.24f,0),.13f,.09f,.03f));k=vmin(k,disco(w-v3(0,-.01f,0),.275f,.03f,.02f));cual(d,id,k,62);}cual(d,id,disco(q-v3(.68f,2.80f,-.35f),.10f,.07f,.03f),63);
    V3 l=t.lt(lt(q));vf b=caja(l-v3(0,2.12f,.02f),.36f,1.78f,.035f,.03f)*.50f;cual(d,id,b,42);cual(d,id,vmin(len(l)-.13f,cap(l,{0,0,-.03f},{0,Olla::yT(te),-.045f},.052f))*.50f,43);
    if(any(cuerpo(q,.09f)<.1f)){vf e=F(9);for(int i=0;i<16;i++){float v_=.9f+.6f*azar(i,61),u=std::fmod(T*v_+azar(i,62)*9,1.f),an=i*2.4f,ra=.25f+.95f*azar(i,64);float rr=(.02f+.055f*u)*(1-.45f*pr);e=vmin(e,len(q-v3(ra*std::cos(an),.14f+.95f*u,ra*std::sin(an)))-rr);}cual(d,id,e,45);}
  }
  vf vid(V3 p)const{V3 q=p-v(c);vf bo=vsqrt(q.x*q.x+q.z*q.z)-1.6f;if(!any(vmax(bo,q.y-1.4f)<.3f))return vmax(bo,q.y-1.4f)+.05f;return vmax(vmax(cuerpo(q,.10f),(q.y-1.15f-(noise(q.x*4.f+T*2.f,q.z*4.f+T)-.5f)*.07f)*.8f),-(q.z+.95f));}
  Mat mat(V3 p,vf id,V3 n,V3 rd)const{V3 q=p-v(c);vf r=vsqrt(q.x*q.x+q.z*q.z);vf an=vatan2(q.z,q.x);vf ce=noise(q.y*70.f,an*2.f);V3 al=rgb(.27f,.275f,.28f)*(.86f+.20f*ce)*(.92f+.16f*gran(q*2.f));vi in=(r<R-.045f)&(q.y<2.45f);al=sel(in,rgb(.20f,.215f,.23f),al);vf bo=vabs(vent(q));al=mixc(al,rgb(.86f,.80f,.70f),sst(.05f,.035f,bo)*sst(-.2f,-.45f,q.z));Mat A=mate(al,.26f,.58f);A.esp=in?F(.10f):A.esp;Mat P=mate(rgb(.020f,.020f,.022f),.38f,.05f),L=mate(rgb(.62f,.50f,.24f),.22f,.5f),S=mate(rgb(.62f,.05f,.03f),.4f,.05f);
    Olla o=t;o.c={0,0,0};o.te=te;Mat m=o.mat(lt(q),id,n,rd);Mat k=elige(id>62.5f,S,L);k=elige(id<61.5f,P,k);k=elige(id<60.5f,A,k);return elige(id<59.5f,m,k);}
};
// ---- COCINA en la Ciudad de México: la estufa de qui-11 y una ventana hacia los volcanes
struct Casa:Base{ Cocina co;Olla o;Expres x;bool ex=false;static constexpr float WX=.9f,WY=5.25f,HX=3.75f,HY=3.12f;
  Casa(){luz.L={-.55f,.75f,-.60f};luz.c={1.75f,1.55f,1.25f};luz.cielo={.24f,.29f,.36f};luz.suelo={.10f,.080f,.062f};luz.cL={.5f,.35f,.8f};luz.contra={.55f,.62f,.70f};luz.lsom=3.6f;luz.pen=8;luz.grosor=.2f;cerca=.2f;lejos=60;eps=.0022f;paso=.88f;pasos=190;psom=24;hayVidrio=true;o.c={0,.655f,0};}
  vf dd(V3 p,vf&id)const{vf d=p.y+9.f;id=F(0);{vf m=vabs(p.z-5.2f)-.6f;V3 w=p-v3(WX,WY,0);vf h=vmax(vabs(w.x)-HX,vabs(w.y)-HY);cual(d,id,vmax(m,-h),1);
      vf f=vmax(vabs(p.z-4.95f)-.16f,vmin(vabs(h+.14f)-.14f,vmax(vabs(w.y-2.3f)-.075f,h)));cual(d,id,f,18);cual(d,id,caja(p-v3(WX,WY-HY-.02f,4.45f),HX+.25f,.10f,.42f,.05f),19);}
    {V3 q=p-v3(1.8f,-4.2f,1.2f);vf bo=caja(q,4.0f,5.0f,3.5f,.1f);if(any(bo<1.2f)){vf k;vf y=co.est(p,k);id=y<d?k:id;d=vmin(d,y);}else cual(d,id,vmax(bo,.3f),2);}
    {V3 q=p-v3(1.8f,-.17f,1.45f);q.x=vabs(q.x)-9.0f;cual(d,id,caja(q,5.05f,.20f,3.12f,.08f),12);cual(d,id,caja(q-v3(0,-4.5f,.15f),5.0f,4.3f,2.9f,.06f),11);}
    { // maceta con romero y jarra en la repisa
      V3 q=p-v3(-2.15f,2.21f,4.35f);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-.9f,vabs(q.y-.8f)-1.0f);if(any(bo<.4f)){cual(d,id,vmin(smax(cono(q,{0,.05f,0},{0,.62f,0},.26f,.36f),vabs(q.y-.34f)-.34f,.03f),disco(q-v3(0,.66f,0),.42f,.06f,.03f)),20);vf h=F(9);for(int i=0;i<9;i++){float a=i*2.4f,r=.10f+.24f*azar(i,3);f3 e={r*1.7f*std::cos(a),1.15f+.5f*azar(i,4),r*1.7f*std::sin(a)*.6f};h=vmin(h,cono(q,{r*.6f*std::cos(a),.6f,r*.5f*std::sin(a)},e,.055f,.03f)-.05f*vabs(noise(q.y*22.f+i*7.f,q.x*9.f)-.3f));}cual(d,id,h*.7f,21);}else cual(d,id,bo+.05f,20);}
    if(ex)x.sol(p,d,id);else o.sol(p,d,id);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf vidrio(V3 p)const{return ex?x.vid(p):o.vid(p);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)nv;V3 rf=rd-n*(2.f*dot(n,rd));return Olla::pasa(c,n,rd,gr,fr,sp,reflejo(rf));}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vi es=(id>1.5f)&(id<12.5f);Mat m=mate(rgb(.3f,.12f,.07f),.4f,.05f);if(any(es))m=co.mat(p,n,rd);
    {V3 pa=rgb(.56f,.42f,.20f)*(.92f+.13f*fbm(p.x*2.f,p.y*2.f,3));V3 mu=sel((p.y<2.05f)&(p.y>0.f),Cocina::azul(p),pa);m=elige((id>.5f)&(id<1.5f),mate(mu,.42f,.045f),m);}
    m=elige((id>17.5f)&(id<18.5f),mate(rgb(.060f,.19f,.22f)*(.9f+.2f*noise3(p*8.f)),.38f,.05f),m);m=elige((id>18.5f)&(id<19.5f),mate(rgb(.44f,.15f,.080f)*(.85f+.3f*gran(p*3.f)),.35f,.05f),m);m=elige((id>19.5f)&(id<20.5f),mate(rgb(.42f,.165f,.085f)*(.8f+.4f*noise3(p*12.f)),.7f,.04f),m);m=elige((id>20.5f)&(id<21.5f),mate(rgb(.075f,.15f,.060f)*(.6f+.9f*noise3(p*17.f)),.6f,.04f,.3f),m);
    vi ol=id>39.5f;if(any(ol)){Mat k=ex?x.mat(p,id,n,rd):o.mat(p,id,n,rd);m=elige(ol,k,m);}return m;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z)*(180/PI),e=vatan2(r.y,vsqrt(r.x*r.x+r.z*r.z))*(180/PI);return DF.en((340.f+1400.f*(.5f+(a-4.2f)*(1/25.f)))*(1/2140.f),(11.3f-e)*(1/18.6f))*1.55f;}
  V3 reflejo(V3 r)const{vf a=vatan2(r.x,-r.z);vf ve=sst(.60f,.42f,vabs(a+.80f))*sst(.10f,.26f,r.y)*sst(.95f,.85f,r.y);vf cr=sst(.02f,.05f,vabs(a+.80f))*sst(.02f,.05f,vabs(r.y-.52f));vf v2=sst(.8f,.3f,vabs(a-1.7f))*sst(-.1f,.3f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(2.6f,2.6f,2.5f)*(ve*cr)+rgb(.35f,.40f,.45f)*v2;}
};
