#pragma once
#include "com.h"
// ---- MOTOR DE MOLÉCULAS: cada cuadro convierte cientos de tubitos (átomos, letras, cadenas) en un volumen de distancias con color. 1 unidad = 20 Å (S=.05)
static const float S=.05f;
struct Pr{f3 a,b;float ra,rb;f3 c;float e;}; // tubito: extremos, radios, color, brillo
struct Vox{int nx=0,ny=0,nz=0,cx=0,cy=0,cz=0;float h=.1f,mg=.4f;f3 o;std::vector<float>D,C,G;static const int Q=4;
  void llena(const std::vector<Pr>&P,float H,float k=0){h=H;mg=6.5f*h;if(P.empty()){nx=0;return;}f3 lo{1e9f,1e9f,1e9f},hi{-1e9f,-1e9f,-1e9f};for(auto&p:P)for(f3 q:{p.a,p.b}){float r=std::max(p.ra,p.rb)+mg+h;lo={std::min(lo.x,q.x-r),std::min(lo.y,q.y-r),std::min(lo.z,q.z-r)};hi={std::max(hi.x,q.x+r),std::max(hi.y,q.y+r),std::max(hi.z,q.z+r)};}
    const float b=Q*h;lo={std::floor(lo.x/b)*b,std::floor(lo.y/b)*b,std::floor(lo.z/b)*b};o=lo;cx=(int)std::ceil((hi.x-lo.x)/b)+1;cy=(int)std::ceil((hi.y-lo.y)/b)+1;cz=(int)std::ceil((hi.z-lo.z)/b)+1;nx=cx*Q;ny=cy*Q;nz=cz*Q;size_t n=(size_t)nx*ny*nz;if(n>26000000)fprintf(stderr,"volumen grande %zu\n",n);D.assign(n,mg);C.assign(n*4,0.f);G.resize((size_t)cx*cy*cz);
    #pragma omp parallel for schedule(dynamic,1)
    for(int kz=0;kz<cz;kz++){for(int z=kz*Q;z<kz*Q+Q;z++){float Z=o.z+(z+.5f)*h;for(auto&p:P){float r=std::max(p.ra,p.rb)+mg;if(Z<std::min(p.a.z,p.b.z)-r||Z>std::max(p.a.z,p.b.z)+r)continue;int x0=std::max(0,(int)((std::min(p.a.x,p.b.x)-r-o.x)/h)),x1=std::min(nx-1,(int)((std::max(p.a.x,p.b.x)+r-o.x)/h)+1),y0=std::max(0,(int)((std::min(p.a.y,p.b.y)-r-o.y)/h)),y1=std::min(ny-1,(int)((std::max(p.a.y,p.b.y)+r-o.y)/h)+1);f3 ba=p.b-p.a;float iv=1/(dot(ba,ba)+1e-12f);
        for(int y=y0;y<=y1;y++){float Y=o.y+(y+.5f)*h;size_t f=((size_t)z*ny+y)*nx;for(int x=x0;x<=x1;x++){f3 q{o.x+(x+.5f)*h-p.a.x,Y-p.a.y,Z-p.a.z};float t=std::min(1.f,std::max(0.f,dot(q,ba)*iv));f3 e=q-ba*t;float d=std::sqrt(dot(e,e))-(p.ra+(p.rb-p.ra)*t);float&W=D[f+x];float*c=&C[(f+x)*4];if(d<W){c[0]=p.c.x;c[1]=p.c.y;c[2]=p.c.z;c[3]=p.e;}if(k>0){float u=std::max(k-std::fabs(d-W),0.f)/k;W=W>=mg?std::min(d,W):std::min(d,W)-u*u*k*.25f;}else W=std::min(W,d);}}}}
      // rejilla gruesa: distancia segura desde cualquier punto de la celda
      for(int y=0;y<cy;y++)for(int x=0;x<cx;x++){f3 w{o.x+(x+.5f)*Q*h,o.y+(y+.5f)*Q*h,o.z+(kz+.5f)*Q*h};float m=1e9f;for(auto&p:P){f3 q=w-p.a,ba=p.b-p.a;float t=std::min(1.f,std::max(0.f,dot(q,ba)/(dot(ba,ba)+1e-12f)));f3 e=q-ba*t;float d2=dot(e,e),r=std::max(p.ra,p.rb)+m;if(d2<r*r)m=std::sqrt(d2)-std::max(p.ra,p.rb);}G[((size_t)kz*cy+y)*cx+x]=m-k*.3f;}}}
  static vf fuera(vf a,float n){return vmax(vabs(a-n*.5f)-n*.5f,0.f);}
  NOI vf d(V3 p)const{if(!nx)return F(1e3f);const float ih=1/h;V3 g=(p-v(o))*ih;vf fx=fuera(g.x,(float)nx),fy=fuera(g.y,(float)ny),fz=fuera(g.z,(float)nz);vf fu=vsqrt(fx*fx+fy*fy+fz*fz)*h;vi di=fu<=0.f;if(!any(di))return fu+mg*.9f;
    vf gx=clamp(g.x-.5f,0,nx-1.01f),gy_=clamp(g.y-.5f,0,ny-1.01f),gz_=clamp(g.z-.5f,0,nz-1.01f);vf ix=vfloor(gx),iy=vfloor(gy_),iz=vfloor(gz_);const float iq=1.f/Q;vf ax=clamp(g.x*iq-.5f,0,cx-1.01f),ay=clamp(g.y*iq-.5f,0,cy-1.01f),az=clamp(g.z*iq-.5f,0,cz-1.01f);vf jx=vfloor(ax),jy=vfloor(ay),jz=vfloor(az);ax=ax-jx;ay=ay-jy;az=az-jz;vi co=(toi(jz)*cy+toi(jy))*cx+toi(jx);auto GL=[&](vi j){return recoge(G.data(),j);};auto GP=[&](vi q){return mix(mix(GL(q),GL(q+1),ax),mix(GL(q+cx),GL(q+cx+1),ax),ay);};vf gr=mix(GP(co),GP(co+cx*cy),az);vi ce=di&(gr<mg*.85f);vf r=vmax(gr-.12f*Q*h,h*.5f);
    if(any(ce)){fx=gx-ix;fy=gy_-iy;fz=gz_-iz;vi i=(toi(iz)*ny+toi(iy))*nx+toi(ix);auto L=[&](vi j){return recoge(D.data(),j);};auto P=[&](vi k){return mix(mix(L(k),L(k+1),fx),mix(L(k+nx),L(k+nx+1),fx),fy);};vf f=mix(P(i),P(i+nx*ny),fz);r=ce?f:r;}return di?r:fu+mg*.9f;}
  // color y brillo, suavizados entre celdas y solo con las que tienen materia cerca
  NOI void color(V3 p,V3&c,vf&e)const{V3 g=(p-v(o))*(1/h);vf gx=clamp(g.x-.5f,0,nx-1.01f),gy_=clamp(g.y-.5f,0,ny-1.01f),gz_=clamp(g.z-.5f,0,nz-1.01f);vf ix=vfloor(gx),iy=vfloor(gy_),iz=vfloor(gz_),fx=gx-ix,fy=gy_-iy,fz=gz_-iz;vi i=(toi(iz)*ny+toi(iy))*nx+toi(ix);vf s=F(1e-5f);c=v3(0,0,0);e=F(0);for(int q=0;q<8;q++){vi j=i+((q&1)+((q>>1)&1)*nx+(q>>2)*nx*ny);vf w=((q&1)?fx:1.f-fx)*((q&2)?fy:1.f-fy)*((q&4)?fz:1.f-fz);vf dd=recoge(D.data(),j);w=w*(dd<mg*.98f?F(1):F(0));vi k=j*4;c=c+v3(recoge(C.data(),k),recoge(C.data(),k+1),recoge(C.data(),k+2))*w;e=e+recoge(C.data(),k+3)*w;s=s+w;}vi va=s<1e-3f;c=sel(va,v3(.06f,.45f,.55f),c*(1.f/s));e=va?F(.05f):e*(1.f/s);}
};
// ---- superficies reales de proteína (fuente/*.bin): distancia con signo en Å
struct Vol{Tex t;float L=90;void lee(const char*a,float l){L=l;t.w=96;t.h=9216;t.d.resize(96*9216);std::vector<unsigned short>b(t.d.size());FILE*q=fopen(a,"rb");if(!q||fread(b.data(),2,b.size(),q)!=b.size()){fprintf(stderr,"falta %s\n",a);exit(2);}fclose(q);for(size_t i=0;i<b.size();i++)t.d[i]=(b[i]-32768.f)*(12.f/32767.f);}
  NOI vf en(V3 q)const{const float h=L/96;V3 a=v3(clamp(q.x/h+47.5f,0,94.99f),clamp(q.y/h+47.5f,0,94.99f),clamp(q.z/h+47.5f,0,94.99f));vf iz=vfloor(a.z),fz=a.z-iz,ix=vfloor(a.x),iy=vfloor(a.y),fx=a.x-ix,fy=a.y-iy;vi i=(toi(iz)*96+toi(iy))*96+toi(ix);auto G=[&](vi j){return recoge(t.d.data(),j);};auto S2=[&](vi k){return mix(mix(G(k),G(k+1),fx),mix(G(k+96),G(k+97),fx),fy);};vf d=mix(S2(i),S2(i+9216),fz);V3 o=v3(vmax(vabs(q.x)-L/2+.7f,0.f),vmax(vabs(q.y)-L/2+.7f,0.f),vmax(vabs(q.z)-L/2+.7f,0.f));return d+len(o);}};
static Vol VTA,VTQ;static std::vector<float> KL; // Taq con ADN, Taq completa, Klenow (cuadros de la cadena)
struct Pose{f3 c{0,0,0};float s=S;float y=0,x=0,z=0;f3 a(f3 q)const{return c+gz(gx(gy(q*s,y),x),z);}V3 l(V3 p)const{V3 q=p-v(c);if(z!=0)q=rz(q,-z);if(x!=0)q=rx(q,-x);if(y!=0)q=ry(q,-y);return q*(1/s);}};
static V3 plasma(V3 r,V3 a,V3 b){vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.05f)*(r.y-.05f)*1.4f));return mix(a,b,sat(c*.95f+n*.4f-.16f));}
// ---- ADN: colores de la hebra vieja, la nueva y las cuatro letras
static const f3 VIEJA{.95f,.50f,.07f},NUEVA{.05f,.62f,.78f},GUIA{.92f,.10f,.42f},ARNc{.55f,.16f,.86f},LET[4]={{.20f,.62f,.20f},{.80f,.13f,.10f},{.16f,.30f,.85f},{.86f,.66f,.10f}}; // A T C G
static inline int letra(int i){return (int)(azar(i,77)*3.999f);} static inline int pareja(int b){return b^1;}
struct Nt{f3 P,B;f3 col;int let;float e=.04f;float r=1;}; // fosfato y punta de la letra (Å)
static void hebra(std::vector<Pr>&o,const std::vector<Nt>&n,float s=S,f3 c0={0,0,0}){size_t N=n.size();if(!N)return;auto P=[&](int i){return n[std::min((int)N-1,std::max(0,i))].P;};
  for(size_t i=0;i<N;i++){const Nt&a=n[i];if(i+1<N){f3 p0=P(i-1),p1=P(i),p2=P(i+1),p3=P(i+2),A=p1;for(int j=1;j<=3;j++){float t=j/3.f,t2=t*t,t3=t2*t;f3 b=(p1*2+(p2-p0)*t+(p0*2-p1*5+p2*4-p3)*t2+(p1*3-p0-p2*3+p3)*t3)*.5f;float q=(j-.5f)/3;o.push_back({c0+A*s,c0+b*s,1.85f*s*a.r,1.85f*s*a.r,mx(a.col,n[i+1].col,q<.5f?0.f:1.f),a.e});A=b;}}
    o.push_back({c0+a.P*s,c0+a.P*s,2.75f*s*a.r,2.75f*s*a.r,a.col,a.e});f3 m=mx(a.P,a.B,.30f);o.push_back({c0+a.P*s,c0+m*s,1.5f*s*a.r,1.7f*s*a.r,a.col*.8f,a.e});o.push_back({c0+m*s,c0+a.B*s,2.0f*s*a.r,1.75f*s*a.r,LET[a.let],a.e*1.3f});}}
static const float GI=34.3f*PI/180,DE=150*PI/180,RP=9.4f,SU=3.4f;
static inline f3 rad(float a,float r,float y){return{r*std::sin(a),y,-r*std::cos(a)};} // giro positivo hacia arriba = dextrógira en pantalla
struct Lin:Base{ // escena de moléculas
  Vox V;bool hayV=false;struct Enz{Pose E;int k;float a;float ca;f3 c;};std::vector<Enz> en,ev; // en: opacas; ev: traslúcidas
  V3 A=rgb(.006f,.012f,.030f),Bf=rgb(.035f,.080f,.16f);float calor=0;
  Lin(){luz.L={-.55f,.75f,-.70f};luz.c={2.7f,2.6f,2.45f};luz.cielo={.30f,.32f,.40f};luz.suelo={.11f,.09f,.12f};luz.cL={.6f,.35f,.7f};luz.contra={.55f,.70f,1.0f};luz.lsom=4.5f;luz.pen=6;luz.grosor=.2f;cerca=.4f;lejos=46;eps=.03f;paso=.88f;pasos=150;psom=16;luz.niebla=.020f;}
  void templa(float k){calor=k;A=rgb(mx(.004f,.030f,k),mx(.012f,.010f,k),mx(.034f,.008f,k));Bf=rgb(mx(.020f,.27f,k),mx(.085f,.075f,k),mx(.19f,.022f,k));luz.contra={mx(.45f,1.5f,k),mx(.70f,.60f,k),mx(1.1f,.25f,k)};luz.c={mx(2.45f,2.9f,k),mx(2.6f,2.45f,k),mx(2.65f,1.95f,k)};}
  V3 fondo(V3 r)const{return plasma(r,A,Bf);} V3 reflejo(V3 r)const{return fondo(r)*1.7f+rgb(.24f,.24f,.26f)*sst(.2f,.8f,r.y);}
  static vf enz(V3 p,const Enz&g){const Vol&W=g.k?VTQ:VTA;V3 q=g.E.l(p);if(!g.k)q=q-v(CTAQ);vf b=len(q)-(W.L*.5f);return (b>6.f?b:W.en(q))*g.E.s*.86f;}
  NOI vf dd(V3 p,vf&id)const{vf d=F(8);id=F(-1);if(hayV)cual(d,id,V.d(p),0);for(auto&g:en)cual(d,id,enz(p,g),1);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat piel(V3 p,V3 n,V3 rd,const Enz&g)const{vf nv=sat(-dot(n,rd));V3 q=g.E.l(p);vf no=gran(q*.16f)*.6f+noise3(q*.055f)*.4f;Mat m=mate(v(g.c)*(.55f+.9f*no),.36f,.055f,.35f);m.emi=bor(nv,2.f)*.5f+.02f;m.ce=v(g.c)*1.3f+rgb(.06f,.06f,.06f);if(g.ca>0)m.ce=mix(m.ce,rgb(1.5f,.5f,.12f),F(g.ca*.7f));return m;}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=mate(rgb(.5f,.5f,.5f));if(hayV&&V.nx){V3 c;vf e;V.color(p,c,e);vf no=gran(p*5.f);m=mate(c*(.72f+.5f*no),.33f,.055f,.35f);m.emi=e+bor(nv,2.f)*.40f;m.ce=c*1.7f+rgb(.05f,.05f,.05f);}
    if(any(id>.5f)){vf mejor=F(9);Mat w=m;for(auto&g:en){vf x=enz(p,g);w=elige(x<mejor,piel(p,n,rd,g),w);mejor=vmin(mejor,x);}m=elige(id>.5f,w,m);}return m;}
  NOI vf vidrio(V3 p)const{vf d=F(8);for(auto&g:ev)d=vmin(d,enz(p,g));return d;}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{if(ev.empty())return c;vf mejor=F(9);Mat m=mate(rgb(0,0,0));vf al=F(0);for(auto&g:ev){vf x=enz(p,g);vi k=x<mejor;m=elige(k,piel(p,n,rd,g),m);al=k?F(g.a):al;mejor=vmin(mejor,x);}V3 L=v(nrm(luz.L));vf nl=sat(dot(n,L));vf q=clamp(1.f-.55f*sst(0.f,.9f,vidrio(p+n*.5f)*-1.f+.55f),.35f,1.f);V3 s=m.a*(v(luz.c)*(nl*.8f+.12f)+mix(v(luz.suelo),v(luz.cielo),n.y*.5f+.5f))*q+m.ce*m.emi+v3(.5f,.5f,.5f)*sp*.35f;vf a=sat(al*(.62f+.5f*bor(nv,1.5f)));return mix(c,s,a);}
};
