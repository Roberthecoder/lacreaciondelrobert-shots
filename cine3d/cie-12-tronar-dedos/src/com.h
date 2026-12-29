#pragma once
#include "env.h"
#include <algorithm>
static float T=0; // segundo del video
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline void cual(vf&d,vf&id,vf e,float i){id=e<d?F(i):id;d=vmin(d,e);}
static inline vf rho2(vf a,vf b){return vsqrt(a*a+b*b);}
static vf gran(V3 p){return noise3(p*3.1f)*.45f+noise3(p*8.7f)*.33f+noise3(p*23.f)*.22f;}
static inline V3 madera(V3 p,vf&ve){vf tb=vfloor(p.z/.92f+.5f);vf gx=p.z*9.f+fbm(p.z*2.2f+tb*7.f,p.x*.55f,4)*7.f;ve=fbm(gx,p.x*.9f+tb*3.f,4);vf fi=noise(p.z*90.f,p.x*3.5f);V3 cm=mix(rgb(.165f,.082f,.038f),rgb(.40f,.225f,.112f),ve*.85f+fi*.22f);vf ju=vabs(p.z/.92f+.5f-tb-.5f);ju=vmin(ju,1.f-ju);return cm*(.22f+.78f*sst(.004f,.018f,ju));}
static void motas(Buf&B,float t,int n,f3 col){for(int i=0;i<n;i++){float X=azar(i,1)*WD+30*std::sin(t*.3f+i)*U(),Y=std::fmod(azar(i,2)*HT-t*(8+16*azar(i,3))*U()+40*HT,(float)HT);mancha(B,X,Y,(1.2f+2.8f*azar(i,4))*U(),col*(.4f+azar(i,5)),.01f);}}
static void mezcla(Buf&A,const Buf&B,float k){for(size_t j=0;j<A.c.size();j++)A.c[j]=mx(A.c[j],B.c[j],k);for(size_t j=0;j<A.z.size();j++)A.z[j]=std::min(A.z[j],B.z[j]);}
// ================= LA MANO. 1 = 1 cm. Local: x hacia el meñique, y hacia los dedos, z hacia la palma; origen en la muñeca. lado −1 = izquierda.
// Proporciones medidas en la foto dorsal de Commons «DIP, PIP and MCP joints of hand» y en la figura 1 de Kawchuk 2015.
struct Man{f3 P{0,0,0},ex{1,0,0},ey{0,1,0},ez{0,0,1};float lado=1,edad=0,sep=0/*cm que se separa el nudillo del índice*/,flacos=0;int manga=1;float yManga=-4.5f;
  float mcp[4]={.10f,.12f,.16f,.22f},pip[4]={.16f,.18f,.20f,.24f},dip[4]={.08f,.09f,.10f,.10f},ab[4]={-.13f,-.02f,.08f,.22f};
  f3 Th[4]={{-1.9f,1.5f,.7f},{-4.35f,4.6f,1.3f},{-5.75f,7.6f,1.5f},{-6.35f,10.3f,1.5f}},Tn{-.45f,-.30f,-.84f}; // pulgar: 4 puntos y hacia dónde ve la uña
  static constexpr float KX[4]={-2.65f,-.55f,1.45f,3.15f},KY[4]={9.0f,9.35f,8.85f,7.95f},LP[4]={4.4f,4.9f,4.5f,3.6f},LM[4]={2.55f,3.0f,2.8f,2.05f},LD[4]={1.75f,1.9f,1.85f,1.65f},R0[4]={.93f,.95f,.90f,.79f};
  f3 J[5][4],dr[5][3],no[5][3],la[5];float rr[5][4];
  void arma(){for(int i=0;i<4;i++){float a=ab[i];f3 d{std::sin(a),std::cos(a),0},n{0,0,-1};la[i]={std::cos(a),-std::sin(a),0};float th[3]={mcp[i],pip[i],dip[i]},L[3]={LP[i],LM[i],LD[i]};J[i][0]={KX[i],KY[i],0};for(int k=0;k<3;k++){float c=std::cos(th[k]),s=std::sin(th[k]);f3 d2=d*c-n*s,n2=n*c+d*s;d=d2;n=n2;dr[i][k]=d;no[i][k]=n;J[i][k+1]=J[i][k]+d*(L[k]+(k==0&&i==0?sep:0));}float r=R0[i];rr[i][0]=r*1.02f;rr[i][1]=r*.93f;rr[i][2]=r*.80f;rr[i][3]=r*.66f;}
    for(int k=0;k<4;k++)J[4][k]=Th[k];f3 n=nrm(Tn);for(int k=0;k<3;k++){dr[4][k]=nrm(Th[k+1]-Th[k]);f3 m=nrm(n-dr[4][k]*dot(n,dr[4][k]));no[4][k]=m;}la[4]=nrm(cruz(dr[4][2],no[4][2]));rr[4][0]=1.35f;rr[4][1]=1.12f;rr[4][2]=1.0f;rr[4][3]=.80f;}
  V3 loc(V3 w)const{V3 q=w-v(P);return v3(dot(q,v(ex))*lado,dot(q,v(ey)),dot(q,v(ez)));}
  V3 dirl(V3 q)const{return v3(dot(q,v(ex))*lado,dot(q,v(ey)),dot(q,v(ez)));}
  f3 mundo(f3 q)const{return P+ex*(q.x*lado)+ey*q.y+ez*q.z;}
  vf bola(V3 q)const{return vmin(caja(q-v3(-.8f,8.6f,1.2f),7.0f,12.6f,5.8f,1.f),caja(q-v3(0,-17.f,0),5.6f,16.f,5.6f,1.f));}
  // marco de la uña del dedo i: u a lo largo, w a lo ancho, h hacia arriba
  void marco(V3 q,int i,vf&u,vf&w,vf&h)const{f3 c=mx(J[i][2],J[i][3],i==4?.74f:.70f);V3 a=q-v(c);u=dot(a,v(dr[i][2]));w=dot(a,v(la[i]));h=dot(a,v(no[i][2]));}
  // id: 0 piel, 1 uña, 2 manga
  vf dd(V3 q,vf&id)const{id=F(0);float fl=1-.10f*edad;V3 z=v3(q.x,q.y,q.z*1.12f);
    vf pa=cono(z,{-1.35f,1.0f,.30f},{KX[0],KY[0]-.35f,.38f},1.35f*fl,1.03f*fl);pa=smin(pa,cono(z,{-.45f,1.0f,.25f},{KX[1],KY[1]-.35f,.36f},1.35f*fl,1.06f*fl),.8f);pa=smin(pa,cono(z,{.45f,1.0f,.25f},{KX[2],KY[2]-.35f,.40f},1.35f*fl,1.0f*fl),.8f);pa=smin(pa,cono(z,{1.25f,1.0f,.30f},{KX[3],KY[3]-.35f,.45f},1.30f*fl,.90f*fl),.8f);
    pa=smin(pa,elip(q-v3(.1f,7.6f,1.05f),3.3f,1.35f,.62f),.6f); // cojinete de la palma
    pa=smin(pa,cono(q,{1.75f,1.6f,.85f},{2.65f,6.0f,.85f},1.20f,.85f),.7f); // hipotenar
    f3 tm=mx(J[4][0],J[4][1],.55f);pa=smin(pa,cono(q,J[4][0],J[4][1],1.50f*fl,1.10f),.9f);pa=smin(pa,cono(q,{-1.4f,2.0f,.8f},tm+f3{.5f,.2f,.35f},1.2f,1.15f),.8f);{f3 w=mx(tm,{KX[0],KY[0]-2.6f,.4f},.42f);pa=smin(pa,elip(q-v(w),1.5f,1.6f,.62f),.9f);} // tenar y tela del pulgar
    pa=smin(pa,cono(v3(q.x,q.y,q.z*1.38f),{0,.4f,.1f},{0,-9.f,.1f},2.62f*fl,3.35f),1.3f)*.86f;pa=vmin(pa,cono(v3(q.x,q.y,q.z*1.22f),{0,-9.f,.1f},{0,-34.f,.1f},3.35f,4.9f)*.82f);
    // cabezas del cúbito y nudillos
    pa=smin(pa,len(q-v3(1.75f,-1.4f,-.75f))-.75f,.7f);
    vf pr=F(99),re=F(99);for(int i=0;i<5;i++){const float*r=rr[i];float e=i<4?fl:1;if(i<4){pr=vmin(pr,smin(cono(q,J[i][0]+f3{0,0,.10f},mx(J[i][0],J[i][1],.55f),r[0]*e,r[1]*.96f*e),cono(q,mx(J[i][0],J[i][1],.45f),J[i][1],r[1]*.95f*e,r[1]*1.05f),.3f));}
      vf m=cono(q,J[i][1],J[i][2],r[1]*1.05f,r[2]*1.04f);if(i<4)m=smin(m,cap(q,mx(J[i][1],J[i][2],.35f)-no[i][1]*.28f,mx(J[i][1],J[i][2],.65f)-no[i][1]*.28f,r[2]*.92f),.3f);
      f3 pu=mx(J[i][2],J[i][3],.62f)-no[i][2]*(r[3]*.16f);vf x=smin(cono(q,J[i][2],J[i][3]-dr[i][2]*(r[3]*.35f),r[2]*1.03f,r[3]*.98f),len(q-v(pu))-r[3]*1.12f,.30f);
      vf y=smin(m,x,.16f);if(i==4)pa=smin(pa,m,.5f);re=vmin(re,y);}
    // telas entre los dedos
    for(int i=0;i<3;i++){f3 a=J[i][0]+dr[i][0]*1.35f,b=J[i+1][0]+dr[i+1][0]*1.35f;pr=smin(pr,cap(q,a,b,.50f),.55f);}
    vf d=smin(pa,pr,.75f);d=smin(d,re,.14f);
    // uñas: placa curva hundida en la piel
    vf un=F(99);for(int i=0;i<5;i++){vf bo=len(q-v(mx(J[i][2],J[i][3],.7f)))-1.6f;if(!any(bo<.2f)){continue;}vf u,w,h;marco(q,i,u,w,h);float r=rr[i][3],a=r*.98f,b=r*.86f;vf c=(w*w)*(.62f/r)+u*u*.045f;vf hh=h-(r*.98f-c);vf s=vsqrt(vsqrt((u/a)*(u/a)*(u/a)*(u/a)+(w/b)*(w/b)*(w/b)*(w/b)))-1.f;s=s*(b*.8f);vf hueco=vmax(s-.05f,-(hh+.03f));d=smax(d,-vmax(hueco,vabs(h-r)-r*.8f),.05f);vf pl=smax(vabs(hh+.02f)-.030f,s,.03f);un=vmin(un,vmax(pl,bo));}
    cual(d,id,un*.8f,1);
    if(manga){vf yy=q.y-yManga;vf ro=noise3(q*.55f+v3(3.f,0,1.f))*.5f+vsin(q.y*1.9f+noise3(q*.7f)*4.f)*.13f;vf R=vsqrt(q.x*q.x+q.z*q.z*1.4f);vf m=vmax(R-(manga==2?4.1f:3.55f)+yy*.075f-ro*(manga==2?.55f:.35f)*sst(0,-3.f,yy),yy);m=vmax(m,-(R-(manga==2?3.7f:3.2f)-ro*.2f+yy*.075f));cual(d,id,(m-.05f)*.72f,2);if(manga==1){vf pu=vmax(vabs(R-3.35f+yy*.03f)-.32f,vabs(yy+1.3f)-1.5f);cual(d,id,(pu-.10f)*.72f,2);}}
    return d*.93f;}
  vf d(V3 w,vf&id)const{V3 q=loc(w);vf b=bola(q);if(!any(b<.6f)){id=F(0);return b+.3f;}vf x=dd(q,id);return b<.6f?vmax(x,b-.2f):b+.3f;}
  // relieve fino: arrugas de los nudillos, tendones, venas y poros (solo para la normal)
  vf arrugas(V3 q)const{vf s=F(0);for(int i=0;i<5;i++)for(int k=0;k<2;k++){if(i==4&&k==0)continue;f3 c=J[i][k+1];V3 a=q-v(c);if(!any(len(a)<2.2f))continue;f3 t=nrm(dr[i][k]+dr[i][k+1]),n=nrm(no[i][k]+no[i][k+1]);vf u=dot(a,v(t)),h=dot(a,v(n)),w=dot(a,v(la[i]));float r=rr[i][k+1],A=k?.45f:1.f;vf do_=sst(.05f*r,.75f*r,h),pal=sst(-.25f*r,-.7f*r,h);vf cu=u-(w*w)*(u>0.f?F(.20f):F(-.20f));vf ce=vexp(-u*u*(k?14.f:5.0f));vf on=vsin(cu*(k?21.f:15.f)+noise3(q*2.6f)*2.6f);on=vabs(on);s=s+do_*ce*(on-1.f)*(-1.f)*(-.040f*A*(1.f+.9f*edad));vf p1=vexp(-(u+.05f)*(u+.05f)*160.f)+vexp(-(u-.24f)*(u-.24f)*200.f)*.6f;s=s-pal*p1*.045f*(len(a)<2.f?F(1):F(0));}return s;}
  vf venas(V3 q)const{vf x=q.x+(noise3(q*.55f+v3(5.f,1.f,2.f))-.5f)*1.7f,y=q.y;auto li=[&](float x0,float y0,float x1,float y1,float a){vf px=x-x0,py=y-y0;float bx=x1-x0,by=y1-y0;vf h=sat((px*bx+py*by)/(bx*bx+by*by));vf dx=px-h*bx,dy=py-h*by;return vexp(-(dx*dx+dy*dy)/(a*a));};vf s=li(-1.5f,7.6f,-1.2f,4.f,.15f);s=vmax(s,li(.45f,8.2f,.2f,5.2f,.16f));s=vmax(s,li(2.35f,7.4f,1.5f,4.4f,.15f));s=vmax(s,li(.2f,5.2f,-1.2f,4.f,.14f));s=vmax(s,li(.2f,5.2f,1.5f,4.4f,.14f));s=vmax(s,li(-1.2f,4.f,-1.7f,-3.f,.17f));s=vmax(s,li(1.5f,4.4f,1.2f,-6.f,.18f));return s*sst(.1f,-.45f,q.z)*sst(8.8f,7.6f,q.y);}
  vf relieve(V3 w,vf id)const{V3 q=loc(w);vf b=bola(q);vf si=b<.3f?F(1):F(0);vf te=F(0);for(int i=0;i<4;i++){vf k=sat((q.y-1.f)/(KY[i]-1.f));vf dx=q.x-(k*(KX[i]*1.0f)+(1.f-k)*(-.5f+.33f*i));te=te+vexp(-dx*dx*22.f);}te=te*sst(2.4f,5.f,q.y)*sst(KY[1]+.2f,KY[1]-1.6f,q.y)*sst(0.f,-.5f,q.z);
    vf po=(noise3(q*7.5f)*.45f+noise3(q*17.f)*.35f+noise3(q*41.f)*.20f-.5f);vf fi=vabs(noise3(v3(q.x*6.f,q.y*13.f,q.z*6.f))-.5f);
    vf pie=arrugas(q)-te*(.065f+.07f*edad)-venas(q)*(.040f+.055f*edad)+po*.016f-fi*(.018f+.035f*edad)*sst(.4f,-.3f,q.z);
    vf tej=(vsin(q.x*17.f)*vsin(q.y*17.f)+noise3(q*9.f))*(-.018f);if(manga==1)tej=tej-vabs(vsin(vatan2(q.z,q.x)*34.f))*.06f*(q.y>yManga-2.9f?F(1):F(.35f));
    return si*(id<.5f?pie:id<1.5f?vsin(noise3(q*3.f)*2.f)*.002f:tej);}
  static Mat unam(V3 c){Mat m=mate(c,.30f,.030f,.35f);m.ce=c*v3(1.f,.80f,.74f);m.emi=F(.16f);return m;}
  Mat mat(V3 w,V3 n,vf id,V3 tono,V3 tela)const{V3 q=loc(w);vf g=gran(q*.55f),f=noise3(q*1.1f+v3(9.f,0,0));V3 c=tono*(.80f+.40f*g);c=mixc(c,c*v3(1.12f,.80f,.72f),f*.55f);
    vf nu=F(0),pi_=F(0);for(int i=0;i<5;i++){for(int k=0;k<3;k++){if(i==4&&k==0)continue;V3 a=q-v(J[i][k]);nu=vmax(nu,vexp(-dot(a,a)*(k?1.5f:.8f)));}V3 a=q-v(J[i][3]);pi_=vmax(pi_,vexp(-dot(a,a)*.7f));}
    c=mixc(c,c*v3(1.13f,.66f,.58f),nu*.60f+pi_*.55f);vf pal=sst(-.1f,.7f,q.z);c=mixc(c,c*v3(1.16f,.98f,.93f)+v3(.03f,.015f,.012f),pal*.6f);vf ar=sat(arrugas(q)*-22.f);c=c*(1.f-.34f*ar);c=mixc(c,c*v3(.70f,.78f,.88f),venas(q)*(.32f+.30f*edad));
    if(edad>0){vf m=sst(.60f,.80f,noise3(v3(q.x*2.1f+q.y*1.3f,q.y*2.1f-q.x*1.3f,q.z*2.f)+v3(3.f,7.f,1.f))*.62f+noise3(q*4.7f+v3(1.f,2.f,5.f))*.38f)*sst(.2f,-.4f,q.z);c=mixc(c,c*v3(.60f,.45f,.36f),m*.55f*edad);}
    Mat m=mate(c,.46f,.030f,.30f);m.rug=.42f+.14f*g;
    vf un=id<.5f?F(0):F(1);if(any((id>.5f)&(id<1.5f))){V3 cu=rgb(.70f,.44f,.36f);for(int i=0;i<5;i++){vf u,ww,h;marco(q,i,u,ww,h);vi yo=len(q-v(mx(J[i][2],J[i][3],.7f)))<1.5f;float r=rr[i][3];vf lu=sst(.10f,-.06f,vsqrt((u+r*1.0f)*(u+r*1.0f)+ww*ww*.8f)-r*.46f),bl=sst(.80f*r,.88f*r,u+ww*ww*.12f);V3 k=mixc(cu,rgb(.82f,.66f,.58f),lu*.65f);k=mixc(k,rgb(.80f,.72f,.62f),bl*.6f);k=mixc(k,k*v3(.75f,.5f,.45f),sst(r*.70f,r*.86f,vabs(ww))*.5f);cu=sel(yo,k,cu);}m=elige((id>.5f)&(id<1.5f),unam(cu),m);}(void)un;(void)n;
    vf te=.80f+.35f*noise3(q*6.f);m=elige(id>1.5f,mate(tela*te,.85f,.025f,.08f),m);return m;}
  // ---- huesos: 5 metacarpianos, 14 falanges, carpo, radio y cúbito
  static vf hueso(V3 q,f3 a,f3 b,float ra,float s,float rb){f3 d=nrm(b-a);return smin(smin(cono(q,a+d*(ra*.6f),b-d*(rb*.6f),s*1.06f,s),len(q-v(a+d*(ra*.72f)))-ra*.86f,.42f),len(q-v(b-d*(rb*.80f)))-rb*.92f,.36f);}
  vf huesos(V3 w)const{V3 q=loc(w);vf b=bola(q);if(!any(b<.6f))return b+.5f;vf d=F(99);static const float cx[4]={-1.15f,-.35f,.45f,1.2f};
    for(int i=0;i<4;i++){f3 a{cx[i],1.95f,.05f+.06f*std::abs(i-1.5f)},K=J[i][0]+f3{0,-.10f,.08f};d=vmin(d,hueso(q,a,K,.62f,.34f,.74f));f3 b0=J[i][0]+dr[i][0]*(.12f+(i==0?sep:0));float r=R0[i];f3 u=dr[i][0],hc=K+f3{0,-.59f,0}+u*(i==0?sep:0);vf fa=hueso(q,b0+u*.35f,J[i][1]-u*.10f,.55f*r,.36f*r,.55f*r);fa=smin(fa,cono(q,b0+u*.40f,b0+u*1.0f,.80f*r,.44f*r),.30f);d=vmin(d,smax(fa,-(len(q-v(hc))-.80f),.08f));d=vmin(d,hueso(q,J[i][1]+dr[i][1]*.12f,J[i][2]-dr[i][1]*.08f,.57f*r,.31f*r,.45f*r));d=vmin(d,hueso(q,J[i][2]+dr[i][2]*.12f,J[i][3]-dr[i][2]*.30f,.46f*r,.23f*r,.30f*r));}
    d=vmin(d,hueso(q,J[4][0]+dr[4][0]*.2f,J[4][1]-dr[4][0]*.1f,.72f,.42f,.68f));d=vmin(d,hueso(q,J[4][1]+dr[4][1]*.14f,J[4][2]-dr[4][1]*.08f,.64f,.40f,.56f));d=vmin(d,hueso(q,J[4][2]+dr[4][2]*.12f,J[4][3]-dr[4][2]*.4f,.56f,.28f,.34f));
    vf ca=elip(q-v3(-1.45f,1.10f,.25f),.62f,.55f,.55f);ca=vmin(ca,elip(q-v3(-.35f,1.0f,.05f),.55f,.80f,.60f));ca=vmin(ca,elip(q-v3(.65f,1.05f,.05f),.50f,.72f,.60f));ca=vmin(ca,elip(q-v3(-1.0f,.10f,.10f),.80f,.48f,.55f));ca=vmin(ca,elip(q-v3(.15f,.02f,.05f),.58f,.50f,.58f));ca=vmin(ca,elip(q-v3(1.1f,.22f,.10f),.55f,.45f,.5f));d=vmin(d,ca*.85f);
    d=vmin(d,smin(cono(q,{-.85f,-.95f,0},{-1.2f,-3.f,0},1.02f,.62f),cap(q,{-1.2f,-3.f,0},{-1.7f,-30.f,0},.62f),.4f));d=vmin(d,smin(len(q-v3(1.35f,-1.05f,-.15f))-.68f,cap(q,{1.45f,-1.4f,-.1f},{1.7f,-30.f,0},.50f),.5f));return b<.6f?vmax(d*.9f,b-.2f):b+.5f;}
};
static inline V3 colHueso(V3 q){vf g=gran(q*1.3f);return mix(rgb(.62f,.52f,.36f),rgb(.86f,.79f,.63f),g*1.1f)*(1.f-.25f*sst(.62f,.80f,noise3(q*5.f)));}
