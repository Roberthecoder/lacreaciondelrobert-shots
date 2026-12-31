#pragma once
#include "com.h"
// ---- OLLA de vidrio con agua y termómetro de columna roja: la misma en todas las escenas (1 = 8 cm; radio 1.35)
static Tex ESC; // escala del termómetro: 60 a 130 °C
struct Olla{ f3 c{0,0,0};float h=1,te=92,s=1,vis=1;bool hue=false;int nb=44;float ty=0; // h: hervor 0–1 · te: temperatura · hue: huevos adentro
  static constexpr float RO=1.35f,AL=2.0f,NV=1.48f;
  static float yT(float te){return .7f+(te-60)*(3.f/70);}
  V3 loc(V3 p)const{return (p-v(c))*(1/s);}
  V3 lt(V3 q)const{return rx(rz(q-v3(.52f,.42f,.30f),.10f),-.10f);} // eje del termómetro
  vf caja0(V3 q)const{return vmin(vmax(vsqrt(q.x*q.x+q.z*q.z)-1.75f,vabs(q.y-1.1f)-1.2f),caja(q-v3(.33f,3.0f,.45f),.62f,1.6f,.50f,0));}
  f3 bub(int i,float&r)const{float v_=1.0f+.7f*azar(i,61),u=std::fmod(T*v_+azar(i,62)*9,1.f);int k=(int)(T*v_+azar(i,62)*9);int o=i%9;float a=o*2.4f+.35f*azar(k*31+i,5),R=o?.42f+.72f*azar(o,64):.1f;r=(.022f+.085f*u*std::sqrt(h)*(.5f+azar(k*17+i,8)));float w=u<.15f?0:.07f*std::sin(u*13+i);return{R*std::cos(a)+w,.07f+(NV-.05f)*u*u*.35f+(NV-.05f)*u*.65f,R*std::sin(a)+w*.7f};}
  vf ola(V3 q)const{return ((noise(q.x*3.1f+T*2.1f,q.z*3.1f+T*1.3f)-.5f)*.17f+(noise(q.x*6.7f-T*3.4f,q.z*6.7f+T*2.6f)-.5f)*.11f)*h;}
  void sol(V3 p,vf&d,vf&id)const{V3 q=loc(p);vf bo=caja0(q)*s;if(!any(bo<.25f*s)){cual(d,id,bo+.05f*s,40);return;}vf r=vsqrt(q.x*q.x+q.z*q.z);vf x;
    x=vsqrt((r-RO-.03f)*(r-RO-.03f)+(q.y-AL)*(q.y-AL))-.055f;x=vmin(x,vmax(vabs(r-RO-.03f)-.035f,vabs(q.y-.05f)-.06f)); // aro y base de acero
    {V3 a=v3(vabs(q.x)-RO-.10f,q.y-1.86f,q.z);x=vmin(x,vmax(vmax(caja(a,.10f,.10f,.34f,.05f),-9.f),-9.f));V3 b=v3(vabs(q.x)-RO-.30f,q.y-1.90f,vmax(vabs(q.z)-.22f,0.f));x=vmin(x,vsqrt(b.x*b.x+b.y*b.y+b.z*b.z)-.075f);x=vmin(x,cap(v3(vabs(q.x),q.y,vabs(q.z)),{RO+.05f,1.86f,.26f},{RO+.30f,1.90f,.24f},.06f));}
    cual(d,id,x*s,41);
    {V3 l=lt(q);vf b=caja(l-v3(0,2.12f,.02f),.36f,1.78f,.035f,.03f);cual(d,id,b*s,42);x=vmin(len(l)-.13f,cap(l,{0,0,-.03f},{0,yT(te),-.045f},.052f));cual(d,id,x*s,43);cual(d,id,vmin(cap(l,{0,yT(te)+.02f,-.045f},{0,3.72f,-.045f},.050f),caja(l-v3(0,3.86f,0),.12f,.10f,.07f,.04f))*s,44);}
    if(any((r<1.5f)&(q.y<1.7f))){vf e=F(9);for(int i=0;i<nb*vis;i++){float rr;f3 b=bub(i,rr);if(i>=(int)(nb*(.15f+.85f*h)))break;e=vmin(e,elip(q-v(b),rr*1.12f,rr*.88f,rr*1.12f));}for(int i=0;i<(int)(11*h);i++){float v_=1.6f+1.2f*azar(i,71),f=T*v_+azar(i,72)*9;int k=(int)f;f-=k;float a=azar(k*13+i,73)*6.283f,R=1.15f*std::sqrt(azar(k*7+i,74)),rr=(.10f+.10f*azar(k*5+i,75))*std::sqrt(f)*(f>.9f?(1-f)*10:1.f);e=vmin(e,len(q-v3(R*std::cos(a),NV+.02f,R*std::sin(a)))-rr);}
      cual(d,id,e*s*.8f,45);
      if(hue){for(int i=0;i<3;i++){float a=i*2.1f+1.0f;V3 k=q-v3(.62f*std::cos(a)+.03f*std::sin(T*5+i),.40f+.03f*std::sin(T*6.3f+i*2),.62f*std::sin(a)-.15f);k=ry(k,a+.4f);vf w=elip(k,.42f-.0f*i,.31f,.31f);cual(d,id,w*s*.9f,46);}}}
  }
  vf vid(V3 p)const{V3 q=loc(p);vf r=vsqrt(q.x*q.x+q.z*q.z);vf bo=vmax(r-1.45f,vabs(q.y-1.f)-1.15f);if(!any(bo<.2f))return (bo+.05f)*s;vf w=vmax(vmax(r-RO-.026f,(q.y-NV-ola(q))*.62f),.03f-q.y);vf g=vmax(vabs(r-RO)-.028f,vabs(q.y-1.f)-1.0f);return vmin(w,g)*s*.95f;}
  Mat mat(V3 p,vf id,V3 n,V3 rd)const{V3 q=loc(p);vf nv=sat(-dot(n,rd));Mat ac=mate(rgb(.50f,.51f,.52f)*(.9f+.15f*noise(q.y*60.f,q.x*3.f)),.20f,.60f);
    V3 l=lt(q);vf E=ESC.en(clamp(l.x*(1/.72f)+.5f,.004f,.996f),clamp((3.90f-l.y)*(1/3.56f),.002f,.998f));vi cien=vabs(l.y-yT(100))<.022f;V3 ce=mix(rgb(.012f,.014f,.02f),rgb(.80f,.77f,.68f),E);ce=sel(cien&(l.x<-.07f),rgb(.70f,.06f,.03f),ce);ce=sel(n.z<-.5f,ce,rgb(.50f,.33f,.17f));Mat es=mate(ce,.45f,.04f);es.emi=F(.10f);es.ce=ce;
    Mat ro=mate(rgb(.80f,.018f,.012f),.15f,.06f,.2f);ro.emi=F(.42f);ro.ce=rgb(1.f,.03f,.015f);Mat tu=mate(rgb(.62f,.64f,.64f),.12f,.08f);
    Mat bu=mate(rgb(.30f,.42f,.47f),.06f,.12f);bu.emi=bor(nv,1.8f)*1.1f+sst(.55f,.95f,n.y)*.35f;bu.ce=rgb(.85f,.97f,1.f);bu.a=bu.a*(.30f+.7f*bor(nv,1.f));
    Mat hu=mate(rgb(.70f,.47f,.33f)*(.93f+.12f*noise3(q*26.f)),.5f,.04f,.25f);
    Mat m=elige(id>45.5f,hu,bu);m=elige(id<44.5f,tu,m);m=elige(id<43.5f,ro,m);m=elige(id<42.5f,es,m);return elige(id<41.5f,ac,m);}
  static V3 pasa(V3 c,V3 n,V3 rd,vf gr,vf fr,vf sp,V3 re){gr=vmin(gr,3.f);vf an=vatan2(n.x,-n.z),la=sst(.35f,.15f,vabs(n.y)),su=sst(.25f,.7f,n.y);(void)rd;vf br=(sst(.10f,.05f,vabs(an+.80f))+sst(.035f,.015f,vabs(an+.60f))*.7f+sst(.05f,.02f,vabs(an-1.0f))*.8f)*la; // brillos verticales del vidrio
    return c*v3(vexp(gr*-.36f),vexp(gr*-.13f),vexp(gr*-.085f))*(1.f-fr*.62f)+rgb(.075f,.185f,.21f)*(1.f-vexp(gr*-.55f))+rgb(.26f,.36f,.38f)*fr+re*(fr*.6f+.05f)+(re*.20f+rgb(.12f,.20f,.22f))*su+rgb(.75f,.80f,.82f)*(br*.42f)+rgb(1,1,1)*(sp*.8f);}
};
// ---- hornilla portátil (parrilla): cuerpo plano, quemador y cuatro apoyos; la olla se apoya en y=.62
static void parrilla(V3 q,vf&d,vf&id){vf bo=caja(q-v3(0,.3f,0),1.9f,.45f,1.6f,0);if(!any(bo<.3f)){cual(d,id,bo+.05f,50);return;}vf r=vsqrt(q.x*q.x+q.z*q.z);cual(d,id,caja(q-v3(0,.14f,0),1.75f,.14f,1.45f,.09f),50);vf b=disco(q-v3(0,.32f,0),.46f,.07f,.03f);cual(d,id,b,51);V3 l=v3(vabs(q.x),q.y,vabs(q.z));vf a=vmin(caja(l-v3(.85f,.55f,0),.55f,.06f,.05f,.02f),caja(l-v3(0,.55f,.85f),.05f,.06f,.52f,.02f));a=vmin(a,vmin(caja(l-v3(1.37f,.40f,0),.05f,.18f,.05f,.02f),caja(l-v3(0,.40f,1.33f),.05f,.18f,.05f,.02f)));cual(d,id,a,51);cual(d,id,disco(yz(q-v3(1.25f,.14f,-1.50f)),.12f,.10f,.03f),51);(void)r;}
static Mat matParr(V3 p,vf id){return elige(id<50.5f,mate(rgb(.055f,.16f,.21f)*(.85f+.25f*noise3(p*9.f)),.32f,.06f),mate(rgb(.030f,.030f,.032f),.45f,.12f));}
static void flamas(Buf&B,const Cam&c,f3 o,float R,float L,float g,int n=22){struct Fl{float z;int i;};std::vector<Fl> v_;for(int i=0;i<n;i++)v_.push_back({std::sin(i*6.2832f/n),i});std::sort(v_.begin(),v_.end(),[](Fl a,Fl b){return a.z>b.z;});for(auto&f:v_){float a=f.i*6.2832f/n;f3 d={std::cos(a),0,std::sin(a)};float pu=1+.10f*std::sin(T*31+f.i*2.1f)+.07f*std::sin(T*47+f.i);f3 b=o+d*R;llamita(B,c,b,b+d*(L*pu)+f3{0,L*.62f*pu,0},.080f,g);}}
static f3 VAP={.62f,.66f,.70f};
static void vapor(Buf&B,const Cam&c,f3 o,float g,float s=1,float vx=.0f,f3 col=VAP,int N=14){if(g<.01f)return;const float RV=(1.75f+vx*14)*s,YA=o.y,YB=o.y+5.4f*s;
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float u=((x+.5f)/WD*2-1)*c.tv*c.asp,w=(1-(y+.5f)/HT*2)*c.tv;f3 rd=nrm(c.r*u+c.u*w+c.f);float qx=c.C.x-o.x,qz=c.C.z-o.z,A=rd.x*rd.x+rd.z*rd.z,b=qx*rd.x+qz*rd.z,k=b*b-A*(qx*qx+qz*qz-RV*RV);if(k<=0)continue;k=std::sqrt(k);float t0=std::max(.05f,(-b-k)/A),t1=std::min((-b+k)/A,B.z[(size_t)y*WD+x]/dot(rd,c.f));float iy=1/(std::fabs(rd.y)<1e-5f?1e-5f:rd.y),a0=(YA-c.C.y)*iy,a1=(YB-c.C.y)*iy;t0=std::max(t0,std::min(a0,a1));t1=std::min(t1,std::max(a0,a1));if(t1<=t0)continue;
    float ds=(t1-t0)/N,q=0,j=.5f+.8f*(azar(x*31+y*977,7)-.5f);for(int i=0;i<N;i++){f3 p=c.C+rd*(t0+(i+j)*ds);float Y=(p.y-o.y)/s;if(Y<0||Y>5.4f)continue;float dx=(p.x-o.x)/s-vx*Y*Y-.11f*Y*std::sin(Y*1.1f-T*1.6f),dz=(p.z-o.z)/s;float W=1.0f+.10f*Y,r=(dx*dx+dz*dz)/(W*W);if(r>1.6f)continue;float n=rn(dx*1.7f+3,Y*1.15f-T*2.3f,dz*1.7f+5)*.62f+rn(dx*3.9f,Y*2.6f-T*4.1f,dz*3.9f)*.38f;q+=std::max(0.f,n*2.3f-1.02f)*std::exp(-1.9f*r)*std::min(1.f,Y*2.5f)*std::exp(-.36f*Y)*(1-ss(4.f,5.4f,Y));}
    q*=ds*g*1.9f/s;if(q<1e-4f)continue;float e=1-std::exp(-q);float*z=B.at(x,y);z[0]=z[0]*(1-.55f*e)+col.x*e;z[1]=z[1]*(1-.55f*e)+col.y*e;z[2]=z[2]*(1-.55f*e)+col.z*e;}}
