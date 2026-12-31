#pragma once
#include "lugares.h"
// relieve en dos texturas (parte entera y fracción)
struct Rel{Tex a;void lee(const char*n,int W,int H){std::string s=std::string("rot/")+n;a.lee((s+"a.raw").c_str(),W,H);Tex b;b.lee((s+"b.raw").c_str(),W,H);for(size_t i=0;i<a.d.size();i++)a.d[i]+=b.d[i]*(1/255.f);}vf en(vf u,vf w)const{return a.en(clamp(u,.002f,.998f),clamp(w,.002f,.998f));}};
static Rel EV,OR_;static Tex TP_,TR2;
// ================= EVEREST en 3D con su relieve real (1 = 1 km; x al este, z al norte). Centro 86.822 E, 27.972 N
struct Ever:Base{ 
  Ever(){luz.L={-.22f,.36f,-.80f};luz.c={3.3f,2.95f,2.4f};luz.cielo={.13f,.22f,.42f};luz.suelo={.09f,.11f,.16f};luz.cL={.5f,.4f,.7f};luz.contra={.1f,.14f,.2f};luz.lsom=5;luz.pen=18;luz.niebla=.012f;cerca=.3f;lejos=34;eps=.012f;paso=.40f;pasos=430;psom=44;}
  static f3 en(float lon,float lat,float km){return{(lon-86.822f)*98.4f,km,(lat-27.972f)*110.9f};}
  static vf alt(V3 p){return 3.8f+5.1f*EV.en(p.x*(1/34.f)+.5f,.5f-p.z*(1/17.f));}
  vf d(V3 p)const{return p.y-alt(p);}
  vf df(V3 p)const{vf r=noise(p.x*4.f+p.y*2.f,p.z*4.f)*.5f+noise(p.x*11.f,p.z*11.f+p.y*7.f)*.3f+noise(p.x*27.f,p.z*27.f+p.y*15.f)*.2f;return d(p)-r*.17f;}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{(void)rd;(void)n;const float h=.07f;vf gx=(alt(p+v3(h,0,0))-alt(p-v3(h,0,0)))*(.5f/h),gz_=(alt(p+v3(0,0,h))-alt(p-v3(0,0,h)))*(.5f/h);vf g=vsqrt(gx*gx+gz_*gz_)+1e-4f;vf ny=1.f/vsqrt(1.f+g*g); // pendiente del relieve real
    vf tr=(p.x*gz_-p.z*gx)/g; // coordenada a lo largo de la ladera: canaletas de nieve que bajan
    (void)tr;vf ca=noise(p.x*6.f+p.y*2.f,p.z*6.f)*.36f+noise(p.x*15.f,p.z*15.f+p.y*5.f)*.36f+noise(p.x*37.f+p.y*11.f,p.z*37.f)*.28f;vf es=noise(p.y*11.f+p.x*.9f,p.z*1.3f+p.x*.7f);V3 ro=mix(rgb(.032f,.030f,.034f),rgb(.115f,.098f,.09f),es*.65f+ca*.35f);ro=mixc(ro,rgb(.27f,.20f,.12f),sst(8.12f,8.22f,p.y+(ca-.5f)*.15f)*sst(8.42f,8.34f,p.y+(ca-.5f)*.15f)*.24f); // la «banda amarilla»
    vf rep=sst(.70f,.82f,es+ (ca-.5f)*.5f)*.10f;vf sn=sst(.66f,.72f,ny+(ca-.5f)*.34f+rep)*sst(5.1f,5.7f,p.y+(ca-.4f)*.9f);V3 c=mix(ro,rgb(.80f,.85f,.92f),sn);return mate(c,.8f,.03f);}
  V3 fondo(V3 r)const{V3 c=mix(rgb(.40f,.62f,.98f),rgb(.035f,.13f,.46f),sst(-.02f,.40f,r.y));vf n=fbm(r.x*5.f+1.f,r.y*16.f,4);return mixc(c,rgb(.95f,1.f,1.05f),sst(.62f,.8f,n)*sst(.20f,.02f,r.y)*.5f);}
};
// ================= DE LA PLAYA AL PICO DE ORIZABA: maqueta con relieve real (17 km por unidad; altura ×5.8) y una columna de aire encima de cada quien
struct Colu:Base{ float ca=0,cb=0,pu=0,gk=.6f; // aparición de cada columna y pulso de peso
  static constexpr float KH=.34f; // unidades por km de altura
  static f3 VER(){return{4.05f,0,1.02f};} static f3 ORI(){static float h=0;const float x=-2.25f+.30f,z=-1.07f-.10f;if(h==0){vf a=alt(v3(x,0,z));h=a[0]-.02f;}return{x,h,z};}
  Colu(){luz.L={-.35f,.62f,-.62f};luz.c={2.7f,2.45f,2.05f};luz.cielo={.20f,.27f,.38f};luz.suelo={.06f,.07f,.09f};luz.cL={.5f,.4f,.7f};luz.contra={.3f,.42f,.55f};luz.lsom=3;luz.pen=14;cerca=.3f;lejos=60;eps=.006f;paso=.55f;pasos=260;psom=30;hayVidrio=true;}
  static vf alt(V3 p){return 5.7f*KH*OR_.en(p.x*.1f+.5f,.5f-p.z*.25f);}
  static vf gente(V3 q,vf&id,vf d){vf bo=len(q-v3(0,.32f,0))-.42f;if(!any(bo<.12f))return vmin(d,bo+.06f);vf x=len(q-v3(0,.56f,0))-.075f;x=smin(x,cono(q,{0,.26f,0},{0,.42f,0},.070f,.085f),.03f);V3 a=v3(vabs(q.x),q.y,q.z);x=vmin(x,cono(a,{.045f,.25f,0},{.055f,.0f,0},.042f,.030f));x=vmin(x,cono(a,{.10f,.43f,0},{.145f,.24f,-.02f},.028f,.022f));vf s=vmin(elip(q-v3(0,.61f,0),.15f,.018f,.15f),elip(q-v3(0,.64f,0),.07f,.06f,.07f));id=x<d?F(5):id;d=vmin(d,x);id=s<d?F(6):id;return vmin(d,s);}
  vf dd(V3 p,vf&id)const{vf u=vmax(vabs(p.x)-5.f,vabs(p.z)-2.f);vf h=alt(p);vf d=vmax((p.y-h)*.7f,u);id=F(0);d=vmax(d,-.55f-p.y);vf mr=vmax(vmax(p.y-.012f-.008f*noise(p.x*9.f+T,p.z*9.f+T*.7f),u-.01f),-.55f-p.y);vf m2=(p.x>3.f)&(h<.006f)?mr:F(9);cual(d,id,m2,1);{const float k=gk;vf a=d*(1/k);a=gente((p-v(VER())-v3(0,.02f,0))*(1/k),id,a);a=gente((p-v(ORI()))*(1/k),id,a);d=a*k;}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-(i<.5f?noise3(p*14.f)*.008f:F(0));}
  static constexpr float RC=1.0f;
  vf vidrio(V3 p)const{vf d=F(9);if(ca>.01f){V3 q=p-v(VER());d=vmax(vsqrt(q.x*q.x+q.z*q.z)-RC,vabs(p.y-.02f-6.0f*ca)-6.0f*ca);}if(cb>.01f){V3 q=p-v(ORI());float a=ORI().y,h=(12.02f-a)*cb;d=vmin(d,vmax(vsqrt(q.x*q.x+q.z*q.z)-RC,vabs(p.y-a-h*.5f)-h*.5f));}return d;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)rd;(void)nv;(void)sp;vf km=vmax(p.y,0.f)*(1/KH);vf de=vexp(km*(-1/8.f));vf pl=vexp(-(p.y-pu)*(p.y-pu)*3.f)*(pu>0?.35f:0.f);vf k=(1.f-vexp(gr*-.55f*de));vf la=vabs(n.y)>.5f?F(0):fr;return c*(1.f-k*.45f)+rgb(.09f,.27f,.42f)*(k*1.0f)+rgb(.45f,.80f,1.05f)*(la*de*.75f+pl*(.3f+fr));}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);(void)rd;vf km=p.y*(1/KH);vf f=fbm(p.x*5.f,p.z*5.f,4);V3 c=mix(rgb(.12f,.20f,.055f),rgb(.055f,.115f,.045f),sst(.2f,1.8f,km+f));c=mix(c,rgb(.30f,.23f,.13f),sst(-3.3f,-4.2f,p.x+f*1.2f)*sst(3.6f,2.f,km));c=mix(c,rgb(.24f,.20f,.175f),sst(3.7f,4.4f,km+(f-.45f)*.9f));c=mix(c,rgb(.86f,.89f,.93f),sst(4.40f,4.75f,km+(f-.45f)*1.1f+n.z*.0f));vf pl=sst(.11f,.05f,km)*sst(3.3f,3.9f,p.x+f*.5f);c=mix(c,rgb(.70f,.60f,.42f),pl);
    vi la=(vabs(n.y)<.35f)&((vabs(p.x)>4.98f)|(vabs(p.z)>1.98f)|(p.y<-.5f));vf es=vsin(p.y*24.f+fbm(p.x*1.2f,p.z*1.2f,3)*5.f);c=sel(la,mix(rgb(.20f,.125f,.075f),rgb(.36f,.24f,.145f),es*.5f+.5f),c);Mat m=mate(c,.85f,.03f);Mat a=mate(mix(rgb(.045f,.42f,.44f),rgb(.010f,.13f,.26f),sst(3.9f,4.9f,p.x+f*.4f)),.12f,.05f);m=elige((id>.5f)&(id<1.5f),a,m);{f3 V=VER(),O=ORI();vi iz=p.x<1.f;V3 q=sel(iz,(p-v(O))*(1/gk),(p-v(V)-v3(0,.02f,0))*(1/gk));V3 pi=rgb(.42f,.21f,.12f);V3 k=sel(q.y>.455f,pi,sel(vabs(q.x)>.112f,sel(q.y>.34f,rgb(.62f,.06f,.05f),pi),sel(q.y>.255f,rgb(.62f,.06f,.05f),rgb(.035f,.07f,.19f))));m=elige((id>4.5f)&(id<5.5f),mate(k,.7f,.04f,.1f),m);}return elige(id>5.5f,mate(rgb(.80f,.66f,.36f),.7f,.04f),m);}
  V3 fondo(V3 r)const{return mix(rgb(.050f,.10f,.17f),rgb(.006f,.014f,.040f),sst(-.35f,.45f,r.y));} V3 reflejo(V3 d)const{return mix(rgb(.05f,.07f,.09f),rgb(.40f,.55f,.70f),sst(-.1f,.6f,d.y));}
};
// ================= MÉXICO con su relieve (pieza de bio-12 / fes-13)
struct Mexi:Base{static f3 en(float lon,float lat,float y=0){return{((lon+118.5f)/32.5f-.5f)*10,y,((lat-13.5f)/20.f-.5f)*6.667f};}
  Mexi(){luz.L={-.65f,.50f,.20f};luz.c={2.8f,2.45f,1.95f};luz.cielo={.20f,.25f,.34f};luz.suelo={.05f,.06f,.07f};luz.cL={.5f,.4f,.8f};luz.contra={.3f,.4f,.5f};luz.lsom=1.0f;luz.pen=12;cerca=.3f;lejos=44;eps=.007f;paso=.60f;pasos=280;psom=30;}
  vf alt(V3 p,vf&pa,vf&re)const{vf u=p.x*.1f+.5f,w=.5f-p.z*(1.f/6.667f);vi in=(u>.002f)&(u<.998f)&(w>.002f)&(w<.998f);pa=in?TP_.en(u,w):F(0);re=in?TR2.en(u,w):F(0);vf ti=sst(.12f,.36f,pa),mx_=sst(.50f,.85f,pa);return ti*.035f+mx_*.05f+re*.42f*(.35f+.65f*mx_)*ti-.015f;}
  vf dd(V3 p,vf&id)const{vf a,b;vf d=p.y-alt(p,a,b);id=F(0);cual(d,id,p.y,1);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{vf i;vf x=dd(p,i);return x-(i<.5f?noise(p.x*60.f,p.z*60.f)*.004f:noise(p.x*9.f+T*.3f,p.z*9.f)*.005f);}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{(void)n;(void)rd;vf id,pa,re;dd(p,id);alt(p,pa,re);vf fb=fbm(p.x*5.f,p.z*5.f,4);vf mxx=sst(.50f,.85f,pa);vf se=sst(1.2f,3.0f,p.x)*sst(.4f,-.8f,p.z);V3 a=mix(rgb(.40f,.265f,.14f),rgb(.085f,.15f,.050f),sat(se+sst(.12f,.02f,re)*.45f+fb*.3f-.12f));a=mixc(a,rgb(.50f,.38f,.25f),sst(.35f,.65f,re));V3 gr=rgb(.075f,.078f,.078f)*(.7f+.6f*fb);
    Mat L=mate(mix(gr,a,mxx),.85f,.03f);Mat M=mate(mix(rgb(.008f,.040f,.070f),rgb(.030f,.20f,.23f),sst(0.f,.22f,pa)),.25f,.05f);return elige(id<.5f,L,M);}
  V3 fondo(V3)const{return rgb(.006f,.012f,.020f);} V3 reflejo(V3 d)const{return mix(rgb(.02f,.03f,.04f),rgb(.34f,.42f,.50f),sst(-.1f,.7f,d.y));}
};
// ================= DENTRO DEL AGUA: burbujas de vapor que nacen en el fondo y empujan contra el aire (esquema)
struct Den:Base{ static constexpr float H=7; f3 hb{0,-9,0};float hr=0,ag=.3f,cal=1;std::vector<f3> b;std::vector<float> r;std::vector<f3> mo;std::vector<float> ma,mk;float dh=.02f; // hb: burbuja principal con moléculas de agua adentro
  Den(){luz.L={-.35f,.85f,-.35f};luz.c={1.5f,1.8f,1.95f};luz.cielo={.12f,.30f,.42f};luz.suelo={.20f,.10f,.05f};luz.cL={.4f,.5f,.8f};luz.contra={.25f,.5f,.65f};luz.lsom=3;luz.pen=9;luz.niebla=.052f;cerca=.3f;lejos=46;eps=.0035f;paso=.88f;pasos=150;psom=20;hayVidrio=true;}
  vf sup(V3 p)const{return H+((noise(p.x*.9f+T*1.5f,p.z*.9f+T)-.5f)*.7f+(noise(p.x*2.1f-T*2.4f,p.z*2.1f+T*2.f)-.5f)*.34f)*ag;}
  vf dd(V3 p,vf&id)const{vf n=noise(p.x*2.f,p.z*2.f);vf d=(p.y-.05f*n)*.9f;id=F(0);vf bo=len(p-v(hb))-hr;if(!mo.empty()){if(any(bo<.1f)){static const float s=1.f;(void)s;for(size_t i=0;i<mo.size();i++){vf l=len(p-v(mo[i]))-.24f;if(!any(l<d))continue;V3 q=rz(ry(p-v(mo[i]),ma[i]),ma[i]*1.7f+1);cual(d,id,len(q)-.115f*mk[i],1);{float k=mk[i];cual(d,id,vmin(len(q-v3(.080f*k,.062f*k,0)),len(q-v3(-.080f*k,.062f*k,0)))-.068f*k,2);};}}else d=vmin(d,vmax(bo,0.f)+.09f);}return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p)-noise3(p*22.f)*.004f;}
  vf vidrio(V3 p)const{vf s=vabs(p.y-sup(p)+.10f)-.10f;s=vmax(s*.55f,-1.95f-p.z);for(size_t i=0;i<b.size();i++){V3 q=p-v(b[i]);vf l=len(q)-r[i];if(!any(l<s+.5f))continue;float R=r[i];vf e=elip(q,R*1.14f,R*.86f,R*1.14f)*.9f;s=smin(s,e,.05f+.16f*R);}if(hr>.02f){vf e=len(p-v(hb))-hr-.02f*vsin(p.y*5.f+T*6.f)*hr;s=smin(s,e*.95f,.30f*hr);}return s;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;V3 rf=rd-n*(2.f*dot(n,rd));vf ri=bor(nv,2.2f);return c*(1.f-.30f*fr)+rgb(.030f,.065f,.075f)*(1.f-nv*.6f)+rgb(.40f,.80f,1.0f)*(ri*.62f)+reflejo(rf)*(.05f+fr*.35f)+rgb(1.f,1.f,1.f)*(sp*.9f)+rgb(.9f,.32f,.07f)*(sat(-n.y)*.10f*cal*sst(3.f,.5f,p.y));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf g=gran(p*2.2f);V3 c=mix(rgb(.105f,.115f,.125f),rgb(.20f,.21f,.22f),g*.5f+.35f*noise(vsqrt((p.x-3.f)*(p.x-3.f)+(p.z-9.f)*(p.z-9.f))*26.f,F(3.f)));Mat m=mate(c,.34f,.30f);m.emi=cal*(.13f+.06f*noise(p.x*.6f+3.f,p.z*.6f));m.ce=rgb(1.f,.26f,.045f);
    Mat o=mate(rgb(.80f,.055f,.035f),.28f,.06f,.2f);o.emi=bor(nv,2.f)*.5f+.05f;o.ce=rgb(1.f,.35f,.25f);Mat h=mate(rgb(.80f,.83f,.86f),.3f,.05f,.2f);h.emi=F(.10f);h.ce=rgb(.8f,.9f,1.f);m=elige((id>.5f)&(id<1.5f),o,m);return elige(id>1.5f,h,m);}
  V3 fondo(V3 r)const{V3 a=mix(rgb(.012f,.080f,.125f),rgb(.035f,.20f,.27f),sst(-.6f,.0f,r.y-dh));V3 i=mix(rgb(.030f,.050f,.085f),rgb(.008f,.012f,.030f),sst(0.f,.5f,r.y-dh));return mix(a,i,sst(-.012f,.012f,r.y-dh));}
  V3 reflejo(V3 r)const{vf ve=sst(.5f,.3f,vabs(r.x+.45f))*sst(.35f,.55f,r.y)*sst(.95f,.85f,r.y);return mix(rgb(.05f,.09f,.11f),rgb(.18f,.36f,.46f),sst(-.3f,.6f,r.y))+rgb(1.8f,2.1f,2.2f)*ve;}
};
// aire: parejitas de moléculas (nitrógeno y oxígeno) que rebotan sobre el agua
static void aire(Buf&B,const Cam&c,float n,float y0,float y1,float w,float z0,float z1,float baja=0){int N=(int)std::ceil(n);for(int i=0;i<N;i++){float a=std::min(1.f,n-i);auto on=[](float x){x=x-2*std::floor(x*.5f);return x<1?x:2-x;};float v_=.30f+.30f*azar(i,91);f3 p={(on(azar(i,92)*2+T*v_*.35f*(azar(i,93)-.5f))-.5f)*w,y0+(y1-y0)*on(azar(i,94)*2+T*v_*.55f),z0+(z1-z0)*azar(i,95)};(void)baja;float an=T*(1+2*azar(i,96))+i;f3 e={.085f*std::cos(an),.085f*std::sin(an),0};float x,y,z;for(int s=-1;s<2;s+=2){if(!proy(c,p+e*(float)s,x,y,z)||z<.3f)continue;float R=std::max(1.2f*U(),.085f/z/c.tv*HT*.5f);trazo(B,x-.1f,y,x+.1f,y,R,i%5==0?f3{1.25f,.50f,.36f}:f3{.50f,.80f,1.35f},.92f*a,z);}}}
