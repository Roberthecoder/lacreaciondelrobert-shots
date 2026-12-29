#pragma once
#include "bol1.h"
// ================= CAMPO DE ALGODÓN: cápsula abierta, surco con agua que se pone verde (ref. fotos de Gossypium hirsutum)
struct Algodon:Base{ float verde=0,ag=0;
  Algodon(){luz.L={-.50f,.62f,-.42f};luz.c={3.4f,2.95f,2.25f};luz.cielo={.36f,.46f,.58f};luz.suelo={.17f,.12f,.07f};luz.cL={.6f,.4f,.7f};luz.contra={.9f,.75f,.5f};luz.lsom=3.2f;luz.pen=7;luz.grosor=.20f;cerca=.3f;lejos=90;eps=.003f;paso=.72f;pasos=190;psom=40;luz.niebla=.013f;}
  // cápsula: cinco copos de fibra sobre brácteas secas abiertas en estrella. Centro en el origen, radio ~1
  static vf copo(V3 q,vf&k){k=F(0);vf a=vatan2(q.z,q.x);float s=6.2831853f/5;vf i=vround(a/s);vf aa=a-i*s;vf r=vsqrt(q.x*q.x+q.z*q.z);V3 l=v3(r*vcos(aa),q.y,r*vsin(aa));
    vf fl=(noise3(q*2.6f)-.5f)*.26f+(noise3(q*6.3f)-.5f)*.12f;vf d=smin(elip(l-v3(.40f,.10f,0),.50f,.60f,.42f),len(q-v3(0,.25f,0))-.42f,.10f)+fl;d=d*.75f;
    V3 h=l-v3(.52f,-.42f,0);vf br=vmax(elip(rz(h,-.42f),.40f,.055f,.22f),-(q.y+1.1f));vf cz=cono(q,{0,-.50f,0},{0,-.78f,0},.24f,.13f);br=smin(br,cz,.06f);k=br<d?F(1):k;return vmin(d,br*.8f);}
  static vf hoja(V3 q){vf r=vsqrt(q.x*q.x+q.z*q.z),a=vatan2(q.x,q.z);vf b=vabs(a),pu=vexp(-b*b*7.f),lt=vexp(-(b-1.12f)*(b-1.12f)*8.f);vf lo=.50f+.72f*pu+.50f*lt-.22f*sst(2.6f,3.14f,b);vf y=q.y+.16f*r*r-.05f*vsin(a*3.f)*r-.03f*vcos(q.x*5.f);return vmax(vabs(y)-.018f,(r-lo*1.12f)*.6f)*.75f;}
  static V3 sup(V3 p,vf&s){s=p.x-.35f*vsin(p.z*.12f);return p;}
  vf suelo(V3 p)const{vf s;sup(p,s);const float C=5.2f;vf x=s-vround(s*(1/C))*C;vf lo=.55f*vcos(x*(6.2831853f/C));return p.y+lo-(fbm(p.x*1.3f,p.z*1.3f,4)-.45f)*.34f;}
  vf planta(V3 p,vf&k,float pad=0)const{const float C=5.2f,D=2.1f;vf s;sup(p,s);vf ix=vround(s*(1/C)-.5f)+.5f;vf iz=vround(p.z*(1/D));vi h=hashi(toi(ix*2.f)+9,toi(iz)+31);vf a=h2f(h),b=h2f(h*5+3);V3 q=v3(s-ix*C-(a-.5f)*.3f,p.y-2.0f-.35f*b,p.z-iz*D-(b-.5f)*.2f);k=F(2);vf fo=elip(q,1.05f+pad,1.75f,.98f)*.75f;vf z0=vmax(D*.5f-vabs(p.z-iz*D),0.f)+.14f;vf lim=(iz<1.5f)&(ix>0.f)&(ix<1.f)?F(1):F(0);
    if(!any(fo<.7f))return SOM?vmax(fo-.3f,.6f):vmin(vmax(fo-.3f,.2f),vmax(z0,fo-.3f));if(SOM)z0=F(9);
    vf ho=(noise3(q*2.5f+v3(a*20.f,0.f*a,b*9.f))-.5f)*.75f+(noise3(q*6.1f)-.5f)*.34f;vf d=(fo+ho)*.52f;
    // copos blancos repartidos en la mata
    V3 g=q*(1/.72f);V3 cc=v3(vround(g.x),vround(g.y),vround(g.z));vi hh=hashi(toi(cc.x)*7+toi(cc.y)*13+toi(iz)*5,toi(cc.z)*3+toi(ix*2.f));vf ju=h2f(hh);V3 l=(g-cc)*.72f-v3((h2f(hh*3)-.5f)*.18f,(h2f(hh*5)-.5f)*.18f,F(0));vf co=len(l)-.19f-(noise3(l*13.f)-.5f)*.12f;vf en=elip(cc*.72f,1.10f,1.80f,1.02f);vi hay=(ju>.40f)&(vabs(en)<.33f);co=hay?co*.7f:vmax(F(SOM?.8f:.16f),fo-.35f);k=co<d?F(3):k;d=vmin(d,co);d=lim>.5f?F(3):d;return vmin(d,vmax(z0,fo-.3f));}
  static f3 HC(){return {1.35f,3.05f,-3.6f};}
  __attribute__((noinline)) vf heroe(V3 p,vf&k,V3&lo)const{vf d=F(9);k=F(4);lo=p;static const f3 c[2]={{1.35f,3.05f,-3.6f},{2.95f,1.35f,-1.9f}};static const float r[2]={1.f,.82f};for(int i=0;i<2;i++){V3 q=rz(rx(p-v(c[i]),i?.25f:-.30f),i?-.2f:.16f)*(1/r[i]);q=ry(q,.25f);vf bo=len(q)-1.5f;if(!any(bo<.2f)){d=vmin(d,lej(bo,.18f)*r[i]);continue;}vf j;vf x=copo(q,j)*r[i];vi m=x<d;k=m?j*1.f+4.f:k;lo=sel(m,q,lo);d=vmin(d,x);}
    vf ta=vmin(vmin(cono(p,{2.0f,-.4f,-2.7f},{1.95f,2.3f,-3.0f},.13f,.09f),cono(p,{1.95f,2.0f,-3.0f},{1.42f,2.36f,-3.45f},.075f,.06f)),vmin(cono(p,{1.97f,.7f,-2.9f},{2.88f,.75f,-1.95f},.07f,.055f),cono(p,{1.95f,2.3f,-3.0f},{2.3f,3.7f,-2.6f},.08f,.04f)));k=ta<d?F(6):k;d=vmin(d,ta*.9f);
    static const f3 h[4]={{1.35f,1.35f,-3.5f},{2.75f,3.35f,-2.9f},{2.35f,4.15f,-2.3f},{2.95f,.95f,-3.3f}};static const float gi[4]={2.0f,-1.3f,-.4f,2.5f};for(int i=0;i<4;i++){V3 q=ry(p-v(h[i]),gi[i]);q=rx(q,-.45f-.1f*i);vf x=hoja(q);vi m=x<d;k=m?F(7):k;lo=sel(m,q,lo);d=vmin(d,x);vf pe=cono(p,{1.95f,h[i].y+.25f,-2.95f},h[i],.035f,.03f);k=pe<d?F(6):k;d=vmin(d,pe);}return d;}
  vf dd(V3 p,vf&id,V3&lo)const{lo=p;vf d=suelo(p)*.75f;id=F(0);vf a=p.y+.30f-ag;id=a<d?F(1):id;d=vmin(d,a);vf k;vf x=planta(p,k);id=x<d?k:id;d=vmin(d,x);vf bo=len(p-v3(1.8f,2.4f,-3.f))-3.1f;if(any(bo<.3f)){V3 l;x=heroe(p,k,l);vi m=x<d;id=m?k:id;lo=sel(m,l,lo);d=vmin(d,x);}else d=vmin(d,lej(bo,.25f));return d;}
  vf d(V3 p)const{vf i;V3 l;return dd(p,i,l);}
  vf ds(V3 p)const{SOM=true;vf i;V3 l;vf x=dd(p,i,l);return x;} /* SOM se apaga en reflejo() */
  vf df(V3 p)const{vf i;V3 l;vf x=dd(p,i,l);vf ol=(noise(p.x*3.4f,p.z*2.2f-T*2.6f)+noise(p.x*6.1f+T*.5f,p.z*4.7f-T*3.4f)*.5f)*.035f*(1.f-verde*.6f);return x-((i>.5f)&(i<1.5f)?ol:(i<.5f?noise3(p*9.f)*.05f:((i>3.5f)&(i<4.5f)?(noise3(l*v3(23.f,23.f,23.f))*.5f+noise3(l*51.f)*.3f)*.035f:F(0))));}
  Mat mat(V3 p,V3 n,V3 rd)const{SOM=true;vf id;V3 l;dd(p,id,l);vf nv=sat(-dot(n,rd));vf f=fbm(p.x*2.1f,p.z*2.1f,4);vf mo=sst(.55f,.0f,p.y+.30f-ag);V3 s=mix(rgb(.15f,.085f,.045f),rgb(.36f,.23f,.13f),f)*(1.f-.55f*mo);Mat m=mate(s,.88f,.03f);
    vf al=sat(verde*1.5f-1.f+fbm(p.x*1.1f+3.f,p.z*.8f-T*.05f,4)*1.35f);V3 ca=mix(rgb(.060f,.070f,.058f),mix(rgb(.075f,.125f,.018f),rgb(.155f,.225f,.035f),noise(p.x*4.f,p.z*4.f)*.5f+noise(p.x*15.f,p.z*15.f)*.5f),sst(.10f,.42f,al));Mat A=mate(ca,.06f,.07f);A.rug=mix(F(.06f),F(.55f),sst(.15f,.45f,al));m=elige((id>.5f)&(id<1.5f),A,m);
    vf nn=noise3(p*5.f);V3 cv=mix(rgb(.045f,.10f,.018f),rgb(.15f,.22f,.05f),nn);cv=mixc(cv,rgb(.24f,.15f,.05f),sst(.62f,.8f,noise3(p*2.3f+v3(5.f,1.f,2.f)))*.6f);Mat V=mate(cv,.75f,.03f,.3f);m=elige((id>1.5f)&(id<2.5f),V,m);
    V3 bl=rgb(.86f,.83f,.76f)*(.80f+.25f*noise3(l*17.f));Mat W=mate(bl,.95f,.02f,.55f);W.emi=borde(nv,2.4f)*.30f;W.ce=rgb(1.f,.93f,.80f);m=elige(((id>2.5f)&(id<3.5f))|((id>3.5f)&(id<4.5f)),W,m);
    V3 pa=mix(rgb(.16f,.080f,.035f),rgb(.36f,.21f,.10f),noise3(l*8.f));m=elige((id>4.5f)&(id<5.5f),mate(pa,.75f,.03f),m);m=elige((id>5.5f)&(id<6.5f),mate(mix(rgb(.20f,.060f,.035f),rgb(.17f,.17f,.055f),nn),.6f,.04f),m);
    vf a=vatan2(l.x,l.z),r=vsqrt(l.x*l.x+l.z*l.z);vf ve=vmin(vabs(vsin(a)),vmin(vabs(vsin(a-1.05f)),vabs(vsin(a+1.05f))))*r;vf ra=vabs(fract(r*4.f-vabs(vsin(a*1.5f))*1.4f)-.5f);V3 ho=mix(rgb(.060f,.16f,.026f),rgb(.12f,.25f,.045f),noise3(l*6.f));ho=mixc(ho,rgb(.36f,.42f,.17f),vmax(sst(.035f,.012f,ve),sst(.06f,.02f,ra)*.0f));Mat H=mate(ho,.45f,.05f,.65f);return elige(id>6.5f,H,m);}
  V3 cielo(V3 r)const{vf k=sst(-.03f,.55f,r.y);vf n=fbm(r.x*2.f/(vabs(r.y)+.3f)+2.f,r.z*2.f/(vabs(r.y)+.3f),4);return mix(mix(rgb(.92f,.78f,.58f),rgb(.22f,.42f,.68f),k),rgb(1.f,.95f,.88f),sst(.48f,.75f,n)*.6f);}
  V3 fondo(V3 r)const{return cielo(r);} V3 reflejo(V3 r)const{SOM=false;return sel(r.y>.05f,cielo(r)*.9f,rgb(.10f,.12f,.06f));}
};
static void pelusa(Buf&B,const Cam&c,f3 o,float R,int n,float t){for(int i=0;i<n;i++){f3 u=dirAz(i,3);if(u.y<.05f)continue;f3 p=o+f3{u.x*R*.86f,u.y*R*.66f+.12f*R,u.z*R*.86f};hebra(B,c,p,u+dirAz(i,8)*.8f,R*(.16f+.16f*azar(i,5)),.0036f*R,f3{1.25f,1.18f,1.02f},.45f,i,t*.5f,.985f,.22f,8);}}
static void esc_algodon(Buf&B,float t,Cam&c){Algodon e;e.ag=.30f*ss(14.4f,16.4f,t);e.verde=ss(16.6f,18.3f,t);float k=ss(12.7f,15.3f,t),q=ss(15.0f,17.2f,t);f3 C=mx(mx(f3{.75f,3.35f,-7.1f},f3{.35f,3.6f,-8.4f},k),f3{-.25f,3.3f,-10.2f},q),A=mx(mx(f3{1.30f,2.95f,-3.6f},f3{1.15f,2.75f,-3.6f},k),f3{.15f,.55f,-3.6f},q);c=mira(C,A,42,0,mx(.0085f,.0030f,q));c.foco=mx(c.foco,5.8f,q);traza(B,e,c);pelusa(B,c,Algodon::HC(),1.f,900,t);dof(B,c);}
// ================= CAPA DE OZONO: franja delgada sobre la Tierra; donde se adelgaza pasa el ultravioleta
struct Ozono:Base{ float dan=0,giro=0;static constexpr float R=30.f;struct M{f3 c;float a,b,r;int n;};M m[16];int nm=0;
  Ozono(){luz.L={-.45f,.75f,-.30f};luz.c={3.2f,3.1f,2.9f};luz.cielo={.12f,.18f,.30f};luz.suelo={.05f,.08f,.14f};luz.cL={.7f,.5f,.6f};luz.contra={.35f,.55f,1.0f};luz.lsom=1.8f;luz.pen=8;luz.grosor=.2f;cerca=.4f;lejos=140;eps=.004f;paso=.9f;pasos=130;psom=24;}
  static f3 O(){return {0,-R-1.2f,9.f};}
  vf mol(V3 p,vf&id)const{vf d=F(9);id=F(1);for(int i=0;i<nm;i++){V3 q=p-v(m[i].c);vf bo=len(q)-.62f*m[i].r;if(!any(bo<.2f)){d=vmin(d,lej(bo,.18f));continue;}q=rz(ry(q,m[i].a),m[i].b)*(1/m[i].r);float se=1.0f;vf x=smin(len(q)-.26f,len(q-v3(-.36f,-.20f,0))-.25f,.05f);if(m[i].n==3)x=smin(x,len(q-v3(.36f*se,-.20f,0))-.25f,.05f);d=vmin(d,x*m[i].r);}return d;}
  vf dd(V3 p,vf&id)const{vf t=len(p-v(O()))-R;vf i;vf x=mol(p,i);id=x<t?F(1):F(0);return vmin(t,x);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);V3 u=(p-v(O()))*(1/R);u=rz(u,giro);vf a=u.x*7.f,b=(u.z+.0f)*7.f;vf co=fbm(a*.9f+4.f,b*.9f+2.f,5);V3 c=mix(rgb(.008f,.035f,.085f),rgb(.015f,.075f,.13f),fbm(a*3.f,b*3.f,3));c=mixc(c,mix(rgb(.070f,.11f,.035f),rgb(.26f,.20f,.11f),fbm(a*5.f,b*5.f,4)),sst(.50f,.525f,co));vf nu=fbm(a*2.3f+T*.03f+3.f*fbm(a*1.3f,b*1.3f,3),b*3.1f,5);c=mixc(c,rgb(.80f,.83f,.86f),sst(.47f,.70f,nu)*.92f);vf nv=sat(-dot(n,rd));c=mixc(c,rgb(.16f,.36f,.62f),borde(nv,3.2f)*.85f);Mat E=mate(c,.8f,.03f);E.emi=borde(nv,4.f)*.5f;E.ce=rgb(.10f,.30f,.65f);
    Mat M=mate(rgb(.62f,.055f,.045f),.28f,.06f,.2f);M.emi=borde(nv,2.5f)*.55f;M.ce=rgb(.45f,.35f,.95f);return elige(id>.5f,M,E);}
  static vf hueco(vf x,float dan){return 1.f-dan*.93f*vexp(-(x-.02f)*(x-.02f)*300.f);}
  V3 fondo(V3 r)const{V3 oc=v(C0-O());vf b=dot(oc,r);V3 cl=oc-r*b;vf h=vsqrt(dot(cl,cl))-R;vf ad=b<0.f?F(1):F(0);V3 pc=cl*(1/(R+1));vf x=pc.x;V3 c=rgb(.0015f,.0025f,.007f);vi hh=hashi(toi(r.x*420.f),toi(r.y*420.f));c=c+rgb(.7f,.75f,.9f)*((h2f(hh)>.9965f?F(1):F(0))*h2f(hh*7)*sst(2.f,5.f,h));
    c=c+rgb(.14f,.36f,.75f)*(vexp(-vmax(h,0.f)*1.9f)*.85f*ad);vf g=hueco(x,dan);vf fr=vexp(-(h-1.55f)*(h-1.55f)*6.f)*(.75f+.5f*noise(x*46.f+T*.2f,h*3.f+T*.1f));c=c+rgb(.36f,.42f,1.35f)*(fr*g*1.15f*ad);return c;}
  V3 reflejo(V3 r)const{return mix(rgb(.05f,.10f,.22f),rgb(.25f,.35f,.75f),sst(-.2f,.6f,r.y));}
  f3 C0;
};
static void esc_ozono(Buf&B,float t,Cam&c){Ozono e;float k=ss(27.3f,30.9f,t);e.dan=ss(27.9f,29.8f,t);e.giro=-.02f*(t-27);f3 C=mx(f3{.4f,.9f,-7.0f},f3{0,1.6f,-3.6f},k),A={0,1.05f,9.f};c=mira(C,A,44,0,.0010f);c.foco=11;e.C0=C;
  e.nm=11;for(int i=0;i<11;i++){float s=i<6?-1:1;float x=(i%6-2.5f)*1.0f+(i<6?0.f:.45f),y=(i<6?1.75f:.75f)+.55f*azar(i,2);bool cen=std::fabs(x)<1.0f&&true;float r=.50f+.16f*azar(i,4);f3 p={x+.35f*(azar(i,5)-.5f)+.10f*std::sin(t*.9f+i),y+(i<6?.0f:-.55f)+.07f*std::sin(t*1.3f+i*2),4.2f+2.5f*azar(i,6)};int n=3;if(cen){float q=ss(28.0f+.22f*(i%4),28.5f+.22f*(i%4),t);r*=1-q;}(void)s;e.m[i]={p,t*.5f+i*1.3f,t*.35f+i*2.1f,std::max(.01f,r),n};}
  {int j=0;for(int i=0;i<11;i++)if(e.m[i].r>.03f)e.m[j++]=e.m[i];e.nm=j;}
  traza(B,e,c);
  // ultravioleta: rebota en la capa sana; por la parte delgada llega al suelo
  for(int i=0;i<13;i++){float x=(i-6)*.95f;bool ce=std::fabs(x)<1.6f;float g=ce?ss(.0f,1.f,e.dan):0;float ca=std::sqrt(std::max(0.f,900.f-x*x*1.f))-31.2f;float yc=ca+1.9f,yf=mx(yc,ca+.0f,g);f3 a={x-1.6f,9.5f,9.f};std::vector<f3> p;f3 b={x+.0f*(1-g),yf,9.f};for(int s=0;s<=120;s++){float q=s/120.f;f3 w=mx(a,b,q);w.x+=.13f*std::sin(q*46-t*9+i);p.push_back(w);}linea3(B,c,p,.030f,.030f,f3{.75f,.30f,1.7f},.55f*ss(27.4f,28.1f,t),true);
    float sx,sy,z;if(proy(c,b,sx,sy,z))mancha(B,sx,sy,(10+16*g)*U(),f3{.45f,.18f,.95f}*(ss(27.6f,28.2f,t)*(.35f+.75f*g)),z*.9f);}
  dof(B,c);}
// ================= LONDRES: pretil de piedra junto al río; 131 tickets
struct Londres:Base{ Rej g;BP b;f3 ct{-1.8f,0,3.2f};
  Londres(){luz.L={-.50f,.72f,-.40f};luz.c={1.95f,1.85f,1.7f};luz.cielo={.36f,.42f,.48f};luz.suelo={.16f,.15f,.14f};luz.cL={.6f,.4f,.7f};luz.contra={.4f,.42f,.45f};luz.lsom=8.f;luz.pen=6;luz.grosor=.15f;cerca=.5f;lejos=420;eps=.006f;paso=.80f;pasos=210;psom=36;luz.niebla=.0030f;}
  static f3 BB(){return {24.f,-15.f,215.f};}
  static vf torreR(V3 p,vf&k){V3 q=p-v(BB());k=F(4);const float w=6.6f;vf ax=vabs(q.x),az=vabs(q.z);vf mx1=vmax(ax,az);vf fu=vmax(mx1-w,q.y-62.f);fu=fu-.30f*sst(.30f,.42f,vabs(fract(q.x*.38f)-.5f))*sst(.30f,.42f,vabs(fract(q.y*.10f)-.5f))*0.f;vf re=vmax(mx1-w-1.1f,vabs(q.y-69.5f)-7.8f);vf co=vmax(mx1-w-1.7f,vabs(q.y-61.3f)-.7f);co=vmin(co,vmax(mx1-w-1.7f,vabs(q.y-77.8f)-.7f));vf d=vmin(vmin(fu,re),co);
    vf es=cilZ(v3(q.x,q.y-69.5f,q.z+w+1.0f),5.4f,.5f,.1f);k=es<d?F(5):k;d=vmin(d,es);
    vf t1=vmax(vmax((mx1-(w+.9f)+(q.y-78.5f)*.52f)*.88f,78.5f-q.y),q.y-85.f);vf li=vmax(mx1-3.5f,vabs(q.y-88.f)-3.6f);vf t2=vmax((mx1-4.0f+(q.y-91.5f)*.25f)*.97f,91.3f-q.y);vf te=vmin(t1,t2);k=te<d?F(6):k;d=vmin(d,te);k=li<d?F(7):k;d=vmin(d,li);
    // palacio bajo, detrás y a la izquierda
    vf pa=caja(q-v3(-44.f,14.f,14.f),40.f,16.f,8.f,.1f);vf pi=q.x-vround(q.x*(1/9.f))*9.f;vf ag=vmax(vmax(vabs(pi),vabs(q.z-7.f))-1.1f+vmax(q.y-32.f,0.f)*.22f,vmax(q.x+5.f,-q.x-84.f));pa=vmin(pa,ag*.9f);k=pa<d?F(4):k;d=vmin(d,pa);vf rb=caja(q-v3(-10.f,-1.f,4.f),160.f,4.f,18.f,.2f);k=rb<d?F(6):k;return vmin(d,rb);}
  __attribute__((noinline)) vf dd(V3 p,vf&id,V3&lo)const{lo=p;vf d=caja(p-v3(0,-1.2f,-9.f),60.f,1.2f,17.f,.16f);id=F(0);vf ag=p.y+17.f;id=ag<d?F(1):id;d=vmin(d,ag);vf k;vf x=torreR(p,k)*.9f;id=x<d?k:id;d=vmin(d,x);
    vf bo=len(p-v(ct)-v3(0,3.f,0))-3.75f;if(any(bo<.3f)){V3 q=ry(p-v(ct),.12f);Bol t=tote(q,b);t.d=t.d*.66f;vi m=t.d<d;id=m?t.k+2.f:id;lo=sel(m,q,lo);d=vmin(d,t.d);}else d=vmin(d,lej(bo,.25f));
    V3 l;x=rejd(p,g,l);vi m=x<d;id=m?F(8):id;lo=sel(m,l,lo);return vmin(d,x);}
  vf d(V3 p)const{vf i;V3 l;return dd(p,i,l);} vf ds(V3 p)const{SOM=true;vf i;V3 l;vf x=dd(p,i,l);return x;} /* SOM se apaga en reflejo() */ vf df(V3 p)const{vf i;V3 l;vf x=dd(p,i,l);return x-(i<.5f?noise(p.x*11.f,p.z*11.f)*.012f+fbm(p.x*2.f,p.z*2.f,3)*.03f-.05f*sst(.05f,.01f,vabs(p.x-vround(p.x*(1/13.f)+.5f)*13.f+6.5f)):(i<1.5f?(noise(p.x*.35f+T,p.z*.12f)+noise(p.x*.8f,p.z*.3f-T)*.5f)*.5f:F(0)));}
  Mat mat(V3 p,V3 n,V3 rd)const{SOM=true;vf id;V3 l;dd(p,id,l);vf nv=sat(-dot(n,rd));V3 q=p-v(BB());V3 s=mix(rgb(.13f,.12f,.105f),rgb(.27f,.25f,.22f),fbm(p.x*1.1f,p.z*1.1f,4));s=s*(.72f+.5f*noise(p.x*17.f,p.z*17.f));s=mixc(s,rgb(.15f,.17f,.075f),sst(.56f,.70f,fbm(p.x*.7f+8.f,p.z*.7f,4))*.5f);s=s*(1.f-.55f*sst(.07f,.02f,vabs(p.x-vround(p.x*(1/13.f)+.5f)*13.f+6.5f)));Mat m=mate(s,.8f,.04f);
    m=elige((id>.5f)&(id<1.5f),mate(rgb(.12f,.13f,.11f),.12f,.06f),m);m=elige((id>1.5f)&(id<3.5f),matTote(l,id-2.f,nv),m);
    vf hx=vabs(n.x)>.6f?q.z:q.x;vf co=sst(.18f,.32f,vabs(fract(hx*.30f)-.5f));vf pis=sst(.36f,.44f,vabs(fract(q.y*.105f)-.5f));V3 pi=rgb(.50f,.39f,.23f)*(.55f+.45f*co)*(1.f-.35f*pis)*(.85f+.25f*noise(hx*1.4f,q.y*.5f));m=elige((id>3.5f)&(id<4.5f),mate(pi,.85f,.03f),m);
    vf r=vsqrt(q.x*q.x+(q.y-69.5f)*(q.y-69.5f)),a=vatan2(q.x,q.y-69.5f);V3 es=rgb(.82f,.80f,.70f);es=mixc(es,rgb(.03f,.05f,.12f),sst(3.7f,3.8f,r)*sst(4.8f,4.7f,r)*sst(.30f,.24f,vabs(fract(a*(12/6.2831853f)+.5f)-.5f))+sst(4.9f,5.0f,r));vf mh=sst(.26f,.18f,vabs(vsin(a-1.0f))*r)*(vcos(a-1.0f)>0.f?F(1):F(0))*sst(2.9f,2.8f,r),mm=sst(.20f,.13f,vabs(vsin(a+2.1f))*r)*(vcos(a+2.1f)>0.f?F(1):F(0))*sst(4.5f,4.4f,r);es=mixc(es,rgb(.02f,.03f,.08f),vmax(mh,mm));m=elige((id>4.5f)&(id<5.5f),mate(es,.5f,.04f),m);
    m=elige((id>5.5f)&(id<6.5f),mate(rgb(.13f,.15f,.15f)*(.8f+.4f*co),.6f,.05f),m);m=elige((id>6.5f)&(id<7.5f),mate(rgb(.42f,.32f,.14f)*(.35f+.65f*co),.6f,.05f),m);return elige(id>7.5f,mate(tinta(l.x*(.5f/TX)+.5f,.5f-l.z*(.5f/TZ)),.7f,.04f,.3f),m);}
  V3 fondo(V3 r)const{r.y=vmax(r.y,0.f);vf n=fbm(r.x*2.f/(r.y+.25f)+T*.02f,r.z*1.6f/(r.y+.25f),5);V3 c=mix(rgb(.66f,.68f,.68f),rgb(.34f,.42f,.52f),sst(-.02f,.5f,r.y));return mix(c,rgb(.80f,.79f,.76f),sst(.35f,.68f,n)*.75f);}
  V3 reflejo(V3 r)const{SOM=false;return mix(rgb(.16f,.16f,.15f),rgb(.55f,.58f,.60f),sst(-.1f,.3f,r.y));}
};
static void esc_londres(Buf&B,float t,Cam&c){Londres e;e.g.cols=10;e.g.max=131;e.g.o={0,0,-.3f};e.g.cz=1.50f;e.g.cx=1.05f;e.g.n=lin(31.2f,35.0f,t)*134.5f;e.b.fas=.06f*std::sin(t);float k=ss(31.0f,34.9f,t);f3 C=mx(f3{-.8f,6.2f,-15.f},f3{0,20.2f,-35.8f},k),A=mx(f3{1.6f,8.0f,3.f},f3{.1f,.9f,-4.f},k);c=mira(C,A,50,0,.0009f);traza(B,e,c);dof(B,c);}
