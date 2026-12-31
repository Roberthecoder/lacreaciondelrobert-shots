#pragma once
// Objetos de qui-13 (1 = 5 cm). Proporciones y colores medidos en fotos: Hass abierto (Wikimedia, Live Science 33660), guacamole con hueso, molcajete de basalto.
#include "com.h"
static float un(vf a){return a[0];}
// esfera sombreada sobre la imagen (moléculas chicas, gotas): respeta y escribe profundidad
static void bola(Buf&B,const Cam&c,f3 p,float r,f3 k,float a=1,float em=.10f){float X,Y,z;if(a<.01f||!proy(c,p,X,Y,z)||z<.05f)return;float R=r/z/c.tv*HT*.5f;if(R<.35f)return;int x0=std::max(0,(int)(X-R-1)),x1=std::min(WD-1,(int)(X+R+1)),y0=std::max(0,(int)(Y-R-1)),y1=std::min(HT-1,(int)(Y+R+1));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float u=(x+.5f-X)/R,w=-(y+.5f-Y)/R,q=u*u+w*w;float al=std::min(1.f,std::max(0.f,(1-std::sqrt(q))*R+.5f))*a;if(al<=0)continue;float n=std::sqrt(std::max(0.f,1-q)),zz=z-r*n;size_t i=(size_t)y*WD+x;if(zz>B.z[i])continue;float l=std::max(0.f,-.48f*u+.68f*w+.55f*n),s=std::pow(std::max(0.f,-.30f*u+.42f*w+.857f*n),40.f)*1.1f,e=.20f+1.25f*l+em*(1-n)*4;float*o=B.at(x,y);o[0]=o[0]*(1-al)+(k.x*e+s)*al;o[1]=o[1]*(1-al)+(k.y*e+s)*al;o[2]=o[2]*(1-al)+(k.z*e+s)*al;if(al>.9f)B.z[i]=zz;}}
static const f3 OX={.78f,.045f,.035f};
static void o2(Buf&B,const Cam&c,f3 p,float r,float g,float a=1){f3 d=f3{std::cos(g),std::sin(g*.7f)*.6f,std::sin(g)}*(r*.72f);bola(B,c,p+d,r,OX,a);bola(B,c,p-d,r,OX,a);}
struct Mar{f3 c{0,0,0},X{1,0,0},Y{0,1,0},Z{0,0,1};float e=1;V3 l(V3 p)const{V3 q=p-v(c);return v3(dot(q,v(X)),dot(q,v(Y)),dot(q,v(Z)))*(1/e);}f3 a(f3 q)const{return c+(X*q.x+Y*q.y+Z*q.z)*e;}};
static Mar marco(f3 c,f3 Y,f3 Z,float e=1){Mar m;m.c=c;m.Y=nrm(Y);m.Z=nrm(Z-m.Y*dot(m.Y,Z));m.X=cruz(m.Y,m.Z);m.e=e;return m;}
// ---- AGUACATE: eje largo y (cuello arriba); mitad = z>0, cara cortada mira a −z local
struct Ag:Mar{float br=0;int piel=0;bool hueso=true;};
static Ag agua(f3 c,f3 cuello,f3 cara,float br=0,int piel=0,bool h=true,float e=1){Ag a;(Mar&)a=marco(c,cuello,cara*-1.f,e);a.br=br;a.piel=piel;a.hueso=h;return a;}
static inline vf agW(V3 q){return smin(elip(q-v3(0,-.16f,0),.74f,.80f,.76f),elip(q-v3(0,.52f,0),.45f,.55f,.45f),.42f);}
NOI static vf agD(V3 p,const Ag&a,vf&id){V3 q=a.l(p);id=F(0);vf bo=len(q-v3(0,.04f,0))-1.16f;if(!any(bo<.25f))return bo*a.e+.02f;vf w=agW(q);if(a.piel==0)w=w-.020f*noise3(q*12.f)-.008f*noise3(q*27.f)+.012f;vf d=smax(w,-q.z-.010f*noise(q.x*5.f,q.y*5.f),.022f);d=smax(d,-elip(q-v3(0,-.17f,0),.415f,.465f,.415f),.02f);if(a.hueso){vf h=elip(q-v3(0,-.17f,0),.395f,.445f,.395f)-.004f*noise3(q*7.f);cual(d,id,h,1);}return (bo>.25f?bo+.02f:d*.82f)*a.e;}
static inline V3 cafe(V3 q){return mix(rgb(.115f,.052f,.018f),rgb(.235f,.125f,.042f),gran(q*4.f));}
NOI static Mat agM(V3 p,V3 n,const Ag&a,vf id){V3 q=a.l(p);vf w=-agW(q);vf no=gran(q*3.f+v3(a.piel*7.f,0,0));vf cara=-dot(n,v(a.Z));
  // piel
  vf bu=noise3(q*12.f);Mat pi=a.piel==0?mate(mix(rgb(.020f,.012f,.009f),rgb(.075f,.040f,.026f),sst(.35f,.8f,bu)),.40f,.055f):mate(mix(rgb(.050f,.115f,.022f),rgb(.105f,.20f,.040f),no)+rgb(.10f,.12f,.03f)*sst(.70f,.80f,noise3(q*30.f)),.34f,.05f);
  // pulpa: orilla verde angosta, lo demás color mantequilla
  vf e=w+.05f*(no-.5f);V3 c=mix(rgb(.040f,.125f,.010f),rgb(.165f,.285f,.030f),sst(.035f,.095f,e));c=mix(c,rgb(.39f,.42f,.085f),sst(.09f,.21f,e));c=mix(c,rgb(.53f,.445f,.135f),sst(.20f,.40f,e));
  vf an=vatan2(q.x,q.y+.17f);vf fi=noise(an*22.f,len(q)*3.f);c=c*(.90f+.12f*no+.08f*fi);c=mixc(c,rgb(.12f,.055f,.020f),sst(.024f,.008f,w)*.9f);
  if(a.br>0){vf rh=len(v3(q.x,(q.y+.17f)*.89f,F(0)));vf f=no*.62f+fi*.26f+.20f*sst(.62f,.42f,rh)+.16f*sst(.55f,.9f,q.y)+.10f*sst(.16f,.04f,w);float k=1.12f-1.02f*a.br;vf m=sst(k-.10f,k+.20f,f);c=mix(c,cafe(q)*(.75f+.5f*fi),m*.93f);c=mix(c,c*rgb(.86f,.72f,.55f),F(.6f*a.br));}
  Mat pu=mate(c,.34f,.050f,.30f);
  vf ve=sst(.10f,.0f,vabs(noise(q.x*3.4f+noise3(q*5.f)*1.4f,q.y*2.2f)-.5f));V3 hc=mix(rgb(.36f,.125f,.050f),rgb(.21f,.060f,.028f),sst(.3f,.75f,no));hc=mix(hc,rgb(.13f,.035f,.018f),ve*.5f);Mat hu=mate(hc*(.85f+.3f*noise3(q*24.f)),.36f,.055f,.08f);
  Mat m=elige((w<.030f)&(cara<.55f),pi,pu);return elige(id>.5f,hu,m);}
// ---- GUACAMOLE en su cuenco
struct Sur{f3 a,b;float w,de;};
struct Cue{f3 c{0,0,0};int ty=0;float top=2.10f,br=1,bs=0,niv=0,gr=1;std::vector<Sur> s;f3 h{0,0,0};float hR=0,r0=0;bool trozos=true,corta=false;float ver=1;};
static inline vf seg2(V3 q,f3 a,f3 b){vf x=q.x-a.x,z=q.z-a.z;float ex=b.x-a.x,ez=b.z-a.z;vf k=sat((x*ex+z*ez)*(1/(ex*ex+ez*ez+1e-6f)));x=x-ex*k;z=z-ez*k;return vsqrt(x*x+z*z);}
static inline vf alt0(V3 q,const Cue&k){vf r2=q.x*q.x+q.z*q.z;vf an=vsin(vsqrt(r2)*6.5f+noise(q.x*1.3f,q.z*1.3f)*5.f);return F(k.top-.15f+k.niv)-r2*.022f+(.13f*(noise(q.x*1.7f+3.f,q.z*1.7f+1.f)-.5f)+.030f*an+.075f*(noise(q.x*4.3f,q.z*4.3f+7.f)-.5f)+.034f*(noise(q.x*11.f,q.z*11.f)-.5f)+.014f*noise(q.x*25.f,q.z*25.f))*k.gr;}
NOI static vf alt(V3 q,const Cue&k){vf h=alt0(q,k);for(auto&s:k.s){vf d=seg2(q,s.a,s.b)+.05f*(noise(q.x*7.f,q.z*7.f)-.5f);vf u=d*(1/s.w),w=(d-s.w*1.55f)*(1/(s.w*.42f));h=h-s.de*vexp(-(u*u))+.26f*s.de*vexp(-(w*w));}if(k.hR>0){vf x=q.x-k.h.x,z=q.z-k.h.z;vf r2=x*x+z*z;vi in=r2<k.hR*k.hR;h=in?vmin(h,k.h.y-vsqrt(vmax(k.hR*k.hR-r2,0.f))):h;}return h;}
static float altf(float x,float z,const Cue&k){return un(alt(v3(x,0,z),k))+k.c.y;}
static inline vf ollaIn(V3 q,const Cue&k){return k.ty==0?elip(q-v3(0,k.top,0),1.72f,1.18f,1.72f):elip(q-v3(0,k.top,0),1.74f,1.32f,1.74f);}
struct Tr{f3 p;int k;float g;};static std::vector<Tr> TZ; // jitomate, cebolla, cilantro
static void trozos(){for(int i=0;i<26;i++){float a=i*2.39996f+.8f*azar(i,5),r=1.50f*std::sqrt((i+.7f)/26);TZ.push_back({{r*std::cos(a),0,r*std::sin(a)},i%5<2?0:i%5<4?1:2,azar(i,3)*6.28f});}}
// ids: 0 guacamole · 1 cuenco · 2 jitomate · 3 cebolla · 4 cilantro
NOI static vf cueD(V3 p,const Cue&k,vf&id){V3 q=p-v(k.c);id=F(1);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-2.25f,q.y-k.top-.45f);if(!any(bo<.3f))return bo+.05f;vf r=vsqrt(q.x*q.x+q.z*q.z);vf in=ollaIn(q,k);vf d;
  if(k.ty==0){vf o=(r-(1.50f+.62f*(q.y-.9f)-.14f*(q.y-.9f)*(q.y-.9f)))*.84f;d=smax(smax(o,q.y-k.top,.12f),.72f-q.y,.35f);vf an=vatan2(q.z,q.x)+.5f;float s=2*PI/3;vf a2=an-vround(an*(1/s))*s;V3 l=v3(r*vcos(a2),q.y,r*vsin(a2));d=smin(d,cono(l,{1.02f,1.05f,0},{1.42f,.20f,0},.42f,.25f),.22f);d=smax(d,-in,.08f);d=smax(d,.02f-q.y,.05f);vi ce=d<.2f;if(any(ce)){V3 g=rz(rx(q,.6f),.5f);vf po=sst(.58f,.80f,noise3(g*11.f)*.7f+noise3(g*23.f)*.3f)*.038f;d=d+po-.020f*noise3(g*3.f);}d=d*.80f;}
  else{vf o=elip(q-v3(0,k.top,0),1.86f,1.46f,1.86f);d=smax(smax(o,-in,.03f),q.y-k.top,.07f);d=vmin(d,disco(q-v3(0,.09f,0),.82f,.09f,.04f))*.86f;}
  {vf y=q.y-k.top-k.niv+.13f;vf g;if(any((vabs(y)<.55f)&(in<.3f))){vf h=alt(q,k);g=smax((q.y-h)*.62f,in-.03f,.05f);id=g<d?F(0):id;d=vmin(d,g);
     if(k.trozos){vi ce=(q.y-h<.22f)&(q.y-h>-.3f);if(any(ce))for(auto&t:TZ){V3 w=q-v(t.p);vf l=vabs(w.x)+vabs(w.z);if(!any((l<.32f)&ce))continue;float hh=un(alt(v(t.p),k));w.y=w.y-hh-.004f;w=ry(w,t.g);w=rz(w,.35f*std::sin(t.g*3));vf x=t.k==0?caja(w,.068f,.045f,.055f,.020f):t.k==1?caja(w,.064f,.022f,.036f,.012f):caja(w,.052f,.009f,.036f,.008f);cual(d,id,x*.85f,2+t.k);}}}
   else{g=vmax(y-.18f,in-.03f);id=g<d?F(0):id;d=vmin(d,g);}}
  if(k.corta)d=smax(d,-q.z,.012f);return bo>.3f?bo+.05f:d;}
NOI static Mat cueM(V3 p,V3 n,const Cue&k,vf id){V3 q=p-v(k.c);V3 qg=rz(rx(q,.7f),.4f);vf no=gran(qg*4.5f),fi=noise3(qg*21.f);if(k.corta)no=mix(no,fbm(q.x*4.f,q.y*4.f+q.z*3.f,4),sst(.7f,.95f,-n.z)*.85f);
  vf dep=alt0(q,k)-q.y+.018f*(no-.5f);vf ca=1.f-sst(.030f,.075f,dep);if(k.corta){ca=1.f-sst(.10f,.16f,dep+.10f*(noise(q.x*3.f,q.y*2.f)-.5f));}
  vf b=ca*k.br;if(k.bs>0){vf b2=1.f-sst(.02f,.06f,alt(q,k)-q.y);b=vmax(b,b2*sat(k.bs*1.6f-(no*.75f+fi*.15f)));}
  if(k.r0>0){vf x=q.x-k.h.x,z=q.z-k.h.z;vf r=vsqrt(x*x+z*z)+.05f*(no-.5f);b=b*sst(k.r0-.035f,k.r0+.035f,r);}
  V3 ve=mix(rgb(.125f,.165f,.018f),rgb(.30f,.300f,.058f),sst(.28f,.72f,no));ve=mixc(ve,rgb(.47f,.43f,.13f),sst(.55f,.85f,fbm(q.x*5.f+q.y*3.f,q.z*5.f-q.y*4.f,3))*.6f);ve=ve*(.88f+.22f*fi);
  V3 cf=mix(rgb(.085f,.043f,.016f),rgb(.215f,.125f,.046f),sst(.25f,.75f,no))*(.8f+.4f*fi);Mat g=mate(mix(ve,cf,sat(b)),.33f,.050f,.22f);g.rug=F(.30f)+.16f*fi;
  Mat o;if(k.ty==0){V3 g=rz(rx(q,.6f),.5f);vf po=noise3(g*11.f)*.7f+noise3(g*23.f)*.3f;V3 c=mix(rgb(.105f,.098f,.090f),rgb(.235f,.225f,.21f),gran(q*2.6f+v3(1,2,3)));c=c*(1.f-.65f*sst(.56f,.74f,po))*(.75f+.5f*noise3(g*34.f));o=mate(c,.82f,.035f);if(k.corta)o.a=mix(o.a,o.a*1.5f,sst(.8f,.95f,-n.z));}
  else{o=mate(rgb(.72f,.71f,.67f),.14f,.05f,.10f);vf ry_=q.y-k.top;o.a=mix(o.a,rgb(.05f,.13f,.30f),sst(.02f,.0f,vabs(ry_+.17f)-.035f)*sst(1.6f,1.7f,vsqrt(q.x*q.x+q.z*q.z)));}
  Mat m=elige(id<.5f,g,o);m=elige((id>1.5f)&(id<2.5f),mate(rgb(.40f,.030f,.013f)*(.7f+.6f*no),.22f,.055f,.45f),m);m=elige((id>2.5f)&(id<3.5f),mate(rgb(.56f,.53f,.44f),.26f,.05f,.5f),m);return elige(id>3.5f,mate(rgb(.022f,.075f,.008f)*(.7f+.7f*fi),.45f,.045f,.3f),m);}
// ---- limón mexicano partido, totopo, cuchara, tejolote, pelota
struct Li:Mar{};static Li lima(f3 c,f3 eje,float e=1){Li l;f3 o=std::fabs(eje.x)>.8f?f3{0,0,1}:f3{1,0,0};(Mar&)l=marco(c,eje,o,e);return l;} // cara cortada mira a +y local
static vf limD(V3 p,const Li&l){V3 q=l.l(p);vf d=elip(q,.43f,.47f,.43f)-.006f*noise3(q*24.f);vf r=vsqrt(q.x*q.x+q.z*q.z);vf an=vatan2(q.z,q.x);vf ga=vabs(fract(an*(10/(2*PI)))-.5f);return smax(d,q.y+.010f*sst(.30f,.48f,ga)*sst(.36f,.30f,r)-.012f*noise(q.x*30.f,q.z*30.f),.025f)*.85f*l.e;}
static Mat limM(V3 p,const Li&l){V3 q=l.l(p);vf r=vsqrt(q.x*q.x+q.z*q.z);vf an=vatan2(q.z,q.x);vf ga=vabs(fract(an*(10/(2*PI)))-.5f);vf me=sst(.075f,.030f,(.5f-ga)*r*.628f*2.f);vf ve=noise(an*34.f,r*7.f);V3 pu=mix(rgb(.34f,.50f,.080f),rgb(.50f,.60f,.19f),ve);V3 c=mix(pu,rgb(.74f,.77f,.50f),vmax(me*.75f,sst(.345f,.37f,r)));c=mix(c,rgb(.74f,.77f,.50f),sst(.055f,.03f,r));c=mix(c,rgb(.10f,.24f,.018f),sst(.395f,.405f,r));Mat a=mate(c,.18f,.055f,.55f);Mat b=mate(mix(rgb(.085f,.22f,.016f),rgb(.19f,.34f,.030f),gran(q*3.f))*(.8f+.4f*noise3(q*28.f)),.30f,.055f,.15f);return elige(q.y>-.035f,a,b);}
struct To:Mar{};static To toto(f3 c,f3 punta,f3 cara,float e=1){To t;(Mar&)t=marco(c,punta,cara,e);return t;} // triángulo con punta hacia +y local, delgado en z
static vf totD(V3 p,const To&t){V3 q=t.l(p);vf bo=len(q)-.85f;if(!any(bo<.2f))return bo*t.e+.03f;q.z=q.z+.22f*q.x*q.x-.10f*q.y*q.y+.030f*vsin(q.x*5.f+q.y*3.f);vf a=vabs(q.x)*.875f+q.y*.483f-.36f,b=-q.y-.42f;vf d=smax(smax(a,b,.12f),vabs(q.z)-.022f-.012f*noise(q.x*8.f,q.y*8.f),.02f);return (bo>.2f?bo+.03f:d*.72f)*t.e;}
static Mat totM(V3 p,const To&t){V3 q=t.l(p);vf n=gran(q*5.f);V3 c=mix(rgb(.60f,.34f,.085f),rgb(.80f,.56f,.20f),n);c=mixc(c,rgb(.26f,.10f,.022f),sst(.70f,.84f,noise3(q*9.f)));return mate(c*(.85f+.3f*noise3(q*40.f)),.55f,.045f,.2f);}
struct Cr:Mar{}; // cuchara: cuenco en el origen, mango hacia +z local subiendo
static vf crD(V3 p,const Cr&c){V3 q=c.l(p);vf b=smax(elip(q,.33f,.15f,.47f),-elip(q-v3(0,.075f,0),.30f,.145f,.44f),.012f);b=smax(b,q.y-.045f,.012f);V3 m=q;m.x=m.x*.55f;m.y=m.y-.02f-.22f*sst(.35f,1.3f,q.z)-.10f*(q.z-.4f);vf g=smax(smax(vsqrt(m.x*m.x+m.y*m.y)-.045f,.42f-q.z,.03f),q.z-5.f,.02f);return smin(b,g,.05f)*.8f*c.e;}
static vf tejD(V3 q){vf d=smin(elip(q,.52f,.42f,.52f),cono(q,{0,.1f,0},{0,2.45f,0},.38f,.29f),.2f);if(any(d<.15f)){V3 g=rz(rx(q,.6f),.5f);d=d+sst(.58f,.80f,noise3(g*11.f)*.7f+noise3(g*23.f)*.3f)*.030f;};return d*.8f;}
static Mat piedra(V3 q){V3 g=rz(rx(q,.6f),.5f);vf po=noise3(g*11.f)*.7f+noise3(g*23.f)*.3f;return mate(mix(rgb(.075f,.070f,.066f),rgb(.18f,.17f,.16f),gran(q*3.f))*(1.f-.55f*sst(.55f,.73f,po))*(.75f+.5f*noise3(q*30.f)),.80f,.035f);}
static float GO[180][3];static void golfP(){for(int i=0;i<180;i++){float y=1-2*(i+.5f)/180,r=std::sqrt(1-y*y),a=i*2.39996323f;GO[i][0]=r*std::cos(a);GO[i][1]=y;GO[i][2]=r*std::sin(a);}}
static vf golfD(V3 q){const float R=.427f;vf l=len(q);vf d=l-R;if(any(d<.03f)){V3 n=q*(1.f/vmax(l,1e-4f));vf m=F(-1);for(int i=0;i<180;i++)m=vmax(m,n.x*GO[i][0]+n.y*GO[i][1]+n.z*GO[i][2]);d=d+.012f*sst(.9905f,.9985f,m);}return d*.9f;}
// ---- azulejo de cocina
static V3 azul(V3 p){vf X=p.x/1.9f,Y=p.y/1.9f;vf ix=vfloor(X),iy=vfloor(Y),u=X-ix-.5f,w=Y-iy-.5f;vf e=vmax(vabs(u),vabs(w));vf t=h2f(hashi(toi(ix)+40,toi(iy)+9));V3 c=mix(rgb(.56f,.53f,.45f),rgb(.64f,.615f,.54f),t);vf r=vsqrt(u*u+w*w),an=vatan2(w,u);V3 cc=mix(c,rgb(.035f,.10f,.30f),sst(.02f,-.02f,r-.20f-.10f*vcos(an*4.f)));cc=mix(cc,rgb(.70f,.42f,.05f),sst(.02f,-.02f,r-.07f));c=sel(t>.45f,cc,c);return mix(c,rgb(.33f,.31f,.27f),sst(.465f,.485f,e));}
