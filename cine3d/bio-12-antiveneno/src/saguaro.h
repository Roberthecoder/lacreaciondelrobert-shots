#pragma once
#include "com.h"
// ---- saguaro (Carnegiea gigantea): columna con costillas y brazos que suben
struct Sag{f3 o;float s;int f;}; // base, escala, forma
static vf costilla(V3 q,vf R){vf a=vatan2(q.z,q.x);vf r=vsqrt(q.x*q.x+q.z*q.z);return r-R*(1.f+.085f*vabs(vsin(a*9.f))-.05f);}
static vf saguaro(V3 p,const Sag&g){V3 q=(p-v(g.o))*(1/g.s);vf b=len(v3(q.x,(q.y-3.f)*.42f,q.z))-1.75f;if(!any(b<.4f))return b*g.s;auto col=[&](V3 r,float h,float R){vf y=clamp(r.y,-1.f,h);V3 e=v3(r.x,r.y-y,r.z);vf d=costilla(r,F(R)*(.88f+.12f*sst(0.f,1.5f,r.y)));vf t=len(e)-R*.98f;return r.y>h?t:d;};
  vf d=col(q,5.4f-.6f*(g.f&1),.36f);for(int i=0;i<2+(g.f%2);i++){float a=g.f*1.3f+i*2.6f,h=1.9f+.75f*i,L=.95f;f3 e={std::cos(a)*L,h,std::sin(a)*L};vf br=cap(q,{0,h-.1f,0},e,.21f);V3 r=q-v(e);d=smin(d,smin(br,col(r,1.9f-.5f*i,.23f),.12f),.06f);}return vmin(vmax(d,b-.0f),b+3.f)*g.s*.8f;}
static Mat matSag(V3 p,const Sag&g,V3 n){V3 q=(p-v(g.o))*(1/g.s);vf a=vatan2(q.z,q.x);vf co=vabs(vsin(a*9.f));vf pu=sst(.72f,.95f,co)*sst(.45f,.6f,noise3(q*22.f));V3 c=mix(rgb(.022f,.036f,.020f),rgb(.062f,.088f,.044f),co);c=mix(c,rgb(.42f,.36f,.24f),pu*.7f);c=mix(c,rgb(.16f,.115f,.07f),sst(.9f,.1f,q.y+noise3(q*4.f)*.6f));return mate(c,.7f,.03f);}
