#pragma once
#include "mol.h"
// ---- MESA DE LABORATORIO en macro: tubito de PCR (1 u = 3 mm), dedos con guante, hisopo, bloque térmico
struct Tubito{float x=0,z=0;float niv=-.6f;f3 li{.45f,.75f,.85f};float bri=0;};
static inline vf perfil(vf r,vf y,float ex){ // cono de pared delgada: y=-3.6 punta, y=3 boca
  vf R=mix(F(.36f),F(1.f),sst(-3.7f,.2f,y)*.5f+sat((y+3.6f)*(1/3.8f))*.5f)-ex;vf d=(r-R)*.94f;vf b=vsqrt(r*r+(y+3.25f)*(y+3.25f))-(.42f-ex);return y<-3.25f?b:smax(d,-(y+3.25f)-.42f,.05f);}
struct Lab:Base{Copias K;bool copias=false,dedos=true,hisopo=false,bloque=false,vial=false;std::vector<Tubito> tu;float hy=0,hgi=0;float bril=0;f3 bc{.2f,1.f,.75f};float calor=0;float niv=1.6f;std::vector<f3> mot;
  Lab(){luz.L={-.55f,.70f,-.62f};luz.c={2.5f,2.45f,2.4f};luz.cielo={.36f,.42f,.52f};luz.suelo={.10f,.12f,.16f};luz.cL={.7f,.3f,.6f};luz.contra={.5f,.75f,1.1f};luz.lsom=8;luz.pen=6;luz.grosor=.35f;cerca=.5f;lejos=90;eps=.008f;paso=.85f;pasos=170;psom=26;hayVidrio=true;tu.push_back({});}
  V3 fondo(V3 r)const{V3 q=norm(r);vf b=vexp(-((q.x-.15f)*(q.x-.15f)*7.f+(q.y+.10f)*(q.y+.10f)*3.5f));V3 c=mix(rgb(.008f,.018f,.040f),rgb(.040f,.105f,.19f),b);for(int i=0;i<9;i++){f3 l=nrm(f3{(azar(i,3)-.5f)*1.0f,(azar(i,4)-.5f)*1.5f,1.f});V3 e=q-v(l);vf k=dot(e,e)*(1/(.0009f+.0024f*azar(i,5)));c=c+v(i%3?f3{.05f,.13f,.20f}:f3{.20f,.12f,.05f})*sst(1.25f,.75f,k);}return c;}
  V3 reflejo(V3 r)const{V3 c=mix(rgb(.05f,.06f,.08f),rgb(.35f,.42f,.50f),sst(-.4f,.7f,r.y));return c+rgb(1.9f,1.95f,2.f)*sst(.80f,.90f,vexp(-((r.x+.5f)*(r.x+.5f)*4.f+(r.y-.62f)*(r.y-.62f)*14.f)));}
  static vf rho(vf x,vf z){return vsqrt(x*x+z*z);}
  void cer(V3 p,vf&x,vf&z,vf&k)const{x=p.x;z=p.z;k=F(0);if(tu.size()==1){x=p.x-tu[0].x;z=p.z-tu[0].z;return;}vf bd=F(1e9f);for(size_t i=0;i<tu.size();i++){vf a=p.x-tu[i].x,b=p.z-tu[i].z,q=a*a+b*b;vi m=q<bd;bd=m?q:bd;x=m?a:x;z=m?b:z;k=m?F((float)i):k;}}
  static NOI vf dedo(V3 p,f3 a,f3 b,f3 c,float r0,float r1){vf d=smin(cono(p,a,b,r0,r1*.98f),cono(p,b,c,r1,r1*1.06f),.5f);vf bo=d-.9f;if(!any(bo<0.f))return d-.10f;f3 u=nrm(b-a);V3 q=p-v(a);vf s=q.x*u.x+q.y*u.y+q.z*u.z;vf w1=noise3(p*.8f)*1.6f;vf ar=noise3(v3(s*1.9f+w1,p.x*.7f-p.z*.4f,p.z*.7f));vf on=(1.f-sst(.0f,.10f,vabs(ar-.5f)))*.10f*sst(1.0f,3.2f,s);vf fi=gran(p*1.4f)*.07f+noise3(p*9.f)*.010f;vf li=vexp(-(s-3.6f-w1*.12f)*(s-3.6f-w1*.12f)*14.f)*.11f+vexp(-(s-4.15f+w1*.1f)*(s-4.15f+w1*.1f)*18.f)*.10f+vexp(-(s-4.7f)*(s-4.7f)*22.f)*.06f;return d+on+fi+li;}
  NOI vf dd(V3 p,vf&id,bool som=false)const{vf d=F(6);id=F(-1);vf x,z,k;cer(p,x,z,k);vf r=rho(x,z);
    if(!vial){vf y=p.y; // tapa y collar
      vf co=smax(r-1.22f,vabs(y-3.0f)-.16f,.06f);co=smax(co,.98f-r,.05f);cual(d,id,co,1);vf ta=smax(r-1.20f,vabs(y-3.42f)-.20f,.10f);ta=vmin(ta,caja(v3(x,y-3.42f,z-1.35f),.42f,.13f,.35f,.06f));cual(d,id,ta,1);}
    else{vf rr=rho(p.x,p.z);vf ro=vmax(vabs(rr-1.62f)-.05f+.010f*vsin(p.y*16.f),vabs(p.y-3.2f)-.7f);cual(d,id,ro*.8f,1);}
    // superficie del líquido
    if(!bloque){vf R=vial?F(1.42f):vmax(F(0),F(.86f+.0f*niv));vf me=.10f*vpow(sat(r*(1/1.f)),4.f);vf li=vmax(r-(vial?1.42f:mx(.60f,.90f,ss(-2,1.6f,niv))),vabs(p.y-niv-me-.02f*std::sin(T*3)*x)-.018f);cual(d,id,li,3);(void)R;}
    if(dedos){vf a=dedo(p,{-2.62f,1.55f,-.35f},{-3.7f,-5.2f,-.1f},{-4.6f,-15.f,2.f},1.55f,1.95f);cual(d,id,a,2);vf b=dedo(p,{2.50f,2.05f,.35f},{3.6f,-4.4f,.6f},{4.4f,-15.f,3.f},1.42f,1.75f);cual(d,id,b,2);vf c=dedo(p,{5.2f,.3f,2.6f},{6.3f,-5.f,3.2f},{7.f,-15.f,5.f},1.45f,1.75f);cual(d,id,c,2);}
    if(hisopo){V3 q=v3(p.x,p.y-hy,p.z);q=rz(q,.05f);vf pa=cap(q,{0,3.2f,0},{0,26,0},.24f);cual(d,id,pa,4);vf b=cap(q,{0,.4f,0},{0,2.9f,0},.80f);vf y=b;if(any(b<.4f)){vf an=vatan2(q.x,q.z);vf fi=noise(an*11.f,q.y*9.f)*.55f+noise(an*23.f+q.y*3.f,q.y*19.f)*.45f;y=(b-.10f+fi*.24f)*.62f;}cual(d,id,y,5);}
    if(bloque){vf b=caja(v3(p.x,p.y+4.2f,p.z-1.0f),15.f,2.6f,7.5f,.18f);vf hu=perfil(r,p.y,-.10f);// pozos
      vf X=p.x-vround(p.x*(1/3.f))*3.f,Z=p.z-3.f-clamp(vround((p.z-3.f)*(1/3.f)),-0.f,1.f)*3.f;vf p2=perfil(rho(X,Z),p.y,-.10f);b=vmax(b,-vmin(hu,p2)+0.f);cual(d,id,b,6);
      vf ti=caja(v3(p.x,p.y-2.92f,p.z),11.4f,.09f,.42f,.06f);cual(d,id,ti,1);
      // líquido que brilla
      vf l=vmax(perfil(r,p.y,.10f),p.y-.35f);cual(d,id,l,7);}
    if(copias&&!som){vf q=vmax(rho(p.x,p.z)-1.f,p.y-1.6f);if(!any(q<.15f))d=vmin(d,q+.03f);else{V3 l;vf o,e;vf c=K.dd(p,l,o,e);cual(d,id,c,8);}}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);} vf ds(V3 p)const{vf i;return dd(p,i,true);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf no=gran(p*2.f);Mat m=mate(rgb(.62f,.70f,.76f),.35f,.05f,.5f);
    {Mat g=mate(rgb(.035f,.115f,.46f)*(.82f+.36f*no),.42f,.05f,.22f);vf po=sst(.62f,.80f,noise3(p*15.f));g.a=g.a*(1.f-po*.18f);g.emi=bor(nv,2.6f)*.20f;g.ce=rgb(.25f,.45f,1.f);if(bril>0){vf q=vexp(-(p.x*p.x+(p.y+.8f)*(p.y+.8f)*.35f+p.z*p.z)*.05f)*bril;g.emi=g.emi+q*sat(-(p.x*n.x+(p.y+.8f)*n.y+p.z*n.z)*.35f+.25f)*1.1f;g.ce=mix(g.ce,v(bc)*.55f,F(.8f));}m=elige((id>1.5f)&(id<2.5f),g,m);}
    m=elige((id>2.5f)&(id<3.5f),[&]{Mat g=mate(rgb(.16f,.34f,.42f),.12f,.05f,.4f);g.emi=F(.10f+bril*.5f);g.ce=v(mx(f3{.35f,.65f,.8f},bc,std::min(1.f,bril)));return g;}(),m);
    m=elige((id>3.5f)&(id<4.5f),mate(rgb(.80f,.80f,.78f),.4f,.05f,.4f),m);{vf mo=vial?sst(niv+.3f,niv-.4f,p.y):F(0);m=elige((id>4.5f)&(id<5.5f),mate(mix(rgb(.86f,.84f,.80f),rgb(.62f,.66f,.70f),mo)*(.72f+.4f*no),.9f,.03f,.6f),m);}
    {vf ra=noise(p.x*2.f+p.z*31.f,p.z*60.f+p.y*80.f);Mat g=mate(rgb(.17f,.18f,.20f)*(.8f+.3f*ra),.42f,.45f,0);if(calor>0){g.emi=F(calor*.10f)*sst(-1.f,-3.f,p.y+0.f*p.x)+F(calor*.02f);g.ce=rgb(1.f,.28f,.05f);}m=elige((id>5.5f)&(id<6.5f),g,m);}
    if(bloque){static thread_local float gb[16];for(int i=0;i<16;i++)gb[i]=i<(int)tu.size()?tu[i].bri:0;vf x,z,k;cer(p,x,z,k);vf b=recoge(gb,toi(k));Mat g=mate(mix(rgb(.10f,.16f,.20f),rgb(.05f,.55f,.28f),sat(b)),.25f,.05f,.5f);g.emi=.05f+b*(.14f+.52f*nv*nv);g.ce=rgb(.20f,1.5f,.62f);m=elige((id>6.5f)&(id<7.5f),g,m);}
    if(copias){V3 l;vf o,e;K.dd(p,l,o,e);m=elige(id>7.5f,K.mat(l,p,o,e,nv),m);}return m;}
  NOI vf vidrio(V3 p)const{if(vial){vf r=rho(p.x,p.z);return smax(r-1.55f,vabs(p.y+.9f)-3.5f,.35f);}vf x,z,k;cer(p,x,z,k);vf r=rho(x,z);return vmax(perfil(r,p.y,0),p.y-2.9f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf x,z,k;cer(p,x,z,k);vf li=sst(niv+.05f,niv-.05f,p.y)*(bloque?0.f:1.f);vf b=bloque?F(0):F(bril);if(bloque){static thread_local float gb[16];for(int i=0;i<16;i++)gb[i]=i<(int)tu.size()?tu[i].bri:0;b=recoge(gb,toi(k))*.5f*sst(1.8f,-1.f,p.y);}
    V3 t=c*mix(v3(.88f,.92f,.94f),v3(.70f,.88f,.93f),li)+rgb(.012f,.030f,.040f)*li*(1.f+gr);V3 bc2=bloque?rgb(.10f,.9f,.40f):v(bc);t=t+bc2*(b*(li*.7f+(bloque?.3f:0.f))*(.10f+.10f*nv));V3 rf=reflejo(rd-n*(2.f*dot(n,rd)));vf bo=bor(nv,2.2f);t=t*(1.f-bo*.35f)+rgb(.30f,.42f,.50f)*(bo*.40f)+rf*(fr*.55f+.035f)+v3(1,1,1)*sp*.6f;vf ma=sst(.03f,.0f,vabs(p.y-niv))*(bloque?0.f:1.f);t=t+rgb(.25f,.36f,.40f)*ma;return t;}
};
