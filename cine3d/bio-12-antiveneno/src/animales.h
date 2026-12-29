#pragma once
#include "com.h"
// ================= CABALLO bayo (Equus caballus), copiado de fotos de iNaturalist (caballo de Namibia, taxón 209233). 1 unidad = 10 cm. Hocico hacia -x, cascos en y=0
struct Caballo{f3 pos{0,0,0};float giro=0,cu=0,lad=0,ca=0,cl=0,ore=0,par=0,resp=0,col=0; // cu baja el cuello, lad lo voltea, ca inclina la cabeza, cl voltea la cabeza, ore orejas, par párpado
  static constexpr f3 BC{-5.0f,12.4f,0},NU{-4.45f,6.05f,0}; // base del cuello; nuca respecto a la base
  V3 loc(V3 p)const{V3 q=p-v(pos);return giro!=0?ry(q,-giro):q;}
  V3 cue(V3 q)const{V3 a=q-v(BC);if(lad!=0)a=ry(a,-lad);if(cu!=0)a=rz(a,-cu);return a;}
  V3 cab(V3 a)const{V3 b=a-v(NU);if(cl!=0)b=ry(b,-cl);b=rz(b,-ca);return v3(b.x*-.70f+b.y*-.714f,b.x*-.714f+b.y*.70f,b.z);}
  f3 cueM(f3 a)const{a=gz(a,cu);a=gy(a,lad);return pos+gy(a+BC,giro);}
  f3 cabM(f3 h)const{f3 b{h.x*-.70f+h.y*-.714f,h.x*-.714f+h.y*.70f,h.z};b=gz(b,ca);b=gy(b,cl);return cueM(b+NU);}
  static vf aplas(V3 q,f3 a,f3 b,float r0,float r1,float k){return cono(v3(q.x,q.y,q.z*k),{a.x,a.y,a.z*k},{b.x,b.y,b.z*k},r0,r1)/k;}
  NOI static vf craneo(V3 h){V3 e=v3(h.x,h.y,vabs(h.z));vf a=elip(h-v3(1.15f,-.45f,0),1.75f,1.22f,.92f);a=smin(a,elip(h-v3(1.75f,-1.25f,0),1.45f,1.28f,.74f),.55f);a=smin(a,aplas(h,{1.3f,-.18f,0},{4.75f,-.42f,0},.98f,.66f,1.18f),.50f);a=smin(a,elip(h-v3(5.10f,-.62f,0),.80f,.72f,.64f),.45f);a=smin(a,cono(h,{2.3f,-1.72f,0},{4.8f,-1.22f,0},.52f,.36f),.45f);a=smin(a,elip(h-v3(5.12f,-1.25f,0),.46f,.32f,.42f),.22f);
    a=smin(a,cono(e,{2.35f,-.50f,.70f},{3.75f,-.62f,.52f},.13f,.07f),.25f);a=smin(a,elip(e-v3(1.72f,.20f,.74f),.62f,.40f,.27f),.28f);a=smax(a,-elip(e-v3(1.80f,.10f,1.05f),.30f,.17f,.13f),.14f); // arco y cuenca del ojo
    a=smax(a,-elip(rz(e-v3(.72f,-.05f,.92f),.3f),.42f,.26f,.13f),.2f);
    a=smin(a,elip(rz(e-v3(5.42f,-.28f,.44f),.5f),.36f,.30f,.20f),.14f);a=smax(a,-elip(rz(e-v3(5.52f,-.30f,.60f),.75f),.26f,.115f,.17f),.07f); // ollar
    vf bo=vmax(vabs(h.y+1.02f+(h.x-4.6f)*.10f)-.018f,4.35f-h.x);a=smax(a,-vmax(bo,vabs(h.z)-2.f),.05f);return a;}
  NOI vf oreja(V3 h)const{V3 e=v3(h.x,h.y,vabs(h.z));V3 q=e-v3(-.05f,.45f,.50f);q=rx(q,-.22f);q=rz(q,-.62f+ore);vf y=q.y;vf w=.34f*vsin(clamp((y+.35f)*1.38f,0,3.13f))+.004f;vf r=vsqrt(q.x*q.x*1.0f+q.z*q.z*1.7f);vf d=vmax(r-w,vabs(y-.74f)-1.16f);vf hu=vsqrt((q.x+.20f)*(q.x+.20f)+q.z*q.z*1.9f)-(w-.085f);return smax(d,-vmax(hu,.10f-y),.05f)*.62f;}
  NOI static vf patas(V3 q){vf z=vabs(q.z);V3 e=v3(q.x,q.y,z);vf d=F(9);
    auto baja=[&](vf d0,f3 k,f3 fe,f3 pi,float rk,float rc,float rf){vf a=smin(d0,elip(e-v(k),rk*.95f,rk*1.45f,rk*.88f),.45f);a=smin(a,cono(e,k,fe,rk*.66f,rc),.30f);a=smin(a,cap(e,k+f3{.30f,-.6f,0},fe+f3{.26f,.35f,0},rc*.52f),.18f);a=smin(a,elip(e-v(fe),rf,rf*1.12f,rf*.92f),.20f);a=smin(a,cono(e,fe,pi,rf*.76f,rf*.84f),.14f);return a;};
    vf A=smin(cono(e,{-4.3f,9.6f,1.35f},{-4.55f,5.4f,1.28f},1.25f,.62f),elip(e-v3(-4.2f,8.9f,1.40f),1.2f,1.7f,.95f),.6f);A=baja(A,{-4.6f,4.95f,1.26f},{-4.6f,1.95f,1.24f},{-5.02f,.80f,1.24f},.66f,.37f,.50f);
    vf B=smin(elip(rz(e-v3(4.7f,9.7f,1.30f),.35f),2.1f,3.1f,1.45f),cono(e,{4.6f,8.6f,1.45f},{6.55f,5.9f,1.25f},1.40f,.62f),.9f);B=smin(B,cap(e,{6.95f,6.35f,1.22f},{6.6f,8.4f,1.2f},.20f),.5f);B=baja(B,{6.70f,5.25f,1.22f},{6.55f,2.0f,1.20f},{6.10f,.80f,1.20f},.72f,.40f,.52f);return vmin(A,B);}
  static vf cascos(V3 q){V3 e=v3(q.x,q.y,vabs(q.z));vf d=F(9);for(int i=0;i<2;i++){f3 c=i?f3{6.02f,0,1.20f}:f3{-5.10f,0,1.24f};V3 r=e-v(c);vf y=r.y;vf R=.74f-y*.22f;V3 u=v3(r.x-y*.40f,y,r.z);vf a=vsqrt(u.x*u.x*.86f+u.z*u.z)-R;d=vmin(d,smax(a*.88f,vabs(y-.42f)-.42f,.08f));}return d;}
  NOI vf tronco(V3 q)const{vf d=elip(q-v3(-.1f,11.55f,0),6.4f,3.15f+.05f*resp,2.72f+.10f*resp);d=smin(d,elip(q-v3(-4.4f,11.7f,0),2.9f,3.45f,2.35f),1.6f);d=smin(d,elip(rz(q-v3(5.0f,12.35f,0),.10f),3.35f,2.85f,2.55f),1.6f);d=smin(d,elip(rz(q-v3(-3.3f,14.55f,0),-.10f),2.9f,.95f,.62f),1.1f);d=smin(d,elip(q-v3(-5.95f,11.2f,0),1.15f,1.7f,1.65f),1.0f);V3 e=v3(q.x,q.y,vabs(q.z));d=smin(d,elip(rz(e-v3(-4.7f,11.6f,1.55f),-.45f),1.35f,2.9f,.95f),.7f);d=smax(d,-(q.y-8.35f-vmax(q.x+1.f,0.f)*.17f),1.2f);return d;}
  static constexpr f3 DN{-.592f,.806f,0},NN{.806f,.592f,0};
  NOI static vf pescuezo(V3 a){vf d=aplas(a,{.7f,-1.4f,0},{-2.2f,2.85f,0},3.05f,1.85f,1.55f);d=smin(d,aplas(a,{-2.2f,2.85f,0},{-4.35f,5.75f,0},1.85f,1.18f,1.42f),.9f);return d;}
  vf hebra(V3 a,vf u)const{return noise(u*7.5f+noise(a.y*1.3f,u)*1.6f,a.y*.55f+a.z*.5f)*.6f+noise(u*19.f+noise(a.y*2.f,u*2.f)*2.f,a.y*.7f)*.4f;}
  // id: 0 pelo, 1 crin y cola, 2 casco, 3 ojo, 4 cabestro, 5 herraje
  NOI vf dl(V3 q,vf&id)const{id=F(0);vf d=tronco(q);vf pb=vmax(q.y-13.5f,vabs(q.x)-9.f);if(any(pb<d+.8f))d=smin(d,patas(q),.75f);cual(d,id,cascos(q),2);
    V3 a=cue(q);vf cb=len(a-v3(-4.f,4.f,0))-8.4f;if(any(cb<d+1.f)){vf n=pescuezo(a);V3 h=cab(a);vf hb=len(h-v3(2.6f,-.4f,0))-3.7f;vf c=hb;if(any(hb<.6f)){c=craneo(h);c=hb>.6f?hb:c;}
        vf nc=smin(n,c,.55f);d=smin(d,cb>1.f?cb:nc,1.15f);
        if(any(hb<1.4f)){vf o=oreja(h);d=smin(d,o,.12f);vf oj=len(v3(h.x-1.80f,h.y-.12f,(vabs(h.z)-.74f)))-.255f;cual(d,id,oj,3);V3 e=v3(h.x,h.y,vabs(h.z));vf lid=vmax(len(e-v3(1.80f,.12f,.73f))-.315f,-vmin(e.y-.12f+.18f-.30f*par,F(9)));vf lid2=vmax(len(e-v3(1.80f,.12f,.73f))-.305f,(e.y-.12f+.17f));lid=vmin(vmax(lid,-(e.y-.12f-.115f+.26f*par)),lid2);id=lid<d?F(0):id;d=vmin(d,lid);
          // cabestro: muserola, carrillera y testera; argolla
          vf ba=vmax(c-.075f,vabs(h.x-3.75f+h.y*.10f)-.15f),ca_=vmax(nc-.080f,vmax(vabs(h.y+.62f-(h.x-3.7f)*.10f)-.12f,vmax(h.x-3.75f,.55f-h.x))),te=vmax(nc-.085f,vabs(h.x-.55f-h.y*.12f)-.15f);te=vmax(te,-h.y-1.02f);cual(d,id,vmin(ba,vmin(ca_,te))*.8f,4);vf ar=vsqrt((h.x-3.72f)*(h.x-3.72f)+(h.y+.62f)*(h.y+.62f))-.20f;cual(d,id,vsqrt(ar*ar+(vabs(h.z)-.80f)*(vabs(h.z)-.80f))-.045f,5);{vf a2=vsqrt((h.x-.60f)*(h.x-.60f)+(h.y+.95f)*(h.y+.95f))-.17f;vf s=vabs(nc-.08f);cual(d,id,vsqrt(a2*a2+s*s)-.042f,5);}
          // copete
          vf fl=smin(cono(h,{-.1f,.55f,0},{1.15f,.82f,.10f},.30f,.24f),cono(h,{1.15f,.82f,.10f},{2.1f,.62f,.16f},.24f,.05f),.2f);cual(d,id,(fl-(hebra(v3(h.z,h.x,h.y),h.z*1.4f)-.5f)*.14f)*.7f,1);}
        vf w=a.x*NN.x+a.y*NN.y+.05f,u=a.x*DN.x+a.y*DN.y;vf us=u-(w-1.7f)*.85f;vf st=hebra(a*.6f,us);vf cr=1.72f-sst(2.f,7.f,u)*.62f;vf m1=vmax(n-.16f-(st-.5f)*.30f,vmax(cr-1.95f-(noise(us*1.7f,F(3.f))-.5f)*1.7f-(noise(us*6.f,F(7.f))-.5f)*.45f-w,-a.z-.25f));vf arc=vsqrt(a.z*a.z+(w-cr-.12f)*(w-cr-.12f)*.7f)-.34f-(st-.5f)*.25f;m1=vmax(vmin(m1,arc),vmax(-u-.9f,u-7.75f));cual(d,id,m1*.62f,1);}
    vf tb=len(v3(q.x-8.9f,(q.y-9.5f)*.32f,q.z))-1.9f;if(any(tb<d+.3f)){float k=col;vf y=q.y;V3 c=v3(q.x,q.y,q.z-k*sst(14.f,5.f,y)*1.6f);vf t=cono(c,{7.6f,14.2f,0},{8.75f,13.0f,0},.42f,.48f);t=smin(t,cono(c,{8.75f,13.0f,0},{9.25f,8.8f,0},.48f,.82f),.5f);t=smin(t,cono(c,{9.25f,8.8f,0},{8.85f,3.9f,0},.82f,.22f),.6f);vf an=vatan2(c.z,c.x-9.05f);t=t-(noise(an*6.f+noise(y*.8f,an)*1.5f,y*.35f)-.5f)*.30f-(noise(an*15.f,y*.5f)-.5f)*.13f;cual(d,id,tb>.4f?tb:t*.62f,1);}
    return d;}
  NOI vf dd(V3 p,vf&id)const{V3 q=loc(p);vf b=len(v3((q.x+2.5f)*.72f,q.y-10.5f,q.z*1.0f))-11.4f;if(!any(b<1.2f)){id=F(0);return b;}vf d=dl(q,id);return b>1.2f?b:d*.84f;}
  // punto de la piel del lado de la cámara (z negativa local), a la altura dada del cuello
  f3 piel(f3 a)const{for(float z=-4;z<0;z+=.03f){a.z=z;vf i;if(dd(v(cueM(a)),i)[0]<.02f)break;}return cueM(a);}
  vf rel(V3 p,vf d,vf id)const{V3 q=loc(p);return d-(id<.5f?noise3(v3(q.x*16.f,q.y*9.f,q.z*16.f))*.007f:F(0));}
  NOI Mat mat(V3 p,vf id,V3 n,V3 rd)const{V3 q=loc(p);V3 a=cue(q),h=cab(a);vf nv=sat(-dot(n,rd));vf no=fbm(q.x*.55f+3.f,q.y*.55f+q.z*.3f,3);vf pe=noise3(v3(q.x*30.f+q.y*6.f,q.y*11.f,q.z*30.f));
    V3 ba=mix(rgb(.070f,.0185f,.0055f),rgb(.150f,.046f,.0135f),no);ba=mix(ba,rgb(.22f,.095f,.035f),sst(9.6f,8.2f,q.y)*sst(7.f,8.4f,q.y)*.55f);V3 ne=rgb(.0125f,.0105f,.0105f);
    vf enc=sst(.4f,-.4f,len(a-v3(-4.f,4.f,0))-8.0f);vf ho=sst(3.9f,5.2f,h.x)*enc*sst(3.f,1.4f,vabs(h.z)+vabs(h.y+.6f)*.3f);vf pz=sst(6.4f,5.0f,q.y+(no-.5f)*1.6f)*(1.f-enc*sst(4.f,7.f,q.y));V3 c=mix(ba,ne,vmax(pz,ho*.88f));
    vf lu=sst(.34f,.26f,len(v3((h.x-1.65f)*.55f,(h.y-.75f)*.6f,h.z*1.05f))+(noise3(h*5.f)-.5f)*.14f)*enc;c=mixc(c,rgb(.50f,.47f,.43f),lu); // lucero
    vf ca_=sst(2.5f,2.3f,q.y+(noise(q.x*4.f,q.z*4.f)-.5f)*.4f)*sst(5.f,5.2f,q.x)*(q.z<0.f?F(1):F(0));c=mixc(c,rgb(.42f,.39f,.35f),ca_); // calzado
    c=c*(.72f+.55f*pe);Mat m=mate(c,.42f,.045f,0);{vf bri=noise(q.x*.8f,q.y*.8f);m.rug=.37f+.14f*bri;}
    vf in=enc*sst(.02f,-.05f,len(v3(h.x-5.52f,h.y+.30f,vabs(h.z)-.62f))-.24f);m.a=m.a*(1.f-.6f*in);
    vf hs=noise(q.x*5.f+q.z*5.f,q.y*2.f);Mat w=mate(rgb(.012f,.0105f,.0115f)*(.5f+1.3f*hs),.40f,.05f);m=elige((id>.5f)&(id<1.5f),w,m);Mat k=mate(mix(rgb(.030f,.026f,.023f),rgb(.060f,.052f,.044f),noise(q.x*3.f+q.z*2.f,q.y*9.f)),.45f,.04f);m=elige((id>1.5f)&(id<2.5f),k,m);
    Mat o=mate(rgb(.010f,.0055f,.0035f),.04f,.09f);{vf x=h.x-1.80f,y=(h.y-.12f);vf pu=sst(1.f,.8f,vsqrt(x*x*50.f+y*y*190.f));o.a=mix(rgb(.075f,.030f,.012f),rgb(.002f,.002f,.003f),pu);}m=elige((id>2.5f)&(id<3.5f),o,m);
    vf te=vsin(h.x*60.f+h.y*60.f)*vsin(h.x*60.f-h.y*60.f+h.z*50.f)*.5f+.5f;m=elige((id>3.5f)&(id<4.5f),mate(rgb(.018f,.075f,.20f)*(.6f+.6f*te),.6f,.04f),m);m=elige(id>4.5f,mate(rgb(.55f,.50f,.40f),.2f,.6f),m);(void)nv;return m;}
};
// ================= ALACRÁN Centruroides limpidus: pinzas delgadas, dos bandas oscuras en el lomo, cola delgada (iNaturalist 52325355, 160873331, 198307097). 1 unidad local = 1 cm
struct Alacran{f3 pos{0,0,0};float giro=0,esc=.1f,cola=0,abre=.25f,fase=0,paso=0,lat=0; // cola: 0 en alto, 1 lanza el piquete
  f3 s[7],ag[4];float rs[7];struct Pa{f3 a,b,c,d,e;f3 cc;float R;}P[8];struct Pz{f3 a,b,c,d,f1,f2,m1;}Z[2];
  void arma(){f3 q{1.92f,.40f,0};float L[5]={.44f,.50f,.55f,.60f,.70f};float an=.30f,az=lat;s[0]=q;float da[5]={.52f,.62f,.68f,.66f,.55f};for(int i=0;i<5;i++){an+=da[i]*(1-.38f*cola)*(i==0?.7f:1);q=q+f3{std::cos(an)*L[i]*std::cos(az),std::sin(an)*L[i],std::sin(az)*L[i]*.6f};s[i+1]=q;}an+=.50f-.10f*cola;f3 d{std::cos(an),std::sin(an),0},n{-d.y,d.x,0};s[6]=q+d*.40f;ag[0]=q+d*.50f;ag[1]=ag[0]+d*.15f+n*.03f;ag[2]=ag[1]+d*.10f+n*.09f;ag[3]=ag[2]+d*.045f+n*.12f;
    for(int k=0;k<8;k++){int j=k/2;float z=k&1?1:-1;float x0=-.46f+.24f*j;float w=std::sin(fase+(j+(k&1))*PI)*paso;float al=std::max(0.f,std::cos(fase+(j+(k&1))*PI))*paso;const float dx[4]={-.42f,-.12f,.30f,.72f},D[4]={.86f,.98f,1.02f,1.08f};Pa&p=P[k];p.a={x0,.25f,z*.24f};p.b={x0+dx[j]*.35f+w*.05f,.46f+al*.2f,z*(.24f+D[j]*.30f)};p.c={x0+dx[j]*.80f+w*.12f,.40f+al*.4f,z*(.24f+D[j]*.62f)};p.d={x0+dx[j]*1.15f+w*.2f,.13f+al*.4f,z*(.24f+D[j]*.90f)};p.e={x0+dx[j]*1.38f+w*.24f,.012f+al*.35f,z*(.24f+D[j]*1.03f)};p.cc=(p.a+p.e)*.5f;p.R=0;for(f3 g:{p.a,p.b,p.c,p.d,p.e})p.R=std::max(p.R,lg(g-p.cc));p.R+=.08f;}
    for(int k=0;k<2;k++){float z=k?1:-1;Pz&g=Z[k];float o=std::sin(T*1.3f+k*2)*.05f;g.a={-.62f,.30f,z*.20f};g.b={-.80f,.36f,z*.80f};g.c={-1.42f+o,.40f,z*(1.02f+o)};g.d={-1.92f+o,.34f,z*(.84f+o)};f3 di=nrm(f3{-.80f,-.05f,-z*.52f}),nn{-z*.0f+di.z*z,0,-di.x*z};g.f1=g.d+di*.86f+nn*(-.02f);g.m1=g.d+di*.43f+nn*(.05f+.13f*abre);g.f2=g.d+di*.84f+nn*(.02f+.20f*abre);}}
  V3 loc(V3 p)const{V3 q=p-v(pos);if(giro!=0)q=ry(q,-giro);return q*(1/esc);} f3 mundo(f3 q)const{return pos+gy(q*esc,giro);}
  static vf seg(V3 q,f3 a,f3 b,float r){f3 ba=b-a;V3 pa=q-v(a);vf h=sat((pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)*(1/dot(ba,ba)));f3 e=nrm(ba),n{-e.y,e.x,0};V3 k=pa-v(ba)*h;vf an=vatan2(k.z,k.x*n.x+k.y*n.y);vf cu=vsqrt(vmax(vsin(clamp(h,.004f,.996f)*3.14159f),0.f));return (len(k)-F(r)*(.60f+.44f*cu)-vsqrt(vabs(vcos(an*4.f+.4f)))*-.010f-.004f)*.82f;}
  // id 0 lomo, 1 cola, 2 patas y pinzas, 3 ojos y aguijón
  NOI vf dl(V3 q,vf&id)const{id=F(0);V3 e=v3(q.x,q.y,vabs(q.z));
    vf w=.40f-.05f*sst(.9f,0.f,q.x)-.19f*sst(1.1f,2.05f,q.x);vf d=elip(v3(q.x-.95f,q.y-.36f,q.z*(.40f/1.f)/w),1.12f,.235f,.40f);d=smax(d,-(q.y-.16f),.10f);
    vf g=fract(q.x*(1/.285f)+.12f);vf su=sst(.90f,1.f,g)+sst(.10f,.0f,g);d=d+su*.022f*sst(-.02f,.08f,q.x)*sst(.30f,.42f,q.y);
    vf c=smax(elip(q-v3(-.30f,.35f,0),.62f,.235f,.40f),-(q.x+.74f),.08f);c=smax(c,(e.z+q.x*-.22f-.36f),.06f);d=smin(d,c,.04f);d=smin(d,elip(e-v3(-.74f,.27f,.085f),.15f,.10f,.085f),.03f);
    cual(d,id,len(e-v3(-.36f,.585f,.045f))-.036f,3);
    vf t=F(9);for(int i=0;i<5;i++)t=vmin(t,seg(q,s[i],s[i+1],.168f-.006f*i));vf ve=smin(len(q-v(s[6]-(s[6]-s[5])*.42f))-.175f,len(q-v(s[6]))-.145f,.08f);t=vmin(t,ve);cual(d,id,t,1);vf a=cono(q,ag[0],ag[1],.085f,.050f);a=smin(a,cono(q,ag[1],ag[2],.050f,.028f),.02f);a=smin(a,cono(q,ag[2],ag[3],.028f,.006f),.01f);cual(d,id,a,3);
    vf l=F(9);for(int k=0;k<8;k++){const Pa&p=P[k];vf b=len(q-v(p.cc))-p.R;if(!any(b<vmin(d,l)+.05f))continue;vf x=smin(cono(q,p.a,p.b,.085f,.080f),cono(q,p.b,p.c,.078f,.062f),.02f);x=smin(x,cono(q,p.c,p.d,.055f,.038f),.015f);x=smin(x,cono(q,p.d,p.e,.034f,.016f),.01f);l=vmin(l,x);}
    for(int k=0;k<2;k++){const Pz&p=Z[k];vf b=len(q-v(p.c))-1.35f;if(!any(b<vmin(d,l)+.05f))continue;vf x=smin(cono(q,p.a,p.b,.080f,.085f),cono(q,p.b,p.c,.085f,.088f),.03f);x=smin(x,elip(q-v(mx(p.b,p.c,.5f)),.28f,.100f,.118f),.06f);x=smin(x,cono(q,mx(p.c,p.d,.15f),p.d,.078f,.112f),.03f);x=smin(x,cono(q,p.d,p.f1,.068f,.017f),.05f);x=smin(x,smin(cono(q,p.d,p.m1,.058f,.038f),cono(q,p.m1,p.f2,.038f,.014f),.02f),.03f);l=vmin(l,x);}
    cual(d,id,l,2);return d;}
  NOI vf dd(V3 p,vf&id)const{V3 q=loc(p);vf b=len(q-v3(.45f,.9f,0))-3.15f;if(!any(b<2.2f)){id=F(0);return b*esc;}vf d=dl(q,id);return (b>2.2f?b:d*.82f)*esc;}
  vf rel(V3 p,vf d,vf id)const{V3 q=loc(p);return d-noise3(q*26.f)*.012f*esc*(id<2.5f?F(1):F(0));}
  NOI Mat mat(V3 p,vf id,V3 n,V3 rd)const{V3 q=loc(p);vf z=vabs(q.z);vf no=gran(q*7.f);V3 am=mix(rgb(.115f,.050f,.014f),rgb(.225f,.118f,.038f),no);V3 os=rgb(.0125f,.0085f,.0065f);
    vf g=fract(q.x*(1/.285f)+.12f);vf ban=sst(.055f,.095f,z)*sst(.325f,.265f,z+(noise(q.x*9.f,q.z*9.f)-.5f)*.07f)*sst(-.02f,.06f,q.x)*sst(.93f,.78f,g)*sst(.28f,.36f,q.y);vf car=sst(.48f,.60f,gran(v3(q.x*5.f,F(1.f),z*5.f)))*sst(.04f,-.06f,q.x)*sst(.30f,.40f,q.y);car=vmax(car,sst(.10f,.04f,z-(-.36f-q.x)*.45f)*sst(-.34f,-.42f,q.x));
    V3 c=mix(am,os,vmax(ban,car*.75f)*.90f);Mat m=mate(c,.30f,.055f,.35f);V3 k=mix(rgb(.125f,.053f,.0145f),rgb(.24f,.125f,.040f),no);Mat t=mate(k*(.75f+.4f*noise3(q*18.f)),.30f,.055f,.45f);m=elige((id>.5f)&(id<1.5f),t,m);Mat l=mate(mix(k,rgb(.29f,.160f,.055f),F(.45f)),.32f,.05f,.5f);l.a=mix(l.a,rgb(.10f,.032f,.010f),sst(-2.05f,-2.3f,q.x)*.8f);m=elige((id>1.5f)&(id<2.5f),l,m);Mat o=mate(rgb(.045f,.012f,.006f),.10f,.07f,.2f);m=elige(id>2.5f,o,m);(void)rd;(void)n;return m;}
};
