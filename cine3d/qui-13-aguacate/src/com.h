#pragma once
#include "nucleo.h"
#include "env.h"
#include "moles.h"
#define NOI __attribute__((noinline))
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf bor(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);}
static inline vf gran(V3 p){return noise3(p)*.5f+noise3(p*2.3f)*.3f+noise3(p*5.1f)*.2f;}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline void cual(vf&d,vf&id,vf x,float k){id=x<d?F(k):id;d=vmin(d,x);}
static inline vf disco(V3 q,float R,float h,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-(R-r),y=vabs(q.y)-(h-r);vf X=vmax(x,0.f),Y=vmax(y,0.f);return vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-r;}
static inline vf aro(V3 q,float R,float r){vf x=vsqrt(q.x*q.x+q.z*q.z)-R;return vsqrt(x*x+q.y*q.y)-r;}
static inline V3 yz(V3 q){return v3(q.x,q.z,q.y);} // disco con eje z
static inline V3 xy(V3 q){return v3(q.y,q.x,q.z);} // disco con eje x
static inline float lg(f3 a){return std::sqrt(dot(a,a));}
static inline f3 gy(f3 p,float a){float c=std::cos(a),s=std::sin(a);return{p.x*c-p.z*s,p.y,p.z*c+p.x*s};} static inline f3 gx(f3 p,float a){float c=std::cos(a),s=std::sin(a);return{p.x,p.y*c-p.z*s,p.z*c+p.y*s};} static inline f3 gz(f3 p,float a){float c=std::cos(a),s=std::sin(a);return{p.x*c-p.y*s,p.y*c+p.x*s,p.z};}
struct Ll{float t;f3 C,A;float fov;};
static Cam llave(const std::vector<Ll>&k,float t,float ap=.004f){Ll r=k.back();if(t<=k[0].t)r=k[0];else for(size_t i=0;i+1<k.size();i++)if(t<k[i+1].t){float s=lin(k[i].t,k[i+1].t,t);s=.35f*s+.65f*s*s*(3-2*s);r={t,mx(k[i].C,k[i+1].C,s),mx(k[i].A,k[i+1].A,s),mx(k[i].fov,k[i+1].fov,s)};break;}return mira(r.C,r.A,r.fov,0,ap);}
static void barra(const Cam&c,float largo,float a){BARpx=largo/c.foco/c.tv*HT*.5f;BARa=a;}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD,Y=std::fmod(azar(i,2)*HT-t*(6+14*azar(i,3))*U()+4*HT,(float)HT);mancha(B,X+std::sin(t*.7f+i)*8*U(),Y,(1.2f+2.6f*azar(i,4))*U(),col*(.4f+azar(i,5)),0);}}
static V3 madera(V3 p){vf tb=vfloor(p.x/1.15f+.5f);vf gx=p.x*9.f+fbm(p.x*2.2f+tb*7.f,p.z*.55f,4)*7.f;vf ve=fbm(gx,p.z*.9f+tb*3.f,4),fi=noise(p.x*90.f,p.z*3.5f);V3 c=mix(rgb(.105f,.050f,.024f),rgb(.27f,.145f,.070f),ve*.85f+fi*.22f);vf ju=vabs(p.x/1.15f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);return c*(.22f+.78f*sst(.003f,.014f,ju));}
static vf pol2(vf x,vf y,const float(*P)[2],int n){vf d=F(1e9f);vf s=F(1);for(int i=0,j=n-1;i<n;j=i++){float ex=P[j][0]-P[i][0],ey=P[j][1]-P[i][1];vf wx=x-P[i][0],wy=y-P[i][1];vf h=sat((wx*ex+wy*ey)*(1/(ex*ex+ey*ey)));vf bx=wx-h*ex,by=wy-h*ey;d=vmin(d,bx*bx+by*by);vi a=y>=P[i][1],b=y<P[j][1],c=(wy*ex)<(wx*ey)?F(1)>F(0):F(0)>F(1);/*cruce*/vi c2=(ex*wy)>(ey*wx);(void)c;vi t=(a&b&c2)|(~a&~b&~c2);s=t?-s:s;}return s*vsqrt(d);}
// ---- gas: velo con volumen (el gas real es invisible; aquí se pinta) y puntos amarillos = etil mercaptano
static float rn(float x,float y,float z){auto h=[](int a,int b,int c){unsigned q=a*374761393u+b*668265263u+c*2147483647u*3u;q=(q^(q>>13))*1274126177u;return ((q^(q>>16))&0xffff)/65536.f;};float ix=std::floor(x),iy=std::floor(y),iz=std::floor(z),fx=x-ix,fy=y-iy,fz=z-iz;fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);fz=fz*fz*(3-2*fz);int a=ix,b=iy,c=iz;auto L=[&](int k){return mx(mx(h(a,b,k),h(a+1,b,k),fx),mx(h(a,b+1,k),h(a+1,b+1,k),fx),fy);};return mx(L(c),L(c+1),fz);}
template<class D> static void gasvol(Buf&B,const Cam&c,D dens,f3 col,float y0,float y1,float tmax,int N=12){
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float u=((x+.5f)/WD*2-1)*c.tv*c.asp,w=(1-(y+.5f)/HT*2)*c.tv;f3 rd=nrm(c.r*u+c.u*w+c.f);float t0=.05f,t1=std::min(tmax,B.z[(size_t)y*WD+x]/dot(rd,c.f));float iy=1/(std::fabs(rd.y)<1e-5f?1e-5f:rd.y),a=(y0-c.C.y)*iy,b=(y1-c.C.y)*iy;t0=std::max(t0,std::min(a,b));t1=std::min(t1,std::max(a,b));if(t1<=t0)continue;float ds=(t1-t0)/N,s=0,j=.5f+.5f*(azar(x*31+y*977,7)-.5f);for(int i=0;i<N;i++)s+=dens(c.C+rd*(t0+(i+j)*ds));s*=ds;if(s<1e-4f)continue;float k=1-std::exp(-s);float*q=B.at(x,y);q[0]=q[0]*(1-.55f*k)+col.x*k;q[1]=q[1]*(1-.55f*k)+col.y*k;q[2]=q[2]*(1-.55f*k)+col.z*k;}}
static const f3 AMA={1.9f,1.25f,.10f};
static void punto(Buf&B,const Cam&c,f3 p,float r,float a){float x,y,z;if(a<.01f||!proy(c,p,x,y,z)||z<.1f)return;float R=std::max(1.3f*U(),r/z/c.tv*HT*.5f);R=std::min(R,60*U());mancha(B,x,y,R,AMA*(1.2f*a),z);mancha(B,x,y,R*3.4f,AMA*(.10f*a),z);}
// ---- moléculas en bolas y varillas con su forma real
struct Ins{const Mo*m;f3 c;float s,ay,ax,az_;float glow=0;f3 a(f3 q)const{return c+gz(gx(gy(q*s,ay),ax),az_);}};
struct Mols{std::vector<Ins> v_;struct P{f3 p[14];};std::vector<P> w;
  void arma(){w.resize(v_.size());for(size_t i=0;i<v_.size();i++)for(int k=0;k<v_[i].m->n;k++)w[i].p[k]=v_[i].a(v_[i].m->a[k].p);}
  void dist(const V3&p,vf&d,vf&id,vf*qu=nullptr)const{static const float R[3]={.62f,.42f,.86f};for(size_t i=0;i<v_.size();i++){const Ins&e=v_[i];vf bo=len(p-v(e.c))-e.m->R*e.s;if(!any(bo<d))continue;vf d0=d;for(int k=0;k<e.m->n;k++)cual(d,id,len(p-v(w[i].p[k]))-R[e.m->a[k].e]*e.s,20+e.m->a[k].e);for(int k=0;k<e.m->m;k++)cual(d,id,cap(p,w[i].p[e.m->u[k].a],w[i].p[e.m->u[k].b],.17f*e.s),23);if(qu)*qu=d<d0?F((float)i):*qu;}}
  static Mat mat(vf id,vf nv,vf glow){Mat C=mate(rgb(.060f,.066f,.080f),.30f,.06f),H=mate(rgb(.74f,.77f,.80f),.32f,.05f,.2f),S=mate(rgb(.95f,.62f,.02f),.28f,.06f,.4f);C.emi=bor(nv,3.f)*.5f;C.ce=rgb(.25f,.45f,.70f);S.emi=bor(nv,2.f)*.4f+.12f+glow*1.3f;S.ce=rgb(1.f,.68f,.05f);Mat v=mate(rgb(.30f,.32f,.36f),.35f,.06f);Mat m=elige(id>22.5f,v,S);m=elige(id<21.5f,H,m);return elige(id<20.5f,C,m);}
};
// ---- flama pequeña de quemador: cono claro adentro, manto azul afuera, doblada hacia arriba
static void llamita(Buf&B,const Cam&c,f3 b,f3 e,float w,float g){float x0,y0,z0,x1,y1,z1,xm,ym,zm;f3 m=b+f3{(e.x-b.x)*.80f,(e.y-b.y)*.30f,(e.z-b.z)*.80f};if(g<=.01f||!proy(c,b,x0,y0,z0)||!proy(c,e,x1,y1,z1)||!proy(c,m,xm,ym,zm))return;float W=w/z0/c.tv*HT*.5f;int X0=std::max(0,(int)(std::min(x0,std::min(x1,xm))-W*1.5f)),X1=std::min(WD-1,(int)(std::max(x0,std::max(x1,xm))+W*1.5f)),Y0=std::max(0,(int)(std::min(y1,y0)-W*1.5f)),Y1=std::min(HT-1,(int)(std::max(y0,y1)+W*1.5f));const int N=10;float px[N+1],py[N+1];for(int i=0;i<=N;i++){float q=i/(float)N;px[i]=(1-q)*(1-q)*x0+2*q*(1-q)*xm+q*q*x1;py[i]=(1-q)*(1-q)*y0+2*q*(1-q)*ym+q*q*y1;}
  for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){if(z0>B.z[(size_t)y*WD+x]*1.01f)continue;float bd=1e9f,bq=0;for(int i=0;i<N;i++){float dx=px[i+1]-px[i],dy=py[i+1]-py[i],h=((x-px[i])*dx+(y-py[i])*dy)/(dx*dx+dy*dy+1e-6f);h=std::min(1.f,std::max(0.f,h));float ex=x-px[i]-dx*h,ey=y-py[i]-dy*h,d=ex*ex+ey*ey;if(d<bd){bd=d;bq=(i+h)/N;}}bd=std::sqrt(bd);float pf=W*(.50f+1.1f*std::sqrt(bq))*std::pow(std::max(0.f,1-bq),.62f)+.3f;float a=bd/pf;float s=1-ss(.65f,1.1f,a);float ci=bq<.42f?bd/(W*.62f*(1-bq/.42f)+.2f):9;float k=1-ss(.7f,1.05f,ci);float*o=B.at(x,y);f3 q=f3{.045f,.16f,.95f}*(s*(.55f+.8f*a*a)*(1-.45f*bq))+f3{.25f,.85f,1.25f}*(k*1.0f);o[0]+=q.x*g;o[1]+=q.y*g;o[2]+=q.z*g;}}
// ---- mano: palma hacia +z, dedos hacia +y, pulgar en +x (1 = 10 cm)
static vf manoG(V3 q,float cu,vf&id,float lm=5.4f){vf d=caja(q,.40f,.45f,.14f,.13f);static const float X[4]={-.30f,-.10f,.10f,.29f},L[4]={.66f,.80f,.86f,.76f};float c1=std::cos(cu),s1=std::sin(cu),c2=std::cos(2*cu),s2=std::sin(2*cu),c3=std::cos(2.7f*cu),s3=std::sin(2.7f*cu);for(int i=0;i<4;i++){f3 k={X[i],.38f,0},m=k+f3{0,c1,s1}*(L[i]*.46f),n=m+f3{0,c2,s2}*(L[i]*.32f),e=n+f3{0,c3,s3}*(L[i]*.24f);vf f=vmin(vmin(cono(q,k,m,.105f,.095f),cono(q,m,n,.095f,.086f)),cono(q,n,e,.086f,.074f));d=smin(d,f,.045f);}
  d=smin(d,vmin(cono(q,{.30f,-.25f,.02f},{.56f,.08f,.12f},.155f,.110f),cono(q,{.56f,.08f,.12f},{.60f,.42f,.24f},.110f,.085f)),.08f);d=smin(d,cono(q,{0,-.40f,0},{0,-1.5f,-.10f},.24f,.30f),.14f);id=F(0);vf m=cono(q,{0,-1.15f,-.07f},{0,-lm,-.5f},.40f,.30f+.055f*lm);id=m<d?F(1):id;return vmin(d,m)*.9f;}
static Mat matMano(V3 q,vf id){vf n=noise3(q*9.f);V3 a=mix(rgb(.46f,.235f,.150f),rgb(.56f,.31f,.21f),n);a=mixc(a,rgb(.60f,.27f,.20f),sst(.7f,1.2f,q.y)*.35f);Mat P=mate(a,.42f,.045f,.30f);V3 t=rgb(.055f,.16f,.23f)*(.75f+.5f*noise(q.x*40.f,q.y*40.f));return elige(id<.5f,P,mate(t,.8f,.03f));}
