#pragma once
#include "mundo.h"
// ================= MACETA de barro con potos, hongos, mano, perrito y juguetes. 1 unidad = 1 cm; la tierra está en y=0
static Tex TB,TF;
static constexpr float ATX=11.6f,ATZ=-6.5f;
struct Ter{f3 p;float r;float mi;};
struct Maceta:Base{ std::vector<Ter> ter; bool bolsa=false; static V3 lbol(V3 p){return rx(rz(p-v3(9.2f,15.4f,-1.5f),.98f),-.50f);}
  static vf bolD(V3 p,vf&lab){V3 q=lbol(p);vf bo=len(q-v3(0,1.f,0))-13.f;lab=F(0);if(!any(bo<1.2f))return bo;vf ta=sst(-9.5f,-3.f,q.y);vf gz=.9f+2.5f*ta*sst(10.f,5.f,q.y)*vsqrt(vmax(1.f-q.x*q.x*(1/44.f),.02f));vf d;vf plg=vsin(q.x*1.7f+q.y*.6f+noise3(q*.4f)*7.f)*.10f+vsin(q.y*2.1f-q.x*.7f+noise3(q*.5f)*5.f)*.07f;V3 w=v3(vabs(q.x)-5.9f,vabs(q.y-.0f)-9.2f,vabs(q.z)-gz-plg);d=vmax(vmax(w.x,w.y),w.z*.75f);d=smax(vmax(w.x,w.y),w.z*.75f,1.6f);vf hu=vmax(vmax(vabs(q.x)-5.2f,vabs(q.z)-gz+.35f),q.y+6.0f);d=smax(d,-hu,.25f);return d*.80f;}
  std::vector<Hg> h; std::vector<HP> k; std::vector<Hj> hj; std::vector<std::array<f3,3>> pec; Mano m; float mic=0,perro=0,jug=0,hum=.25f,nivel=0,olf=0; f3 per{-15.f,6.8f,-3.6f}; float atom=0,gat=0; bool planta=true,barro=true,afuera=true; float dia=1;
  Maceta(){luz.L={-.62f,.74f,-.42f};luz.c={2.45f,2.15f,1.70f};luz.cielo={.30f,.36f,.42f};luz.suelo={.14f,.095f,.06f};luz.cL={.75f,.35f,.6f};luz.contra={.75f,.68f,.42f};luz.lsom=7.f;luz.pen=7;luz.grosor=.5f;cerca=1.f;lejos=170;eps=.006f;paso=.82f;pasos=190;psom=24;
    auto H=[&](f3 b,f3 c,f3 d,f3 n,float L,int id,float cu,float pl){hj.push_back(hoja(c,d,n,L,id,cu,pl));f3 q=c;pec.push_back({b,mx(b,c,.55f)+f3{0,1.4f,0},q});};
    H({.3f,0,1.2f},{-3.4f,11.8f,.4f},{-.82f,.16f,-.48f},{-.10f,.80f,-.60f},8.6f,1,.10f,.24f);H({.7f,0,1.5f},{3.6f,9.6f,-.2f},{.74f,-.02f,-.66f},{.15f,.80f,-.58f},9.0f,2,.10f,.22f);H({.2f,0,1.9f},{-1.0f,12.5f,1.6f},{-.42f,.25f,-.72f},{0,.72f,-.70f},9.2f,3,.12f,.24f);
    H({.9f,0,2.2f},{4.6f,12.8f,3.0f},{.80f,.28f,-.40f},{-.1f,.86f,-.5f},8.8f,4,.12f,.24f);H({-.2f,0,2.2f},{-5.2f,14.2f,3.6f},{-.86f,.18f,-.26f},{.05f,.88f,-.46f},8.6f,5,.14f,.24f);H({.4f,0,2.6f},{1.4f,16.f,3.2f},{.20f,.42f,-.62f},{0,.66f,-.74f},8.8f,6,.14f,.24f);
    H({0,0,2.8f},{-3.4f,16.4f,5.0f},{-.62f,.50f,-.1f},{.1f,.75f,-.65f},8.2f,7,.12f,.24f);H({.9f,0,2.8f},{6.4f,17.0f,5.6f},{.7f,.45f,-.1f},{-.1f,.8f,-.6f},8.4f,8,.12f,.24f);H({.3f,0,3.f},{.2f,20.5f,5.0f},{-.15f,.80f,-.35f},{0,.42f,-.9f},8.0f,9,.12f,.22f);}
  void pon(){k.clear();for(auto&x:h)k.push_back(forma(x.s));}
  std::vector<Hj> secas;
  vf micel(vf x,vf z)const{if(mic<=0)return F(0);vf m=F(0);const f3 C[4]={{.6f,0,-4.7f},{-3.4f,0,-4.9f},{3.6f,0,-3.4f},{-1.4f,0,-2.6f}};const float R[4]={2.1f,1.5f,1.7f,1.4f};for(int i=0;i<4;i++){vf r=vsqrt((x-C[i].x)*(x-C[i].x)+(z-C[i].z)*(z-C[i].z));vf an=noise(x*1.7f+i*5.f,z*1.7f)*.9f+noise(x*5.f,z*5.f)*.45f;m=vmax(m,sst(R[i]*mic,R[i]*mic*.35f,r+an-.55f));}return m*sst(.28f,.62f,fbm(x*2.3f+4.f,z*2.3f,3)+.12f);}
  vf maceta(V3 p)const{vf r=vsqrt(p.x*p.x+p.z*p.z);vf rc=6.0f+(p.y+14.f)*.168f;vf cu=vmax((r-rc)*.98f,vmax(p.y+.6f,-14.f-p.y));vf b2=smax(vabs(r-8.30f)-.62f,vabs(p.y+.55f)-1.40f,.35f);cu=vmax(cu,-(vmax(r-vmin(F(7.7f),rc-.55f),-6.f-p.y)));return vmin(cu,b2);}
  vf perrito(V3 p,vf&id)const{V3 q=p-v(per);id=F(0);vf bo=len(q-v3(-4.f,-3.f,0))-14.f;if(!any(bo<1.2f))return bo;float a=olf;q=rz(q,.22f+a);
    vf pe=(noise3(v3(q.x*1.6f,q.y*1.6f,q.z*1.6f))-.5f)*.12f+(noise3(v3(q.x*3.5f+q.y*4.f,q.y*13.f-q.x*4.f,q.z*13.f))-.5f)*.050f;
    vf cr=elip(q-v3(0,.6f,0),4.3f,3.9f,3.9f);vf ho=cono(q,{2.2f,-.7f,0},{6.0f,-1.35f,0},2.35f,1.72f);vf be=vmin(cap(v3(q.x,q.y,vabs(q.z)),{5.2f,-1.75f,.72f},{6.7f,-1.75f,.55f},1.22f),cono(q,{2.f,-2.6f,0},{5.9f,-2.95f,0},1.55f,.95f));vf d=smin(cr,ho,1.5f);d=smin(d,be,.45f);d=smin(d,cono(q,{-1.5f,-1.0f,0},{-9.f,-9.f,0},3.7f,5.4f),2.2f);
    // cejas y hueco del ojo
    V3 s=v3(q.x,q.y,vabs(q.z));d=smin(d,len(s-v3(2.55f,2.35f,1.75f))-.85f,.8f);d=smax(d,-(len(s-v3(3.75f,1.15f,2.45f))-.85f),.35f);d=d-pe;
    // boca
    vf bc=cap(v3(q.x,q.y+.10f*vsin(q.x*1.1f),s.z),{3.4f,-2.35f,1.95f},{7.4f,-2.35f,.25f},.17f);d=smax(d,-bc,.14f);
    vf or_=elip(rx(rz(s-v3(-1.5f,-.8f,3.95f),.20f),.10f),1.95f,3.7f,.62f);or_=smin(or_,elip(s-v3(-1.2f,2.0f,3.1f),1.45f,1.2f,.95f),1.3f);or_=or_-pe*.6f;id=or_<d?F(1):id;d=smin(d,or_,.18f);
    vf oj=len(s-v3(3.18f,1.10f,1.98f))-.76f;id=oj<d?F(2):id;d=vmin(d,oj);{V3 l=s-v3(3.18f,1.10f,1.98f);vf pa=vmax(vabs(len(l)-.84f)-.07f,-(l.y*.86f-l.x*.30f-l.z*.10f-.16f));vf p2=vmax(vabs(len(l)-.82f)-.05f,(l.y*.95f+l.x*.20f+.44f));pa=vmin(pa,p2);id=pa<d?F(0):id;d=smin(d,pa,.05f);}
    vf na=elip(q-v3(7.42f,-.52f,0),.62f,.56f,1.00f);na=smin(na,elip(q-v3(7.35f,-1.05f,0),.42f,.62f,.30f),.3f);na=smax(na,-(len(s-v3(7.98f,-.55f,.48f))-.23f),.10f);id=na<d?F(3):id;d=vmin(d,na);return d*.80f;}
  vf juguetes(V3 p,vf&id)const{id=F(0);if(jug<=0)return F(99);V3 a=ry(p-v3(-7.6f,-11.8f,-12.2f),.45f),b=ry(p-v3(-2.6f,-11.8f,-13.4f),-.25f),c=ry(p-v3(-5.3f,-7.45f,-12.7f),.12f);vf x=caja(a,2.15f,2.15f,2.15f,.28f),y=caja(b,2.15f,2.15f,2.15f,.28f),z=caja(c,2.15f,2.15f,2.15f,.28f);vf d=x;id=y<d?F(1):id;d=vmin(d,y);id=z<d?F(2):id;d=vmin(d,z);vf bo=len(p-v3(7.6f,-10.4f,-12.5f))-3.6f;id=bo<d?F(3):id;return vmin(d,bo);}
  // atomizador parado en el piso junto a la maceta; parte: 0 botella, 1 cabezal, 2 gatillo y boquilla
  vf atomD(V3 p,vf&pt)const{V3 q=p-v3(ATX,0,ATZ);pt=F(0);vf bo=len(q-v3(-1.f,-3.f,0))-14.f;if(!any(bo<1.2f))return bo;vf r=vsqrt(q.x*q.x+q.z*q.z);vf bot=smax(r-3.5f,vabs(q.y+7.4f)-6.55f,.9f);bot=smin(bot,cono(q,{0,-1.6f,0},{0,1.7f,0},2.3f,1.15f),1.1f);vf cu=vmax(r-1.45f+vcos(vatan2(q.z,q.x)*18.f)*.035f,vabs(q.y-2.3f)-.75f);vf cab=smin(caja(q-v3(.3f,4.9f,0),2.3f,1.25f,1.05f,.6f),cono(q,{0,3.f,0},{0,4.4f,0},1.1f,1.2f),.6f);cab=smin(cab,cono(q,{-1.6f,5.0f,0},{-4.0f,5.0f,0},.95f,.70f),.5f);cab=vmin(cab,cu);float g=.55f*gat;vf ga=cono(q,{-1.7f,4.0f,0},{-3.0f+1.2f*g,1.1f+.2f*g,0},.42f,.34f);ga=vmin(ga,vmax(vsqrt((q.y-5.f)*(q.y-5.f)+q.z*q.z)-.82f,vabs(q.x+4.45f)-.42f));pt=cab<bot?F(1):pt;vf d=vmin(bot,cab);pt=ga<d?F(2):pt;return vmin(d,ga)*.9f;}
  vf dd(V3 p,vf&id,vf&sb)const{sb=F(0);vf r2=vsqrt(p.x*p.x+p.z*p.z);vf d=p.y+14.f;id=F(0);vf ma=F(90);if(barro){vf bo=vmax(r2-9.2f,vabs(p.y+6.f)-8.6f);ma=any(bo<1.2f)?maceta(p):bo;}id=ma<d?F(1):id;d=vmin(d,ma);
    // tierra
    {vf bo=vmax(r2-7.9f,vabs(p.y+nivel)-1.6f);if(any(bo<1.1f)){Tie t=tierra(p.x,p.z);vf mi=micel(p.x,p.z);vf lis=(noise(p.x*.45f,p.z*.45f)-.5f)*.55f+.30f+(noise(p.x*1.9f,p.z*1.9f)-.5f)*.22f;t.h=mix(t.h,vmax(lis,t.h*.7f+lis*.3f),mi*.85f);vf y=p.y+nivel-t.h+.35f-mi*(.03f+.045f*noise(p.x*17.f,p.z*17.f)+.03f*noise(p.x*41.f,p.z*41.f))-.35f*vexp(-((p.x-.3f)*(p.x-.3f)+(p.z-1.8f)*(p.z-1.8f))*.12f);vf g=vmax(vmax(y*.5f,r2-7.70f+vmax(-p.y,0.f)*.20f),-1.1f-p.y-nivel);id=g<d?F(2):id;d=vmin(d,g);}else{vf g=bo;d=vmin(d,g);}}
    if(planta){vf bo=len(p-v3(0,13.f,.0f))-17.5f;if(any(bo<1.2f)){for(size_t i=0;i<hj.size();i++){HR o=hojaD(p,hj[i],.035f);sb=o.d<d?F((float)i):sb;id=o.d<d?F(3):id;d=vmin(d,o.d);auto&a=pec[i];vf t=F(9);for(int j=0;j<5;j++){float u0=j*.2f,u1=u0+.2f;auto P=[&](float u){return bez(a[0],mx(a[0],a[1],.8f),mx(a[2],a[1],.6f),a[2],u);};t=vmin(t,cono(p,P(u0),P(u1),.24f-.11f*u0,.24f-.11f*u1));}id=t<d?F(4):id;d=vmin(d,t);}}else d=vmin(d,bo);}
    for(size_t i=0;i<secas.size();i++){HR o=hojaD(p,secas[i],.030f);sb=o.d<d?F((float)i):sb;id=o.d<d?F(5):id;d=vmin(d,o.d);}
    for(size_t i=0;i<h.size();i++){vf o=hongo(p,h[i],k[i]);sb=o<d?F((float)i):sb;id=o<d?F(6):id;d=vmin(d,o);}
    if(m.on){vf o=mano(p,m);id=o<d?F(7):id;d=vmin(d,o);}
    if(perro>0){vf e;vf o=perrito(p,e);sb=o<d?e:sb;id=o<d?F(8):id;d=vmin(d,o);}
    if(jug>0){vf e;vf o=juguetes(p,e);sb=o<d?e:sb;id=o<d?F(9):id;d=vmin(d,o);}
    if(atom>0){vf e;vf o=atomD(p,e);sb=o<d?e:sb;id=o<d?F(12):id;d=vmin(d,o);}
    if(bolsa){vf e;vf o=bolD(p,e);id=o<d?F(10):id;d=vmin(d,o);}
    if(!ter.empty())for(size_t i=0;i<ter.size();i++){V3 q=p-v(ter[i].p);vf o=len(q)-ter[i].r;if(any(o<.8f)){V3 u=q*(1/ter[i].r);o=(o+(noise3(u*2.3f+v3((float)i,1.f,2.f))-.45f)*ter[i].r*.7f+(noise3(u*6.f)-.5f)*ter[i].r*.22f)*.7f;}sb=o<d?F((float)i):sb;id=o<d?F(11):id;d=vmin(d,o);}
    return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf df(V3 p)const{vf i,s;vf x=dd(p,i,s);return x-(i>.5f&i<1.5f?noise3(p*3.f)*.02f+noise3(p*31.f)*.004f:F(0));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);
    // piso de madera
    vf tb=vfloor(p.z/9.f+.5f);vf ve=fbm(p.x*.10f+tb*7.f,p.z*1.1f+tb*3.f,4),fi=noise(p.x*.6f,p.z*14.f);V3 cm=mix(rgb(.17f,.085f,.040f),rgb(.40f,.225f,.115f),ve*.85f+fi*.22f);vf ju=vabs(p.z/9.f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);cm=cm*(.3f+.7f*sst(.003f,.014f,ju));Mat M=mate(cm,.42f,.045f);
    if(any((id>.5f)&(id<1.5f))){vf f=fbm(p.x*.5f+p.z*.4f,p.y*.35f,4),g=noise3(p*8.f);V3 c=mix(rgb(.36f,.125f,.058f),rgb(.56f,.235f,.120f),f*.8f+g*.25f);vf sal=sst(.52f,.75f,fbm(p.x*.9f+7.f,p.y*1.1f+p.z*.6f,4));c=mixc(c,rgb(.62f,.45f,.34f),sal*.38f);M=elige((id>.5f)&(id<1.5f),mate(c,.82f,.035f),M);}
    if(any((id>1.5f)&(id<2.5f))){Tie t=tierra(p.x,p.z);Mat g=matTierra(p.x,p.z,t,F(hum),p.y);vf mi=micel(p.x,p.z);vf fi2=fbm(p.x*6.f,p.z*6.f,3);g.a=mixc(g.a,rgb(.76f,.73f,.46f)*(.62f+.45f*fi2+.22f*noise(p.x*44.f,p.z*44.f)),mi*(.55f+.7f*fi2));g.rug=mix(g.rug,F(.95f),mi);M=elige((id>1.5f)&(id<2.5f),g,M);}
    vi e=(id>2.5f)&(id<3.5f);if(any(e))for(size_t i=0;i<hj.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHoja(p,n,rd,hj[i],F(0)),M);}
    e=(id>3.5f)&(id<4.5f);if(any(e))M=elige(e,mate(rgb(.115f,.25f,.045f),.4f,.045f,.3f),M);
    e=(id>4.5f)&(id<5.5f);if(any(e))for(size_t i=0;i<secas.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHoja(p,n,rd,secas[i],micel(p.x,p.z)*.65f),M);}
    e=(id>5.5f)&(id<6.5f);if(any(e))for(size_t i=0;i<h.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHongo(p,n,rd,h[i],k[i]),M);}
    e=(id>6.5f)&(id<7.5f);if(any(e))M=elige(e,matMano(p,m),M);
    e=(id>7.5f)&(id<8.5f);if(any(e)){V3 q=rz(p-v(per),.22f+olf);vf pl=noise3(v3(q.x*3.5f+q.y*4.f,q.y*13.f-q.x*4.f,q.z*13.f)),pn=noise3(q*.35f);V3 c=mix(rgb(.42f,.23f,.095f),rgb(.66f,.42f,.20f),pl*.35f+pn*.65f);c=mixc(c,rgb(.80f,.69f,.52f),vmax(sst(2.8f,5.2f,q.x)*sst(.6f,-1.2f,q.y),sst(-3.2f,-5.5f,q.y)*sst(-6.f,-2.f,q.x)*.8f));V3 o=mix(rgb(.22f,.105f,.045f),rgb(.40f,.21f,.095f),pl);Mat a=elige(sb>.5f,mate(o,.9f,.03f,.08f),mate(c,.9f,.03f,.10f));a=elige((sb>1.5f)&(sb<2.5f),mate(sel(len(v3(q.x-3.62f,q.y-1.06f,vabs(q.z)-2.60f))<.34f,rgb(.006f,.005f,.005f),sel(len(v3(q.x-3.62f,q.y-1.06f,vabs(q.z)-2.60f))<.60f,rgb(.15f,.062f,.020f),rgb(.05f,.028f,.018f))),.07f,.06f),a);a=elige(sb>2.5f,mate(rgb(.018f,.014f,.014f),.34f,.05f),a);M=elige(e,a,M);}
    e=(id>9.5f)&(id<10.5f);if(any(e)){V3 q=lbol(p);vf fr=(q.z<0.f?F(1):F(0));vf tx=TB.en((q.x+5.9f)/11.8f,(9.2f-q.y)/18.4f)*fr;V3 c=mix(rgb(.060f,.20f,.085f),rgb(.74f,.72f,.60f),tx);c=c*(.85f+.2f*noise3(q*3.f));M=elige(e,mate(c,.26f,.05f,.12f),M);}
    e=id>11.5f;if(any(e)){V3 q=p-v3(ATX,0,ATZ);vf an=vatan2(q.x,-q.z);vf et=(vabs(an)<.95f)&(q.y>-10.4f)&(q.y<-2.4f)?F(1):F(0);vf tx=TF.en((an+.95f)/1.9f,(-2.4f-q.y)/8.f)*et;V3 az=mix(rgb(.012f,.075f,.27f),rgb(.030f,.15f,.42f),sst(-14.f,0.f,q.y));V3 c=sel(sb<.5f,mix(mix(az,rgb(.70f,.69f,.64f),et),rgb(.42f,.04f,.03f),tx),sel(sb<1.5f,rgb(.62f,.61f,.58f),rgb(.55f,.055f,.035f)));M=elige(e,mate(c,.24f,.05f,.18f),M);}
    e=(id>10.5f)&(id<11.5f);if(any(e)){V3 c=mix(rgb(.030f,.018f,.012f),rgb(.13f,.075f,.042f),noise3(p*9.f));vf mi=F(0),pe=F(0);for(size_t i=0;i<ter.size();i++){vi q=vabs(sb-(float)i)<.5f;mi=q?F(ter[i].mi):mi;pe=q?(azar((int)i,9)<.16f?F(1):F(0)):pe;}c=mixc(c,rgb(.62f,.60f,.56f),pe*(mi>0.f?F(0):F(1)));c=mixc(c,rgb(.74f,.72f,.50f)*(.75f+.4f*noise3(p*14.f)),mi*sst(.34f,.62f,noise3(p*2.6f)*.6f+noise3(p*7.f)*.4f));M=elige(e,mate(c,.9f,.03f,.05f),M);}
    e=(id>8.5f)&(id<9.5f);if(any(e)){V3 c=sel(sb<.5f,rgb(.60f,.07f,.045f),sel(sb<1.5f,rgb(.06f,.22f,.52f),sel(sb<2.5f,rgb(.10f,.40f,.16f),rgb(.70f,.24f,.05f))));M=elige(e,mate(c,.34f,.045f),M);}
    return M;}
  float alto(float x,float z)const{Tie t=tierra(F(x),F(z));float mi=micel(F(x),F(z))[0],l=((noise(F(x*.45f),F(z*.45f))-.5f)*.55f+.30f+(noise(F(x*1.9f),F(z*1.9f))-.5f)*.22f)[0],h=t.h[0];h=mx(h,std::max(l,h*.7f+l*.3f),mi*.85f);return h-.35f-nivel;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z);V3 c=mix(rgb(.085f,.060f,.045f),rgb(.21f,.175f,.135f),sst(-.4f,.6f,r.y));// pared cálida y ventana desenfocada
    vf ve=sst(.60f,.36f,vabs(a+.62f))*sst(-.12f,.06f,r.y)*sst(1.1f,.75f,r.y);vf cr=sst(.012f,.045f,vabs(a+.62f));V3 ja=mix(rgb(.55f,.80f,.42f),rgb(1.5f,1.55f,1.35f),sst(.0f,.55f,r.y+.25f*fbm(a*6.f,r.y*6.f,3)));c=mix(c,ja,ve*(.25f+.75f*cr)*.62f*dia);return c;}
  V3 reflejo(V3 r)const{vf ve=sst(.75f,.45f,vabs(vatan2(r.x,-r.z)+.85f))*sst(.05f,.3f,r.y)*sst(1.f,.8f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(2.6f,2.4f,2.0f)*(ve*dia);}
};
// racimo de la escena principal (cada quien con su etapa)
static std::vector<Hg> racimo(){std::vector<Hg> h;auto A=[&](float x,float z,float s,float e,float ix,float iz,int id){Hg g;g.b={x,-.25f,z};g.s=s;g.e=e;g.ix=ix;g.iz=iz;g.id=id;h.push_back(g);};
  A(.55f,-5.0f,1.40f,1.0f,1.0f,-.25f,1);A(-.75f,-5.2f,1.10f,.95f,-1.25f,-.25f,2);A(2.6f,-4.3f,1.f,.85f,1.1f,.0f,3);A(-.15f,-3.7f,2.15f,1.f,-.75f,.45f,4);A(2.35f,-6.1f,.62f,1.f,.25f,-.1f,5);A(-2.6f,-6.4f,.52f,.95f,-.2f,-.1f,6);A(-.55f,-6.7f,.40f,.9f,.0f,-.1f,7);A(.75f,-6.8f,.28f,.9f,0,0,8);A(-2.1f,-2.7f,.30f,.9f,0,0,9);return h;}
