#pragma once
#include "nucleo.h"
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static const f3 AIRE={.22f,1.05f,1.35f},HUESO={1.55f,.86f,.20f}; // azul = la voz por el aire · dorado = la voz por el hueso
// ---- frentes de onda que viajan desde una fuente (la voz)
struct Tren{f3 c{0,0,0};f3 dir{1,0,0};float con=-2;float r[10];float a[10];int n=0;float w=.07f;f3 col=AIRE;};
// frentes que nacen cada per segundos desde t0 (hasta t1) y avanzan a vel; se apagan entre r0 y r1
static Tren tren(f3 c,f3 dir,float con,float t,float t0,float t1,float per,float vel,float r0,float r1,float w,f3 col,float amp=1){Tren o;o.c=c;o.dir=nrm(dir);o.con=con;o.w=w;o.col=col;int k0=std::max(0,(int)std::floor((std::min(t,t1)-t0)/per));for(int k=k0;k>=0&&o.n<10;k--){float tk=t0+k*per;if(tk>t1||tk>t)continue;float r=(t-tk)*vel;if(r>r1)break;float a=amp*ss(0,.12f,r)*(1-ss(r0,r1,r));if(a>.004f){o.r[o.n]=r;o.a[o.n++]=a;}}return o;}
static vf enTren(V3 p,const Tren&o,float ancho=1){V3 q=p-v(o.c);vf d=len(q);vf s=F(0);float w=o.w*ancho;for(int k=0;k<o.n;k++){vf x=(d-o.r[k])*(1.f/w);s+=vexp(-x*x)*o.a[k];}if(o.con>-1.5f){vf ca=(q.x*o.dir.x+q.y*o.dir.y+q.z*o.dir.z)/vmax(d,.01f);s=s*sst(o.con-.12f,o.con+.18f,ca);}return s;}
// dibuja las esferas de sonido en el espacio, con prueba de profundidad
static void ondas(Buf&B,const Cam&c,const std::vector<Tren>&L,float fuerza=1){if(L.empty())return;
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float u=((x+.5f)/WD*2-1)*c.tv*c.asp,w=(1-(y+.5f)/HT*2)*c.tv;f3 rd=nrm(c.r*u+c.u*w+c.f);float ca=dot(rd,c.f);float tz=B.z[(size_t)y*WD+x]/ca;float*q=B.at(x,y);
    for(auto&o:L)for(int k=0;k<o.n;k++){f3 e=o.c-c.C;float b=dot(e,rd),h2=dot(e,e)-b*b,r=o.r[k],W=o.w,h=std::sqrt(std::max(0.f,h2));if(h>r+3*W)continue;float mn=std::sqrt(r*W)+1e-4f,s,am;if(h<r){s=std::sqrt(r*r-h2);am=std::sqrt(r*W)/std::sqrt(s*s+mn*mn);}else{s=0;float z=(h-r)/W;am=std::exp(-z*z);}
      for(int j=-1;j<=1;j+=2){float t=b+s*j;if(t<.05f)continue;float vis=1-ss(-.10f,.10f,t-tz);if(vis<=0)continue;if(o.con>-1.5f){f3 p=nrm(c.C+rd*t-o.c);vis*=ss(o.con-.12f,o.con+.18f,dot(p,o.dir));}float a=o.a[k]*am*am*vis*.42f*fuerza;q[0]+=o.col.x*a;q[1]+=o.col.y*a;q[2]+=o.col.z*a;}}}}
// ================= CABEZA. Medidas en decímetros (1 = 10 cm), origen en el conducto del oído, frente = +x, arriba = +y (ref. Gray 190; modelo de cabeza PMC6423684)
static inline V3 giro(V3 q,float cx,float cy,float a){float c=std::cos(a),s=std::sin(a);vf x=q.x-cx,y=q.y-cy;return v3(x*c-y*s+cx,y*c+x*s+cy,q.z);}
static const float CJx=.12f,CJy=-.04f; // cóndilo: de ahí gira la mandíbula
struct Bus{f3 p{0,0,0};float yaw=0,cab=0,jaw=0,es=1;bool craneo=true,manos=false;float corte=9;float man=0;float hom=1;
  V3 loc(V3 w)const{return ry((w-v(p))*(1/es),yaw);}
  f3 mundo(f3 q)const{q=q*es;float c=std::cos(yaw),s=std::sin(yaw);return f3{q.x*c+q.z*s,q.y,q.z*c-q.x*s}+p;}
};
static inline V3 az(V3 q){return v3(q.x,q.y,vabs(q.z));}
// piel (figura de vidrio, sin rasgos de nadie)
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
// cráneo
static inline vf dientes(V3 q,float y0,float y1,float cx,float A,float C,float fase){vf x=(q.x-cx)/A,z=q.z/C;vf an=vatan2(z,x);float s=.215f;vf k=clamp(vfloor(an/s),-7.f,6.f)+.5f;vf ac=k*s;vf px=vcos(ac)*A+cx,pz=vsin(ac)*C;vf nx=vcos(ac)/A,nz=vsin(ac)/C;vf nl=vsqrt(nx*nx+nz*nz);nx=nx/nl;nz=nz/nl;vf dx=q.x-px,dz=q.z-pz;vf u=dx*nx+dz*nz,w=dz*nx-dx*nz;(void)fase;V3 e=v3(u,q.y-(y0+y1)*.5f,w);return caja(e,.030f,(y1-y0)*.5f,.0345f,.020f)*.85f;}
static vf craneo(V3 q,const Bus&b,vf&id){id=F(0);V3 h=giro(q,-.12f,-.85f,b.cab);V3 a=az(h);vf bo=vmin(len(h-v3(.05f,.0f,0))-1.45f,vsqrt((q.x+.1f)*(q.x+.1f)+q.z*q.z)-.55f);if(!any(bo<.5f))return bo;
  vf d=elip(h-v3(.02f,.50f,0),.895f,.665f,.675f);d=smin(d,elip(h-v3(.0f,.13f,0),.60f,.36f,.625f),.12f);d=smax(d,-(h.y+.20f-.16f*h.x),.10f); // bóveda y base
  d=smin(d,elip(h-v3(.64f,-.20f,0),.265f,.36f,.27f),.10f); // maxilar
  d=smax(d,-elip(a-v3(.50f,.06f,.665f),.20f,.26f,.135f),.08f); // fosa temporal
  d=smin(d,vmin(cap(a,{.880f,.225f,.09f},{.845f,.285f,.27f},.050f),cap(a,{.845f,.285f,.27f},{.755f,.225f,.44f},.050f)),.12f); // reborde de la órbita
  d=smin(d,cap(a,{.755f,.25f,.445f},{.67f,-.12f,.47f},.040f),.05f);d=smin(d,elip(a-v3(.665f,-.17f,.435f),.115f,.10f,.10f),.07f); // cigomático
  d=smin(d,vmin(cap(a,{.62f,-.18f,.50f},{.36f,-.115f,.655f},.034f),cap(a,{.36f,-.115f,.655f},{.06f,-.02f,.625f},.034f)),.03f);
  d=smin(d,elip(a-v3(-.12f,-.17f,.52f),.115f,.215f,.105f),.08f); // mastoides
  d=smax(d,-elip(ry(a-v3(.82f,.065f,.285f),.30f),.27f,.178f,.182f),.05f); // órbitas
  d=smin(d,cap(h,{.90f,.17f,0},{1.00f,-.035f,0},.042f),.05f);
  vf nz=vmax(elip(h-v3(.93f,-.185f,0),.22f,.165f,.105f),-(vabs(h.z)-.008f)*1.f);d=smax(d,-nz,.025f); // abertura nasal con tabique
  d=smax(d,-(len(a-v3(.0f,-.02f,.66f))-.055f),.03f); // conducto del oído
  vf ds=dientes(h,-.545f,-.42f,.58f,.325f,.265f,0);d=smin(d,elip(h-v3(.66f,-.40f,0),.215f,.09f,.235f),.05f);
  V3 m=giro(h,CJx,CJy,b.jaw);V3 n=az(m);vf j=smin(elip(n-v3(.80f,-.855f,.0f),.095f,.125f,.17f),vmin(cap(n,{.80f,-.82f,.10f},{.56f,-.755f,.33f},.085f),cap(n,{.56f,-.755f,.33f},{.19f,-.60f,.475f},.085f)),.06f);
  vf ra=smin(cono(n,{.17f,-.58f,.475f},{.12f,-.06f,.52f},.080f,.048f),cono(n,{.27f,-.52f,.465f},{.40f,-.10f,.455f},.075f,.025f),.10f);j=smin(j,ra,.05f);vf di=dientes(m,-.675f,-.56f,.575f,.300f,.240f,.5f);j=smin(j,vmax(elip(m-v3(.62f,-.735f,0),.24f,.085f,.235f),-elip(m-v3(.52f,-.735f,0),.21f,.2f,.175f)),.05f);
  d=vmin(d,j);vf dd=vmin(ds,di);id=dd<d?F(1):id;d=vmin(d,dd);
  // columna: cuerpos y apófisis espinosas
  {vf iy=clamp(vround((q.y+.30f)/.190f),-12.f,0.f);vf yy=q.y+.30f-iy*.190f;vf cx=-.13f-.05f*vsin(iy*.32f);vf r=vsqrt((q.x-cx)*(q.x-cx)+q.z*q.z*.72f);vf cu=vmax(r-.098f-.014f*vcos(yy*38.f)*-1.f,vabs(yy)-.077f)-.012f;V3 e=v3(q.x-cx,yy,q.z);vf es=cap(e,{-.10f,0,0},{-.27f,-.075f,0},.028f);vf tr=cap(az(e),{-.04f,0,.08f},{-.05f,-.01f,.205f},.034f);vf ve=smin(cu,vmin(es,tr),.04f)*.85f;d=vmin(d,ve);}
  // laringe y tráquea
  {vf r=vsqrt((q.x-.13f)*(q.x-.13f)+q.z*q.z*1.1f);vf iy=vround((q.y+1.72f)/.052f);iy=vmin(iy,2.f);vf yy=q.y+1.72f-iy*.052f;vf an=vsqrt((r-.105f)*(r-.105f)+yy*yy)-.018f;an=vmax(an,-(q.x-.055f));V3 c=az(q-v3(.13f,-1.24f,0));vf ti=vmax(vabs(c.x*.55f+c.z*.84f-.120f)-.014f,smax(vabs(c.y+.02f+.10f*c.x)-.125f-.03f*vcos((c.x+.05f)*14.f),vmax(-c.x-.12f,c.x-.24f),.05f))-.008f;vf cr=vmax(vabs(r-.115f)-.018f,vabs(q.y+1.50f)-.045f);vf hi=vsqrt((r-.20f)*(r-.20f)+(q.y+.93f)*(q.y+.93f))-.022f;hi=vmax(hi,-(q.x-.10f));d=vmin(d,hi*.85f);vf la=vmin(vmin(an,ti),cr)*.85f;id=la<d?F(2):id;d=vmin(d,la);}
  return vmax(d*.90f,bo-.45f);}
static Mat matCraneo(V3 q,const Bus&b,vf id,vf br,f3 lu){V3 h=giro(q,-.12f,-.85f,b.cab);vf n=fbm(h.x*7.f+h.z*3.f,h.y*7.f+h.z*5.f,4),f=noise3(h*42.f);V3 c=mix(rgb(.50f,.42f,.29f),rgb(.86f,.79f,.64f),n*.9f+.12f);c=c*(.86f+.20f*f);
  vf su=vabs(h.x-.28f-.03f*vsin(vabs(h.z)*60.f)-.02f*vsin(vabs(h.z)*133.f)+.1f*(1.2f-h.y));su=vmin(su,vabs(h.x+.62f-.03f*vsin(h.z*52.f)-.35f*(1.f-vabs(h.z))*0.f-.30f*(h.y-.6f)));c=mixc(c,rgb(.30f,.20f,.11f),vexp(-su*su*9000.f)*sst(.30f,.5f,h.y)*.7f); // suturas coronal y lambdoidea
  Mat B=mate(c,.48f,.045f,.25f),D=mate(rgb(.90f,.87f,.78f),.22f,.05f,.3f),L=mate(mix(rgb(.34f,.46f,.50f),rgb(.60f,.72f,.74f),f),.35f,.05f,.45f);Mat m=elige(id<.5f,B,elige(id<1.5f,D,L));m.emi=br;m.ce=v(lu);return m;}
// manos sobre las orejas (palmas): x adelante, y arriba, |z| afuera. man=1 puestas, 0 abajo y afuera
static vf mano(V3 q,float man){V3 a=az(q);float s=1-man;a=a-v3(.05f*s,-1.75f*s,.55f*s*(1-s)+.75f*s);V3 e=a-v3(-.02f,.02f,.835f);e=rz(e,.20f);
  vf d=caja(e-v3(0,-.05f,.03f-0.f),.26f,.28f,.075f,.07f);static const float X[4]={-.205f,-.070f,.065f,.195f} /* pulgar e índice hacia la nuca: palma derecha en oreja derecha */,L[4]={.44f,.50f,.46f,.36f};for(int i=0;i<4;i++){f3 k={X[i],.20f,.03f},m={X[i]*1.12f,.20f+L[i]*.55f,-.015f},p={X[i]*1.16f,.20f+L[i],-.115f};d=smin(d,vmin(cono(e,k,m,.066f,.060f),cono(e,m,p,.060f,.050f)),.030f);}
  d=smin(d,vmin(cono(e,{-.17f,-.20f,.03f},{-.36f,-.05f,.0f},.082f,.066f),cono(e,{-.36f,-.05f,.0f},{-.44f,.12f,-.06f},.066f,.052f)),.05f);
  d=smin(d,cono(e,{-.02f,-.28f,.04f},{-.02f,-.52f,.12f},.140f,.120f),.10f);// antebrazo → codo → hombro, pegados al cuerpo
  V3 u=az(q);f3 mu={-.143f+.05f*s,-.486f-1.75f*s,.955f+.55f*s*(1-s)+.75f*s},co=mx(f3{.34f,-1.95f,2.66f},f3{.30f,-3.7f,2.35f},s),ho={-.34f,-2.36f,1.66f};d=smin(d,cono(u,mu,co,.120f,.190f),.08f);d=smin(d,cono(u,co,mx(co,ho,.45f),.195f,.24f),.10f);return d*.88f;}
static vf brazo(V3 q,float man){float s=1-man;f3 co=mx(f3{.34f,-1.95f,2.66f},f3{.30f,-3.7f,2.35f},s);return cono(az(q),co,{-.34f,-2.36f,1.60f},.195f,.33f)*.88f;}
