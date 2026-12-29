#pragma once
#include "hilos.h"
// ---- superficies reales (rot/dpp, rot/rec)
struct Vol{Tex t;float L=116;void lee(const char*a,const char*b,float l){L=l;t.lee(a,96,9216);Tex q;q.lee(b,96,9216);for(size_t i=0;i<t.d.size();i++)t.d[i]=((t.d[i]*65280+q.d[i]*255)-32768.f)*(12.f/32767.f);}
  vf en(V3 q)const{const float h=L/96;V3 a=v3(clamp(q.x/h+47.5f,0,94.99f),clamp(q.y/h+47.5f,0,94.99f),clamp(q.z/h+47.5f,0,94.99f));vf iz=vfloor(a.z),fz=a.z-iz,ix=vfloor(a.x),iy=vfloor(a.y),fx=a.x-ix,fy=a.y-iy;vi i=(toi(iz)*96+toi(iy))*96+toi(ix);auto G=[&](vi j){return recoge(t.d.data(),j);};auto S=[&](vi k){return mix(mix(G(k),G(k+1),fx),mix(G(k+96),G(k+97),fx),fy);};vf d=mix(S(i),S(i+9216),fz);V3 o=v3(vmax(vabs(q.x)-L/2+.7f,0.f),vmax(vabs(q.y)-L/2+.7f,0.f),vmax(vabs(q.z)-L/2+.7f,0.f));return d+len(o);}};
static Vol VD,VR;
struct Pose{f3 c{0,0,0};float s=.05f;float y=0,x=0,z=0;f3 a(f3 q)const{return c+gz(gx(gy(q*s,y),x),z);}V3 l(V3 p)const{V3 q=p-v(c);if(z!=0)q=rz(q,-z);if(x!=0)q=rx(q,-x);if(y!=0)q=ry(q,-y);return q*(1/s);}};
// ---- cadenas: tubo por los carbonos alfa y una perla por aminoácido. Colores (id): 0 humana (oro) · 1 lagarto (turquesa) · 2 insulina · 3 pieza cambiada · 4 grasa · 5 sin nombre (blanca) · 6 varilla gris · 7 carbono · 8 nitrógeno · 9 oxígeno · 10 CH3
template<class M> static void pep(Hilos&H,const float(*P)[3],int a,int b,M&&m,float s,int col,float cr=99,int e1=-1,int e2=-1,float gr=1){auto Q=[&](int i){i=std::max(a,std::min(b-1,i));return f3{P[i][0],P[i][1],P[i][2]};};float f=std::min(cr,(float)(b-a));for(int i=a;i<b&&i-a<f;i++){float k=std::min(1.f,f-(i-a));for(int j=0;j<4&&i<b-1&&i-a+1<f;j++){float t=j/4.f;f3 p0=Q(i-1),p1=Q(i),p2=Q(i+1),p3=Q(i+2);f3 g=(p1*2+(p2-p0)*t+(p0*2-p1*5+p2*4-p3)*(t*t)+(p1*3-p0-p2*3+p3)*(t*t*t))*.5f;H.mete(m(g),.80f*s*gr,col);}if(i<b-1&&i-a+1<f)H.mete(m(Q(i+1)),.80f*s*gr,col,true);bool e=i==e1||i==e2;H.mete(m(Q(i)),(e?2.15f:1.62f)*s*gr*k,e?3:col,true);}}
static void bolas(Hilos&H,f3 p,float r,int col){H.mete(p,r,col,true);}
static V3 colP(vf k){const float C[11][3]={{.88f,.50f,.045f},{.020f,.42f,.40f},{.66f,.20f,.62f},{.95f,.13f,.05f},{.80f,.70f,.48f},{.75f,.78f,.84f},{.30f,.31f,.34f},{.20f,.21f,.23f},{.08f,.18f,.80f},{.80f,.06f,.045f},{.95f,.035f,.36f}};V3 c=v3(.5f,.5f,.5f);for(int i=0;i<11;i++)c=sel(vabs(k-(float)i)<.5f,rgb(C[i][0],C[i][1],C[i][2]),c);return c;}
static Mat matP(vf k,V3 n,V3 rd){vf nv=sat(-dot(n,rd));V3 c=colP(k);Mat m=mate(c,.30f,.055f,.5f);m.emi=bor(nv,1.9f)*.55f+.07f;m.ce=mix(c,rgb(1.f,.95f,.85f),F(.30f));vi e=(vabs(k-3.f)<.5f)|(k>9.5f);m.emi=e?m.emi+.35f:m.emi;vi g=(k>5.5f)&(k<9.5f);m.emi=g?m.emi*.35f:m.emi;return m;}
static V3 plasma(V3 r,V3 a,V3 b){vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.10f)*(r.y-.10f)*1.4f));return mix(a,b,sat(c*.95f+n*.4f-.16f));}
struct MolBase:Base{Hilos h;V3 A=rgb(.010f,.008f,.022f),Bf=rgb(.095f,.030f,.060f);
  MolBase(){luz.L={-.55f,.75f,-.70f};luz.c={2.7f,2.6f,2.45f};luz.cielo={.30f,.30f,.38f};luz.suelo={.13f,.08f,.10f};luz.cL={.6f,.35f,.7f};luz.contra={.55f,.65f,1.0f};luz.lsom=5.f;luz.pen=6;luz.grosor=.25f;cerca=.4f;lejos=34;eps=.022f;paso=.85f;pasos=150;psom=18;luz.niebla=.030f;}
  V3 fondo(V3 r)const{return plasma(r,A,Bf);} V3 reflejo(V3 r)const{return fondo(r)*1.7f+rgb(.24f,.24f,.26f)*sst(.2f,.8f,r.y);}
};
// ---- DPP-4 humana, las dos mitades (dímero). zc: corte para ver la cavidad por dentro (Å; -99 = entera)
struct Tij:MolBase{std::vector<Pose> e;float zc=-99,sitio=0,late=0;
  static V3 par(V3 q){V3 r=q-v3(DT[0],DT[1],DT[2]);return v3(r.x*DM[0]+r.y*DM[3]+r.z*DM[6],r.x*DM[1]+r.y*DM[4]+r.z*DM[7],r.x*DM[2]+r.y*DM[5]+r.z*DM[8]);}
  vf en(V3 p,const Pose&E,bool c)const{V3 q=E.l(p);vf b=len(q-v3(DT[0]*.5f,DT[1]*.5f,DT[2]*.5f))-86.f;vf o=vmax(b,6.f);if(any(b<8.f)){V3 q2=par(q);vf m1=len(q)-58.f,m2=len(q2)-58.f;vf a=m1>5.f?m1:VD.en(q),g=m2>5.f?m2:VD.en(q2);a=vmin(a,g);if(c&&zc>-90)a=vmax(a,zc-q.z);o=b>8.f?b:a;}else o=b;return o*(E.s*.86f);}
  vf dd(V3 p,vf&id)const{vf d=F(8);id=F(-1);for(size_t i=0;i<e.size();i++)cual(d,id,en(p,e[i],i==0),100+i);return h.dist(p,d,id,0);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matP(id,n,rd);vf nv=sat(-dot(n,rd));for(size_t i=0;i<e.size();i++){vi c=vabs(id-(100.f+i))<.5f;if(!any(c))continue;V3 q=e[i].l(p);V3 q2=par(q);vi lado=VD.en(q)<VD.en(q2);V3 a=sel(lado,rgb(.56f,.050f,.085f),rgb(.40f,.045f,.16f))*(.70f+.6f*noise3(q*.20f));Mat w=mate(a,.38f,.05f,.4f);w.emi=bor(nv,2.2f)*.45f;w.ce=rgb(1.f,.30f,.32f);
      if(i==0&&zc>-90){vi k=(vabs(q.z-zc)<.8f);vf pr=vmin(VD.en(q),VD.en(q2));V3 in=mix(rgb(.78f,.30f,.27f),rgb(.42f,.085f,.10f),sst(-14.f,-1.f,pr)+(gran(q*.30f)-.5f)*.35f);w.a=sel(k,in,w.a);w.emi=k?w.emi*.2f:w.emi;w.rug=k?F(.6f):w.rug;}
      if(i==0){V3 r=q-v3(SER[0][0],SER[0][1],SER[0][2]);vf g=vexp(-dot(r,r)*(1/60.f))*sitio;w.a=mixc(w.a,rgb(1.f,.75f,.25f),g);w.emi=w.emi+g*1.3f;w.ce=mix(w.ce,rgb(1.4f,.85f,.25f),sat(g*2.f));}m=elige(c,w,m);}return m;}
};
// ---- receptor de GLP-1 en la membrana de la célula beta, cortado al frente para ver la cavidad
struct Rec:MolBase{std::vector<Pose> e;float zc=-4;float luzR[2]={0,0};float dent=0;
  Rec(){A=rgb(.006f,.012f,.030f);Bf=rgb(.030f,.085f,.17f);lejos=30;pasos=140;luz.niebla=.036f;}
  // membrana: dos capas de lípidos; las cabezas a ±19 Å del centro
  vf mem(V3 p,vf&id)const{const float s=.05f,P=.40f;float ym=e[0].c.y+YMEM*s;vf y=p.y-ym-.05f*vsin(p.x*1.3f+T*.8f)-.03f*vsin(p.z*1.7f-T*.6f);vf b=vabs(y)-1.35f;id=F(200);if(!any(b<.5f))return b;vf iz=vmax(vround(p.z/(P*.87f)),0.f);vf od=iz-2.f*vfloor(iz*.5f);vf ix=vround(p.x/P-od*.5f);vf la=y>0.f?F(1):F(-1);vi hh=hashi(toi(ix)*7+toi(la),toi(iz)*5+3);vf a=h2f(hh)-.5f,c=h2f(hh*5+1)-.5f;V3 q=v3(p.x-(ix+od*.5f)*P-a*.08f,y*la-.95f-c*.10f,p.z-iz*P*.87f-c*.06f);vf d=len(q)-.165f;vf ond=.05f*vsin(q.y*9.f+a*20.f+T*2.f);V3 k=v3(vabs(q.x+ond)-.075f,q.y+.50f,q.z+ond*.5f);vf yy=vmax(vabs(k.y)-.40f,0.f);vf co=vsqrt(k.x*k.x+yy*yy+k.z*k.z)-.050f;id=co<d?F(201):F(200);d=vmin(d,co);
    for(auto&E:e){vf r=vsqrt((p.x-E.c.x)*(p.x-E.c.x)+(p.z-E.c.z-.1f)*(p.z-E.c.z-.1f));d=vmax(d,.98f-r);}return b>.5f?b:d*.72f;}
  vf re(V3 p,const Pose&E)const{V3 q=E.l(p);vf b=len(v3(q.x,q.y*.62f,q.z))-40.f;vf a=b>6.f?b:vmax(VR.en(q),zc-q.z);return a*(E.s*.85f);}
  vf dd(V3 p,vf&id)const{vf d=mem(p,id);for(size_t i=0;i<e.size();i++)cual(d,id,re(p,e[i]),100+i);return h.dist(p,d,id,0);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matP(id,n,rd);vf nv=sat(-dot(n,rd));Mat a=mate(rgb(.12f,.20f,.46f),.4f,.05f,.4f);a.emi=bor(nv,2.f)*.30f;a.ce=rgb(.35f,.55f,1.f);m=elige(vabs(id-200.f)<.4f,a,m);Mat b=mate(rgb(.34f,.27f,.17f),.5f,.04f,.4f);m=elige(vabs(id-201.f)<.4f,b,m);
    for(size_t i=0;i<e.size();i++){vi c=vabs(id-(100.f+i))<.5f;if(!any(c))continue;V3 q=e[i].l(p);Mat w=mate(rgb(.30f,.13f,.58f)*(.7f+.6f*noise3(q*.2f)),.38f,.05f,.4f);w.emi=bor(nv,2.2f)*.45f;w.ce=rgb(.62f,.42f,1.f);vi k=vabs(q.z-zc)<.8f;vf pr=VR.en(q);V3 in=mix(rgb(.62f,.42f,.80f),rgb(.24f,.10f,.42f),sst(-10.f,-1.f,pr)+(gran(q*.30f)-.5f)*.35f);w.a=sel(k,in,w.a);w.emi=k?w.emi*.2f:w.emi;w.rug=k?F(.6f):w.rug;vf ola=vexp(-(q.y-(14.f-70.f*lin(0,1,luzR[i]*.7f)))*(q.y-(14.f-70.f*lin(0,1,luzR[i]*.7f)))*(1/260.f))*ss(0,.12f,luzR[i])*(1-ss(.9f,1.5f,luzR[i]))+.25f*ss(.2f,.7f,luzR[i]);w.emi=w.emi+ola*.75f;w.ce=mix(w.ce,rgb(1.f,.85f,.45f),sat(ola*1.4f));m=elige(c,w,m);}return m;}
};
// ---- cadenas solas en el líquido
struct Cad:MolBase{vf dd(V3 p,vf&id)const{id=F(-1);return h.dist(p,F(6),id,0);}vf d(V3 p)const{vf i;return dd(p,i);}vf df(V3 p)const{return d(p);}Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);return matP(id,n,rd);}};
// ---- intestino por dentro: células en columna con cepillo, una célula L en medio y un capilar abajo
struct Inte:MolBase{struct Bo{f3 p;float r;int c;};std::vector<Bo> b;float flu=0;
  Inte(){A=rgb(.030f,.010f,.012f);Bf=rgb(.20f,.075f,.050f);luz.c={2.9f,2.5f,2.2f};luz.suelo={.20f,.07f,.07f};lejos=26;pasos=130;eps=.012f;luz.niebla=.035f;luz.lsom=3;}
  static vf dobla(V3 p){return p.y+.030f*p.x*p.x-.10f*vsin(p.x*.9f+.5f);}
  vf cel(V3 p,vf&id)const{vf y=dobla(p);const float P=.66f;vf iz=clamp(vround(p.z/P),0,5);vf ix=vround(p.x/P);vi H_=hashi(toi(ix)*7+1,toi(iz)*3+2);vf a=h2f(H_);V3 q=v3(p.x-ix*P,y-(a-.5f)*.07f,p.z-iz*P);vi L_=(vabs(ix)<.5f)&(iz<.5f);vf an=L_?.315f-.10f*sst(.0f,1.f,q.y):F(.315f);vf X=vabs(q.x)-an+.09f,Y=vabs(q.y)-.93f,Z=vabs(q.z)-.225f;vf d=vsqrt(vmax(X,0.f)*vmax(X,0.f)+vmax(Y,0.f)*vmax(Y,0.f)+vmax(Z,0.f)*vmax(Z,0.f))+vmin(vmax(X,vmax(Y,Z)),0.f)-.09f;id=L_?F(301):F(300);vf nu=elip(q-v3(0,-.30f,-.255f),.17f,.24f,.10f);id=nu<d?F(302):id;d=vmin(d,nu);
    const float m=.062f;vf mx_=vround(p.x/m)*m,mz=vround(p.z/m)*m;vf dz=vmax(-p.z-.30f,p.z-3.6f);V3 c=v3(p.x-mx_,vmax(vabs(q.y-1.06f)-.13f,0.f),p.z-mz);vf mv=vmax(len(c)-.021f,dz);id=mv<d?F(303):id;d=vmin(d,mv);return d*.80f;}
  vf vaso(V3 p,vf&id)const{V3 q=v3(p.x,dobla(p)+1.88f,p.z-.12f);vf r=vsqrt(q.y*q.y+q.z*q.z);vf d=vmax(vabs(r-.72f)-.055f,-q.z-.12f);id=F(304);for(int i=0;i<1;i++){vf x=p.x-flu;const float P=.80f;vf k=vround(x/P);vi h=hashi(toi(k)*5+3,toi(k)*11+7);vf a=h2f(h),b=h2f(h*5+1);V3 g=v3(x-k*P,q.y-(a-.5f)*.55f,q.z-(b-.5f)*.35f-.05f);float w=.6f;(void)w;vf c=vcos(a*6.f+T*.8f),s=vsin(a*6.f+T*.8f);V3 u=v3(g.x*c-g.y*s,g.y*c+g.x*s,g.z);vf rr=vsqrt(u.x*u.x+u.z*u.z);vf es=.085f-.045f*vexp(-rr*rr*55.f);vf X=vmax(rr-.20f,0.f);vf gl=vsqrt(X*X+u.y*u.y)-es;vi m=gl<d;id=m?F(305):id;d=vmin(d,gl*.75f);}return d;}
  vf dd(V3 p,vf&id)const{vf d=cel(p,id),i2;vf w=vaso(p,i2);id=w<d?i2:id;d=vmin(d,w);for(auto&x:b)cual(d,id,len(p-v(x.p))-x.r,x.c);return h.p.empty()?d:h.dist(p,d,id,0);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p)-noise3(p*16.f)*.006f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matP(id,n,rd);vf nv=sat(-dot(n,rd));auto P=[&](int k,V3 a,V3 c,float em,float ss_){Mat w=mate(a*(.75f+.5f*noise3(p*5.f)),.40f,.05f,ss_);w.emi=bor(nv,2.f)*em;w.ce=c;m=elige(vabs(id-(float)k)<.4f,w,m);};
    P(300,rgb(.66f,.21f,.20f),rgb(1.f,.45f,.38f),.4f,.5f);P(301,rgb(.86f,.50f,.12f),rgb(1.f,.75f,.3f),.6f,.5f);P(302,rgb(.20f,.055f,.26f),rgb(.7f,.3f,.8f),.4f,.3f);P(303,rgb(.82f,.38f,.32f),rgb(1.f,.6f,.5f),.35f,.5f);P(304,rgb(.42f,.055f,.075f),rgb(1.f,.25f,.25f),.4f,.4f);P(305,rgb(.62f,.022f,.020f),rgb(1.f,.2f,.15f),.35f,.4f);P(306,rgb(.60f,.44f,.20f),rgb(.9f,.7f,.4f),.2f,.4f);P(307,rgb(.20f,.36f,.075f),rgb(.5f,.8f,.3f),.2f,.4f);P(308,rgb(.66f,.13f,.06f),rgb(1.f,.4f,.3f),.2f,.4f);return m;}
};
// ---- páncreas (cabeza a la izquierda del cuadro, dentro de la curva del duodeno; cola hacia arriba a la derecha) con su arteria
struct Pan:MolBase{std::vector<Inte::Bo> b;float pul=0;f3 art(float u)const{return bez({-3.4f,-3.3f,-1.0f},{-1.9f,.4f,-1.45f},{.3f,.5f,-1.35f},{3.7f,1.75f,-.75f},u);}
  Pan(){A=rgb(.030f,.008f,.012f);Bf=rgb(.17f,.045f,.050f);luz.c={2.9f,2.6f,2.3f};luz.suelo={.20f,.08f,.07f};lejos=26;pasos=130;eps=.014f;luz.niebla=.030f;luz.lsom=3.5f;}
  vf pan(V3 p)const{vf d=cono(p,{-1.75f,-.75f,0},{-1.0f,.05f,-.05f},.98f,.72f);d=smin(d,cono(p,{-1.0f,.05f,-.05f},{.7f,.45f,0},.70f,.60f),.35f);d=smin(d,cono(p,{.7f,.45f,0},{2.9f,1.35f,.25f},.60f,.36f),.35f);d=smin(d,cono(p,{-1.75f,-1.1f,.1f},{-.9f,-1.55f,.2f},.50f,.28f),.3f);return d;}
  vf duo(V3 p)const{f3 K[]={{-1.1f,1.55f,.25f},{-2.6f,1.25f,.2f},{-3.15f,-.4f,.15f},{-2.75f,-2.1f,.15f},{-1.2f,-2.65f,.2f},{.9f,-2.45f,.35f}};vf d=F(9);for(int i=0;i<5;i++)d=smin(d,cap(p,K[i],K[i+1],.56f),.35f);return d;}
  vf dd(V3 p,vf&id)const{vf d=pan(p);id=F(310);if(any(d<.35f)){Ce c=celdas(p*2.7f+v3(20.f,20.f,20.f));d=d<.35f?d-(.5f-c.d)*.17f*(1.f+pul):d;}d=d*.72f;vf u=duo(p);u=u-.030f*vsin((p.x+p.y*1.3f)*7.f);cual(d,id,u*.8f,311);vf a=F(9);f3 q=art(0);for(int i=1;i<=9;i++){f3 r=art(i/9.f);a=smin(a,cap(p,q,r,.115f),.05f);q=r;}cual(d,id,a,312);for(auto&x:b)cual(d,id,len(p-v(x.p))-x.r,x.c);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p)-gran(p*9.f)*.012f;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matP(id,n,rd);vf nv=sat(-dot(n,rd));auto P=[&](int k,V3 a,V3 c,float em){Mat w=mate(a*(.70f+.6f*noise3(p*4.f)),.33f,.05f,.5f);w.emi=bor(nv,2.f)*em;w.ce=c;m=elige(vabs(id-(float)k)<.4f,w,m);};P(310,rgb(.80f,.47f,.24f),rgb(1.f,.7f,.4f),.35f+pul*2.5f);P(311,rgb(.62f,.20f,.17f),rgb(1.f,.4f,.35f),.3f);P(312,rgb(.60f,.020f,.022f),rgb(1.f,.25f,.2f),.45f);return m;}
};
