#pragma once
#include "cocina.h"
// ================= GRANO Y PALOMITA. 1 = 1 cm. Copiados de fotos: Virot y Ponomarenko 2015 (fig. 1 y 3), «Defiant kernel» (Wikimedia) y corte de PMC12205860.
static inline vf largo2(vf x,vf y){return vsqrt(x*x+y*y);}
// grano entero: gota ancha, punta (tip cap) hacia −y, cara del germen hacia −z
static vf kern(V3 q){vf d=smin(elip(q-v3(0,.045f,0),.325f,.305f,.270f),cono(q,{0,-.12f,0},{0,-.365f,0},.165f,.052f),.13f);vf g=vexp(-(q.x*q.x*60.f+(q.y+.10f)*(q.y+.10f)*22.f))*sst(.02f,-.16f,q.z);return d+g*.030f;}
static vf kernB(V3 q){vf an=vatan2(q.x,q.z);return (noise3(q*7.f)-.5f)*.010f+(noise(an*9.f,q.y*2.2f)-.5f)*.0045f+(noise3(q*55.f)-.5f)*.0012f;}
static Mat matKern(V3 q,vf nv){vf n=noise3(q*6.f),an=vatan2(q.x,q.z);V3 a=mix(rgb(.27f,.088f,.009f),rgb(.42f,.165f,.016f),n);a=mixc(a,rgb(.56f,.29f,.045f),sst(.12f,.36f,q.y+.06f*n)*.65f);a=mixc(a,rgb(.17f,.042f,.005f),sst(-.02f,-.24f,q.y)*.55f);
  a=a*(.80f+.26f*noise(an*26.f,q.y*2.6f)+.12f*noise3(q*31.f));vf g=vexp(-(q.x*q.x*62.f+(q.y+.10f)*(q.y+.10f)*20.f))*sst(.0f,-.14f,q.z);a=mixc(a,rgb(.58f,.34f,.10f),g*.7f);
  vf tp=sst(-.255f,-.295f,q.y+(n-.5f)*.03f);a=mixc(a,mix(rgb(.34f,.22f,.11f),rgb(.56f,.42f,.25f),noise3(q*28.f)),tp);a=mixc(a,rgb(.10f,.045f,.02f),sst(-.352f,-.372f,q.y)*.7f);
  Mat m=mate(a,.19f,.055f,.17f);m.rug=m.rug+tp*.45f;(void)nv;return m;}
// ---- volumen precalculado: distancia en una rejilla, se lee con interpolación
struct Vol{int n=0;float h=1;std::vector<float> d;
  template<class Fn> void hace(int N,float H,Fn f){n=N;h=H;d.assign((size_t)n*n*n,0);
    #pragma omp parallel for schedule(dynamic,2)
    for(int z=0;z<n;z++)for(int y=0;y<n;y++){alignas(64) float x_[16],o[16];for(int x=0;x<n;x+=16){for(int j=0;j<16;j++)x_[j]=((x+j)/(n-1.f)*2-1)*h;V3 p=v3(carga(x_),F((y/(n-1.f)*2-1)*h),F((z/(n-1.f)*2-1)*h));vf r;f(p,r);guarda16(o,r);for(int j=0;j<16&&x+j<n;j++)d[((size_t)z*n+y)*n+x+j]=o[j];}}}
  vf en(const V3&p)const{float k=(n-1)*.5f/h;vf x=clamp((p.x+h)*k,0,n-1.01f),y=clamp((p.y+h)*k,0,n-1.01f),z=clamp((p.z+h)*k,0,n-1.01f);vf ix=vfloor(x),iy=vfloor(y),iz=vfloor(z);vf fx=x-ix,fy=y-iy,fz=z-iz;vi i=(toi(iz)*n+toi(iy))*n+toi(ix);const float*D=d.data();int a=n,b=n*n;
    vf c0=mix(mix(recoge(D,i),recoge(D,i+1),fx),mix(recoge(D,i+a),recoge(D,i+a+1),fx),fy),c1=mix(mix(recoge(D,i+b),recoge(D,i+b+1),fx),mix(recoge(D,i+a+b),recoge(D,i+a+b+1),fx),fy);return mix(c0,c1,fz);}
};
// ---- receta de una palomita: brazos de almidón inflado, cada uno con bulbos y botones; copas dobladas que guardan un pedazo de cáscara adentro
struct Bulbo{f3 a,c;float r,k,t0;int br;f3 e;};struct Copa{f3 c,d;float R,g,t0;};
struct Receta{std::vector<Bulbo> b;std::vector<Copa> cp;
  Receta(int sem,int nb,int ncp){auto A=[&](int i,int k){return azar(i+sem*131,k+17);};const float ga=2.39996f;int n=nb+ncp;
    for(int i=0;i<n;i++){float y=1-2*(i+.5f)/n,r=std::sqrt(1-y*y),a=i*ga+sem;f3 D=nrm(f3{r*std::cos(a),y*.85f,r*std::sin(a)}+f3{A(i,1)-.5f,A(i,2)-.5f,A(i,3)-.5f}*.55f);float t0=.02f+.30f*A(i,4);
      if(i%(n/std::max(1,ncp))==1&&(int)cp.size()<ncp){cp.push_back({D*(.345f+.05f*A(i,5)),D,.225f+.04f*A(i,6),.070f,t0});f3 s=nrm(cruz(D,f3{.3f,.8f,.5f})),u=cruz(D,s);for(int j=0;j<7;j++){if(j==1||j==4)continue;float w=j*.8976f+A(i*9+j,7)*.5f;f3 q=D*(.38f+.12f*A(i*9+j,8))+(s*std::cos(w)+u*std::sin(w))*(.235f+.03f*A(i*9+j,9));b.push_back({D*.12f,q,.085f+.085f*A(i*9+j,10)*A(i*9+j,10),.045f,t0+.05f,100+i,{1,1,1}});}continue;}
      f3 s=nrm(cruz(D,f3{.2f,.9f,.4f})),u=cruz(D,s);float L=.30f+.15f*A(i,11),R=.160f+.050f*A(i,12);f3 q=D*L+(s*(A(i,13)-.5f)+u*(A(i,14)-.5f))*.18f;b.push_back({D*.10f,D*(L*.5f),R*.92f,.10f,t0,i,{1,1,1}});b.push_back({D*.14f,q,R,.055f,t0+.04f,i,{1,1,1}});
      int m=4+(int)(A(i,15)*2.2f);for(int j=0;j<m;j++){float w=j*6.283f/m+A(i*9+j,16)*1.1f,el=.35f+.75f*A(i*9+j,17);f3 h=D*std::cos(el)+(s*std::cos(w)+u*std::sin(w))*std::sin(el);float r2=R*(.60f+.30f*A(i*9+j,18));f3 c2=q+h*(R*.95f);b.push_back({D*.16f,c2,r2,.040f,t0+.08f,i,{1,1,1}});
        for(int l=0;l<1;l++){float w3=6.283f*A(i*31+j*5+l,19);f3 h2=nrm(h+(s*std::cos(w3)+u*std::sin(w3))*.95f);b.push_back({q,c2+h2*(r2*.80f),r2*(.42f+.24f*A(i*31+j*5+l,20)),.018f,t0+.12f,i,{1,1,1}});}}}}
  // s: 0 = grano, 1 = palomita abierta. st almidón, hu cáscara
  void campo(const V3&p,float s,vf&st,vf&hu)const{float ce=ss(0,.35f,s);vf w=(noise3(p*3.1f)-.5f);V3 q=p+v3(w*.09f*ce,(noise3(p*3.1f+v3(9,3,1))-.5f)*(.09f*ce),(noise3(p*3.1f+v3(2,7,5))-.5f)*(.09f*ce));
    vf k=kern(p*(1/(1+.10f*ce)))*(1+.10f*ce);vf core=mix(k+.020f,len(q)-.265f,F(ce));st=core;
    for(auto&o:b){float g=ss(o.t0,o.t0+.62f,s);if(g<=.001f)continue;f3 c=mx(o.a*.7f,o.c,g);float r=o.r*(.35f+.65f*std::sqrt(g))*std::min(1.f,g*6);st=smin(st,len(q-v(c))-r,o.k*(.4f+.6f*g));}
    hu=smax(vabs(k+.004f)-.011f,-(vabs(p.x*.8f+p.y*.35f+w*.5f)-.02f-.34f*ce)*-1.f*0.f-F(.2f),.01f);{vf cr=F(9);for(auto&o:b){if(o.br>=100)continue;float g=ss(o.t0,o.t0+.35f,s);if(g<=.001f)continue;f3 D=nrm(o.c);vf al=dot(p,v(D))/vmax(len(p),.02f);cr=vmin(cr,(1.f-.62f*g*g)-al);}hu=smax(hu,-cr*.30f,.01f);}
    for(auto&o:cp){float g=ss(o.t0,o.t0+.7f,s);if(g<=.02f)continue;float R=o.R*(.3f+.7f*g);f3 c=o.c*g;V3 l=q-v(c);vf r=len(l),h=dot(l,v(o.d));vf ab=h-R*(.02f+3.2f*w);vf ca=smax(vabs(r-R)-o.g*g,ab,.05f);st=smax(st,-smax(r-(R-o.g*g*.9f),-h-R*3.f,.03f),.04f);st=smin(st,ca,.05f);vf hc=smax(vabs(r-(R-o.g*g-.004f))-.013f,h-R*(-.10f+1.5f*w),.012f);hc=smax(hc,(noise3(p*9.f+v3(1,6,2))-.60f)*.22f,.008f);hu=vmin(hu,hc);}
    // piel de la espuma: pliegues y facetas pequeñas
    V3 g1=rx(ry(q,.7f),.6f),g2=rz(rx(q,1.1f),.8f);vf f1=vabs(noise3(g1*6.5f)*.6f+noise3(g2*9.f+v3(3,8,1))*.4f-.5f)*2.4f,f2=vabs(noise3(g2*15.f+v3(4,1,7))*.6f+noise3(g1*21.f)*.4f-.5f)*2.4f,f3_=noise3(g1*38.f);st=st+((.5f-vsqrt(f1+.03f))*.026f+(.5f-vsqrt(f2+.03f))*.010f+(f3_-.5f)*.003f)*ce;}
};
static const int NV=5,NM=11;static Vol VD[NV],VA[NV],MD[NM],MA[NM];static const float HV=1.10f;static const Receta*REC[NV];static bool listo=false;
static void hornea(const Receta&r,float s,int n,Vol&D,Vol&A){D.hace(n,HV,[&](const V3&p,vf&o){vf a,b;r.campo(p,s,a,b);o=vmin(a,b);});A.hace(n*2/3/16*16,HV,[&](const V3&p,vf&o){vf a,b;r.campo(p,s,a,b);o=clamp(b-a,-.2f,.2f);});}
static void prepVol(){if(listo)return;listo=true;static const Receta R0(3,6,2),R1(11,6,1),R2(23,7,1),R3(37,5,2),R4(52,7,1);const Receta*r[NV]={&R0,&R1,&R2,&R3,&R4};for(int i=0;i<NV;i++){REC[i]=r[i];hornea(*r[i],1,i?96:176,VD[i],VA[i]);}for(int i=0;i<NM;i++)hornea(R0,i/(NM-1.f),144,MD[i],MA[i]);}
static inline void morf(float s,int&i,float&f){float x=std::min(.99999f,std::max(0.f,s))*(NM-1);i=std::min(NM-2,(int)x);f=x-i;}
static Mat matPal(V3 q,vf hu,vf nv){vf r=len(q),n=noise3(q*5.f),n2=noise3(q*21.f);V3 a=mix(rgb(.68f,.57f,.33f),rgb(.83f,.785f,.64f),sst(.22f,.62f,r)*.75f+n*.25f);a=a*(.93f+.10f*n2);a=mixc(a,rgb(.66f,.37f,.075f),sst(.56f,.20f,r+(n-.5f)*.30f)*.80f);Mat st=mate(a,.58f,.014f,.34f);st.emi=F(.055f);st.ce=rgb(1.f,.74f,.36f);
  V3 h=mix(rgb(.16f,.045f,.008f),rgb(.40f,.150f,.022f),noise3(q*8.f));Mat hu_=mate(h,.18f,.055f,.45f);(void)nv;return elige(hu<0.f,hu_,st);}
// ---- muchos granos y palomitas: 0..4 = palomita, 9 = grano, 10 = palomita abriéndose (s)
struct Ob{int t;f3 c,X,Y,Z;float e=1,s=0;float R()const{return (t==9?.42f:1.0f)*e;}};
static Ob obj(int t,f3 c,float a,float b,float g,float e=1,float s=0){Ob o;o.t=t;o.c=c;o.e=e;o.s=s;o.X=gy(gx(gz({1,0,0},g),b),a);o.Y=gy(gx(gz({0,1,0},g),b),a);o.Z=gy(gx(gz({0,0,1},g),b),a);return o;}
struct Mont{std::vector<Ob> o;struct G{f3 c;float r;int a,b;};std::vector<G> g;
  void arma(int por=8){g.clear();int n=o.size();if(n>24)std::sort(o.begin(),o.end(),[&](const Ob&a,const Ob&b){auto k=[](const Ob&q){int zx=(int)std::floor(q.c.x/(2.6f*q.e)),zz=(int)std::floor(q.c.z/(2.6f*q.e));return zx*1000.f+zz+q.c.y*.01f;};return k(a)<k(b);});for(int i=0;i<n;i+=por){int b=std::min(n,i+por);f3 c={0,0,0};for(int j=i;j<b;j++)c=c+o[j].c;c=c*(1.f/(b-i));float r=0;for(int j=i;j<b;j++)r=std::max(r,lg(o[j].c-c)+o[j].R());g.push_back({c,r,i,b});}}
  static V3 loc(const Ob&k,const V3&p){V3 r=p-v(k.c);float u=1/k.e;return v3(dot(r,v(k.X))*u,dot(r,v(k.Y))*u,dot(r,v(k.Z))*u);}
  static vf forma(const Ob&k,const V3&q){if(k.t==9)return kern(q);V3 c=v3(clamp(q.x,-HV,HV),clamp(q.y,-HV,HV),clamp(q.z,-HV,HV));vf f=len(q-c);if(k.t<NV)return VD[k.t].en(c)+f;int i;float w;morf(k.s,i,w);return mix(MD[i].en(c),MD[i+1].en(c),F(w))+f;}
  void dist(const V3&p,vf&d,vf&id,vf*cu=nullptr)const{for(auto&h:g){vf b=len(p-v(h.c))-h.r;if(!any(b<d))continue;for(int j=h.a;j<h.b;j++){const Ob&k=o[j];vf bo=len(p-v(k.c))-k.R();if(!any(bo<d))continue;vf x=any(bo<.36f*k.e)?forma(k,loc(k,p))*k.e:bo+.02f*k.e;if(cu)*cu=x<d?F((float)j):*cu;cual(d,id,x,k.t==9?40:41);}}}
  void mat(const V3&p,const V3&n,vf nv,vf id,Mat&m)const{if(!any(id>39.5f))return;vf d=F(1e9f),i2,cu=F(-1);dist(p,d,i2,&cu);for(size_t j=0;j<o.size();j++){vi c=(cu>j-.5f)&(cu<j+.5f)&(id>39.5f)&(id<41.5f);if(!any(c))continue;const Ob&k=o[j];V3 q=loc(k,p);if(k.t==9){Mat a=matKern(q,nv);float z=.86f+.28f*azar((int)j,5);a.a=a.a*F(z);m=elige(c,a,m);}else{vf hu;if(k.t<NV)hu=VA[k.t].en(q);else{int i;float w;morf(k.s,i,w);hu=mix(MA[i].en(q),MA[i+1].en(q),F(w));if(k.s<.12f){Mat a=matKern(q,nv),b=matPal(q,hu,nv);b.a=b.a;m=elige(c,elige(hu<.012f,a,b),m);continue;}}m=elige(c,matPal(q,hu,nv),m);}}(void)n;}
  vf relieve(const V3&p,vf d,vf id)const{vf r=noise3(p*46.f)*.0022f+noise3(p*95.f)*.0010f;return d-sel3(id,r);} static vf sel3(vf id,vf r){return (id>40.5f)&(id<41.5f)?r:F(0);}
};
