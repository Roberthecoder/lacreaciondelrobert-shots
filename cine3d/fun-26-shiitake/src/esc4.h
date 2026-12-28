#pragma once
#include "esc3.h"
// ================= 5. TRONCO de cultivo (ref. ACES UNP-0027): encino inoculado con tapones de cera en hilera; los shiitakes brotan. 1 unidad = 3.5 cm
struct Tronco:Base{ float cre=1; struct S{float x,th,e,t0;Shi s;};std::vector<S> h;
  Tronco(){luz.L={-.55f,.75f,-.40f};luz.c={2.1f,2.05f,1.75f};luz.cielo={.17f,.22f,.19f};luz.suelo={.06f,.055f,.035f};luz.cL={.7f,.45f,.6f};luz.contra={.6f,.7f,.5f};luz.lsom=2.6f;luz.pen=7;luz.grosor=.2f;cerca=.5f;lejos=40;eps=.003f;paso=.80f;pasos=190;luz.niebla=.030f;
    float P[8][5]={{-.15f,-.10f,1.f,0,1.f},{-1.75f,.32f,.80f,.10f,2.3f},{1.50f,.28f,.86f,.06f,3.7f},{-2.9f,-.25f,.9f,.2f,4.4f},{2.85f,-.12f,.72f,.15f,5.2f},{.95f,-.62f,.62f,.22f,6.6f},{-1.15f,-.95f,.70f,.12f,7.3f},{2.1f,-1.05f,.58f,.2f,8.2f}};for(auto&q:P){S a;a.x=q[0];a.th=q[1];a.e=q[2];a.t0=q[3];a.s.se=q[4];a.s.alto=.72f;h.push_back(a);}}
  static constexpr float R0=2.05f; // radio del tronco (14 cm de diámetro)
  static vf cort(V3 p,vf&an){vf y=p.y+R0,r=vsqrt(y*y+p.z*p.z);an=vatan2(p.z,y);vf d=r-R0;return vmax(d,vabs(p.x-.6f)-8.f);}
  static vf bark(vf x,vf an){vf a=noise(an*19.f+(noise(x*1.6f,an*5.f)-.5f)*1.5f,x*.85f),b=noise(an*41.f+x*.5f,x*3.6f),c=noise(an*83.f,x*17.f);vf g=vabs(a*2.f-1.f);return sst(.0f,.42f,g)*.55f+b*.28f+c*.17f;}
  static vf cera(vf x,vf an){vf m=F(9);for(int f=0;f<3;f++){float a0=-1.32f+f*.62f;vf u=x+(f&1)*1.9f+.9f;vf k=vround(u/3.8f);vf dx=u-k*3.8f,da=(an-a0)*R0;m=vmin(m,vsqrt(dx*dx+da*da));}return m;}
  float k(const S&a)const{return eo(a.t0,a.t0+.75f,cre);}
  V3 loc(V3 p,const S&a,float&e)const{float q=k(a);e=a.e*mx(.16f,1.f,q);float th=a.th;f3 b={a.x,-R0+R0*std::cos(th),R0*std::sin(th)};V3 w=rx(p-v(b),-th*.55f);w=w*(1/e);return v3(w.x+.17f,w.y-.30f-a.s.alto+.06f,w.z);}
  struct O{vf d,k,id;};O todo(V3 p,float pad)const{O o;vf an;vf t=cort(p,an);o.d=t*.9f;o.k=F(0);o.id=F(0);vf sue=p.y+4.6f;vi m=sue<o.d;o.d=m?sue:o.d;o.k=m?F(1):o.k;
    // troncos recargados al fondo
    {V3 q=p-v3(.3f,-4.6f,9.f);vf c=vround(q.x/3.6f);c=clamp(c,-4.f,4.f);V3 w=v3(q.x-c*3.6f,q.y,q.z);w=rx(w,.42f);vf d=vmax(vsqrt(w.x*w.x+w.z*w.z)-1.25f,w.y-11.f)*.9f;vi e=d<o.d;o.d=e?d:o.d;o.k=e?F(2):o.k;}
    for(size_t i=0;i<h.size();i++){float e;V3 q=loc(p,h[i],e);vf bo=(len(q+v3(0,.35f,0))-1.62f)*e;if(!any(bo<pad)){o.d=vmin(o.d,vmax(bo,pad));continue;}Shi s=h[i].s;s.ab=mx(.05f,.35f+.6f*azar(i,8),k(h[i]));vf id;vf d=vmax(s.d(q,id)*e,bo);vi g=d<o.d;o.d=g?d:o.d;o.k=g?F(10.f+i):o.k;o.id=g?id:o.id;}return o;}
  vf d(V3 p)const{return todo(p,.2f).d;} vf ds(V3 p)const{return todo(p,.9f).d;}
  vf df(V3 p)const{O o=todo(p,.2f);vf x=F(0);if(any(o.k<.5f)){vf an;cort(p,an);vf c=cera(p.x,an);vf ce=sst(.24f,.20f,c);x=o.k<.5f?mix((bark(p.x,an)-.6f)*.11f,F(.045f)-c*.10f,ce):x;}x=(o.k>1.5f)&(o.k<2.5f)?noise(p.x*5.f,p.y*1.2f)*.10f:x;x=(o.k>.5f)&(o.k<1.5f)?noise(p.x*3.f,p.z*3.f)*.16f:x;for(size_t i=0;i<h.size();i++){vi m=(o.k>i+9.5f)&(o.k<i+10.5f);if(!any(m))continue;float e;V3 q=loc(p,h[i],e);Shi s=h[i].s;s.ab=mx(.05f,.35f+.6f*azar(i,8),k(h[i]));x=m?s.fino(q,o.id)*e:x;}return o.d-x;}
  Mat mat(V3 p,V3 n,V3)const{O o=todo(p,.2f);vf an;cort(p,an);vf b=bark(p.x,an);V3 c=mix(rgb(.040f,.030f,.024f),rgb(.215f,.180f,.145f),sst(.15f,.95f,b));vf li=fbm(p.x*1.6f+4.f,an*3.5f,4);c=mixc(c,rgb(.27f,.33f,.25f),sst(.56f,.66f,li)*sst(.3f,.7f,b)*.75f);c=mixc(c,rgb(.10f,.15f,.035f),sst(.60f,.70f,fbm(p.x*1.1f,an*2.2f+8.f,4))*.8f);vf ce=sst(.23f,.20f,cera(p.x,an));c=mixc(c,rgb(.62f,.58f,.46f),ce);Mat m=mate(c,.78f,.035f);m.rug=mix(F(.80f),F(.35f),ce);
    V3 ho=mix(rgb(.055f,.030f,.014f),rgb(.24f,.12f,.045f),noise(p.x*2.2f,p.z*2.2f)*.7f+noise(p.x*6.f,p.z*6.f)*.3f);m=elige((o.k>.5f)&(o.k<1.5f),mate(ho,.8f,.03f),m);m=elige((o.k>1.5f)&(o.k<2.5f),mate(rgb(.105f,.088f,.070f)*(.5f+.9f*noise(p.x*4.f,p.y*1.3f)),.8f,.03f),m);
    for(size_t i=0;i<h.size();i++){vi e=(o.k>i+9.5f)&(o.k<i+10.5f);if(!any(e))continue;float es;V3 q=loc(p,h[i],es);m=elige(e,h[i].s.mat(q,o.id),m);}return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*5.f+2.f,r.y*4.f,3);V3 c=mix(rgb(.020f,.032f,.016f),rgb(.14f,.20f,.085f),sst(.25f,.75f,n)*sst(-.25f,.35f,r.y));for(int i=0;i<12;i++){float bx=azar(i,1)*1.0f-.5f,by=azar(i,2)*.8f-.12f,br=.030f+.045f*azar(i,3);vf d=vsqrt((r.x-bx)*(r.x-bx)+(r.y-by)*(r.y-by));c=c+rgb(.22f,.27f,.12f)*(sst(br,br*.75f,d)*(.2f+.6f*azar(i,4)));}return c;}
};
// ================= 6. HIFA del shiitake con fíbula, tabique y dos núcleos por célula (ref. PMC6737286). 1 unidad = 1 µm
struct Hifas:Base{ float cor=0,bri=0;
  Hifas(){luz.L={-.5f,.75f,-.6f};luz.c={2.5f,2.4f,2.2f};luz.cielo={.20f,.24f,.32f};luz.suelo={.05f,.045f,.05f};luz.cL={.5f,.4f,.8f};luz.contra={.65f,.70f,.80f};luz.lsom=5.f;luz.pen=7;luz.grosor=.8f;cerca=1.f;lejos=70;eps=.006f;paso=.82f;pasos=190;luz.niebla=.022f;}
  static constexpr float R=1.75f,W=.36f;
  static vf eje(vf y){return .35f*vsin(y*.33f+.4f);} 
  vf hilo(V3 p,vf&in)const{V3 q=v3(p.x-eje(p.y),p.y,p.z);vf r=vsqrt(q.x*q.x+q.z*q.z);vf cu=.10f*vexp(-q.y*q.y*1.2f);vf ex=r-R-cu;vf t=vsqrt((q.x-R*.92f)*(q.x-R*.92f)+q.y*q.y);vf fi=vsqrt((t-1.12f)*(t-1.12f)+q.z*q.z)-.60f;ex=smin(ex,fi,.30f);in=ex+W;vf d=ex;if(cor>0){float yc=mx(11.f,-6.5f,cor);d=smax(d,-vmax(p.z+.02f,yc-p.y),.03f);}return d;}
  vf dd(V3 p,vf&id)const{vf in;vf d=hilo(p,in);id=F(0);static const float P[9][6]={{-9,-14,5,-3.6f,14,7},{8,-14,6,4.4f,14,4.6f},{-2,-14,9,3,14,10},{-12,-3,8,12,4,9.5f},{-12,8,7.5f,12,1,11},{-7,-14,11,-9,14,9},{10,-14,11,9,14,12},{-12,-9,10,12,-5,7.5f},{-4,-14,13,-6,14,14}};for(int i=0;i<9;i++){vf q=cap(v3(p.x+.9f*vsin(p.y*.31f+(float)i*2.f),p.y+.8f*vsin(p.x*.35f+(float)i),p.z),{P[i][0],P[i][1],P[i][2]},{P[i][3],P[i][4],P[i][5]},1.35f+.3f*azar(i,2));id=q<d?F(1):id;d=vmin(d,q);}return d*.9f;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-noise3(p*2.3f)*.035f-noise3(p*6.f)*.012f;}
  static vf nuc(vf x,vf y,vf&l){vf m=F(9);l=F(9);static const float N[4][2]={{-.30f,3.9f},{.35f,6.2f},{.30f,-3.6f},{-.35f,-6.0f}};for(auto&n:N){vf dx=x-n[0],dy=y-n[1];vf d=vsqrt(dx*dx*1.5f+dy*dy)-.80f;m=vmin(m,d);l=vmin(l,vsqrt((dx-.2f)*(dx-.2f)+(dy-.15f)*(dy-.15f))-.24f);}return m;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,in;dd(p,id);hilo(p,in);vi co=(n.z<-.88f)&(p.z>-.12f)&(p.z<.06f)&(id<.5f)&(p.y>mx(11.f,-6.5f,cor)-.1f);if(cor<=0)co=CERO;vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);vf g=gran(p,2.4f);Mat H=mate(mix(rgb(.27f,.245f,.19f),rgb(.52f,.485f,.39f),g),.42f,.05f,.45f);H.emi=bo*.45f;H.ce=rgb(.66f,.70f,.70f);H=elige(id>.5f,mate(rgb(.20f,.205f,.20f),.5f,.04f,.35f),H);
    V3 q=v3(p.x-eje(p.y),p.y,p.z);vf fib=vabs(vsin(in*42.f+noise(p.y*1.7f,p.x*2.f)*3.f)),f2=noise(p.y*7.f+in*4.f,in*24.f);V3 pa=mix(rgb(.52f,.23f,.040f),rgb(.98f,.62f,.17f),fib*.55f+f2*.45f);vf ww=sst(-.03f,.03f,in);vf lu;vf nu=nuc(q.x,q.y,lu);V3 ci=mix(rgb(.050f,.052f,.070f),rgb(.21f,.20f,.21f),gran(p,3.3f));vf va=vsqrt((q.x-.5f)*(q.x-.5f)+(q.y-1.7f)*(q.y-1.7f)*.6f)-.50f,va2=vsqrt((q.x+.5f)*(q.x+.5f)+(q.y+1.6f)*(q.y+1.6f)*.7f)-.45f;ci=mixc(ci,rgb(.045f,.095f,.13f),sst(.05f,-.05f,vmin(va,va2)));ci=mixc(ci,rgb(.30f,.24f,.42f)*(.75f+.5f*g),sst(.05f,-.05f,nu));ci=mixc(ci,rgb(.55f,.42f,.68f),sst(.04f,-.04f,lu));
    // tabique con poro y engrosamiento a cada lado (dolíporo), y tabique de la fíbula
    vf ty=vabs(q.y);vf por=vabs(q.x);vf tab=sst(.15f,.11f,ty)*sst(.13f,.17f,por)*sst(R-W+.2f,R-W,por);vf dol=vsqrt((por-.26f)*(por-.26f)+ty*ty)-.21f;tab=vmax(tab,sst(.04f,-.04f,dol));vf t2=sst(.10f,.06f,vabs((q.x-R*.92f)*.35f-(q.y-1.02f)))*sst(R-.1f,R+.1f,q.x)*0.f;tab=vmax(tab,t2);ci=mixc(ci,pa,tab);Mat C=mate(mix(ci,pa,ww),.45f,.045f,.25f);C.emi=F(bri)*sat(ww)*(.45f+.4f*f2);C.ce=rgb(1.0f,.62f,.16f);return elige(co,C,H);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+2.f,r.y*3.f,3);return mix(rgb(.008f,.010f,.018f),rgb(.045f,.055f,.075f),n);}
};
// ================= 7. LENTINANO: triple hélice dextrógira de cadenas β-1,3 de glucosa con 2 ramas β-1,6 cada 5 azúcares. Esquema
struct Molec:Base{ float calor=0,ti=0;int nh=1; // calor: el frente de separación baja de arriba hacia abajo
  Molec(){luz.L={-.5f,.70f,-.65f};luz.c={2.5f,2.4f,2.25f};luz.cielo={.22f,.26f,.32f};luz.suelo={.06f,.05f,.05f};luz.cL={.6f,.3f,.7f};luz.contra={.9f,.75f,.5f};luz.lsom=2.f;luz.pen=7;luz.grosor=.25f;cerca=.8f;lejos=36;eps=.004f;paso=.70f;pasos=230;}
  static constexpr float H=.68f,R0=.84f;
  vf sep(vf y)const{if(calor<=0)return F(0);float yf=8.f-calor*19.f;return sst(yf,yf+4.f,y);}
  struct O{vf d,k;}; // k: 0 cadena 1 oxígeno 2 rama · + 10*s
  O todo(V3 p)const{O o;o.d=F(9);o.k=F(0);vf jy=vround(p.y/H);for(int s=0;s<3;s++){float a0=s*2.0943951f;for(int dj=-1;dj<=1;dj++){vf j=jy+(float)dj;auto ce=[&](vf jj,V3&e){vf y=jj*H;vf u=sep(y);vf an=jj*1.04719755f+a0+ti;vf R=R0*(1.f-.30f*u);vf wx=vsin(y*.75f+s*2.1f+T*1.1f)*.42f+vsin(y*1.7f+(float)s)*.16f;vf wz=vcos(y*.62f+s*1.3f+T*.9f)*.5f;float dx=(s-1)*2.35f,dz=s==1?-.7f:.5f;V3 c=v3(R*vcos(an)+u*(dx+wx),y,R*vsin(an)+u*(dz+wz));e=v3(vcos(an),F(0),vsin(an));return c;};V3 er,er2;V3 c=ce(j,er),c2=ce(j+1.f,er2);V3 q=p-c;vf far=len(q)-1.25f;if(!any(far<.6f)){o.d=vmin(o.d,vmax(far,.5f));continue;}
        // anillo de glucosa (silla): plano formado por y y la tangente
        V3 et=v3(-er.z,F(0),er.x);auto ani=[&](V3 w,V3 a,V3 b,V3 nn,float r,vf&ox){vf x=dot(w,a),y=dot(w,b),z=dot(w,nn);vf ang=vatan2(y,x);vf k=vround(ang/1.04719755f);vf par=1.f-2.f*vabs(k-2.f*vround(k*.5f));vf ca=vcos(k*1.04719755f),sa=vsin(k*1.04719755f);vf xx=x*ca+y*sa,yy=y*ca-x*sa;z=z-par*.055f*(1.f-vabs(yy)*4.f);vf ve=vsqrt((xx-r)*(xx-r)+yy*yy+z*z)-.088f;vf xe=(xx-r)+vabs(yy)*.57735f;vf ar=vsqrt(xe*xe*.75f+z*z)-.048f;ox=vabs(k-2.f)<.5f?ve:F(9);return vmin(ve-(vabs(k-2.f)<.5f?F(.018f):F(0)),vmax(ar,vabs(yy)-r*.52f));};
        V3 b=et*F(.76f)+v3(F(0),F(.65f),F(0)),a=et*F(.65f)-v3(F(0),F(.76f),F(0));vf ox;vf r=ani(q,a,b,er,.330f,ox);vf k=ox<r+.02f?F(1):F(0);
        // enlace al siguiente azúcar (oxígeno en medio)
        V3 p0=c+b*F(.33f),p1=c2-(v3(-er2.z,F(0),er2.x)*F(.76f)+v3(F(0),F(.65f),F(0)))*F(.33f);V3 pa=p-p0,ba=p1-p0;vf h=sat(dot(pa,ba)/vmax(dot(ba,ba),1e-5f));vf en=len(pa-ba*h)-.046f;vf om=len(p-(p0+p1)*F(.5f))-.10f;k=om<vmin(r,en)?F(1):k;r=vmin(r,vmin(en,om));
        // rama
        vf m5=j+(float)(s*2);m5=m5-5.f*vfloor(m5/5.f);vi ra=(m5<.5f)|((m5>1.5f)&(m5<2.5f));if(any(ra)){V3 c3=c+er*F(.92f)-a*F(.34f);V3 p3=c+er*F(.05f)-a*F(.32f);V3 pb=p-p3,bb=c3-er*F(.26f)-p3;vf h2=sat(dot(pb,bb)/vmax(dot(bb,bb),1e-5f));vf e2=len(pb-bb*h2)-.044f;vf o2;vf r2=ani(p-c3,er,v3(F(0),F(.94f),F(0))+et*F(.34f),et*F(.94f)-v3(F(0),F(.34f),F(0)),.275f,o2);vf z=vmin(e2,r2);vi g=ra&(z<r);k=g?(o2<r2+.02f?F(1):F(2)):k;r=g?z:r;}
        vi g=r<o.d;o.d=g?r:o.d;o.k=g?k+10.f*s:o.k;}}return o;}
  vf fib(V3 p)const{vf d=F(9);if(calor>0)return d;for(int i=0;i<6;i++){float x=-6.f+i*2.6f,z=5.2f+2.2f*azar(i,3);f3 a={x-1.5f,-14,z},b={x+1.5f,14,z+1};V3 q=v3(p.x+.4f*vsin(p.y*.5f+(float)i),p.y,p.z);vf t=cap(q,a,b,.75f);d=vmin(d,t-.10f*vsin(p.y*3.1f+(q.x-x)*2.6f+(float)i));}return d*.8f;}
  vf d(V3 p)const{vf bo=vsqrt(p.x*p.x+p.z*p.z)-(calor>0?4.6f:2.3f);vf m=any(bo<.3f)?todo(p).d:bo;m=vmax(m,bo);return vmin(m,fib(p));} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{O o=todo(p);vf f=fib(p);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.6f);vf s=vfloor(o.k*.1f+.02f);vf k=o.k-s*10.f;V3 c=sel(s<.5f,rgb(.80f,.40f,.075f),sel(s<1.5f,rgb(.78f,.56f,.20f),rgb(.66f,.27f,.10f)));c=sel((k>.5f)&(k<1.5f),rgb(.62f,.075f,.045f),c);c=sel(k>1.5f,c*F(.55f)+rgb(.26f,.25f,.20f),c);Mat M=mate(c,.30f,.05f,.35f);M.emi=bo*(.28f+.5f*calor);M.ce=sel(k>0.f,rgb(1.f,.62f,.25f),rgb(1.f,.62f,.25f));Mat G=mate(rgb(.30f,.16f,.045f),.5f,.04f,.4f);return elige(f<o.d,G,M);}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+2.f,r.y*3.f-(calor>0?T*.35f:0.f),3);vf c=vexp(-(r.x*r.x*2.f+r.y*r.y*1.2f));V3 a=mix(rgb(.010f,.013f,.022f),rgb(.060f,.055f,.055f),n*.6f+c*.5f);V3 h=mix(rgb(.028f,.010f,.006f),rgb(.30f,.085f,.020f),n*.55f+sst(.5f,-.6f,r.y)*.6f);return mix(a,h,F(ss(0,.35f,calor)));}
};
// ================= 8. CORTE DE PIEL (ref. histología PMC12055308 / PMC4808700). 1 unidad = 10 µm
static inline void voro(vf x,vf y,vf&d1,vf&bor,vf&id){vf ix=vfloor(x),iy=vfloor(y);d1=F(9);vf d2=F(9);id=F(0);for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){vf cx=ix+(float)i,cy=iy+(float)j;vi h=hashi(toi(cx)+31,toi(cy)+17);vf a=h2f(h),b=h2f(h*5+7);vf dx=cx+.15f+.7f*a-x,dy=cy+.15f+.7f*b-y;vf d=vsqrt(dx*dx+dy*dy);vi m=d<d1;d2=m?d1:vmin(d2,d);id=m?h2f(h*11+3):id;d1=m?d:d1;}bor=d2-d1;}
struct Linf{f3 c;float r;};
struct Piel:Base{ float dil=0,roja=0; std::vector<Linf> L; f3 mast{-3.05f,-1.35f,-.55f}; float flujo=0; bool cel=true;
  Piel(){luz.L={-.45f,.85f,-.55f};luz.c={2.4f,2.25f,2.0f};luz.cielo={.24f,.26f,.31f};luz.suelo={.09f,.055f,.05f};luz.cL={.6f,.4f,.7f};luz.contra={.6f,.5f,.5f};luz.lsom=4.f;luz.pen=7;luz.grosor=.8f;cerca=1.f;lejos=60;eps=.006f;paso=.85f;pasos=170;hayVidrio=true;}
  float ra()const{return mx(.72f,1.34f,dil);}
  static vf cres(vf x){return 2.3f+1.35f*vsin(x*.92f+.6f)+.35f*vsin(x*2.1f+1.f);} // límite epidermis–dermis
  vf sup(V3 p)const{return 7.0f+.30f*vsin(p.x*.55f+.4f)+.22f*vsin(p.z*.8f+p.x*.3f)+(noise(p.x*1.1f,p.z*1.1f)-.5f)*.35f+.55f*roja*vexp(-(p.x)*(p.x)*.045f);}
  static vf ejeV(vf x){return -3.7f+.35f*vsin(x*.45f+.3f);}
  vf vaso(V3 p)const{float r=ra();vf y=p.y-ejeV(p.x);vf d=vsqrt(y*y+(p.z+.25f)*(p.z+.25f))-r;float rc=mx(.34f,.55f,dil);/* asas capilares que suben a las papilas */static const float X[2]={-1.62f+0.f,5.2f};for(int i=0;i<2;i++){float x0=i?4.72f:-2.1f;float top=1.9f;vf dx=vabs(p.x-x0)-.86f;vf yy=p.y-top;vf arc=vsqrt(sq(vsqrt((p.x-x0)*(p.x-x0)+vmax(yy,0.f)*vmax(yy,0.f))-.86f)+(p.z+.15f)*(p.z+.15f));vf rec=vsqrt(dx*dx+(p.z+.15f)*(p.z+.15f)+sq(vmax(-(p.y+3.6f),0.f)));vf a=(yy>0.f?arc:rec)-rc;d=smin(d,a,.30f);}(void)X;return d;}
  static vf sq(vf a){return a*a;}
  vf vidrio(V3 p)const{return vaso(p)*.9f;}
  // glóbulos rojos: discos bicóncavos que corren en fila
  vf glob(V3 p,int c)const{float r=ra();vf y=p.y-ejeV(p.x),z=p.z+.25f;float vel=flujo*(1.f+.25f*c)+c*.47f;float P=mx(1.10f,.98f,dil);vf u=p.x-vel;vf i=vround(u/P);vi h=hashi(toi(i)*7+c*31+5,CERO+c+3);vf a=h2f(h)*6.283f,b=h2f(h*5+7),t=h2f(h*11+3);vf ro=(r-.42f)*vsqrt(b)*(c?1.f:.45f);V3 q=v3(u-i*P,y-ro*vcos(a),z-ro*vsin(a));vf ca=vcos(t*3.f),sa=vsin(t*3.f);q=v3(q.x*ca-q.y*sa,q.y*ca+q.x*sa,q.z);vf rr=vsqrt(q.y*q.y+q.z*q.z);vf gr=.004f+.040f*sst(.02f,.22f,rr);vf dx=vmax(vabs(q.x)-gr,0.f),dr=vmax(rr-.27f,0.f);return (vsqrt(dx*dx+dr*dr)-.085f)*.60f;}
  struct O{vf d,k;};O todo(V3 p)const{O o;vf bl=vmax(-p.z,p.y-sup(p))*.85f;vf vs=vaso(p);bl=smax(bl,-(vs-.16f),.12f);o.d=bl;o.k=F(0);auto pon=[&](vf d,float k){vi m=d<o.d;o.d=m?d:o.d;o.k=m?F(k):o.k;};if(any(vs<.3f)){vf g=glob(p,0);g=vmin(g,glob(p,1));if(dil>.25f)g=vmin(g,glob(p,2));g=vmax(g,vs+.05f);pon(vmin(g,F(.28f)),1);}else pon(vmax(vs,.15f),1);
    if(cel){V3 q=p-v(mast);vf bo=len(q)-1.0f;vf m=bo;if(any(bo<.4f)){m=elip(q,.92f,.70f,.62f);m=smin(m,cap(q,{-.5f,-.1f,0},{-1.35f,-.55f,-.05f},.13f),.35f);m=smin(m,cap(q,{.4f,.2f,0},{1.25f,.65f,-.05f},.12f),.35f);m=smin(m,cap(q,{-.35f,.3f,0},{-.8f,1.0f,0},.11f),.3f);}pon(m,2);}
    for(auto&l:L){if(l.r<.03f)continue;V3 q=p-v(l.c);vf bo=len(q)-l.r;pon(bo,3);}return o;}
  vf d(V3 p)const{return todo(p).d;}
  vf df(V3 p)const{O o=todo(p);vf x=o.k<.5f?(p.z<.05f?noise(p.x*5.f,p.y*5.f)*.03f:noise3(p*2.2f)*.12f):o.k<1.5f?F(0):o.k<2.5f?noise3(p*5.5f)*.10f:noise3(p*6.5f)*.10f;return o.d-x;}
  Mat mat(V3 p,V3 n,V3 rd)const{O o=todo(p);vf nv=sat(-dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.4f);vf su=sup(p);vf cr=cres(p.x);vf y=p.y;vf pro=su-y; // profundidad
    // dermis: haces de colágeno ondulados
    vf w=fbm(p.x*.7f+2.f,y*.9f,3);vf fi=noise((y+w*2.6f)*5.5f+p.x*.8f,p.x*.9f+w*3.f),f2=noise((y-w*2.2f)*11.f-p.x*2.f,p.x*1.6f);V3 de=mix(rgb(.36f,.155f,.130f),rgb(.70f,.44f,.37f),sst(.2f,.8f,fi*.65f+f2*.35f));vf d1,b1,i1;voro(p.x*.62f+4.f,y*.62f,d1,b1,i1);de=mixc(de,rgb(.20f,.095f,.17f),sst(.13f,.08f,d1)*(i1<.45f?F(.8f):F(0)));
    // epidermis: queratinocitos con núcleo; las de abajo, más apretadas; arriba se aplanan
    vf pl=sst(3.2f,1.0f,pro);vf esY=mix(F(1.0f),F(2.1f),pl);(void)esY;vf vx=p.x*.92f+9.f,vy=pro*.95f-pl*pl*1.0f;voro(vx,vy,d1,b1,i1);V3 ce=mix(rgb(.52f,.24f,.17f),rgb(.68f,.37f,.27f),i1);vf bas=sst(1.3f,.2f,y-cr);ce=mixc(ce,rgb(.27f,.115f,.105f),bas*.65f);ce=mixc(ce,rgb(.15f,.055f,.115f),sst(.27f,.20f,d1)*(1.f-pl*.5f));ce=mixc(ce,rgb(.82f,.55f,.43f),sst(.10f,.02f,b1)*.7f);
    vf cor=sst(.95f,.75f,pro);vf ho=vabs(vsin(pro*19.f+noise(p.x*1.3f,pro*2.f)*5.f));V3 co=mix(rgb(.45f,.24f,.15f),rgb(.80f,.60f,.44f),ho);V3 c=mix(de,ce,sst(-.06f,.06f,y-cr));c=mixc(c,co,cor);c=c*mix(v3(1,1,1),v3(1.15f,.80f,.76f),F(roja*.6f));
    V3 ar=pielc(v3(p.x,p.z,p.z),18.f,.15f);ar=mixc(ar,rgb(.43f,.075f,.055f),F(roja*.8f));c=sel(p.z>.12f,ar,c);Mat m=mate(c,.55f,.04f,.35f);
    Mat G=mate(rgb(.52f,.022f,.014f),.30f,.05f,.45f);G.emi=bo*.25f;G.ce=rgb(1.f,.20f,.12f);m=elige((o.k>.5f)&(o.k<1.5f),G,m);vf g=gran(p,4.5f);Mat Ma=mate(mix(rgb(.30f,.17f,.05f),rgb(.86f,.62f,.20f),g),.36f,.05f,.5f);Ma.emi=bo*.5f;Ma.ce=rgb(1.f,.75f,.30f);m=elige((o.k>1.5f)&(o.k<2.5f),Ma,m);Mat Li=mate(mix(rgb(.12f,.10f,.30f),rgb(.34f,.33f,.66f),g),.36f,.05f,.5f);Li.emi=bo*.65f;Li.ce=rgb(.50f,.60f,1.f);return elige(o.k>2.5f,Li,m);}
  V3 fondo(V3 r)const{vf l=sst(-.05f,.5f,r.y);return mix(rgb(.030f,.026f,.030f),rgb(.16f,.17f,.20f),l);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*1.6f);V3 rf=rd-n*(2.f*dot(n,rd));return c*mix(v3(.95f,.72f,.66f),v3(.62f,.22f,.18f),bo)+rgb(.85f,.32f,.25f)*(bo*.42f)+fondo(rf)*(fr*.6f)+rgb(1,1,1)*(sp*.7f)+rgb(.10f,.018f,.012f)*sat(gr*.35f);}
};
// ================= 9. FRANCIA en relieve (Natural Earth 1:10m + elevación Terrain Tiles)
static Tex TA,TM,TT;
struct Francia:Base{ float sube=1,luzf=1;
  Francia(){luz.L={-.65f,.55f,.35f};luz.c={2.6f,2.35f,1.95f};luz.cielo={.17f,.22f,.31f};luz.suelo={.04f,.05f,.06f};luz.cL={.5f,.4f,.8f};luz.contra={.3f,.4f,.5f};luz.lsom=1.2f;luz.pen=7;cerca=.5f;lejos=40;eps=.0040f;paso=.42f;pasos=300;}
  vf alt(V3 p,vf&ti,vf&fr,vf&h)const{const float A=1091.f/1200;vf u=p.x*.1f+.5f,w=.5f-p.z*.1f/A;vi in=(u>0.f)&(u<1.f)&(w>0.f)&(w<1.f);ti=in?TT.en(u,w):F(0);fr=in?TM.en(u,w):F(0);h=in?TA.en(u,w):F(0);vf r=fbm(p.x*7.f,p.z*7.f,4);return sst(.3f,.7f,ti)*(.045f+.02f*r)+h*h*.80f*ti+sst(.12f,.88f,fr)*.20f*sube-.02f;}
  vf dd(V3 p,vf&id)const{vf a,b,h;vf d=p.y-alt(p,a,b,h);vf m=p.y;id=d<m?F(0):F(1);return vmin(d,m);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-(i>.5f?noise(p.x*9.f+T*.3f,p.z*9.f)*.006f:F(0));}
  Mat mat(V3 p,V3 n,V3)const{vf id,ti,fr,h;dd(p,id);alt(p,ti,fr,h);vf f=fbm(p.x*3.f,p.z*3.f,4);vf q=sst(.4f,.6f,fr);V3 a=mix(rgb(.085f,.110f,.045f),rgb(.27f,.215f,.105f),f);a=mixc(a,rgb(.30f,.24f,.16f),sst(.35f,.62f,h));a=mixc(a,rgb(.68f,.68f,.68f),sst(.62f,.80f,h));V3 g=rgb(.085f,.090f,.092f)*(.7f+.6f*f);V3 c=mix(g,a,q);vf be=q*sst(.72f,.45f,n.y);c=mixc(c,rgb(.45f,.34f,.20f),be);Mat L=mate(c,.85f,.03f);L.emi=sst(.10f,.45f,fr)*sst(.85f,.5f,fr)*luzf*.7f;L.ce=rgb(1.f,.62f,.25f);Mat M=mate(mix(rgb(.010f,.030f,.050f),rgb(.025f,.085f,.105f),sst(0.f,.3f,ti)),.28f,.05f);return elige(id<.5f,L,M);}
  V3 fondo(V3)const{return rgb(.006f,.012f,.020f);}
};
