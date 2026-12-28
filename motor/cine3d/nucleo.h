// Núcleo 3D: marcha de distancias con luz directa, sombra suave, oclusión, translucidez, vidrio, niebla y profundidad de campo.
#pragma once
#include "vm.h"
#include <vector>
#include <cstdio>
#include <cstring>
#include <string>
#include <fstream>
#include <omp.h>
static const vi CERO={};
static const float PI=3.14159265f; static float BARpx=0,BARa=0; /* barra de escala: largo en pixeles y opacidad */ static int WD=1080,HT=1920,SPP=2;
static inline float U(){return WD/1080.f;}
struct f3{float x,y,z;}; static inline f3 operator+(f3 a,f3 b){return{a.x+b.x,a.y+b.y,a.z+b.z};} static inline f3 operator-(f3 a,f3 b){return{a.x-b.x,a.y-b.y,a.z-b.z};} static inline f3 operator*(f3 a,float s){return{a.x*s,a.y*s,a.z*s};}
static inline float dot(f3 a,f3 b){return a.x*b.x+a.y*b.y+a.z*b.z;} static inline f3 nrm(f3 a){return a*(1/std::sqrt(dot(a,a)+1e-20f));} static inline f3 cruz(f3 a,f3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};} static inline f3 mx(f3 a,f3 b,float t){return a+(b-a)*t;}
static inline V3 v(f3 a){return v3(a.x,a.y,a.z);} static inline V3 rgb(float r,float g,float b){return v3(r,g,b);}
struct Buf{std::vector<float> c,z;Buf():c((size_t)WD*HT*3),z((size_t)WD*HT,1e9f){}float*at(int x,int y){return &c[((size_t)y*WD+x)*3];}};
struct Cam{f3 C,f,r,u;float tv,asp,foco,ap;};
static Cam mira(f3 C,f3 a,float fov,float foco=0,float ap=0,float rol=0){Cam c;c.C=C;c.f=nrm(a-C);c.r=nrm(cruz(f3{0,1,0},c.f));c.u=cruz(c.f,c.r);if(rol!=0){f3 r=c.r*std::cos(rol)+c.u*std::sin(rol);c.u=c.u*std::cos(rol)-c.r*std::sin(rol);c.r=r;}c.tv=std::tan(fov*PI/360);c.asp=(float)WD/HT;c.foco=foco>0?foco:std::sqrt(dot(a-C,a-C));c.ap=ap;return c;}
static bool proy(const Cam&c,f3 p,float&sx,float&sy,float&z){f3 d=p-c.C;z=dot(d,c.f);if(z<1e-3f)return false;sx=(dot(d,c.r)/z/(c.tv*c.asp)*.5f+.5f)*WD;sy=(.5f-dot(d,c.u)/z/c.tv*.5f)*HT;return true;}
static inline float azar(int i,int k){unsigned h=i*374761393u+k*668265263u;h=(h^(h>>13))*1274126177u;h^=h>>16;return (h&0xffffff)/16777216.f;}
static inline float eo(float a,float b,float x){float t=lin(a,b,x);return 1-(1-t)*(1-t)*(1-t);} static inline float ei(float a,float b,float x){float t=lin(a,b,x);return t*t*t;}
static inline float rebote(float a,float b,float x){float t=lin(a,b,x);return t>=1?1:1-std::exp(-6*t)*std::cos(11*t);} 
// ---- formas
static inline vf smin(vf a,vf b,float k){vf h=vmax(k-vabs(a-b),0.f)/k;return vmin(a,b)-h*h*(k*.25f);} static inline vf smax(vf a,vf b,float k){return -smin(-a,-b,k);}
static inline vf caja(V3 q,float a,float b,float c,float r){vf x=vabs(q.x)-(a-r),y=vabs(q.y)-(b-r),z=vabs(q.z)-(c-r);vf X=vmax(x,0.f),Y=vmax(y,0.f),Z=vmax(z,0.f);return vsqrt(X*X+Y*Y+Z*Z)+vmin(vmax(x,vmax(y,z)),0.f)-r;}
static inline vf cap(V3 q,f3 a,f3 b,float r){V3 pa=q-v(a);f3 ba=b-a;vf h=sat((pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)/(dot(ba,ba)+1e-12f));return len(pa-v(ba)*h)-r;}
static inline vf cono(V3 q,f3 a,f3 b,float r0,float r1){V3 pa=q-v(a);f3 ba=b-a;vf h=sat((pa.x*ba.x+pa.y*ba.y+pa.z*ba.z)/(dot(ba,ba)+1e-12f));return len(pa-v(ba)*h)-(r0+(r1-r0)*h);}
static inline vf elip(V3 q,float a,float b,float c){V3 s=v3(q.x/a,q.y/b,q.z/c);vf k0=len(s);V3 s2=v3(s.x/a,s.y/b,s.z/c);vf k1=vmax(len(s2),1e-6f);return k0*(k0-1.f)/k1;}
static inline V3 ry(V3 p,float a){float c=std::cos(a),s=std::sin(a);return v3(p.x*c-p.z*s,p.y,p.z*c+p.x*s);} static inline V3 rx(V3 p,float a){float c=std::cos(a),s=std::sin(a);return v3(p.x,p.y*c-p.z*s,p.z*c+p.y*s);} static inline V3 rz(V3 p,float a){float c=std::cos(a),s=std::sin(a);return v3(p.x*c-p.y*s,p.y*c+p.x*s,p.z);}
struct Mat{V3 a;vf rug,esp,sss,emi;V3 ce;}; // color, rugosidad, especular, translucidez, emisión
static inline Mat mate(V3 a,float rug=.7f,float esp=.04f,float sss=0){return{a,F(rug),F(esp),F(sss),F(0),v3(0,0,0)};}
static inline Mat elige(vi c,const Mat&a,const Mat&b){return{sel(c,a.a,b.a),c?a.rug:b.rug,c?a.esp:b.esp,c?a.sss:b.sss,c?a.emi:b.emi,sel(c,a.ce,b.ce)};}
struct Luz{f3 L{0,1,0};f3 c{3,3,3};f3 cielo{.4f,.5f,.6f},suelo{.1f,.1f,.1f};float niebla=0;float pen=9;float lsom=6;float grosor=.12f;f3 contra{0,0,0};f3 cL{0,0,1};};
struct Tex{int w=0,h=0;std::vector<float>d;void lee(const char*f,int W,int H){w=W;h=H;d.resize((size_t)w*h);std::vector<unsigned char>b((size_t)w*h);FILE*q=fopen(f,"rb");if(!q||fread(b.data(),1,b.size(),q)!=b.size()){fprintf(stderr,"falta %s\n",f);exit(2);}fclose(q);for(size_t i=0;i<b.size();i++)d[i]=b[i]/255.f;}
  vf en(vf u,vf z)const{vf x=clamp(u*(float)w-.5f,0,w-1.01f),y=clamp(z*(float)h-.5f,0,h-1.01f);vf ix=vfloor(x),iy=vfloor(y);vf fx=x-ix,fy=y-iy;vi k=toi(iy)*w+toi(ix);auto g=[&](vi i){return recoge(d.data(),i);};return mix(mix(g(k),g(k+1),fx),mix(g(k+w),g(k+w+1),fx),fy);}};
// Escena E: d(p) distancia · mat(p,n,rd) material · fondo(rd) · luz · cerca/lejos · opcional vidrio(p) + tinteVidrio
template<class E> static void traza(Buf&B,E&e,const Cam&c){const Luz&z=e.luz;V3 L=v(nrm(z.L)),Lc=v(z.c),CI=v(z.cielo),SU=v(z.suelo),CL=v(nrm(z.cL)),CC=v(z.contra);
  static const float J2X[2]={.25f,.75f},J2Y[2]={.3f,.8f};
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<HT;y++){alignas(64) float ix[16];for(int x=0;x<WD;x+=16){for(int j=0;j<16;j++)ix[j]=x+j;vf X=carga(ix);V3 ac=v3(0,0,0);vf zz=F(1e9f);
    for(int s=0;s<SPP;s++){float jx=SPP==1?.5f:J2X[s],jy=SPP==1?.5f:J2Y[s];vf u=((X+jx)/(float)WD*2.f-1.f)*(c.tv*c.asp),w=F((1.f-(y+jy)/HT*2.f)*c.tv);V3 rd=norm(v3(u*c.r.x+w*c.u.x+c.f.x,u*c.r.y+w*c.u.y+c.f.y,u*c.r.z+w*c.u.z+c.f.z));V3 ro=v(c.C);
      auto marcha=[&](auto&&D,vf t0,vf tm,vi vivo,int N,vi&H,float paso){vf t=t0;H=CERO;float px=c.tv*2.f/HT*.7f;for(int i=0;i<N;i++){vf d=D(ro+rd*t);vi h=(d<px*t)&vivo;H=H|h;vivo=vivo&~h;vivo=vivo&(t<tm);if(!any(vivo))break;t=vivo?t+d*paso:t;}return t;};
      vi H,todo=F(0)<F(1);vf t=marcha([&](V3 p){return e.d(p);},F(e.cerca),F(e.lejos),todo,e.pasos,H,e.paso);V3 fo=e.fondo(rd);V3 col=fo;
      if(any(H)){V3 p=ro+rd*t;float h=e.eps;vf a=e.df(p+v3(h,-h,-h)),b=e.df(p+v3(-h,-h,h)),cc=e.df(p+v3(-h,h,-h)),d=e.df(p+v3(h,h,h));V3 n=norm(v3(a-b-cc+d,cc+d-a-b,b+d-a-cc));
        Mat m=e.mat(p,n,rd);
        vf nl=dot(n,L),so=F(1);{vf st=F(z.lsom*.004f)+t*.0008f;vi vv=H&((nl>0.f)|(m.sss>0.f));V3 po=p+n*(z.lsom*.003f);for(int i=0;i<e.psom;i++){vf dd;if constexpr(requires{e.ds(po);})dd=e.ds(po+L*st);else dd=e.d(po+L*st);so=vv?vmin(so,z.pen*dd/st):so;vv=vv&(so>.005f)&(st<z.lsom);if(!any(vv))break;st=st+clamp(dd,z.lsom*.008f,z.lsom*.12f);}so=sat(so);so=so*so*(3.f-2.f*so);}
        vf ao=F(0);float ea=z.lsom*.012f;for(int i=1;i<=5;i++){float k=ea*i*i*.42f;ao+=(F(k)-e.d(p+n*k))*(1.f/(i*1.f))/ (ea*2.1f);}ao=clamp(1.f-ao*.62f,.06f,1.f);
        vf dif=sat(nl)*so;vf th=F(0);if(any(m.sss>0.f)){float g=z.grosor;vf q=sat(e.d(p+L*g)/g*.5f+.5f)*.6f+sat(e.d(p+L*g*.35f)/(g*.35f)*.5f+.5f)*.4f;th=m.sss*(q*(.35f+.65f*so)*(.55f+.45f*sat(nl*.5f+.5f)));}
        V3 hv=norm(L-rd);vf nh=sat(dot(n,hv)),nv=sat(-dot(n,rd)),r2=m.rug*m.rug;r2=vmax(r2*r2,1e-4f);vf q=nh*nh*(r2-1.f)+1.f;vf D=r2/(q*q*3.14159f);vf fr=vexp(vlog(vmax(1.f-nv,1e-5f))*5.f);vf fh=vexp(vlog(vmax(1.f-sat(dot(hv,L)),1e-5f))*5.f);vf sp=D*(m.esp+(1.f-m.esp)*fh)*.25f/vmax(nv*.7f+.3f,.1f)*sat(nl)*so;
        vf up=n.y*.5f+.5f;V3 am=mix(SU,CI,up);V3 rf=rd-n*(2.f*dot(n,rd));vf rup=sst(-.3f,.5f,rf.y);V3 re=e.reflejo(rf);(void)rup;vf kr=(m.esp+(vmax(1.f-m.rug,m.esp)-m.esp)*fr)*(1.f-m.rug*.75f)*ao;
        vf co=sat(dot(n,CL));co=co*co*fr*0.f+vexp(vlog(vmax(1.f-nv,1e-5f))*2.5f)*sat(dot(n,CL)*.6f+.4f)*ao;
        col=m.a*(Lc*dif+am*ao+Lc*th)+Lc*sp+re*kr+CC*(co*.25f)+CC*m.a*(co*2.f)+m.ce*m.emi; if(z.niebla>0){vf k=1.f-vexp(-t*t*(z.niebla*z.niebla));col=mix(col,fo,k);} col=sel(H,col,fo);zz=vmin(zz,H?t*dot(rd,v(c.f)):F(1e9f));}
      if(e.hayVidrio){vf tm=H?t:F(e.lejos);vi G;vf tg=marcha([&](V3 p){return e.vidrio(p);},F(e.cerca),tm,todo,90,G,.9f);G=G&(tg<tm);if(any(G)){V3 p=ro+rd*tg;float h=e.eps;vf a=e.vidrio(p+v3(h,-h,-h)),b=e.vidrio(p+v3(-h,-h,h)),cc=e.vidrio(p+v3(-h,h,-h)),d=e.vidrio(p+v3(h,h,h));V3 n=norm(v3(a-b-cc+d,cc+d-a-b,b+d-a-cc));vf nv=sat(-dot(n,rd));vf fr=vexp(vlog(vmax(1.f-nv,1e-5f))*3.f);
          vf ts=tg+e.eps*8.f;vi vv=G;vf gr=F(0);for(int i=0;i<40;i++){vf dd=-e.vidrio(ro+rd*ts);vv=vv&(dd>e.eps)&(ts<tm);if(!any(vv))break;ts=vv?ts+vmax(dd,e.eps*3.f):ts;}gr=ts-tg;
          V3 hv=norm(L-rd);vf nh=sat(dot(n,hv));vf sp=vexp(vlog(vmax(nh,1e-4f))*220.f)*2.2f+vexp(vlog(vmax(nh,1e-4f))*26.f)*.10f;V3 c2=e.pasaVidrio(col,p,n,rd,gr,fr,nv,sp);col=sel(G,c2,col);zz=vmin(zz,G?tg*dot(rd,v(c.f))*1.02f:F(1e9f));}}
      col=v3(clamp(col.x,0,40),clamp(col.y,0,40),clamp(col.z,0,40));ac=ac+col*F(1.f/SPP);}
    alignas(64) float r[16],g[16],b[16],zf[16];guarda16(r,ac.x);guarda16(g,ac.y);guarda16(b,ac.z);guarda16(zf,zz);for(int j=0;j<16&&x+j<WD;j++){float*q=B.at(x+j,y);q[0]=r[j];q[1]=g[j];q[2]=b[j];B.z[(size_t)y*WD+x+j]=zf[j];}}}}
struct Base{Luz luz;float cerca=.05f,lejos=40,eps=.0015f,paso=.9f;int pasos=120,psom=26;bool hayVidrio=false;V3 fondo(V3)const{return v3(0,0,0);}V3 reflejo(V3 d)const{vf u=sst(-.25f,.45f,d.y);return mix(v(luz.suelo),v(luz.cielo),u);}vf vidrio(V3)const{return F(1e3f);}V3 pasaVidrio(V3 c,V3,V3,V3,vf,vf,vf,vf)const{return c;}};
// ---- profundidad de campo
static void dof(Buf&B,const Cam&c){if(c.ap<=0)return;Buf A=B;const float mxr=26*U();const int N=44;static float ox[64],oy[64],od[64];for(int i=0;i<N;i++){float r=std::sqrt((i+.5f)/N),a=i*2.39996323f;ox[i]=r*std::cos(a);oy[i]=r*std::sin(a);od[i]=r;}
  std::vector<float> R((size_t)WD*HT);for(size_t i=0;i<R.size();i++){float z=std::min(A.z[i],1e6f);R[i]=std::min(mxr,c.ap*HT*std::fabs(1/c.foco-1/z)*c.foco);} 
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){size_t k=(size_t)y*WD+x;float r0=R[k],z0=A.z[k];float rm=r0;for(int j=0;j<8;j++){int X=x+(int)(ox[j*5+3]*mxr),Y=y+(int)(oy[j*5+3]*mxr);if(X<0||Y<0||X>=WD||Y>=HT)continue;size_t q=(size_t)Y*WD+X;if(A.z[q]<z0*.98f)rm=std::max(rm,R[q]);}if(rm<.7f)continue;
    float s[3]={A.c[k*3],A.c[k*3+1],A.c[k*3+2]},w=1;float an=azar(x*31+y*977,3)*6.283f,ca=std::cos(an),sa=std::sin(an);for(int i=0;i<N;i++){float dx=(ox[i]*ca-oy[i]*sa)*rm,dy=(oy[i]*ca+ox[i]*sa)*rm;int X=(int)(x+dx+.5f),Y=(int)(y+dy+.5f);if(X<0||Y<0||X>=WD||Y>=HT)continue;size_t q=(size_t)Y*WD+X;float rs=R[q];if(A.z[q]>z0*1.02f)rs=std::min(rs,r0*1.2f);float a=std::min(1.f,std::max(0.f,rs-od[i]*rm+1.f));s[0]+=A.c[q*3]*a;s[1]+=A.c[q*3+1]*a;s[2]+=A.c[q*3+2]*a;w+=a;}
    float*o=B.at(x,y);o[0]=s[0]/w;o[1]=s[1]/w;o[2]=s[2]/w;}}
// ---- trazos sobre la imagen con prueba de profundidad (flagelos, hilos de luz)
static void trazo(Buf&b,float x0,float y0,float x1,float y1,float r,f3 col,float al,float z,bool suma=false){float dx=x1-x0,dy=y1-y0,l2=dx*dx+dy*dy+1e-6f;int X0=std::max(0,(int)(std::min(x0,x1)-r-2)),X1=std::min(WD-1,(int)(std::max(x0,x1)+r+2)),Y0=std::max(0,(int)(std::min(y0,y1)-r-2)),Y1=std::min(HT-1,(int)(std::max(y0,y1)+r+2));
  for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){float px=x+.5f-x0,py=y+.5f-y0,h=std::min(1.f,std::max(0.f,(px*dx+py*dy)/l2));float ex=px-dx*h,ey=py-dy*h,d=std::sqrt(ex*ex+ey*ey);float a=std::min(1.f,std::max(0.f,r-d+.5f))*al;if(a<=0)continue;if(z>b.z[(size_t)y*WD+x]*1.01f)continue;float*q=b.at(x,y);float s=1-.45f*(d/r)*(d/r);if(suma){q[0]+=col.x*a;q[1]+=col.y*a;q[2]+=col.z*a;}else{q[0]=q[0]*(1-a)+col.x*s*a;q[1]=q[1]*(1-a)+col.y*s*a;q[2]=q[2]*(1-a)+col.z*s*a;}}}
static void linea3(Buf&B,const Cam&c,const std::vector<f3>&p,float r0,float r1,f3 col,float al,bool suma=false){for(size_t i=0;i+1<p.size();i++){float a,b,za,d,e,zb;if(!proy(c,p[i],a,b,za)||!proy(c,p[i+1],d,e,zb))continue;float k=(i+.5f)/(p.size()-1);float r=(r0+(r1-r0)*k)/(.5f*(za+zb))/c.tv*HT*.5f;float al2=al;if(r<.8f*U()){al2*=r/(.8f*U());r=.8f*U();}trazo(B,a,b,d,e,r,col,al2,.5f*(za+zb),suma);}}
static void mancha(Buf&b,float cx,float cy,float r,f3 c,float z=0){int X0=std::max(0,(int)(cx-3*r)),X1=std::min(WD-1,(int)(cx+3*r)),Y0=std::max(0,(int)(cy-3*r)),Y1=std::min(HT-1,(int)(cy+3*r));for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){if(z>b.z[(size_t)y*WD+x]*1.02f)continue;float d=((x-cx)*(x-cx)+(y-cy)*(y-cy))/(r*r);if(d>9)continue;float a=std::exp(-d*1.6f)-.000001f;float*q=b.at(x,y);q[0]+=c.x*a;q[1]+=c.y*a;q[2]+=c.z*a;}}
