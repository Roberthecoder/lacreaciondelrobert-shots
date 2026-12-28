#pragma once
#include "esc1.h"
// ================= 4. ENZIMA: dentro de la gota ámbar flota la quimosina real (PDB 4AA8). 1 unidad = 20 Å = 2 nm
struct Sopa:Base{ std::vector<Enz> e; float sitio=0;
  Sopa(){luz.L={-.55f,.75f,-.70f};luz.c={2.7f,2.6f,2.4f};luz.cielo={.34f,.30f,.26f};luz.suelo={.16f,.075f,.02f};luz.cL={.6f,.35f,.7f};luz.contra={1.1f,.65f,.28f};luz.lsom=6.5f;luz.pen=6;luz.grosor=.30f;cerca=.4f;lejos=34;eps=.040f;paso=.85f;pasos=150;luz.niebla=.040f;}
  vf dd(V3 p,vf&id)const{vf d=F(6);id=F(0);for(size_t i=0;i<e.size();i++)cual(d,id,enz(p,e[i]),(float)i);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);} vf ds(V3 p)const{return enzS(p,e[0]);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matE(p,n,rd,e[0],sitio);for(size_t i=1;i<e.size();i++)m=elige((id>i-.5f)&(id<i+.5f),matE(p,n,rd,e[i],0),m);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.10f)*(r.y-.10f)*1.5f));return mix(rgb(.030f,.010f,.002f),rgb(.36f,.135f,.018f),sat(c*.95f+n*.4f-.18f));}
  V3 reflejo(V3 r)const{return fondo(r)*1.5f+rgb(.25f,.22f,.18f)*sst(.2f,.8f,r.y);}
};
// ================= 5–6. MICELAS con pelitos de kappa-caseína. 1 unidad = 75 nm (radio de una micela de 150 nm)
struct Mic{f3 c;float R,sem;};
struct Micelas:Base{ std::vector<Mic> m; float h=.15f; bool lejosM=true; float dx=0; f3 toca{0,0,0}; float aprieta=0; float N=17,gr=.013f;
  Micelas(){luz.L={-.50f,.80f,-.70f};luz.c={2.6f,2.55f,2.5f};luz.cielo={.20f,.28f,.42f};luz.suelo={.05f,.06f,.12f};luz.cL={.65f,.30f,.70f};luz.contra={.55f,.75f,1.2f};luz.lsom=2.6f;luz.pen=6;luz.grosor=.18f;cerca=.3f;lejos=40;eps=.0022f;paso=.88f;pasos=190;luz.niebla=.050f;}
  vf dd(V3 p,vf&id,vf&rr)const{vf d=F(4);id=F(0);rr=F(0);for(size_t i=0;i<m.size();i++){V3 q=p-v(m[i].c);float R=m[i].R;vf bo=len(q)-R-h*1.3f;if(!any(bo<.12f)){vi k=bo+.05f<d;id=k?F((float)i*2):id;d=vmin(d,bo+.05f);continue;}vf x=micela(q,R,m[i].sem);vi k=x<d;id=k?F((float)i*2):id;d=vmin(d,x);vf r=len(q);if(h>.01f&&any(r>R*.88f)){f3 u=nrm(toca-m[i].c);float ap=aprieta;float Nl=std::round(N*std::sqrt(R));vf y=pelos(q,R*.95f,h*1.05f,Nl,gr,[&](V3 n,vf){return ap>0?1.f-ap*sst(.80f,.97f,n.x*u.x+n.y*u.y+n.z*u.z):F(1);});k=y<d;id=k?F((float)i*2+1):id;rr=k?sat((r-R*.95f)/h):rr;d=vmin(d,y);}}
    if(lejosM){const float C=3.9f;vi al=p.z>4.2f;if(any(al)){p.x=p.x+dx;vf ix=vround(p.x/C),iy=vround(p.y/C),iz=vmax(vround((p.z-1.5f)/C),1.f);vi H=hashi(toi(ix)*7+toi(iy)*131+5,toi(iz)*17+3);vf a=h2f(H),b=h2f(H*5+1),c=h2f(H*11+7);vf R=.55f+.55f*c;V3 q=v3(p.x-ix*C-(a-.5f)*1.6f,p.y-iy*C-(b-.5f)*1.6f,p.z-1.5f-iz*C-(c-.5f)*1.2f);vf nz=noise3(q*4.f);vf x=(len(q)-R*(.90f+.16f*nz)-vabs(noise3(q*17.f)-.5f)*.24f)*.70f;x=h2f(H*29+3)>.36f?F(1.2f):x;vf e=vmin(vmin(C*.5f-vabs(p.x-ix*C),C*.5f-vabs(p.y-iy*C)),C*.5f-vabs(p.z-1.5f-iz*C));x=vmin(x,vmax(e,0.f)+.35f);x=al?x:4.2f-p.z+.3f;vi k=x<d;id=k?F(100):id;d=vmin(d,x);}else d=vmin(d,4.5f-p.z+vmax(F(0),F(0)));}
    return d;}
  vf d(V3 p)const{vf i,r;return dd(p,i,r);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,r;dd(p,id,r);Mat M=matMic(p,p,n,rd);Mat P=matPelo(r,n,rd);vf im=id*.5f;vi pe=(vabs(im-vfloor(im)-.5f)<.1f)&(id<99.f);Mat o=elige(pe,P,M);Mat Z=mate(mix(cKAP()*.55f,rgb(.60f,.28f,.10f),noise3(p*5.f)),.7f,.03f,.4f);vf nv=sat(-dot(n,rd));Z.emi=bor(nv,1.8f)*.30f;Z.ce=rgb(1.f,.50f,.22f);return elige(id>99.f,Z,o);}
  V3 fondo(V3 r)const{return suero(r);} V3 reflejo(V3 r)const{return suero(r)*2.f+rgb(.2f,.25f,.3f)*sst(.2f,.8f,r.y);}
};
// ================= 7. EL CORTE: una kappa-caseína como collar; 64 cuentas (106 a 169) quedan fuera. 1 unidad = 2 nm; cuentas cada 0.36 nm, como en la proteína
struct Corte:Base{ Enz e; float corte=0,brilla5=0,brilla6=0,sitio=0; std::vector<f3> c; float dia=0; // c[0]=cuenta 97 … c[72]=169
  static constexpr int A0=97,NB=73,I6=9; float rb=.108f;
  Corte(){luz.L={-.55f,.75f,-.65f};luz.c={2.7f,2.6f,2.5f};luz.cielo={.22f,.30f,.42f};luz.suelo={.10f,.08f,.10f};luz.cL={.65f,.30f,.70f};luz.contra={.50f,.75f,1.15f};luz.lsom=6.5f;luz.pen=6;luz.grosor=.25f;cerca=.4f;lejos=40;eps=.026f;paso=.85f;pasos=170;luz.niebla=.035f;}
  static f3 cam(float s,float sem){ // camino del collar: recto por la hendidura, luego ondulado. s en unidades de largo
    float y=s;float w=ss(2.6f,4.2f,s);return f3{w*(.75f*std::sin((s-2.6f)*1.25f+sem*.0f)),y-w*(s-2.6f)*.36f,w*(.55f*std::cos((s-2.6f)*1.25f)-.55f)};}
  void arma(float t){c.resize(NB);for(int i=0;i<NB;i++){float s=(i-I6+.5f)*.18f;f3 p=cam(s,0)+f3{0,0,0};float o=std::max(0.f,s-.9f);p=p+f3{.05f*std::sin(t*1.6f+s*1.1f),0,.05f*std::cos(t*1.3f+s*.9f)}*std::min(1.f,o);if(i>=I6&&corte>0){float k=corte;p=p+f3{.05f*k,.62f*k+.25f*k*k,-.18f*k};}c[i]=p;}}
  static vf piso(V3 p){V3 q=p-v3(0,-13.6f,1.6f);vf n=noise3(p*.85f)*.6f+noise3(p*2.1f)*.3f+noise3(p*4.5f)*.12f;return (len(q)-12.1f-n*.75f)*.85f;}
  vf otros(V3 p)const{vf d=F(9);static const f3 b[7]={{-3.3f,-1.75f,.8f},{3.5f,-1.8f,1.9f},{-1.7f,-1.35f,3.4f},{1.6f,-1.3f,4.4f},{-4.6f,-2.2f,3.4f},{4.9f,-2.3f,4.6f},{-2.6f,-2.0f,-1.7f}};for(int i=0;i<7;i++){V3 q=p-v(b[i]);vf bo=vmax(vsqrt(q.x*q.x+q.z*q.z)-1.25f,q.y-6.8f);if(!any(bo<.4f)){d=vmin(d,bo+.1f);continue;}vf y=q.y;vf w=sst(.3f,1.6f,y);vf ph=y*1.95f+i*1.9f+T*(.5f+.06f*i);vf dx=q.x-w*.62f*vsin(ph),dz=q.z-w*.5f*vcos(ph);vf cu=vabs(fract(y*3.6f)-.5f)*(1/3.6f);vf g=.140f-cu*.50f;vf x=vsqrt(dx*dx+dz*dz)-g;d=vmin(d,vmax(x*.52f,vmax(y-6.4f,-.4f-y)));}return d;}
  vf enzC(V3 p,vf x)const{float v=std::min(1.f,sitio*1.0f);if(v<.02f)return x;vf s=vmax(vabs(p.x-.01f)-.30f*v,vmax(p.z-.42f,vabs(p.y+.10f)-1.75f));return smax(x,-s,.16f);} // ventana: se abre el frente de la hendidura
  vf collar(V3 p,vf&ib)const{vf d=F(9);ib=F(0);for(int g=0;g<NB;g+=8){int m=std::min(NB,g+8);f3 a=(c[g]+c[m-1])*.5f;f3 df=c[g]-a;float r=std::sqrt(dot(df,df))+.55f;vf bo=len(p-v(a))-r;if(!any(bo<.3f)){d=vmin(d,bo+.1f);continue;}for(int i=g;i<m;i++){float k=(i==I6-1)?1+.5f*brilla5:(i==I6)?1+.5f*brilla6:1;vf x=len(p-v(c[i]))-rb*k;vi q=x<d;ib=q?F((float)i):ib;d=vmin(d,x);}}return d;}
  vf dd(V3 p,vf&id,vf&ib)const{vf d=piso(p);id=F(0);cual(d,id,collar(p,ib),1);cual(d,id,otros(p),2);cual(d,id,enzC(p,enz(p,e)),3);return d;}
  vf d(V3 p)const{vf i,b;return dd(p,i,b);} vf df(V3 p)const{return d(p);} vf ds(V3 p)const{vf x=vmin(piso(p),enzC(p,enzS(p,e)));for(int i=0;i<NB;i++)x=vmin(x,len(p-v(c[i]))-rb);return x;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,ib;dd(p,id,ib);vf nv=sat(-dot(n,rd));Mat m=matMic(p,p*.6f,n,rd);Mat P=mate(rgb(.90f,.27f,.07f),.30f,.055f,.6f);P.emi=bor(nv,1.8f)*.6f;P.ce=rgb(1.f,.48f,.18f);vi a=(ib<I6-.5f);P=elige(a,[&]{Mat q=P;q.a=rgb(.88f,.66f,.40f);q.ce=rgb(1.f,.80f,.50f);return q;}(),P);
    Mat Q5=mate(rgb(.86f,.56f,.04f),.22f,.06f,.5f);Q5.emi=F(.30f*brilla5);Q5.ce=rgb(1.1f,.82f,.12f);Mat Q6=mate(rgb(.72f,.74f,.80f),.22f,.06f,.5f);Q6.emi=F(.28f*brilla6);Q6.ce=rgb(.95f,.98f,1.1f);if(brilla5>.01f)P=elige((ib>I6-1.5f)&(ib<I6-.5f),Q5,P);if(brilla6>.01f)P=elige((ib>I6-.5f)&(ib<I6+.5f),Q6,P);
    m=elige((id>.5f)&(id<1.5f),P,m);Mat O=mate(cKAP()*.75f,.5f,.05f,.5f);O.emi=bor(nv,2.f)*.35f;O.ce=rgb(1.f,.45f,.18f);m=elige((id>1.5f)&(id<2.5f),O,m);return elige(id>2.5f,matE(p,n,rd,e,sitio),m);}
  V3 fondo(V3 r)const{return suero(r);} V3 reflejo(V3 r)const{return suero(r)*2.f+rgb(.2f,.25f,.3f)*sst(.2f,.8f,r.y);}
};
// ================= 8a. SIN PELITOS se pegan; el calcio brilla en las uniones. 1 unidad = 75 nm
struct Pegan:Base{ static constexpr int N=9; f3 c[N];float R[N];std::vector<f3> ca;std::vector<float> cb;
  Pegan(){Micelas z;luz=z.luz;luz.niebla=.030f;cerca=.4f;lejos=40;eps=.004f;paso=.88f;pasos=150;}
  vf cu(V3 p,vf&k)const{vf d=F(9);k=F(0);for(int i=0;i<N;i++){vf x=micela(p-v(c[i]),R[i],i*1.7f);k=x<d?F((float)i):k;d=smin(d,x,.10f);}return d;}
  vf dd(V3 p,vf&id)const{vf k;vf d=cu(p,k);id=F(0);for(size_t i=0;i<ca.size();i++)if(cb[i]>.02f)cual(d,id,len(p-v(ca[i]))-.075f*cb[i],1);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matMic(p,p,n,rd);vf g=F(0);for(size_t i=0;i<ca.size();i++){V3 q=p-v(ca[i]);g=g+vexp(-dot(q,q)*14.f)*cb[i];}m.emi=m.emi+g*.55f;m.ce=mix(m.ce,rgb(.75f,1.0f,.55f),sat(g*2.f));Mat C=mate(rgb(.80f,1.f,.55f),.2f,.06f);C.emi=F(1.5f);C.ce=rgb(.80f,1.05f,.50f);return elige(id>.5f,C,m);}
  V3 fondo(V3 r)const{return suero(r);} V3 reflejo(V3 r)const{return suero(r)*2.f+rgb(.2f,.25f,.3f)*sst(.2f,.8f,r.y);}
};
// ================= 8b. LA CUAJADA por dentro: red porosa de micelas pegadas, con glóbulos de grasa (ref. MEB: PMC13512830, fig. 6). 1 unidad = 0.5 µm
struct Red:Base{ float arma=1;
  Red(){luz.L={-.45f,.85f,-.60f};luz.c={2.7f,2.6f,2.45f};luz.cielo={.24f,.30f,.40f};luz.suelo={.05f,.06f,.10f};luz.cL={.6f,.3f,.7f};luz.contra={.03f,.05f,.08f};luz.lsom=2.6f;luz.pen=6;luz.grosor=.14f;cerca=.3f;lejos=26;eps=.004f;paso=.80f;pasos=210;luz.niebla=.150f;pasos=300;}
  struct G{f3 c;float r;}; static const G*gl(){static const G g[6]={{{.95f,.65f,.9f},.95f},{{-1.35f,-1.45f,1.1f},1.15f},{{1.9f,-2.6f,2.2f},1.2f},{{-2.1f,2.4f,4.2f},1.45f},{{3.2f,3.0f,6.0f},1.6f},{{-4.2f,.4f,6.6f},1.7f}};return g;}
  vf hilos(V3 q)const{vf a=noise3(q*.95f+v3(3.3f,8.1f,1.7f))*.8f+noise3(q*2.1f+v3(1,5,2))*.2f-.5f,b=noise3(q*.95f+v3(13.7f,2.2f,9.4f))*.8f+noise3(q*2.1f+v3(7,3,8))*.2f-.5f;vf d=(vsqrt(a*a+b*b)-.115f*arma)*.78f;return smax(d,.0f-q.z,.25f);}
  vf pres(V3 q)const{return vabs(noise3(q*.62f+v3(3.3f,8.1f,1.7f))*.75f+noise3(q*1.35f+v3(1,5,2))*.25f-.5f);}
  vf dd(V3 p,vf&id)const{vf d0=hilos(p);for(int i=0;i<6;i++)d0=vmax(d0,-(len(p-v(gl()[i].c))-gl()[i].r-.02f));vf d=vmax(d0-.30f,.035f);id=F(0);vi ce=d0<.34f;
    if(any(ce)){const float C=.25f;vf bx=vfloor(p.x/C-.5f),by=vfloor(p.y/C-.5f),bz=vfloor(p.z/C-.5f);vf m=F(.075f);for(int k=0;k<8;k++){vf ix=bx+(float)(k&1),iy=by+(float)((k>>1)&1),iz=bz+(float)(k>>2);vi H=hashi(toi(ix)*7+toi(iy)*131+5,toi(iz)*17+3);vf a=h2f(H),b=h2f(H*5+1),c=h2f(H*11+7);V3 ce3=v3((ix+.5f+(a-.5f)*.60f)*C,(iy+.5f+(b-.5f)*.60f)*C,(iz+.5f+(c-.5f)*.60f)*C);vf x=len(p-ce3)-C*(.50f+.16f*h2f(H*23+9));if(!any((x<.075f)&ce))continue;x=hilos(ce3)<.020f?x:F(9);m=smin(m,x,.018f);}d=ce?m*.82f:d;}
    for(int i=0;i<6;i++)cual(d,id,len(p-v(gl()[i].c))-gl()[i].r+.03f,1);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);} vf ds(V3 p)const{vf x=hilos(p)-.02f;for(int i=0;i<6;i++)x=vmin(x,len(p-v(gl()[i].c))-gl()[i].r+.03f);return x;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matMic(p,p*3.f,n,rd);m.emi=m.emi*.15f;vf nv=sat(-dot(n,rd));Mat G=mate(mix(rgb(.85f,.55f,.10f),rgb(.98f,.76f,.26f),noise3(p*3.f)),.16f,.055f,.6f);G.emi=bor(nv,2.f)*.4f;G.ce=rgb(1.f,.80f,.35f);return elige(id>.5f,G,m);}
  V3 fondo(V3 r)const{return suero(r);} V3 reflejo(V3 r)const{return suero(r)*2.f+rgb(.2f,.25f,.3f)*sst(.2f,.8f,r.y);}
};
// ================= 9. BACTERIAS: Escherichia coli, bastón de ~2 µm. 1 unidad = 0.5 µm
struct Bas{f3 a,b;float r,cin;};
struct Anillo{f3 c{0,0,0};float R=2.f,r=.24f;float inc=0,gir=0,az=0;float g0=.62f;f3 gd{0,0,0};float ga=0;int vueltas=26;bool gen=true;float viva=1;}; // plásmido: g0 = medio ancho (rad) del tramo dorado; gd,ga = desplazamiento y giro del tramo antes de entrar
static f3 anP(const Anillo&h,float f){f3 q={h.R*std::cos(f),h.R*std::sin(f),0};q=rot3(q,{0,0,1},h.gir);q=rot3(q,{1,0,0},h.inc);return h.c+rot3(q,{0,1,0},h.az);}
static vf helA(V3 q,const Anillo&h,int cual_,vf&id){vf f=vatan2(q.y,q.x);vf de=f-1.5707963f;de=de-vround(de/6.2831853f)*6.2831853f;vf ro=vsqrt(q.x*q.x+q.y*q.y);vf u=ro-h.R,w=q.z;vf bo=vsqrt(u*u+w*w)-h.r*1.3f;id=F(0);vf lim=cual_?(vabs(de)-h.g0):(h.g0-vabs(de));vf al=lim*h.R;vf ext=vmax(bo,al);if(!any(ext<h.r*.8f))return vmax(ext,h.r*.4f);
  float tw=(float)h.vueltas;vf an=f*tw;vf c=vcos(an),s=vsin(an);vf x=u*c+w*s,z=w*c-u*s;float R=h.r,g=R*.16f;vf d0=vsqrt((x-R)*(x-R)+z*z)-g;float c2=std::cos(2.35f),s2=std::sin(2.35f);vf d1=vsqrt((x-R*c2)*(x-R*c2)+(z-R*s2)*(z-R*s2))-g;vf d=vmin(d0,d1)*.55f;
  float pa=6.2831853f/(h.vueltas*9);vf k=vround(f/pa)*pa;vf ca=vcos(f-k),sa=vsin(f-k);vf uu=ro*ca-h.R,tt=ro*sa;vf a2=k*tw;vf cc=vcos(a2),sc=vsin(a2);vf xx=uu*cc+w*sc,zz=w*cc-uu*sc;f3 A={R,0,0},B={R*c2,0,R*s2};vf ba=cap(v3(xx,tt,zz),A,B,R*.075f)*.8f;id=ba<d?F(1):id;d=vmin(d,ba);return vmax(d,al*.8f);}
static vf anillo(V3 p,const Anillo&h,vf&id){V3 q=p-v(h.c);vf bo=len(q)-h.R-h.r*1.6f-std::sqrt(dot(h.gd,h.gd));if(!any(bo<h.r)){id=F(0);return bo+h.r*.3f;}auto L=[&](V3 s){if(h.az!=0)s=ry(s,-h.az);if(h.inc!=0)s=rx(s,-h.inc);if(h.gir!=0)s=rz(s,-h.gir);return s;};q=L(q);vf a,b;vf d=helA(q,h,0,a);id=a;if(h.gen){V3 g=q-v(h.gd)-v3(0,h.R,0);if(h.ga!=0)g=rz(g,-h.ga);g=g+v3(0,h.R,0);vf e=helA(g,h,1,b);id=e<d?b+2.f:id;d=vmin(d,e);}return d;}
static Mat matAn(vf id,V3 n,V3 rd){vf nv=sat(-dot(n,rd));vf b=bor(nv,2.f);vi g=id>1.5f;V3 c=sel(g,sel(id>2.5f,rgb(.98f,.78f,.34f),cGEN()),sel(id>.5f,rgb(.42f,.52f,.62f),rgb(.30f,.42f,.62f)));Mat m=mate(c,.28f,.06f,.35f);m.emi=(g?F(.55f):F(.22f))+b*.8f;m.ce=c;return m;}
struct Bact:Base{ std::vector<Bas> b; int heroe=-1; float ver=0; bool ani=false; Anillo an; std::vector<f3> mo; std::vector<float> ms; f3 gru{0,0,0}; float gt=0; float vivo=0; bool campo=true;
  Bact(){luz.L={-.50f,.80f,-.65f};luz.c={2.6f,2.5f,2.5f};luz.cielo={.26f,.28f,.40f};luz.suelo={.09f,.05f,.10f};luz.cL={.65f,.35f,.70f};luz.contra={.85f,.65f,1.0f};luz.lsom=3.f;luz.pen=6;luz.grosor=.45f;cerca=.4f;lejos=46;eps=.005f;paso=.86f;pasos=170;luz.niebla=.032f;hayVidrio=true;}
  static V3 ejeB(V3 q,const Bas&s){f3 d=nrm(s.b-s.a);return v3(q.x*d.x+q.y*d.y,q.y*d.x-q.x*d.y,q.z);}
  static vf bas(V3 p,const Bas&s){V3 pa=p-v(s.a);f3 ba=s.b-s.a;vf h=(pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)/(dot(ba,ba));vf hc=sat(h);vf r=F(s.r);if(s.cin>0)r=r-s.r*s.cin*vexp(-(h-.5f)*(h-.5f)*260.f);return (len(pa-v(ba)*hc)-r)*.9f;}
  vf dd(V3 p,vf&id,vf&ai)const{vf d=F(5);id=F(0);ai=F(0);for(size_t i=0;i<b.size();i++){if((int)i==heroe)continue;cual(d,id,bas(p,b[i]),1);}
    if(campo){const float C=6.4f;vi al=p.z>7.f;if(any(al)){vf ix=vround(p.x/C),iy=vround(p.y/C),iz=vmax(vround((p.z-4.f)/C),1.f);vi H=hashi(toi(ix)*7+toi(iy)*131+9,toi(iz)*17+3);float t0=T*.15f;vf a=h2f(H)*6.28f+t0,c=h2f(H*5+1)*3.f;V3 q=v3(p.x-ix*C-(h2f(H*3+5)-.5f)*2.f,p.y-iy*C-(h2f(H*13+5)-.5f)*2.f,p.z-4.f-iz*C);vf cx=vcos(a)*vcos(c),cy=vsin(a)*vcos(c),cz=vsin(c);vf h=clamp(q.x*cx+q.y*cy+q.z*cz,-1.25f,1.25f);vf x=len(v3(q.x-cx*h,q.y-cy*h,q.z-cz*h))-.78f;vf e=vmin(vmin(C*.5f-vabs(p.x-ix*C),C*.5f-vabs(p.y-iy*C)),C*.5f-vabs(q.z));x=h2f(H*29+3)>.5f?F(3):x;x=vmin(x*.9f,vmax(e,0.f)+.4f);x=al?x:7.f-p.z+.35f;cual(d,id,x,1);}else d=vmin(d,7.3f-p.z);}
    if(heroe>=0&&ver>.01f){const Bas&s=b[heroe];vf ca=bas(p,s);V3 q=ejeB(p-v((s.a+s.b)*.5f),s);if(any(ca<.2f)){vf nu=smin(elip(q-v3(-.42f,.08f,.40f),.62f,.30f,.26f),elip(q-v3(.45f,-.08f,.44f),.62f,.28f,.24f),.2f)-noise3(q*5.f)*.14f;cual(d,id,nu*.8f,2);}else d=vmin(d,ca+.1f);
      for(size_t i=0;i<mo.size();i++)if(ms[i]>.02f)cual(d,id,mini(p,mo[i],.115f*ms[i],i*1.7f),3);if(gt>.02f){vf g=elip(p-v(gru),.50f*gt+.02f,.46f*gt+.02f,.42f*gt+.02f)-noise3(p*8.f)*.10f*gt;cual(d,id,g*.75f,4);}}
    if(ani){vf a;vf x=anillo(p,an,a);ai=x<d?a:ai;cual(d,id,x,5);}return d;}
  vf d(V3 p)const{vf i,a;return dd(p,i,a);} vf df(V3 p)const{vf i,a;vf x=dd(p,i,a);return x-(i<1.5f?noise3(p*6.f)*.035f+noise3(p*17.f)*.012f:F(0));}
  vf ds(V3 p)const{vf d=F(5);for(size_t i=0;i<b.size();i++)if((int)i!=heroe)d=vmin(d,bas(p,b[i]));if(gt>.02f)d=vmin(d,len(p-v(gru))-.42f*gt);if(ani&&heroe<0)d=F(5);return d;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,ai;dd(p,id,ai);vf nv=sat(-dot(n,rd));vf g=gran(p,4.5f);Mat m=mate(mix(rgb(.30f,.11f,.26f),rgb(.66f,.32f,.52f),g),.42f,.05f,.6f);m.emi=bor(nv,2.0f)*.7f;m.ce=rgb(.95f,.58f,.88f);Mat N=mate(mix(rgb(.20f,.20f,.42f),rgb(.38f,.38f,.62f),g),.6f,.04f,.5f);N.emi=bor(nv,2.f)*.3f;N.ce=rgb(.5f,.5f,.9f);m=elige((id>1.5f)&(id<2.5f),N,m);Mat Q=mate(cQUI(),.3f,.05f,.4f);Q.emi=F(.40f)+bor(nv,2.f)*.8f;Q.ce=rgb(.16f,.85f,.85f);vf gg=noise3(p*13.f);Mat K=Q;K.a=mix(rgb(.02f,.26f,.30f),rgb(.10f,.62f,.64f),gg);K.emi=F(.22f)+bor(nv,2.f)*.7f;m=elige((id>2.5f)&(id<3.5f),Q,m);m=elige((id>3.5f)&(id<4.5f),K,m);return ani?elige(id>4.5f,matAn(ai,n,rd),m):m;}
  vf vidrio(V3 p)const{if(heroe<0)return F(1e3f);vf x=bas(p,b[heroe]);return x-noise3(p*5.f)*.03f-(ver<.9f?noise3(p*17.f)*.008f*(1-ver):F(0));}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{vf g=gran(p,4.5f);vf bo=bor(nv,1.6f);V3 so=mix(rgb(.30f,.11f,.26f),rgb(.66f,.32f,.52f),g);vf nl=sat(dot(n,v(nrm(luz.L))));V3 S=so*(v(luz.c)*(nl*.75f+.10f)+v(luz.cielo))+rgb(.95f,.58f,.88f)*(bo*.7f)+rgb(1,1,1)*(sp*.25f);vf gm=gran(p*1.4f,3.f);V3 G=c*(1.f-.30f*bo)*mix(rgb(1,1,1),rgb(.86f,.66f,.84f),sat(gr*.35f))+rgb(.95f,.55f,.86f)*(bo*.62f+.028f+.030f*gm)+rgb(1,.9f,1)*(sp*.18f)+fondo(rd-n*(2.f*dot(n,rd)))*(fr*.6f);return mix(S,G,F(ver));}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.05f,r.y*3.f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.05f)*(r.y-.05f)*1.4f));return mix(rgb(.012f,.008f,.026f),rgb(.085f,.055f,.150f),sat(c*.9f+n*.4f-.12f));}
  V3 reflejo(V3 r)const{return fondo(r)*2.f+rgb(.24f,.22f,.30f)*sst(.2f,.8f,r.y);}
};
