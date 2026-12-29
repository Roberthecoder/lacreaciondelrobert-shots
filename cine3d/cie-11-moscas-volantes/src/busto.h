#pragma once
#include "com.h"
// Cabeza estilizada de cie-10-voz-grabada (sin parecido a nadie). 1 = 10 cm, origen en el oído, frente = +x
static inline V3 giro(V3 q,float cx,float cy,float a){float c=std::cos(a),s=std::sin(a);vf x=q.x-cx,y=q.y-cy;return v3(x*c-y*s+cx,y*c+x*s+cy,q.z);}
static const float CJx=.12f,CJy=-.04f; // cóndilo: de ahí gira la mandíbula
struct Bus{f3 p{0,0,0};float yaw=0,cab=0,jaw=0,es=1;bool craneo=true,manos=false;float corte=9;float man=0;float hom=1;
  V3 loc(V3 w)const{return ry((w-v(p))*(1/es),yaw);}
  f3 mundo(f3 q)const{q=q*es;float c=std::cos(yaw),s=std::sin(yaw);return f3{q.x*c+q.z*s,q.y,q.z*c-q.x*s}+p;}
};
static inline V3 az(V3 q){return v3(q.x,q.y,vabs(q.z));}
static vf oreja(V3 h){V3 e=h-v3(-.015f,.03f,.722f);e=rz(e,.17f);e=ry(e,-.22f);vf ax=e.x/.185f,ay=e.y/.325f;ay=ay*(1.f+.10f*sst(0.f,-1.f,ay));ax=ax*(1.f+.55f*sst(0.f,-1.f,ay));vf r=vsqrt(ax*ax+ay*ay);vf pl=vmax((r-1.f)*.17f,vabs(e.z)-.030f);vf bor=vsqrt((r-.90f)*(r-.90f)*.030f+(e.z-(-.0f)-.030f)*(e.z-.030f))-.036f;bor=smax(bor,-(e.y+.23f-.5f*vmax(e.x,0.f)),.06f);vf ant=vsqrt((r-.56f)*(r-.56f)*.030f+(e.z-.022f)*(e.z-.022f))-.026f;ant=vmax(ant,e.x-.04f);vf tr=len(e-v3(.10f,-.045f,.035f))-.042f;vf lob=elip(e-v3(.012f,-.285f,.005f),.075f,.080f,.036f);vf d=smin(smin(pl,bor,.035f),ant,.03f);d=smin(d,tr,.05f);d=smin(d,lob,.09f);vf con=elip(e-v3(.035f,-.035f,.05f),.075f,.105f,.055f);return smax(d,-con,.03f)*.8f;}
static vf piel(V3 q,const Bus&b){V3 h=giro(q,-.12f,-.85f,b.cab);V3 a=az(h);
  vf d=elip(h-v3(.035f,.52f,0),.985f,.765f,.775f);
  d=smin(d,elip(h-v3(.52f,-.18f,0),.475f,.70f,.535f),.18f);
  d=smin(d,elip(h-v3(.02f,.08f,0),.62f,.44f,.705f),.14f); // sienes a la altura del oído
  d=smin(d,vmin(cap(a,{.60f,-.17f,.47f},{.36f,-.115f,.615f},.105f),cap(a,{.36f,-.115f,.615f},{.02f,-.02f,.60f},.105f)),.14f);d=smin(d,elip(a-v3(-.12f,-.17f,.50f),.17f,.27f,.165f),.14f);
  d=smin(d,cap(a,{.775f,.235f,.415f},{.70f,-.10f,.455f},.080f),.12f); // sien: cubre el borde de la órbita
  // mandíbula: baja al hablar
  V3 m=giro(a,CJx,CJy,b.jaw);vf j=smin(elip(m-v3(.70f,-.80f,0),.29f,.185f,.27f),vmin(cap(m,{.15f,-.54f,.475f},{.56f,-.75f,.335f},.150f),cap(m,{.56f,-.75f,.335f},{.72f,-.82f,.14f},.150f)),.20f);d=smin(d,j,.17f);
  d=smin(d,elip(giro(a,CJx,CJy,b.jaw*.5f)-v3(.40f,-.40f,.345f),.42f,.42f,.285f),.26f); // mejilla y masetero
  d=smin(d,cap(a,{.915f,.27f,.10f},{.84f,.29f,.38f},.060f),.16f); // cejas
  d=smax(d,-elip(a-v3(1.02f,.10f,.32f),.13f,.105f,.17f),.14f);d=smin(d,elip(a-v3(.822f,.080f,.30f),.092f,.082f,.120f),.055f); // cuenca y párpado
  d=smin(d,elip(a-v3(.74f,-.22f,.40f),.16f,.15f,.14f),.16f); // pómulo
  {vf nn=cono(h,{.95f,.22f,0},{1.135f,-.175f,0},.052f,.092f);nn=smin(nn,elip(a-v3(1.050f,-.225f,.078f),.095f,.058f,.066f),.08f);nn=smax(nn,-elip(a-v3(1.085f,-.285f,.055f),.045f,.035f,.028f),.02f);d=smin(d,nn,.10f);} // nariz
  d=smin(d,elip(h-v3(.935f,-.455f,0),.090f,.050f,.175f),.085f);d=smin(d,elip(m-v3(.925f,-.575f,0),.085f,.056f,.150f),.085f); // labios
  float ab=b.jaw*.80f;if(b.jaw>.021f)d=smax(d,-elip(h-v3(1.00f,-.515f-ab*.5f,0),.26f,.012f+ab*.52f,.165f)-F(.05f*(1-ss(.022f,.05f,b.jaw))),.02f); // boca
  d=smin(d,oreja(a),.05f);
  vf k=cono(q,{-.14f,-.40f,0},{-.24f,-1.70f,0},.50f,.53f);k=smin(k,elip(q-v3(.26f,-1.22f,0),.165f,.24f,.17f),.14f);d=smin(d,k,.22f);
  vf t=elip(q-v3(-.34f,-2.42f,0),.68f,.62f,1.95f*b.hom);t=smin(t,elip(q-v3(-.30f,-3.9f,0),.86f,1.95f,1.55f*b.hom),.75f);t=smin(t,elip(q-v3(-.10f,-2.02f,0),.44f,.52f,1.05f*b.hom),.40f);d=smin(d,t,.72f);return d*(.88f+(1.1f-.88f)*sst(-1.05f,-1.45f,q.y));}
