#pragma once
// Piezas compartidas del shot: punto de tejido, suéter, hebras sueltas. El suéter coral es lo que se sigue de principio a fin.
#include "nucleo.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline vf borde(vf nv,float e){return vexp(vlog(vmax(1.f-nv,1e-4f))*e);}
static inline V3 chueco(V3 p){return rx(ry(p,.73f),.61f);} // gira la cuadrícula del ruido para que no se note
static inline float vol01(float x){return x-std::floor(x);}
static const f3 CORAL={.80f,.150f,.075f},CREMA={.78f,.66f,.48f};
static inline float lz(float a,float b,float t){return a*std::pow(b/a,t);} // acercamiento parejo (escala logarítmica)
// punto jersey: columnas de «V» (ref. foto de suéter tejido). u = columna, v = renglón. Devuelve altura 0..1
static inline vf punto(vf u,vf v){vf x=vabs(fract(u)-.5f);vf y=fract(v+x*1.25f)-.5f;vf a=(x-.25f)*4.f;vf h=vsqrt(vmax(1.f-a*a*.92f,0.f));vf b=vsqrt(vmax(1.f-y*y*3.6f,0.f));return h*(.35f+.65f*b);}
static inline vf resorte(vf u){vf a=vcos(u*6.2831853f);return .5f+.5f*a;} // elástico de puños y cuello
struct Tela{vf d,u,v,rib,raya,den;}; // distancia y coordenadas del tejido
// Suéter extendido y arrugado. q: derecha +x, arriba +y, el frente mira a -z. fas mueve los pliegues.
static Tela sueter(V3 q,float fas,float arr=1,float apl=0){if(apl>0){q.y=q.y*(1.f/mx(1.f,.52f,apl));arr=arr*mx(1.f,1.9f,apl);}
  q.z=q.z+(.13f*vsin(q.x*2.3f+fas)+.11f*vsin(q.y*2.9f+fas*1.3f+q.x*1.1f)+.05f*vsin(q.x*5.3f-q.y*4.1f+fas*.7f))*arr;q.x=q.x+.07f*arr*vsin(q.y*3.1f+fas*.8f);q.y=q.y+.05f*arr*vsin(q.x*3.4f+fas);
  Tela o;vf ax=vabs(q.x);vf yb=q.y+.20f*vmax(ax-.18f,0.f);vf d=caja(v3(q.x*(1.f+.07f*q.y),yb+.05f,q.z),.60f,.72f,.115f,.10f);
  f3 a={.50f,.40f,0},b={1.06f,-.46f,0};V3 m=v3(ax,q.y,q.z*1.5f);f3 ba=b-a;vf h=sat(((m.x-a.x)*ba.x+(m.y-a.y)*ba.y)/dot(ba,ba));vf w=(m.x-a.x)*ba.y-(m.y-a.y)*ba.x;w=w*(1.f/std::sqrt(dot(ba,ba)));vf dm=(len(m-v(a)-v(ba)*h)-(.205f-.075f*h))*.75f;
  vf hueco=elip(q-v3(0,.70f,-.10f),.245f,.20f,.16f);vf r=vsqrt(q.x*q.x*(1.f/(.255f*.255f))+(q.y-.69f)*(q.y-.69f)*(1.f/(.205f*.205f)));vf cu=vsqrt((r-1.f)*(r-1.f)*.05f+(q.z+.055f)*(q.z+.055f))-.040f;
  vf man=dm<d?F(1):F(0);vf dd=smin(d,dm,.07f);dd=smax(dd,-hueco,.03f);cu=smax(cu,q.y-.655f+.16f*ax,.03f);vi c=cu<dd;o.d=smin(dd,cu,.02f);
  o.u=man>.5f?w*13.f:q.x*13.f;o.v=man>.5f?h*17.f:q.y*17.f;o.rib=vmax(vmax(man>.5f?sst(.86f,.875f,h):sst(-.60f,-.615f,q.y),F(0)),c?F(1):F(0));
  vf ye=man>.5f?.42f-h*.95f:q.y;(void)ye;o.raya=(man>.5f?sst(.30f,.31f,h)*sst(.42f,.41f,h)+sst(.50f,.51f,h)*sst(.62f,.61f,h):sst(.02f,.03f,q.y)*sst(.14f,.13f,q.y)+sst(-.20f,-.19f,q.y)*sst(-.08f,-.09f,q.y));o.raya=o.raya*(c?F(0):F(1));
  o.den=sst(.06f,-.005f,hueco)*(c?F(0):F(1));o.d=o.d*.62f*mx(1.f,.50f,apl);return o;}
static inline vf relieve(const Tela&s){return mix(punto(s.u,s.v),resorte(s.u*1.25f),s.rib);}
static Mat matTela(const Tela&s,V3 p,vf nv,float gasto=0){vf h=relieve(s);vf n=noise3(p*46.f)*.6f+noise3(p*97.f)*.4f;V3 c=mix(v(CORAL),v(CREMA),s.raya);c=mixc(c,rgb(.30f,.030f,.030f),s.rib);c=c*(1.f-.85f*s.den);c=c*(.22f+.86f*h)*(.78f+.42f*n);if(gasto>0)c=mixc(c,(v(CORAL)*.55f+v3(.22f,.17f,.14f)),F(gasto*.28f));Mat m=mate(c,.86f,.03f,.22f);m.emi=borde(nv,2.6f)*.20f;m.ce=c*1.6f+rgb(.10f,.05f,.04f);return m;}
// hebra suelta: curva suave de n tramos, con prueba de profundidad (zb<1: se deja ver a través del agua)
static void linz(Buf&B,const Cam&c,const f3*p,int n,float r0,float r1,f3 col,float al,float zb=1){ // cilindro continuo: cada pixel lo pinta solo el tramo más cercano
  float X[26],Y[26],Z[26];bool ok[26];for(int i=0;i<n;i++)ok[i]=proy(c,p[i],X[i],Y[i],Z[i]);
  for(int i=0;i+1<n;i++){if(!ok[i]||!ok[i+1])continue;float z=.5f*(Z[i]+Z[i+1]),r=(r0+(r1-r0)*((i+.5f)/(n-1)))/z/c.tv*HT*.5f,a2=al;if(r<.8f*U()){a2*=r/(.8f*U());r=.8f*U();}if(a2<=.01f||r>160*U())continue;float zt=z*zb;
    float dx=X[i+1]-X[i],dy=Y[i+1]-Y[i],l2=dx*dx+dy*dy+1e-6f,il=1/std::sqrt(l2);int x0=std::max(0,(int)(std::min(X[i],X[i+1])-r-2)),x1=std::min(WD-1,(int)(std::max(X[i],X[i+1])+r+2)),y0=std::max(0,(int)(std::min(Y[i],Y[i+1])-r-2)),y1=std::min(HT-1,(int)(std::max(Y[i],Y[i+1])+r+2));
    auto seg=[&](int k,float px,float py){float ex=X[k+1]-X[k],ey=Y[k+1]-Y[k],qx=px-X[k],qy=py-Y[k],h=std::min(1.f,std::max(0.f,(qx*ex+qy*ey)/(ex*ex+ey*ey+1e-6f)));float ux=qx-ex*h,uy=qy-ey*h;return ux*ux+uy*uy;};
    for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float px=x+.5f,py=y+.5f,d2=seg(i,px,py);if(d2>(r+1)*(r+1)||zt>B.z[(size_t)y*WD+x]*1.01f)continue;if(i>0&&ok[i-1]&&seg(i-1,px,py)<=d2)continue;if(i+2<n&&ok[i+2]&&seg(i+1,px,py)<d2)continue;float d=std::sqrt(d2);float a=std::min(1.f,std::max(0.f,r-d+.5f))*a2;if(a<=0)continue;float w=((px-X[i])*dy-(py-Y[i])*dx)*il/r*(dy*.45f+dx*.9f>0?1.f:-1.f);w=std::min(1.f,std::max(-1.f,w));float sh=r<1.6f*U()?.85f:.72f+.42f*w-.30f*w*w;float*q=B.at(x,y);q[0]=q[0]*(1-a)+col.x*sh*a;q[1]=q[1]*(1-a)+col.y*sh*a;q[2]=q[2]*(1-a)+col.z*sh*a;}}}
static void hebra(Buf&B,const Cam&c,f3 p,f3 dir,float L,float r,f3 col,float al,int id,float t,float zb=1,float ond=.16f,int n=15){if(al<=.01f)return;col=col*(.62f+.5f*azar(id,97));dir=nrm(dir);f3 s1=nrm(cruz(dir,std::fabs(dir.y)>.9f?f3{1,0,0}:f3{0,1,0})),s2=cruz(dir,s1);f3 q[24];float a=azar(id,91)*6.28f,k=1.1f+1.5f*azar(id,92),g=azar(id,93)-.5f;for(int i=0;i<n;i++){float s=(float)i/(n-1)-.5f;q[i]=p+dir*(s*L)+s1*(ond*L*(std::sin(k*s*2+a+t*1.3f)+g*4*s*s))+s2*(ond*.7f*L*std::sin(k*1.4f*s*2+a*1.7f-t));}linz(B,c,q,n,r,r*.8f,col,al,zb);}
// pedacito de plástico: lámina irregular de 5 lados con prueba de profundidad
static void trozo(Buf&B,const Cam&c,f3 p,float R,f3 col,float al,int id,float t,float zb=1){if(al<=.01f)return;float a=azar(id,51)*6.28f+t*.5f,b=azar(id,52)*6.28f+t*.4f;f3 u={std::cos(a),std::sin(a)*.8f,std::sin(a)*.6f},w=nrm(cruz(u,f3{std::sin(b),std::cos(b),.8f}));u=nrm(u);float X[5],Y[5],Z,zz=0;for(int i=0;i<5;i++){float g=i*1.2566f+.7f*(azar(id,53+i)-.5f),r=R*(.65f+.55f*azar(id,60+i));if(!proy(c,p+u*(r*std::cos(g))+w*(r*std::sin(g)*.8f),X[i],Y[i],Z))return;zz+=Z*.2f;}f3 n=cruz(u,w);float s=.60f+.50f*std::fabs(n.x*-.4f+n.y*.75f+n.z*-.5f);zz*=zb;float x0=X[0],x1=X[0],y0=Y[0],y1=Y[0],ar=0;for(int i=0;i<5;i++){x0=std::min(x0,X[i]);x1=std::max(x1,X[i]);y0=std::min(y0,Y[i]);y1=std::max(y1,Y[i]);int j=(i+1)%5;ar+=X[i]*Y[j]-X[j]*Y[i];}float sg=ar>0?1:-1;
  for(int y=std::max(0,(int)y0-1);y<=std::min(HT-1,(int)y1+1);y++)for(int x=std::max(0,(int)x0-1);x<=std::min(WD-1,(int)x1+1);x++){if(zz>B.z[(size_t)y*WD+x]*1.01f)continue;float m=1e9f;for(int i=0;i<5;i++){int j=(i+1)%5;float ex=X[j]-X[i],ey=Y[j]-Y[i];m=std::min(m,sg*(ex*(y+.5f-Y[i])-ey*(x+.5f-X[i]))/std::sqrt(ex*ex+ey*ey+1e-6f));}float k=std::min(1.f,std::max(0.f,m+.5f))*al;if(k<=0)continue;float e=s*(m<1.6f*U()?1.30f:1.f);float*q=B.at(x,y);q[0]=q[0]*(1-k)+col.x*e*k;q[1]=q[1]*(1-k)+col.y*e*k;q[2]=q[2]*(1-k)+col.z*e*k;}}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline f3 dirAz(int i,int k){float a=azar(i,k)*6.283f,z=2*azar(i,k+1)-1,r=std::sqrt(1-z*z);return {r*std::cos(a),z,r*std::sin(a)};}
