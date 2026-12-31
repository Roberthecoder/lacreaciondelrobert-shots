#pragma once
#include "mano.h"
// ================= EL PIE. 1 = 1 cm. Izquierdo, dedos hacia −z (a la cámara), dedo gordo en x=0, los demás hacia +x; esp −1 = derecho.
// Proporciones: foto de pie de Commons; uña enferma: foto CDC/PHIL 579 (T. rubrum, dedo gordo).
struct Pie{f3 P{0,0,0};float esp=1,gir=0;V3 tono=rgb(.45f,.258f,.168f);
  float sano=-.2f,inv=1.4f,dan=1; // sano: fracción de uña nueva desde la base; inv: cuánto invadió desde la punta; dan: fuerza del daño
  float rojo=0,crema=0,rot=1,gru=1; // rot: se quiebra; gru: se engruesa
  void abre(float a){J[4][1].x+=a*.5f;J[4][2].x+=a;J[4][3].x+=a*1.25f;uc[4].x+=a*1.2f;}
  vf pliegue(V3 q,float k)const{V3 a=q-v3(6.98f+.12f*k,1.70f,4.55f);return vexp(-(a.x*a.x*3.2f+a.y*a.y*.9f+a.z*a.z*.50f)*(1.f/k));}
  f3 J[5][4],dr[5],no[5],la[5],uc[5];float rr[5][4],ua[5],ub[5];
  Pie(){static const float X[5][4]={{.75f,.12f,.02f,0},{3.15f,2.98f,2.85f,2.75f},{5.05f,4.88f,4.70f,4.58f},{6.8f,6.55f,6.32f,6.18f},{8.25f,8.0f,7.75f,7.58f}},Y[5][4]={{2.35f,1.95f,1.55f,1.34f},{2.3f,2.10f,1.42f,.98f},{2.1f,1.95f,1.30f,.90f},{1.9f,1.75f,1.18f,.84f},{1.65f,1.5f,1.05f,.78f}},Z[5][4]={{6.4f,3.4f,1.5f,.72f},{5.4f,2.9f,1.35f,.50f},{6.0f,3.6f,2.15f,1.32f},{6.8f,4.6f,3.25f,2.45f},{7.9f,5.8f,4.60f,3.85f}};static const float R[5]={1.24f,.84f,.79f,.75f,.72f};
    for(int i=0;i<5;i++){for(int k=0;k<4;k++)J[i][k]={X[i][k],Y[i][k],Z[i][k]};float r=R[i];rr[i][0]=r*1.12f;rr[i][1]=r*(i?1.02f:1.04f);rr[i][2]=r*(i?.94f:1.03f);rr[i][3]=r*(i?.92f:.98f);f3 d=nrm(J[i][3]-J[i][2]);if(i==0)d=nrm(f3{0,-.22f,-1});dr[i]=d;f3 u=f3{0,1,0};u=nrm(u-d*dot(u,d));no[i]=u;la[i]=nrm(cruz(d,u));if(la[i].x<0)la[i]=la[i]*-1.f;uc[i]=i?mx(J[i][2],J[i][3],.75f):f3{0,1.44f,.78f};ua[i]=i?r*.60f:.88f;ub[i]=i?r*.60f:.86f;}}
  V3 loc(V3 w)const{V3 q=ry(w-v(P),gir);return v3(q.x*esp,q.y,q.z);}
  void marco(V3 q,int i,vf&u,vf&w,vf&h)const{V3 a=q-v(uc[i]);u=dot(a,v(dr[i]));w=dot(a,v(la[i]));h=dot(a,v(no[i]));}
  // enfermedad de la uña grande en el punto (u a lo largo, w a lo ancho)
  vf mal(vf u,vf w)const{vf s=(u/ua[0]+1.f)*.5f;vf on=(noise(w*2.6f+4.f,F(1.7f))-.5f)*.10f-w*w*.10f;vf a=sst(sano-.015f,sano+.035f,s+on*.5f);vf b=sst(1.f-inv-.06f,1.f-inv+.10f,s+(noise(w*4.f,F(3.f))-.5f)*.22f+vabs(w)*.05f);return a*b*dan;}
  // id: 0 piel, 1 uña gorda, 2 las otras uñas
  NOI vf dd(V3 q,vf&id)const{id=F(0);
    vf pa=cono(q,{1.05f,2.15f,6.6f},{2.9f,5.0f,13.6f},1.85f,2.9f);pa=smin(pa,cono(q,{4.2f,2.2f,6.8f},{3.9f,5.3f,14.f},1.75f,3.0f),1.2f);pa=smin(pa,cono(q,{7.5f,1.75f,8.2f},{4.9f,4.1f,14.5f},1.45f,2.9f),1.2f);
    pa=smin(pa,cono(q,{3.8f,7.f,16.8f},{3.8f,40.f,18.8f},3.35f,4.6f),2.2f);pa=smin(pa,cono(q,{3.8f,2.7f,21.3f},{3.9f,2.4f,13.f},2.75f,2.5f),1.6f);pa=smin(pa,len(q-v3(.95f,7.2f,16.6f))-.9f,1.1f);
    vf d=pa;vf re=F(99);
    for(int i=0;i<5;i++){const float*r=rr[i];vf bo=len(q-v(mx(J[i][0],J[i][3],.55f)))-(i?4.2f:5.0f);if(!any(bo<.8f)){d=vmin(d,bo+.4f);continue;}V3 z=i?q:v3(q.x,q.y*1.06f-.06f,q.z);
      vf m=smin(cono(z,J[i][0],J[i][1],r[0],r[1]),cono(z,J[i][1],J[i][2],r[1],r[2]),.25f);
      f3 pu=J[i][3]+f3{0,-r[3]*.10f,i?0.f:.10f};m=smin(m,smin(cono(z,J[i][2],J[i][3],r[2],r[3]*.94f),len(z-v(pu))-r[3]*1.02f,.3f),.22f);re=vmin(re,m);}
    d=smin(d,re,.42f);d=smax(d,F(.02f)-q.y,.25f);
    vf un=F(99);for(int i=0;i<5;i++){float a=ua[i],b=ub[i];vf bo=len(q-v(uc[i]+no[i]*(i?rr[i][3]*.6f:.9f)))-(i?1.0f:1.75f);if(!any(bo<.25f))continue;vf u,w,h;marco(q,i,u,w,h);float r=i?rr[i][3]*.98f:1.17f;vf c=w*w*(i?.60f/r:.40f)+u*u*(i?.10f:.045f);vf hh=h-(r-c);vf x=vabs(u)/a,y=vabs(w)/b;vf s=(vsqrt(vsqrt(x*x*x*x+y*y*y*y))-1.f)*(b*.86f);
      vf ma=i?F(0):mal(u,w);if(i==0){vf fr=sst(.35f,.95f,u/a);s=s+ma*fr*rot*(.12f*sst(.45f,.80f,noise(w*3.1f+2.f,u*1.5f+5.f))+.035f*noise(w*9.f,u*5.f));}
      vf lomo=vexp(-(s-.10f)*(s-.10f)*(i?130.f:55.f))*sst(a*.75f,a*.1f,u)*sst(-.6f,-.1f,h-r*.45f);vf ce=bo<.2f?F(1):F(0);d=d-lomo*(i?.035f:.085f)*ce;
      vf hueco=vmax(s-.035f,-(hh+.04f));d=smax(d,-vmax(hueco,vabs(h-r)-r*.75f),.06f);vf th=(i?.026f:.034f)+ma*gru*.050f;vf pl=smax(vabs(hh+.02f-ma*gru*.036f)-th,s,.04f);pl=bo<.2f?pl:F(99);id=pl<un?F(i?2.f:1.f):id;un=vmin(un,pl);}
    id=un*.85f<d?id:F(0);d=vmin(d,un*.85f);
    return d*.90f;}
  vf bola(V3 q)const{return vmin(caja(q-v3(4.0f,3.4f,11.2f),6.0f,4.4f,13.2f,1.f),caja(q-v3(3.8f,24.f,18.f),5.4f,20.f,5.8f,1.f));}
  vf d(V3 w,vf&id)const{V3 q=loc(w);vf b=bola(q);if(!any(b<.6f)){id=F(0);return b+.3f;}vf x=dd(q,id);return b<.6f?vmax(x,b-.2f):b+.3f;}
  // arrugas del nudillo: líneas que cruzan el dedo
  vf arru(V3 q)const{vf s=F(0);for(int i=0;i<5;i++){V3 a=q-v(J[i][1]);if(!any(len(a)<2.6f))continue;f3 t=nrm(J[i][3]-J[i][1]);t=nrm(f3{t.x,t.y*.3f,t.z});vf u=dot(a,v(t));float r=rr[i][1];vf cu=u+a.x*a.x*(i?.10f:.12f);vf on=vabs(vsin(cu*(i?11.f:8.0f)+noise3(q*1.9f)*2.4f));vf ce=vexp(-u*u*(i?4.5f:1.7f))*sst(r*.05f,r*.7f,a.y);s=s+ce*(1.f-on)*(1.f-on)*.055f*sst(2.5f,1.8f,len(a));}
    V3 b=q-v3(0,2.7f,2.05f);if(any(len(b)<1.6f)){vf u=b.z+b.x*b.x*.25f;s=s+vexp(-u*u*9.f)*sst(1.2f,.7f,vabs(b.x))*vabs(vsin(u*15.f+noise3(q*3.f)*2.f))*.012f*sst(1.55f,1.1f,len(b));}return s;}
  vf relieve(V3 w,vf id)const{V3 q=loc(w);vf po=(noise3(q*7.5f)*.40f+noise3(q*17.f)*.35f+noise3(q*41.f)*.25f-.5f);vf fi=vabs(noise3(v3(q.x*5.f,q.y*9.f,q.z*12.f))-.5f)+.6f*vabs(noise3(v3(q.x*19.f,q.y*16.f,q.z*15.f))-.5f);
    vf te=F(0);for(int i=0;i<5;i++){vf k=sat((q.z-J[i][0].z)/(13.f-J[i][0].z));vf dx=q.x-(J[i][0].x*(1.f-k)+3.7f*k);te=te+vexp(-dx*dx*9.f)*sst(5.5f,8.f,q.z)*sst(13.f,10.f,q.z);}vf ve=vabs(noise(q.x*.42f+q.z*.16f+3.f,q.z*.20f)-.5f);ve=vexp(-ve*ve*900.f)*sst(6.f,8.5f,q.z);
    vf piel=-arru(q)+po*.014f-fi*.013f+te*.10f*sst(2.f,3.f,q.y)+ve*.05f;vf u,ww,h;marco(q,0,u,ww,h);vf ma=mal(u,ww);vf est=(noise(ww*8.f,u*.7f)-.5f)*.020f+(noise(ww*22.f,u*1.2f)-.5f)*.006f;vf gru=(noise3(q*5.f)-.5f)*.045f+(noise3(q*13.f)-.5f)*.022f;
    float cre=crema;if(cre>0)piel=piel+cre*.05f*sst(.30f,.55f,pliegue(q,.75f)+.25f*(noise3(q*3.5f)-.5f))*(.7f+.6f*noise3(q*6.f));vf una=(noise(ww*24.f,u*.7f)-.5f)*.0045f*(1.f-ma)+ma*(est+gru*sst(-.2f,.8f,u));return id<.5f?piel:id<1.5f?una:id>2.5f?(noise3(q*4.f)-.5f)*.14f:F(0);}
  NOI Mat mat(V3 w,vf id)const{V3 q=loc(w);vf g=granM(q*.5f),f=noise3(q*.9f+v3(9.f,0,0));V3 c=tono*(.80f+.40f*g);c=mixc(c,c*v3(1.12f,.80f,.72f),f*.5f);vf pu=F(0);for(int i=0;i<5;i++){V3 a=q-v(J[i][3]);pu=vmax(pu,vexp(-dot(a,a)*(i?.8f:.45f)));a=q-v(J[i][1]);pu=vmax(pu,vexp(-dot(a,a)*.9f)*.7f);}
    c=mixc(c,c*v3(1.16f,.74f,.66f),pu*.60f);c=c*(1.f-.40f*sat(arru(q)*20.f));c=mixc(c,c*v3(1.12f,1.02f,.95f)+v3(.03f,.018f,.012f),sst(1.1f,.3f,q.y)*.5f);
    if(rojo>0){c=mixc(c,rgb(.58f,.13f,.10f),pliegue(q,1.25f)*1.1f*rojo*(.6f+.5f*noise3(q*4.f)));}
    if(rojo>0)c=mixc(c,rgb(.70f,.56f,.48f),sst(.62f,.74f,noise3(q*7.f))*pliegue(q,1.f)*rojo*.7f);if(crema>0)c=mixc(c,rgb(.80f,.79f,.75f),crema*.92f*sst(.30f,.55f,pliegue(q,.75f)+.25f*(noise3(q*3.5f)-.5f)));Mat m=mate(c,.46f,.030f,.30f);m.rug=.42f+.14f*g;
    if(any(id>.5f)){vf u,ww,h;marco(q,0,u,ww,h);vf ma=mal(u,ww),s=(u/ua[0]+1.f)*.5f;float L=.3f*tono.x[0]+.6f*tono.y[0]+.1f*tono.z[0];float tk=std::min(1.f,.62f+L);V3 ro=rgb(.68f*tk,.395f*tk,.325f*tk);V3 k=mixc(ro,rgb(.83f,.66f,.58f),sst(.10f,-.04f,vsqrt((u+.95f)*(u+.95f)+ww*ww*.7f)-.42f)*.7f);k=mixc(k,rgb(.83f,.77f,.66f),sst(.90f,.935f,s+ww*ww*.05f)*.85f);k=mixc(k,k*v3(.78f,.55f,.50f),sst(.62f,.84f,vabs(ww))*.5f);k=k*(.94f+.12f*noise(ww*16.f,u*.6f));
      vf e1=noise(ww*7.f+3.f,u*.55f),e2=noise(ww*15.f+9.f,u*.9f+4.f),e3=fbm(ww*3.f+1.f,u*2.6f,3);V3 a=mix(rgb(.34f,.205f,.075f),rgb(.54f,.415f,.245f),sat(e1*.8f+e2*.45f-.1f));a=mixc(a,rgb(.235f,.130f,.050f),sst(.54f,.76f,e2*.5f+e3*.62f)*.75f);a=mixc(a,rgb(.70f,.64f,.49f),sst(.52f,.72f,e3)*sst(.55f,.95f,s)*.65f);k=mix(k,a,ma);
      Mat n=mate(k,.26f,.035f,.32f);n.rug=.25f+.42f*ma;n.ce=k*v3(1.f,.80f,.70f);n.emi=F(.13f);m=elige(id==1.f,n,m);Mat o=mate(ro,.28f,.035f,.32f);o.ce=ro;o.emi=F(.12f);m=elige(id==2.f,o,m);m=elige(id==3.f,mate(rgb(.88f,.87f,.84f),.35f,.05f,.4f),m);}
    return m;}
};
