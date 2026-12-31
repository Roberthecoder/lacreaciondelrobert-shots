#pragma once
#include "pie.h"
#include "micro.h"
static V3 losa(V3 p,float L,V3 a,V3 b,vf&ju){vf x=p.x/L,z=p.z/L;vf ix=vfloor(x),iz=vfloor(z);ju=vmin(.5f-vabs(x-ix-.5f),.5f-vabs(z-iz-.5f))*L;vf k=h2f(hashi(toi(ix)*7+3,toi(iz)*5+1));V3 c=mix(a,b,k*.6f+.4f*fbm(p.x*.25f,p.z*.25f,3));return mix(rgb(.30f,.29f,.27f),c,sst(.10f,.17f,ju));}
// ---- CASA: el pie sobre madera, junto a su blíster de pastillas (sin marca). 1 = 1 cm
struct Casa:Base{Pie p;bool bl=true;f3 ta{0,9,0};float tg=0;float vac=0;float sol=0;f3 bC{-.2f,.05f,-5.4f};float bA=1.22f;
  Casa(){cerca=3;lejos=70;eps=.006f;pasos=150;paso=.86f;psom=36;luz.L={-.62f,.66f,-.34f};luz.c={2.75f,2.35f,1.9f};luz.cielo={.27f,.31f,.38f};luz.suelo={.16f,.10f,.07f};luz.lsom=9;luz.pen=8;luz.grosor=.55f;luz.contra={.5f,.6f,.8f};luz.cL={.7f,.4f,.5f};}
  vf blis(V3 w,vf&id)const{V3 q=ry(w-v(bC),bA);vf d=caja(q,1.45f,.030f,4.55f,.028f);id=F(5);vf X=clamp(vround(q.x/1.3f-.5f)+.5f,-.5f,.5f),Z=clamp(vround(q.z/1.25f),-3.f,3.f);V3 a=v3(q.x-X*1.3f,q.y,q.z-Z*1.25f);vf n=(Z+3.f)*2.f+(X+.5f);vf e=sst(0.f,1.f,vac*14.6f-n);
    vf bo=disco(a-v3(0,.10f,0),.53f,.17f,.10f);d=smin(d,bo,.06f);vf hu=len(v3(a.x,(a.y-.34f)*1.5f,a.z))-.46f;d=smax(d,-(hu+(1.f-e)*.9f),.05f);vf t=disco(a-v3(0,.245f,0),.40f,.105f,.07f)+e*1.2f;cual(d,id,t,6);return d;}
  NOI vf dd(V3 w,vf&id)const{vf d=w.y;id=F(4);vf i;vf x=p.d(w,i);id=x<d?i:id;d=vmin(d,x);if(bl){vf b=len(w-v(bC))-5.4f;if(any(b<.5f)){vf e=blis(w,i);e=b<.5f?vmax(e,b-.2f):b+.2f;id=e<d?i:id;d=vmin(d,e);}else d=vmin(d,b+.2f);
      V3 q=rx(w-v(ta),tg);vf t=disco(q,.40f,.15f,.07f);t=smax(t,-vmax(vabs(q.x)-.022f,.125f-q.y),.02f);cual(d,id,t,7);}return d;}
  NOI vf d(V3 w)const{vf i;return dd(w,i);}
  NOI vf df(V3 w)const{vf i;vf x=dd(w,i);vf ve;if(any(i==4.f)){V3 q=v3(w.z*.11f+4.f,F(0),w.x*.11f+.2f);madera(q,ve);x=x-(i==4.f?ve*.010f:F(0));}return x-(i<4.f?p.relieve(w,i):i==5.f?(noise(w.x*9.f,w.z*9.f)-.5f)*.012f:F(0));}
  NOI Mat mat(V3 w,V3 n,V3)const{vf i;dd(w,i);vf ve;V3 c=madera(v3(w.z*.11f+4.f,F(0),w.x*.11f+.2f),ve);Mat m=mate(c*1.15f,.40f,.045f);if(any(i<4.f))m=elige(i<4.f,p.mat(w,i),m);m=elige(i==5.f,mate(rgb(.58f,.60f,.62f),.30f,.45f),m);m=elige(i>5.5f,mate(rgb(.86f,.85f,.82f),.40f,.05f,.25f),m);return m;}
  NOI V3 fondo(V3 d)const{return rgb(.20f,.15f,.12f);}
};
// ---- LOSETA: pies en la orilla de la alberca (hilera) o en la regadera con sandalias
struct Losa:Base{std::vector<Pie> g;bool sand=false,alb=false;float gotas=0,onda=0;f3 gc{0,0,0};V3 ca=rgb(.26f,.33f,.34f),cb=rgb(.40f,.47f,.46f);
  Losa(){cerca=3;lejos=90;eps=.007f;pasos=150;paso=.86f;psom=34;luz.L={-.52f,.74f,-.36f};luz.c={2.5f,2.35f,2.1f};luz.cielo={.32f,.40f,.46f};luz.suelo={.14f,.17f,.18f};luz.lsom=9;luz.pen=8;luz.grosor=.55f;luz.contra={.5f,.7f,.9f};luz.cL={.7f,.4f,.5f};}
  static vf seg2(vf x,vf z,float x0,float z0,float x1,float z1,vf&h){float bx=x1-x0,bz=z1-z0;vf a=x-x0,b=z-z0;h=sat((a*bx+b*bz)/(bx*bx+bz*bz));return rho2(a-h*bx,b-h*bz);}
  NOI vf dd(V3 w,vf&id,vf&cu)const{vf d=w.y;id=F(4);cu=F(0);if(alb){vf ju;losa(w,9.f,ca,cb,ju);vf bo=-5.2f-w.z;d=smax(d,bo,.8f);vf ag=w.y+1.6f;cual(d,id,ag,5);}
    for(size_t k=0;k<g.size();k++){vf i;vf x=g[k].d(w,i);if(sand){V3 q=g[k].loc(w);vf bb=g[k].bola(q);if(any(bb<2.f)){vf h;vf co=vmin(seg2(q.x,q.z,1.75f,3.7f,-1.2f,10.5f,h),seg2(q.x,q.z,1.75f,3.7f,8.9f,10.8f,h))-.62f;vf ti=smax(x-.24f,vmax(co,vmax(-q.y,q.z-12.f)),.12f);ti=vmin(ti,cap(q,{1.70f,-.2f,2.7f},{1.78f,3.1f,4.1f},.26f));cual(x,i,ti,6);
          vf hh;vf s=seg2(q.x,q.z,3.7f,4.0f,3.9f,20.8f,hh)-(5.25f-1.5f*hh);vf y=vabs(q.y+.88f)-.86f;vf so=smax(s,y,.28f);cual(x,i,so,7);x=bb<2.f?x:bb;}}
      cu=x<d?F((float)k):cu;id=x<d?i:id;d=vmin(d,x);}return d;}
  NOI vf d(V3 w)const{vf i,k;return dd(w,i,k);}
  NOI vf df(V3 w)const{vf i,k;vf x=dd(w,i,k);vf r=F(0);for(size_t j=0;j<g.size();j++){vi m=(i<4.f)&(k==(float)j);if(any(m))r=m?g[j].relieve(w,i):r;}vf ju;losa(w,alb?9.f:7.f,ca,cb,ju);vf mo=(noise(w.x*.9f,w.z*.9f)-.5f)*.03f-sst(.20f,.05f,ju)*.10f;if(gotas>0){vf rr=rho2(w.x-gc.x,w.z-gc.z);mo=mo+gotas*.05f*vsin((rr-onda)*3.2f)*vexp(-(rr-onda)*(rr-onda)*.35f);}
    vf ol=(noise(w.x*.55f+T*.5f,w.z*.8f-T*.35f)+.5f*noise(w.x*1.3f-T*.6f,w.z*1.7f+T*.5f)-.75f)*.38f;return x-(i<4.f?r:i==4.f?mo:i==5.f?ol:i==7.f?vsin(w.y*14.f)*.012f:F(0));}
  NOI Mat mat(V3 w,V3 n,V3)const{vf i,k;dd(w,i,k);vf ju;V3 c=losa(w,alb?9.f:7.f,ca,cb,ju);Mat m=mate(c,alb?.32f:.15f,.055f);for(size_t j=0;j<g.size();j++){vi q=(i<4.f)&(k==(float)j);if(any(q))m=elige(q,g[j].mat(w,i),m);}
    vf ca_=noise(w.x*.5f+T*.4f,w.z*.6f)-noise(w.x*.55f+3.f,w.z*.5f-T*.4f);ca_=vexp(-ca_*ca_*90.f);Mat a=mate(mix(rgb(.03f,.26f,.34f),rgb(.12f,.55f,.62f),ca_*.6f),.06f,.06f);a.ce=rgb(.3f,.9f,1.f);a.emi=ca_*.12f+.05f;m=elige(i==5.f,a,m);m=elige(i==6.f,mate(rgb(.03f,.10f,.17f),.42f,.045f),m);m=elige(i==7.f,mate(sel(vabs(n.y)>.7f,rgb(.10f,.36f,.48f),rgb(.55f,.62f,.62f)),.55f,.04f),m);return m;}
  NOI V3 fondo(V3 d)const{return rgb(.10f,.17f,.20f);}
};
// ---- MESA DEL ESTUDIO: 22 manos derechas, 11 de cada lado; una pluma marca la uña junto a la cutícula
static V3 tonoDe(vf h){V3 c=rgb(.49f,.295f,.20f);c=sel(h>.22f,rgb(.40f,.225f,.14f),c);c=sel(h>.45f,rgb(.58f,.37f,.275f),c);c=sel(h>.68f,rgb(.24f,.130f,.080f),c);return sel(h>.86f,rgb(.13f,.070f,.046f),c);}
struct Mesa22:Base{Man m;float marca=0;f3 plu{0,99,0};static constexpr float PZ=16.5f;
  Mesa22(){m.P={-25.5f,2.36f,-1.f};m.ex={0,0,-1};m.ey={1,0,0};m.ez={0,-1,0};m.manga=1;for(int i=0;i<4;i++){m.mcp[i]=.09f;m.pip[i]=.17f;m.dip[i]=.08f;}m.Tn={-.45f,-.30f,-.84f};m.arma();cerca=4;lejos=210;eps=.010f;pasos=170;paso=.84f;psom=26;luz.L={-.30f,.86f,-.30f};luz.c={2.2f,2.1f,1.95f};luz.cielo={.34f,.38f,.44f};luz.suelo={.20f,.19f,.18f};luz.lsom=12;luz.pen=7;luz.grosor=.5f;luz.contra={.4f,.5f,.7f};luz.cL={.2f,.4f,.9f};luz.niebla=.0050f;}
  V3 celda(V3 w,vf&n)const{vf la=w.x>0.f?F(1):F(0);vf x=-vabs(w.x),z=w.x>0.f?-w.z+PZ*11.f:w.z;vf i=clamp(vfloor(z/PZ),0.f,10.f);n=i+la*11.f;return v3(x,w.y,z-(i+.5f)*PZ);}
  NOI vf dd(V3 w,vf&id,float mar)const{vf d=w.y;id=F(4);vf al=w.y-6.2f;if(plu.y<50){vf p=cono(w,plu,plu+f3{-.35f,.9f,-.25f},.045f,.30f);p=vmin(p,cap(w,plu+f3{-.35f,.9f,-.25f},plu+f3{-4.6f,11.5f,-3.3f},.36f));cual(d,id,p*.9f,5);}if(!any(al<.6f))return vmin(d,al+.4f);vf n;V3 q=celda(w,n);vf i;vf x=m.d(q,i);vf bx=vmax(PZ*.5f-vabs(q.z),0.f)+mar;x=vmin(x,bx);id=x<d?i:id;d=vmin(d,x);return al<.6f?d:vmin(d,al+.4f);}
  NOI vf d(V3 w)const{vf i;return dd(w,i,.7f);} NOI vf ds(V3 w)const{vf i;return dd(w,i,3.f);}
  NOI vf df(V3 w)const{vf i;vf x=dd(w,i,.7f);vf n;V3 q=celda(w,n);return x-(i<3.f?m.relieve(q,i):F(0));}
  NOI Mat mat(V3 w,V3 no,V3)const{vf i;dd(w,i,.7f);vf n;V3 q=celda(w,n);vf h=h2f(hashi(toi(n)*13+5,toi(n)*7+2));V3 te=sel(h2f(hashi(toi(n)*3+1,toi(n)+9))>.5f,rgb(.10f,.20f,.32f),rgb(.42f,.22f,.12f));te=sel(h>.6f,rgb(.36f,.38f,.36f),te);V3 c=mix(rgb(.40f,.41f,.41f),rgb(.47f,.48f,.47f),fbm(w.x*.3f,w.z*.3f,3));vf tap=caja(v3(q.x+15.f,F(0),q.z),10.5f,1.f,7.2f,.8f);c=mixc(c,rgb(.10f,.25f,.29f),sst(.1f,-.1f,tap));Mat r=mate(c,.50f,.04f);
    if(any(i<4.f)){V3 t=sel(n==0.f,rgb(.45f,.258f,.168f),tonoDe(h));Mat pz=m.mat(q,no,i,rgb(.45f,.258f,.168f),te);V3 f_=v3(t.x*(1/.45f),t.y*(1/.258f),t.z*(1/.168f));pz.a=sel(i<.5f,pz.a*f_,pz.a);vf ll=.3f*f_.x+.5f*f_.y+.2f*f_.z;pz.a=sel(i==1.f,pz.a*(.55f+.45f*vmin(ll,1.f)),pz.a);
      if(marca>0){V3 l=m.loc(q);vf u,ww,hh;m.marco(l,0,u,ww,hh);float r3=m.rr[0][3];vf li=sst(.040f,.022f,vabs(u+r3*.62f+ww*ww*.10f))*sst(-r3*.9f+1.8f*r3*marca+.02f,-r3*.9f+1.8f*r3*marca-.02f,ww)*(n==0.f?F(1):F(0));V3 a=l-v(mx(m.J[0][2],m.J[0][3],.7f));li=li*(len(a)<1.4f?F(1):F(0))*(i==1.f?F(1):F(0));pz.a=mixc(pz.a,rgb(.02f,.03f,.10f),li);pz.emi=pz.emi*(1.f-li);}
      r=elige(i<4.f,pz,r);}return elige(i==5.f,mate(rgb(.05f,.09f,.22f),.28f,.06f),r);}
  NOI V3 fondo(V3 d)const{return rgb(.17f,.20f,.24f);}
};
// ---- MANO Y PIE lado a lado, con una regla en milímetros entre los dos. 1 = 1 cm
struct Par:Base{Pie p;Man m;float a=0,b=0;static constexpr float Z0=1.42f,XR=-2.36f,YR=2.62f; // cm que avanzó cada marca
  Par(){p.sano=1;p.dan=0;m.manga=0;m.ex={-1,0,0};m.ey={0,0,-1};m.ez={0,-1,0};for(int i=0;i<4;i++){m.mcp[i]=.09f;m.pip[i]=.17f;m.dip[i]=.08f;}m.Th[1]={-3.0f,4.6f,2.0f};m.Th[2]={-2.7f,7.2f,2.5f};m.Th[3]={-2.4f,9.2f,2.5f};m.ab[0]=-.04f;m.arma();f3 c=mx(m.J[0][2],m.J[0][3],.70f)-m.dr[0][2]*(m.rr[0][3]*.80f);m.P={0,0,0};f3 w=m.mundo(c);m.P={-4.05f-w.x,2.05f-w.y+0.f,Z0-w.z};
    cerca=6;lejos=60;eps=.006f;pasos=150;paso=.86f;psom=34;luz.L={-.55f,.76f,-.20f};luz.c={2.5f,2.3f,2.05f};luz.cielo={.30f,.35f,.42f};luz.suelo={.17f,.14f,.13f};luz.lsom=7;luz.pen=8;luz.grosor=.55f;luz.contra={.4f,.5f,.7f};luz.cL={.7f,.4f,.5f};}
  NOI vf dd(V3 w,vf&id)const{vf d=w.y;id=F(4);vf i;vf x=p.d(w,i);id=x<d?i:id;d=vmin(d,x);x=m.d(w,i);id=x<d?i+10.f:id;d=vmin(d,x);cual(d,id,caja(w-v3(XR,YR-.06f,.45f),.62f,.06f,1.45f,.04f),5);cual(d,id,caja(w-v3(XR,YR-1.42f,.9f),.40f,1.36f,1.2f,.05f),4);return d;}
  NOI vf d(V3 w)const{vf i;return dd(w,i);} NOI vf df(V3 w)const{vf i;vf x=dd(w,i);return x-(i<4.f?p.relieve(w,i):i>9.f?m.relieve(w,i-10.f):F(0));}
  NOI Mat mat(V3 w,V3 n,V3)const{vf i;dd(w,i);Mat r=mate(mix(rgb(.11f,.20f,.25f),rgb(.16f,.27f,.32f),fbm(w.x*.5f,w.z*.5f,3)),.55f,.04f);if(any(i<4.f))r=elige(i<4.f,p.mat(w,i),r);if(any(i>9.f))r=elige(i>9.f,m.mat(w,n,i-10.f,rgb(.45f,.258f,.168f),rgb(.3f,.3f,.3f)),r);
    vf z=Z0-w.z;auto li=[&](float av){return sst(.036f,.018f,vabs(z-av));};vf ma=(i==11.f?li(a):F(0))+(i==1.f?li(b):F(0));r.a=mixc(r.a,rgb(.02f,.03f,.12f),ma);r.emi=r.emi*(1.f-sat(ma));
    V3 c=rgb(.80f,.79f,.74f);vf mm=z*10.f;vf k=vround(mm);vf cinco=vabs(k-vround(k*.2f)*5.f)<.1f?F(1):F(0);vf x=w.x-XR;vf lar=.20f+.12f*cinco;vf tk=sst(.13f,.07f,vabs(mm-k))*sst(.60f,.62f,vabs(x)+lar)*(k>-.5f?F(1):F(0))*(k<17.5f?F(1):F(0));vf ba=sst(-.01f,.01f,z)*(x<0.f?sst(a+.006f,a-.006f,z):sst(b+.006f,b-.006f,z))*sst(.20f,.24f,vabs(x));V3 cb=sel(x<0.f,rgb(.03f,.62f,.60f),rgb(.92f,.44f,.05f));c=mixc(c,cb,ba);c=mixc(c,rgb(.03f,.03f,.04f),tk*(n.y>.6f?F(1):F(0)));Mat re=mate(c,.45f,.045f);re.ce=cb;re.emi=ba*.45f*(1.f-tk);return elige(i==5.f,re,r);}
  NOI V3 fondo(V3 d)const{return rgb(.09f,.13f,.16f);}
};
