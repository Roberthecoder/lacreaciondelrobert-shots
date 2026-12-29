#pragma once
#include "env.h"
#include <algorithm>
static float T=0; // segundo del video
static Tex PAN; // pantalla del celular
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline void cual(vf&d,vf&id,vf e,float i){id=e<d?F(i):id;d=vmin(d,e);}
static inline vf rho2(vf a,vf b){return vsqrt(a*a+b*b);}
static vf gran(V3 p){return noise3(p*3.1f)*.45f+noise3(p*8.7f)*.33f+noise3(p*23.f)*.22f;}
// ---- cielo de día con nubes; d = hacia dónde se mira (y arriba)
static V3 cielo(V3 d){vf y=sat(d.y);V3 c=mix(rgb(.62f,.86f,1.18f),rgb(.17f,.42f,1.02f),vsqrt(y));vf k=1.f/(vmax(d.y,.02f)+.22f);vf x=d.x*k*1.15f,z=d.z*k*1.15f;vf n=fbm(x*1.5f+3.7f,z*1.5f+1.3f,5);vf m=fbm(x*.62f+9.1f,z*.62f+4.2f,3);vf nu=sst(.50f,.80f,n+(m-.46f)*.9f);c=mix(c,rgb(1.18f,1.22f,1.28f),nu*.62f);return c;}
// ================= LAS MANCHITAS: una sola lista de formas; se ven igual flotando en el gel que como sombra en la vista
struct Mosca{std::vector<f3> p;float r;f3 c;int tipo;float lag,fz;}; // tipo 0 hebra, 1 anillo/punto
static std::vector<Mosca> MO;static void haceMoscas(){auto heb=[&](int s,float L,float r,f3 c,float curva,float lag,float fz){Mosca m;m.r=r;m.c=c;m.tipo=0;m.lag=lag;m.fz=fz;float a=azar(s,1)*6.28f,x=0,y=0,z=0;int n=13;std::vector<f3> q;for(int i=0;i<n;i++){q.push_back({x,y,z});a+=(azar(s,i+5)-.5f)*curva+.22f*(azar(s,2)>.5f?1:-1);x+=std::cos(a)*L/n;y+=std::sin(a)*L/n;z+=(azar(s,i+40)-.5f)*L/n*.7f;}{std::vector<f3> s;for(int i=0;i+1<n;i++)for(int k=0;k<2;k++){f3 a0=q[std::max(0,i-1)],a1=q[i],a2=q[i+1],a3=q[std::min(n-1,i+2)];float u=k*.5f;s.push_back((a1*2+(a2-a0)*u+(a0*2-a1*5+a2*4-a3)*(u*u)+(a1*3-a0-a2*3+a3)*(u*u*u))*.5f);}s.push_back(q[n-1]);q=s;n=q.size();}f3 g{0,0,0};for(auto&w:q)g=g+w*(1.f/n);for(auto&w:q)w=w-g;m.p=q;MO.push_back(m);};
  // coordenadas: 1 = el ancho de la pantalla, desde el centro de la mirada
  heb(8,.56f,.0125f,{-.20f,.27f,0},1.5f,1.f,1.f);heb(11,.40f,.0105f,{.24f,.05f,0},2.4f,.8f,.95f);heb(23,.62f,.0085f,{-.17f,-.37f,0},1.3f,1.2f,.8f);heb(31,.27f,.0125f,{.27f,.47f,0},2.9f,.9f,.8f);heb(47,.34f,.0095f,{-.31f,-.02f,0},2.0f,1.1f,.75f);
  float P[9][3]={{.10f,.33f,.017f},{-.17f,.13f,.013f},{.34f,-.20f,.016f},{-.36f,.45f,.012f},{.07f,-.43f,.015f},{-.25f,-.42f,.013f},{.03f,.56f,.012f},{.37f,.24f,.011f},{-.12f,.44f,.010f}};for(auto&q:P){Mosca m;m.p={{0,0,0}};m.r=q[2];m.c={q[0],q[1],0};m.tipo=1;m.lag=.7f+q[2]*30;m.fz=.7f;MO.push_back(m);}}
// la mirada: puntos (t, giro, altura) con saltos rápidos y pausas
struct Mir{float t,y,p;};
static void mirada(const Mir*m,int n,float t,float&y,float&p){y=m[0].y;p=m[0].p;for(int i=1;i<n;i++){float d=.16f+1.1f*std::sqrt((m[i].y-m[i-1].y)*(m[i].y-m[i-1].y)+(m[i].p-m[i-1].p)*(m[i].p-m[i-1].p));d=std::min(d,1.25f);float k=ss(m[i].t,m[i].t+d,t);y+=(m[i].y-m[i-1].y)*k;p+=(m[i].p-m[i-1].p)*k;}}
struct Res{float x=0,y=0;}; // cuánto se quedan atrás las manchitas respecto a la mirada
static Res atras(const Mir*m,int n,float t,float t0,float w=5.2f,float z=.34f){float x,y,vx=0,vy=0;mirada(m,n,t0,x,y);float dt=1/160.f;float gy=x,gp=y;for(float s=t0;s<t;s+=dt){mirada(m,n,s,gy,gp);vx+=(w*w*(gy-x)-2*z*w*vx)*dt;vy+=(w*w*(gp-y)-2*z*w*vy)*dt;x+=vx*dt;y+=vy*dt;}mirada(m,n,t,gy,gp);return{x-gy,y-gp};}
// sombras vistas desde adentro: bordes oscuros suaves, centro claro y halo (difracción), nunca negras
static void manchitas(Buf&B,float t,Res a,float fz,float ppr,int extra=0,float ex=0){int N=(int)MO.size()+extra;std::vector<float> ac((size_t)WD*HT,0.f);
  for(int j=0;j<N;j++){Mosca m;float k=1;if(j<(int)MO.size())m=MO[j];else{int e=j-MO.size();float na=azar(e,71)*.85f;k=ss(na,na+.10f,ex);if(k<=0)continue;m.tipo=1;m.p={{0,0,0}};m.r=.0055f+.011f*azar(e,72)*azar(e,75);m.c={(azar(e,73)-.5f)*1.0f,(azar(e,74)-.5f)*1.6f,0};m.lag=.6f+azar(e,76)*.8f;m.fz=1.5f+azar(e,77);if(e%6==0){m=MO[e/6%5];m.c={(azar(e,73)-.5f)*.9f,(azar(e,74)-.5f)*1.5f,0};m.fz=1.6f;float c=std::cos(e*1.7f),s=std::sin(e*1.7f);for(auto&q:m.p)q={(q.x*c-q.y*s)*.6f,(q.y*c+q.x*s)*.6f,0};}}
    float g=.10f*std::sin(t*.5f+j*1.7f),cg=std::cos(g),sg=std::sin(g);float ox=WD*(.5f+m.c.x+.018f*std::sin(t*.63f+j*2.1f))+a.x*m.lag*ppr,oy=HT*.5f-WD*(m.c.y+.022f*std::sin(t*.41f+j*1.3f))-a.y*m.lag*ppr;
    std::vector<f3> q;for(size_t i=0;i<m.p.size();i++){f3 w=m.p[i];float o=.010f*std::sin(t*1.1f+i*.7f+j);w.x+=o;w.y+=.008f*std::cos(t*.9f+i*.6f+j);q.push_back({ox+(w.x*cg-w.y*sg)*WD,oy-(w.y*cg+w.x*sg)*WD,m.r*WD*(.8f+.35f*azar(j*31+i,9))});}
    float x0=1e9,x1=-1e9,y0=1e9,y1=-1e9,M=m.r*WD*4.2f+2;for(auto&w:q){x0=std::min(x0,w.x-M);x1=std::max(x1,w.x+M);y0=std::min(y0,w.y-M);y1=std::max(y1,w.y+M);}int X0=std::max(0,(int)x0),X1=std::min(WD-1,(int)x1),Y0=std::max(0,(int)y0),Y1=std::min(HT-1,(int)y1);
    #pragma omp parallel for schedule(dynamic,8)
    for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){float px=x+.5f,py=y+.5f,u=99;if(q.size()==1)u=std::sqrt((px-q[0].x)*(px-q[0].x)+(py-q[0].y)*(py-q[0].y))/q[0].z;else for(size_t i=0;i+1<q.size();i++){float bx=q[i+1].x-q[i].x,by=q[i+1].y-q[i].y,h=std::min(1.f,std::max(0.f,((px-q[i].x)*bx+(py-q[i].y)*by)/(bx*bx+by*by+1e-6f)));float ex2=px-q[i].x-bx*h,ey=py-q[i].y-by*h;u=std::min(u,std::sqrt(ex2*ex2+ey*ey)/(q[i].z+(q[i+1].z-q[i].z)*h));}
      if(u>4)continue;float v=.34f*std::exp(-(u-1.f)*(u-1.f)*7.f)+.12f*std::exp(-u*u*.5f)-.16f*std::exp(-u*u*5.f)-.085f*std::exp(-(u-1.9f)*(u-1.9f)*6.f)+(m.tipo?.07f*std::exp(-(u-2.7f)*(u-2.7f)*8.f):0.f);if(j>=(int)MO.size())v+=.24f*std::exp(-u*u*1.4f);ac[(size_t)y*WD+x]+=v*m.fz*k;}}
  #pragma omp parallel for
  for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float v=ac[(size_t)y*WD+x]*fz;if(v==0)continue;v=v>0?1.f-std::exp(-v):v;float*o=B.at(x,y);o[0]*=1-v;o[1]*=1-v*.97f;o[2]*=1-v*.90f;}}
// manchitas en 3D: tubos translúcidos; esc = tamaño, y hacia el fondo de la pantalla del ojo
static vf tubos(V3 q,int i,float esc,float gr){const Mosca&m=MO[i];float R=0;for(auto&w:m.p)R=std::max(R,std::sqrt(dot(w,w)));vf b=len(q)-(R+m.r*2)*esc;if(!any(b<.12f*esc))return b+.02f*esc;vf d=F(9e3f);if(m.p.size()==1){d=len(q)-m.r*esc*gr;}else for(size_t k=0;k+1<m.p.size();k++)d=smin(d,cono(q,m.p[k]*esc,m.p[k+1]*esc,m.r*esc*gr*(.8f+.35f*azar(i*31+(int)k,9)),m.r*esc*gr*(.8f+.35f*azar(i*31+(int)k+1,9))),.012f*esc);return d;}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD+30*std::sin(t*.3f+i)*U(),Y=std::fmod(azar(i,2)*HT-t*(8+16*azar(i,3))*U()+40*HT,(float)HT);mancha(B,X,Y,(1.2f+2.8f*azar(i,4))*U(),col*(.4f+azar(i,5)),2.f+5.f*azar(i,6));}}
