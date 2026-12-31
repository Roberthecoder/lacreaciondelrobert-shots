#pragma once
#include "obj.h"
// ---- MESA de la cocina: cuencos con guacamole, aguacates, limones, totopos, cuchara, hueso suelto, pelota, mano, plástico
struct Mesa:Base{std::vector<Cue> k;std::vector<Ag> a;std::vector<Li> l;std::vector<To> t;bool cu=false,te=false,go=false,hu=false,ma=false,pl=false;Cr cr;f3 tj{0,9,0};float tjr=0;f3 gp,hp;Mar hm;float cur=.7f;float py=3,pw=0;std::vector<Ag> pul;float apl=0;float bocado=0;
  Mesa(){luz.L={-.55f,.80f,-.28f};luz.c={2.75f,2.50f,2.10f};luz.cielo={.33f,.38f,.44f};luz.suelo={.13f,.09f,.06f};luz.cL={.6f,.30f,.75f};luz.contra={.55f,.52f,.45f};luz.lsom=3.6f;luz.pen=8;luz.grosor=.18f;cerca=.3f;lejos=46;eps=.0024f;paso=.9f;pasos=170;psom=26;}
  NOI vf dd(V3 p,vf&id)const{vf d=p.y;id=F(0);cual(d,id,8.5f-p.z,1);vf j;for(size_t i=0;i<k.size();i++){vf x=cueD(p,k[i],j);id=x<d?j+10.f+(float)i*10.f:id;d=vmin(d,x);}
    for(size_t i=0;i<a.size();i++){vf x=agD(p,a[i],j);id=x<d?j+40.f+(float)i*2.f:id;d=vmin(d,x);}
    for(size_t i=0;i<l.size();i++){vf b=len(p-v(l[i].c))-.6f*l[i].e;cual(d,id,(b>.3f?b:limD(p,l[i])),60+i);}
    for(size_t i=0;i<t.size();i++)cual(d,id,totD(p,t[i]),70+i);
    if(cu)cual(d,id,crD(p,cr),90);
    if(te){V3 q=rz(p-v(tj),tjr);cual(d,id,tejD(q),91);}
    if(go)cual(d,id,golfD(p-v(gp)),92);
    if(hu){V3 q=p-v(hp);cual(d,id,elip(q,.395f,.445f,.395f)-.004f*noise3(q*7.f),93);}
    if(ma){V3 q=hm.l(p);vf bo=cap(q,{0,.8f,.1f},{0,-5.4f,-.5f},1.15f)*hm.e;if(any(bo<.8f)){vf x=manoG(q,cur,j)*hm.e;id=x<d?j+95.f:id;d=vmin(d,x);}else cual(d,id,vmax(bo,.3f),95);}
    if(!pul.empty()){for(size_t i=0;i<pul.size();i++){const Ag&g=pul[i];V3 q=g.l(p);float s=1-apl*(.55f+.25f*azar(i,31));q.z=q.z*(1/std::max(.12f,s));V3 w=v3(q.x*(1.12f-.16f*apl),q.y*(1.12f-.16f*apl),q.z);vf x=smax(agW(w)+.04f,-q.z,.05f)*s-.05f*apl*gran(q*3.f)+.20f*apl*(gran(p*2.6f)-.45f)+.05f*apl*(noise3(p*9.f)-.5f);x=smax(x,-elip(w-v3(0,-.17f,0),.40f,.45f,.40f*(1-apl*.6f)),.05f);x=smax(x,ollaIn(p-v(k[0].c),k[0])-.02f,.05f);cual(d,id,x*.6f,80+i);}}
    if(bocado>0&&!t.empty()){V3 q=t[0].l(p)-v3(0,.36f,-.10f);vf x=elip(q,.27f*bocado,.33f*bocado,.15f*bocado)-(.12f*gran(q*3.f)+.010f*noise3(q*15.f)-.06f)*bocado;cual(d,id,x*.7f*t[0].e,99);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  float plano(float x,float z)const{return 0;}
  // plástico: hoja que baja y toma la forma de la superficie y del borde
  vf hpl(V3 q)const{vf h=alt(q,k[0]);vf r=vsqrt(q.x*q.x+q.z*q.z);float top=k[0].top;vf bo=F(top+.03f)-1.25f*vmax(r-1.98f,0.f)-(.10f*vsin(vatan2(q.z,q.x)*13.f+noise(q.x*2.f,q.z*2.f)*5.f)+.07f*noise(q.x*7.f,q.z*7.f))*sst(1.75f,2.4f,r);vf re=mix(h+.022f,bo,sst(1.50f,1.70f,r));vf ar=.030f*noise(q.x*3.f+q.z*4.f,q.z*2.f-q.x)+.020f*vabs(vsin(q.x*5.f+noise(q.x*2.f,q.z*2.f)*6.f));vf li=F(py)+ar*3.f+.05f*vsin(q.x*2.f+T*3.f);return vmax(re+ar*.35f,li);}
  vf vidrio(V3 p)const{if(!pl)return F(1e3f);V3 q=p-v(k[0].c);vf e=vmax(vabs(q.x)-2.45f,vabs(q.z)-2.30f);vf ap=vmax(vabs(q.y-2.f)-2.8f,e);if(!any(ap<.4f))return ap+.05f;vf y=q.y-hpl(q);return ap>.4f?ap+.05f:vmax((vabs(y)-.012f)*.36f,e);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{(void)p;(void)gr;V3 rf=rd-n*(2.f*dot(n,rd));vf bo=vexp(vlog(vmax(1.f-nv,1e-4f))*2.f);vf ar=vabs(noise(p.x*2.1f+p.z*1.3f,p.z*2.3f-p.x)-.5f);vf ar2=vabs(noise(p.x*4.1f-p.z*2.f+9.f,p.z*3.7f+p.x*2.f)-.5f);V3 q=p-v(k[0].c);vf e=vmax(vabs(q.x)-2.45f,vabs(q.z)-2.30f);vf li=sst(.020f,.0f,ar)*.30f+sst(.018f,.0f,ar2)*.16f+sst(-.05f,-.01f,e)*.5f;return c*rgb(.84f,.88f,.90f)+rgb(.075f,.085f,.095f)+rgb(1.f,1.02f,1.05f)*li+v3(vmin(reflejo(rf).x*(fr*.35f+.05f+.07f*bo),F(.22f)),vmin(reflejo(rf).y*(fr*.35f+.05f+.07f*bo),F(.22f)),vmin(reflejo(rf).z*(fr*.35f+.05f+.07f*bo),F(.23f)))+rgb(1,1,1)*vmin(sp*sp*.25f,F(.42f));}
  NOI Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);V3 tb=madera(p*.62f)*rgb(1.45f,1.30f,1.15f);Mat m=mate(tb,.42f,.045f);m=elige((id>.5f)&(id<1.5f),mate(azul(p)*F(.55f),.25f,.045f),m);
    for(size_t i=0;i<k.size();i++){float b=10+10*i;vi q=(id>b-.5f)&(id<b+5.5f);if(any(q))m=elige(q,cueM(p,n,k[i],id-b),m);}
    for(size_t i=0;i<a.size();i++){float b=40+2*i;vi q=(id>b-.5f)&(id<b+1.5f);if(any(q))m=elige(q,agM(p,n,a[i],id-b),m);}
    for(size_t i=0;i<l.size();i++)m=elige((id>59.5f+i)&(id<60.5f+i),limM(p,l[i]),m);
    for(size_t i=0;i<t.size();i++)m=elige((id>69.5f+i)&(id<70.5f+i),totM(p,t[i]),m);
    if(cu){V3 q=cr.l(p);vf n_=gran(q*5.f);Mat w=mate(rgb(.27f,.27f,.26f),.24f,.75f);Mat g=mate(mix(rgb(.17f,.10f,.035f),rgb(.25f,.27f,.05f),sst(.4f,.6f,noise3(q*4.f+v3(3,0,0)))),.34f,.05f,.2f);w=elige((q.z<.30f)&(n_+q.z*-.35f>.47f),g,w);m=elige((id>89.5f)&(id<90.5f),w,m);}m=elige((id>90.5f)&(id<91.5f),piedra(p-v(tj)),m);m=elige((id>91.5f)&(id<92.5f),mate(rgb(.80f,.80f,.78f),.20f,.05f,.1f),m);
    if(hu){Ag g;g.c=hp;m=elige((id>92.5f)&(id<93.5f),agM(p,n,g,F(1)),m);}
    if(ma){V3 q=hm.l(p);m=elige((id>94.5f)&(id<96.5f),matMano(q,id-95.f),m);}
    for(size_t i=0;i<pul.size();i++){vi q=(id>79.5f+i)&(id<80.5f+i);if(any(q)){V3 w=pul[i].l(p);vf e=-agW(w)+.06f*(gran(w*3.f)-.5f);V3 c=mix(rgb(.16f,.27f,.030f),rgb(.51f,.44f,.13f),sst(.05f,.30f,vmax(e,0.f)));c=c*(.85f+.3f*gran(p*5.f));m=elige(q,mate(c,.32f,.05f,.3f),m);}}
    if(bocado>0){Cue z;z.br=0;Mat g=cueM(v3(p.x,p.y*.7f+.3f,p.z),n,z,F(0));m=elige(id>98.5f,g,m);}
    (void)rd;return m;}
  V3 fondo(V3 r)const{return mix(rgb(.10f,.07f,.05f),rgb(.30f,.28f,.24f),sst(-.1f,.4f,r.y));}
  V3 reflejo(V3 r)const{vf a=vatan2(r.x,-r.z);vf ve=sst(.60f,.45f,vabs(a+.95f))*sst(.25f,.38f,r.y)*sst(.96f,.88f,r.y);return mix(v(luz.suelo),v(luz.cielo),sst(-.2f,.5f,r.y))+rgb(2.6f,2.5f,2.3f)*ve;}
};
