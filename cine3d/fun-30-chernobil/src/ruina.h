#pragma once
#include "piezas.h"
#include <array>
#include <utility>
// ===== radiación: trazos breves de luz (no se ve en la realidad; el rótulo lo dice). De A hacia B, i-ésimo rayo
static const f3 ORO={1.0f,.80f,.30f};
static void trazoR(Buf&b,float x0,float y0,float x1,float y1,float r0,float r1,f3 col,float al,float z0,float z1){float R=std::max(r0,r1)+1.5f,dx=x1-x0,dy=y1-y0,l2=dx*dx+dy*dy+1e-6f;int X0=std::max(0,(int)(std::min(x0,x1)-R)),X1=std::min(WD-1,(int)(std::max(x0,x1)+R)),Y0=std::max(0,(int)(std::min(y0,y1)-R)),Y1=std::min(HT-1,(int)(std::max(y0,y1)+R));
  for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){float px=x+.5f-x0,py=y+.5f-y0,h=std::min(1.f,std::max(0.f,(px*dx+py*dy)/l2)),ex=px-dx*h,ey=py-dy*h,d=std::sqrt(ex*ex+ey*ey),r=(r0+(r1-r0)*h)*(.25f+.75f*h),k=al*h*h;if(r<.8f){k*=r/.8f;r=.8f;}float a=std::min(1.f,std::max(0.f,r-d+.5f))*k;if(a<=0||(z0+(z1-z0)*h)>b.z[(size_t)y*WD+x]*1.01f)continue;float*q=b.at(x,y);q[0]+=col.x*a;q[1]+=col.y*a;q[2]+=col.z*a;}}
static void rayo(Buf&B,const Cam&c,f3 a,f3 b,float u,float lar,float r,float al,f3 col=ORO){if(u<=0||u>=1+lar)return;float u1=std::min(1.f,u),u0=std::max(0.f,u-lar);f3 p=mx(a,b,u0),q=mx(a,b,u1);float x0,y0,z0,x1,y1,z1;if(!proy(c,p,x0,y0,z0)||!proy(c,q,x1,y1,z1)||z0<.3f||z1<.3f)return;trazoR(B,x0,y0,x1,y1,std::min(WD*.02f,r/z0/c.tv*HT*.5f),std::min(WD*.02f,r/z1/c.tv*HT*.5f),col,al,z0,z1);}
static float ciclo(int i,float t,float vel,int&n){float x=t*vel*(.75f+.5f*azar(i,51))+azar(i,52)*7;n=(int)std::floor(x);return x-n;}
// ===== concreto: color y relieve. x,y en decímetros
struct Con{vf h;V3 c;};
static vf conH(vf x,vf y){vf g=fbm(x*.22f,y*.22f,3);vf po=cel2(x*2.6f,y*2.6f).d;vf gr=vabs(noise(x*.42f+3.f,y*.55f+9.f)+.35f*noise(x*2.1f,y*2.1f)-.68f);vf jy=y*(1/6.f),jx=x*(1/11.f);jy=vabs(jy-vround(jy))*6.f;jx=vabs(jx-vround(jx))*11.f;return (g-.5f)*.16f-.05f*sst(.15f,.05f,po)*sst(.62f,.78f,noise(x*.7f,y*.7f))-.10f*sst(.018f,.0f,gr)*sst(.5f,.62f,noise(x*.13f+4.f,y*.13f))-.07f*(sst(.13f,.02f,jy)+sst(.13f,.02f,jx))+(noise(x*7.f,y*7.f)-.5f)*.022f;}
static vf desc(vf x,vf y,float lin){return sst(-.10f,.10f,F(lin)-y+(fbm(x*.16f+3.f,y*.16f,4)-.5f)*9.f*0.f+((fbm(x*.33f+5.f,y*.33f+2.f,4)-.47f)*5.5f)*sst(-9.f,9.f,F(lin)-y+3.f)-1.0f);}
static V3 conC(vf x,vf y,float lin,vf&pin){vf g=fbm(x*.30f+1.f,y*.30f,4),f=noise(x*9.f,y*9.f),ch=fbm(x*.9f,y*.07f+3.f,3);V3 c=mix(rgb(.125f,.118f,.105f),rgb(.33f,.315f,.285f),g*.9f+f*.25f);c=c*(1.f-.55f*sst(.50f,.72f,ch));c=mixc(c,rgb(.26f,.125f,.050f),sst(.60f,.76f,fbm(x*.55f+8.f,y*.10f,3))*.7f);pin=desc(x,y,lin);V3 v=mix(rgb(.085f,.105f,.088f),rgb(.150f,.178f,.148f),g)*(.85f+.25f*f)*(1.f-.4f*sst(.55f,.75f,ch));return mix(c,v,pin);}
// ===== mancha del hongo: colonias que se juntan. tipo 0 = oscuro con melanina; 1 verde, 2 blanco, 3 rosado, 4 ocre
struct Co{float x,y,r;int t;float o=0;};
struct Muro:Base{ std::vector<Co> co; f3 foc{0,0,0};float fr=99,amb=.10f; bool cuarto=true; float lin=1.5f; f3 mon{0,0,0}; bool pila=false; float bri=0; std::vector<std::array<f3,3>> esc_;
  Muro(){luz.L={-.45f,.55f,-.75f};luz.c={3.1f,2.9f,2.5f};luz.cielo={.42f,.46f,.52f};luz.suelo={.20f,.17f,.14f};luz.cL={.8f,.3f,.2f};luz.contra={.25f,.35f,.5f};luz.lsom=4.f;luz.pen=7;luz.grosor=.2f;cerca=.6f;lejos=120;eps=.006f;paso=.8f;pasos=170;psom=22;}
  void manchas(vf x,vf y,vf&v,vf&tip,vf&cen)const{v=F(30);tip=F(0);cen=F(9);for(auto&k:co){if(k.r<=.02f)continue;vf dx=x-k.x,dy=y-k.y;vf q=vsqrt(dx*dx+dy*dy*.92f)-k.r;vi m=q<v;tip=m?F((float)k.t):tip;cen=m?(q+k.r)*(1/k.r):cen;v=smin(v,q,std::min(1.2f,k.r*.6f+.05f));}vi c=v<2.5f;if(any(c)){v=v+(fbm(x*.85f+4.f,y*.85f,3)-.47f)*1.5f*sst(-3.f,.3f,v+.6f)+(noise(x*5.f,y*5.f)-.5f)*.22f;}}
  vf muroH(vf x,vf y)const{vf v,t,c;manchas(x,y,v,t,c);vf h=conH(x,y)+.035f*desc(x,y,lin);vf m=sst(.10f,-.55f,v);if(any(m>0.f)){vf ve=noise(x*11.f,y*11.f)*.6f+noise(x*23.f,y*23.f)*.4f;h=h*(1.f-.6f*m)+m*(.13f+.10f*fbm(x*1.3f,y*1.3f,3)+ve*.095f);}return h;}
  vf caras(V3 p,vf&id)const{id=F(1);vf d=F(60);
    if(cuarto){vf s=p.y+8.6f-fbm(p.x*.5f,p.z*.5f,3)*1.0f;d=s*.8f;vf te=17.f-p.y;vf vg=caja(v3(p.x,p.y-16.5f,p.z+5.f),40,1.6f,1.1f,.08f);te=vmin(te,vg);vf iz=p.x+13.5f;te=vmin(te,iz);d=vmin(d,te);
      vf tb=vsqrt((p.y-10.6f)*(p.y-10.6f)+(p.z+1.9f)*(p.z+1.9f))-.80f;vf bx=p.x*(1/7.f);bx=vabs(bx-vround(bx))*7.f;tb=vmin(tb,vmax(vsqrt((p.y-10.6f)*(p.y-10.6f)+(p.z+1.9f)*(p.z+1.9f))-1.18f,bx-.22f));vf t2=vsqrt((p.x+10.2f)*(p.x+10.2f)+(p.z+1.3f)*(p.z+1.3f))-.55f;t2=vmin(t2,vsqrt((p.y-12.6f)*(p.y-12.6f)+(p.z+1.5f)*(p.z+1.5f))-.38f);vf tt=vmin(tb,t2);id=tt<d?F(2):id;d=vmin(d,tt);}
    else{vf s=p.y+8.6f-fbm(p.x*.5f,p.z*.5f,3)*1.0f;d=s*.8f;}
    for(auto&e:esc_){vf bo=len(p-v(e[0]))-(e[1].x+e[1].y+e[1].z);if(!any(bo<1.f)){d=vmin(d,bo);continue;}V3 q=rz(ry(p-v(e[0]),e[2].x),e[2].y);q=rx(q,e[2].z);vf b=caja(q,e[1].x,e[1].y,e[1].z,.10f)-(noise3(q*1.4f)-.5f)*.35f;b=b*.7f;id=b<d?F(3):id;d=vmin(d,b);}
    return d;}
  vf dd(V3 p,vf&id)const{vf w=-p.z;vi c=w<.52f;if(any(c)){vf h=muroH(p.x,p.y);w=c?w-h:w-.42f;}else w=w-.42f;if(cuarto){vf hu=caja(v3(p.x-13.2f,p.y+1.f,p.z),3.6f,9.8f,3.5f,.05f);w=vmax(w,-hu);}w=w*.75f;vf o=caras(p,id);id=w<o?F(0):id;return vmin(w,o);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  __attribute__((noinline)) Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf pin;V3 c=conC(p.x+(id>.5f?p.z*.9f:F(0)),p.y+(id>.5f?p.z*.5f:F(0)),lin,pin);if(any(id>.5f)){vf p2;V3 c2=conC(p.x+p.z*.9f,p.y+p.z*.5f,-99.f,p2);c=sel(id>.5f,c2,c);pin=id>.5f?F(0):pin;}Mat M=mate(c,.85f,.035f,.02f);M.rug=.85f-.35f*pin*(id<.5f?F(1):F(0));
    vf ox=fbm(p.x*1.1f,p.y*1.1f+p.z,4);V3 me=mix(rgb(.16f,.17f,.17f),rgb(.30f,.13f,.045f),sst(.38f,.55f,ox));M=elige((id>1.5f)&(id<2.5f),mate(me,.6f,.08f),M);
    vi w=id<.5f;if(any(w)){vf v,t,cn;manchas(p.x,p.y,v,t,cn);vf m=sst(.16f,-.16f,v);vf g=noise(p.x*17.f,p.y*17.f),g2=fbm(p.x*1.6f,p.y*1.6f,3);vf bo=sst(-.75f,-.05f,v);
      V3 os=mix(rgb(.0035f,.0038f,.0030f),rgb(.019f,.021f,.015f),g*.55f+g2*.6f-.18f);os=mixc(os,rgb(.085f,.090f,.070f),bo*(.15f+.45f*g));
      V3 ve=mix(rgb(.035f,.060f,.048f),rgb(.080f,.115f,.092f),g*.6f+g2*.4f);ve=mixc(ve,rgb(.38f,.39f,.36f),bo);V3 bl=mix(rgb(.28f,.275f,.25f),rgb(.44f,.43f,.40f),g);V3 ro=mix(rgb(.17f,.128f,.110f),rgb(.25f,.200f,.172f),g2);V3 oc=mix(rgb(.15f,.12f,.065f),rgb(.25f,.205f,.12f),g);
      V3 k=sel(t<.5f,os,sel(t<1.5f,ve,sel(t<2.5f,bl,sel(t<3.5f,ro,oc))));M.a=sel(w,mix(M.a,k,m),M.a);M.rug=w?mix(M.rug,F(.92f),m):M.rug;vf nv=sat(-dot(n,rd));M.emi=w&(t<.5f)?m*(.018f+bri*.5f*vpow(1.f-nv,1.5f)*g):F(0);M.ce=mix(rgb(.6f,.7f,.6f),rgb(1.f,.72f,.25f),F(std::min(1.f,bri*3)));}
    if(cuarto){vi hq=w&(p.z>.8f);M.a=sel(hq,M.a*.25f,M.a);}
    // haz de la linterna
    if(fr<90){vf dx=p.x-foc.x,dy=p.y-foc.y,dz=(p.z-foc.z)*.6f;vf r=vsqrt(dx*dx+dy*dy+dz*dz)*(1/fr);vf s=amb+(1.f-amb)*(sst(1.15f,.70f,r)*.78f+.30f*vexp(-r*r*2.5f));M.a=M.a*s;M.esp=M.esp*s;M.emi=M.emi*s;}
    return M;}
  V3 fondo(V3)const{return rgb(.010f,.012f,.016f);}
};
static std::vector<Co> manchaGrande(float k){std::vector<Co>o;static const float P[][3]={{0,0,3.3f},{2.6f,1.9f,2.0f},{-2.7f,-1.5f,2.1f},{1.6f,-2.9f,1.7f},{-1.7f,2.9f,1.5f},{4.6f,-1.1f,1.0f},{-4.9f,1.3f,.95f},{3.7f,4.6f,.8f},{-3.6f,-4.7f,.85f},{.4f,5.4f,.6f},{5.6f,2.7f,.5f},{-5.9f,-2.6f,.6f},{2.9f,-5.6f,.65f},{-.8f,-5.4f,.5f},{-6.4f,4.2f,.45f},{6.9f,-3.6f,.55f}};int i=0;for(auto&p:P){float q=ss(-.6f+.05f*i,1.f+.02f*i,k*1.35f-.02f*i);o.push_back({p[0],p[1],p[2]*(.62f+.38f*k)*mx(i<5?.8f:.35f,1.f,q),0});i++;}
  for(int j=0;j<16;j++){float a=azar(j,61)*6.283f,r=6.f+4.5f*azar(j,62);o.push_back({r*std::cos(a),r*std::sin(a)*1.15f,(.14f+.30f*azar(j,63))*(.4f+.6f*k),0});}return o;}
// pelusa: conidióforos que se asoman de la mancha, con cabecita
static void vello(Buf&B,const Cam&c,const Muro&e,int N,float R,float al,f3 cen={0,0,0},float br=0){for(int i=0;i<N;i++){float a=azar(i,71)*6.283f,r=R*std::sqrt(azar(i,72));float x=cen.x+r*std::cos(a),y=cen.y+r*std::sin(a);float sx,sy,z;if(!proy(c,{x,y,-.3f},sx,sy,z)||sx<-20||sy<-20||sx>WD+20||sy>HT+20)continue;vf v_,t,q;e.manchas(F(x),F(y),v_,t,q);if(v_[0]>-.12f)continue;float h=e.muroH(F(x),F(y))[0];float l=.09f+.24f*azar(i,73)*azar(i,80);float ax=(azar(i,74)-.5f)*.7f,ay=(azar(i,75)-.5f)*.7f+.1f;f3 p0={x,y,-h+.02f},p1={x+ax*l*.5f,y+ay*l*.5f,-h-l*.6f},p2={x+ax*l,y+ay*l,-h-l};float g=.5f+.5f*azar(i,76);f3 cl=mx(f3{.009f,.0095f,.008f},f3{.064f,.067f,.053f},g*g);if(br>0)cl=mx(cl,f3{1.1f,.72f,.22f},br*g*g*g);lineaF(B,c,{p0,p1,p2},.005f,.0045f,cl*.7f,al);
    for(int j=0;j<2;j++){f3 q=p2,d=nrm(f3{(azar(i*2+j,77)-.5f)*2.2f,(azar(i*2+j,78)-.5f)*2.2f,-.9f});for(int k=0;k<3;k++){lineaF(B,c,{q,q+d*.004f},.0135f,.0135f,cl*(1.0f+.45f*azar(i*7+j*3+k,79)),al);q=q+d*.025f;}}}}
static void esc_gancho(Buf&B,float t,Cam&c){Muro e;e.co=manchaGrande(eo(-.8f,3.2f,t));for(int i=0;i<16;i++)e.esc_.push_back({f3{-11.f+22.f*azar(i,1),-8.0f+.5f*azar(i,2),-1.5f-9.f*azar(i,3)},f3{.5f+1.3f*azar(i,4),.3f+.7f*azar(i,5),.5f+1.1f*azar(i,6)},f3{azar(i,7)*3,(azar(i,8)-.5f)*1.1f,(azar(i,9)-.5f)*.9f}});
  float en=eo(-.25f,.9f,t),k=ss(.95f,2.55f,t),q=ss(2.95f,5.1f,t);e.foc=mx(f3{-3.6f,3.8f,0},f3{.1f,.1f,0},en);e.fr=mx(mx(6.2f,7.5f,en),11.5f,q);e.amb=mx(.05f,.13f,q);e.luz.lsom=mx(4.f,7.f,q);
  f3 C=mx(mx(f3{1.0f,-1.2f,-14.6f},f3{-.1f,-.6f,-2.7f},k),f3{3.4f,1.8f,-31.f},q),A=mx(mx(f3{.1f,.2f,0},f3{-1.7f,2.9f,-.2f},k),f3{.6f,2.2f,0},q);
  c=mira(C+f3{.12f*t,.05f*t,0},A,mx(48.f,50.f,q),0,mx(.0015f,.006f,k*(1-q)));traza(B,e,c);if(t<4.6f)vello(B,c,e,(int)(26000*(1-.5f*q)),7.f,mx(.75f,.95f,k)*(1-ss(3.6f,4.6f,t)));dof(B,c);}
// «donde había más radiación, dominaban los hongos oscuros»: un solo muro, de claros a oscuros
static void esc_oscuros(Buf&B,float t,Cam&c){Muro e;e.cuarto=false;e.lin=-3.f;float g=ss(12.8f,16.6f,t);const float X1=34;
  for(int i=0;i<62;i++){float x=-6.f+44.f*azar(i,11),y=-6.5f+15.f*azar(i,12);float f=ss(11.f,24.f,x);bool os=azar(i,13)<f*1.08f;float r=(.45f+1.15f*azar(i,14))*(os?mx(.8f,1.75f,f):mx(1.15f,.4f,f));int ti=os?0:1+(int)(azar(i,15)*3.99f);float gr=os?mx(.45f,1.f,1.f):1;e.co.push_back({x,y,r*gr,ti});}
  for(int i=0;i<18;i++){float a=azar(i,21);e.esc_.push_back({f3{X1-5.f+9.f*azar(i,22),-8.2f+3.4f*(1-std::fabs(a-.5f)*2)*azar(i,23),-1.2f-4.6f*a},f3{.5f+1.1f*azar(i,24),.35f+.7f*azar(i,25),.5f+.9f*azar(i,26)},f3{azar(i,27)*3,(azar(i,28)-.5f)*1.6f,(azar(i,29)-.5f)*1.4f}});}
  float k=ss(12.7f,15.6f,t);float x=mx(1.5f,28.5f,k);e.co.erase(std::remove_if(e.co.begin(),e.co.end(),[&](const Co&q){return std::fabs(q.x-x)>13.f+q.r;}),e.co.end());if(x<12)e.esc_.clear();e.foc={x+.5f,1.0f,0};e.fr=mx(10.5f,12.5f,k);e.amb=.10f;e.luz.lsom=6;c=mira({x-4.5f+4.f*k,1.8f,mx(-21.f,-24.f,k)},{x+1.5f,.4f,0},50,0,.002f);traza(B,e,c);dof(B,c);
  f3 o={X1-1.f,-5.8f,-4.2f};for(int i=0;i<150;i++){int n;float u=ciclo(i,t,1.25f,n);int s=i*97+n*13;f3 b={X1-34.f*azar(s,31)*azar(s,34)*1.2f,-7.f+17.f*azar(s,32),-.25f};float di=std::sqrt(dot(b-o,b-o));if(azar(s,33)>1.f/(1+di*di*.006f))continue;rayo(B,c,o,b,u*1.3f,.28f,.045f,1.1f);if(u>.77f&&u<.95f){float a,d,z;if(proy(c,b,a,d,z))mancha(B,a,d,WD*.010f*(1-lin(.77f,.95f,u)*.5f),ORO*(1.6f*(1-lin(.77f,.95f,u))),0);}}}
// ===== edificio que cubre el reactor 4 (foto de Wikimedia Commons, antes de los refuerzos de 2004-2008). 1 unidad = 10 m
struct Sarco:Base{ float paso_=0; int ng=3; f3 g[3]; bool cerca_=false;
  Sarco(){luz.L={-.55f,.62f,-.55f};luz.c={2.7f,2.5f,2.15f};luz.cielo={.50f,.60f,.74f};luz.suelo={.20f,.18f,.14f};luz.cL={.8f,.3f,.3f};luz.contra={.2f,.25f,.3f};luz.lsom=5.f;luz.pen=11;luz.niebla=.011f;cerca=.25f;lejos=90;eps=.004f;paso=.85f;pasos=190;psom=34;}
  static vf pers(V3 q,float f){ // alto 1.0 (escala aparte); mira hacia +z
    float s=std::sin(f)*.17f,s2=std::sin(f+PI)*.17f;vf d=cono(q,{-.075f,.50f,0},{-.08f,.27f,s*.6f},.080f,.065f);d=vmin(d,cono(q,{-.08f,.27f,s*.6f},{-.08f,.05f,s*1.1f-.03f-(s<0?.07f:0.f)},.066f,.056f));d=vmin(d,cono(q,{.075f,.50f,0},{.08f,.27f,s2*.6f},.080f,.065f));d=vmin(d,cono(q,{.08f,.27f,s2*.6f},{.08f,.05f,s2*1.1f-.03f-(s2<0?.07f:0.f)},.066f,.056f));
    for(int k=0;k<2;k++){float z=(k?s2:s)*1.1f-.03f-((k?s2:s)<0?.07f:0.f);d=vmin(d,cono(q,{k?.08f:-.08f,.032f,z-.02f},{k?.085f:-.085f,.028f,z+.085f},.036f,.030f));}
    vf to=smin(cono(q,{0,.52f,0},{0,.74f,.01f},.110f,.125f),cono(q,{-.12f,.755f,0},{.12f,.755f,0},.062f,.062f),.06f);d=smin(d,to,.04f);for(int k=0;k<2;k++){float x=k?.165f:-.165f,z=(k?s:s2)*.8f;d=smin(d,cono(q,{x,.75f,0},{x*1.22f,.58f,z*.5f-.01f},.050f,.044f),.03f);d=vmin(d,cono(q,{x*1.22f,.58f,z*.5f-.01f},{x*1.12f,.43f,z+.05f},.044f,.040f));}
    d=smin(d,elip(q-v3(0,.905f,.0f),.078f,.095f,.088f),.045f);d=vmin(d,caja(q-v3(0,.68f,-.135f),.085f,.12f,.045f,.02f));return d;}
  static vf rep(vf x,float a){vf k=x*(1/a);return (k-vround(k))*a;}
  vf dd(V3 p,vf&id)const{vf d=p.y-(fbm(p.x*.6f,p.z*.6f,3)-.5f)*.12f*sst(3.4f,4.5f,vabs(p.z))-noise(p.x*9.f,p.z*9.f)*.010f;d=d*.9f;id=F(0);
    auto pon=[&](vf e,float k){id=e<d?F(k):id;d=vmin(d,e);};
    vf bo=caja(v3(p.x+1.2f,p.y-3.4f,p.z-.6f),7.4f,3.6f,4.2f,.1f);if(any(bo<.6f)){
      // escalones de la cara norte
      vf puerta=caja(v3(p.x-.55f,p.y,p.z+3.2f),.095f,.235f,.35f,.004f);
      vf e1=caja(v3(p.x+.35f,p.y-.55f,p.z),3.6f,.55f,3.2f,.02f);e1=vmax(e1,-puerta);vf e2=caja(v3(p.x+.45f,p.y-1.0f,p.z),3.0f,1.05f,2.55f,.02f),e3=caja(v3(p.x-.2f,p.y-1.5f,p.z),2.6f,1.42f,1.95f,.02f);vf rib=vabs(rep(p.x,.42f))-.012f;(void)rib;pon(e1,1);pon(e2,1);pon(e3,1);
      // muro poniente, alto y con contrafuertes
      vf w=caja(v3(p.x-3.25f,p.y-2.0f,p.z),1.05f,2.15f,2.75f,.02f);w=vmin(w,caja(v3(p.x-2.55f,p.y-2.1f,p.z+.6f),.55f,2.4f,2.1f,.02f));w=vmin(w,caja(v3(p.x-3.5f,p.y-1.2f,p.z+.2f),1.15f,1.9f,2.85f,.02f));{vf z=p.z*(1/.95f);z=clamp(vround(z),-2,2);V3 q=v3(p.x-4.65f,p.y,p.z-z*.95f);vf fin=vmax(caja(q-v3(0,1.6f,0),.65f,1.6f,.10f,.01f),(q.x*.93f+q.y*.30f-.62f));w=vmin(w,fin);}pon(w,1);
      // techo inclinado con costillas
      V3 q=v3(p.x-.35f,p.y-3.9f,p.z+.15f);vf te=vmax(caja(q,2.25f,1.6f,1.8f,.02f),(q.y*.83f-q.z*.56f-.62f));vf tub=vsqrt(rep(q.x,.19f)*rep(q.x,.19f)+(q.y*.83f-q.z*.56f-.60f)*(q.y*.83f-q.z*.56f-.60f))-.10f;te=vmin(te,vmax(tub,caja(q,2.25f,1.6f,1.8f,.02f)));pon(te,4);
      {vf x=clamp(vround((p.x-.35f)*(1/.52f)),-3,3)*.52f+.35f;V3 r=v3(p.x-x,p.y-3.35f,p.z+2.05f);r=rx(r,-.18f);pon(caja(r,.055f,.62f,.07f,.01f),1);}
      // torre oriente, bloque de la chimenea y nave
      pon(caja(v3(p.x+2.75f,p.y-2.7f,p.z+.1f),.95f,2.75f,2.2f,.02f),1);pon(caja(v3(p.x+1.55f,p.y-2.5f,p.z+.2f),.5f,2.45f,1.9f,.02f),1);pon(caja(v3(p.x+2.4f,p.y-5.55f,p.z-.2f),.55f,.06f,.8f,.01f),2);
      pon(caja(v3(p.x+.55f,p.y-4.3f,p.z-2.3f),1.7f,1.7f,1.5f,.02f),1);{V3 s=v3(p.x+.2f,p.y-6.0f,p.z-1.2f);pon(vmax(caja(s,1.0f,.5f,1.f,.01f),(s.x*.35f+s.y*.93f-.12f)),1);}
      pon(caja(v3(p.x+6.f,p.y-1.4f,p.z-.4f),2.6f,1.5f,2.7f,.02f),3);{V3 s=v3(p.x+5.5f,p.y-3.2f,p.z-1.f);pon(vmax(caja(s,2.2f,1.1f,1.8f,.02f),(s.y*.8f-s.x*.42f-.20f)),4);}
    }else{id=bo<d?F(1):id;d=vmin(d,bo+.1f);}
    // chimenea de ventilación con su armazón
    V3 q=v3(p.x+.15f,p.y,p.z-2.3f);vf bc=vmax(vsqrt(q.x*q.x+q.z*q.z)-1.9f,vabs(q.y-10.2f)-4.9f);if(any(bc<.5f)){vf r=vsqrt(q.x*q.x+q.z*q.z);vf ch=vmax(r-.46f,vabs(q.y-10.4f)-4.35f);pon(ch,5);
      vf ab=sat((8.0f-q.y)*(1/2.2f))*.75f+.80f;vf a=vatan2(q.z,q.x),s=F(PI/4);vf aa=(a/s-vround(a/s))*s;vf tx=r*vsin(aa),tr=r*vcos(aa);vf po=vsqrt(tx*tx+(tr-ab)*(tr-ab))-.017f;
      vf yk=(q.y-8.35f)*(1/1.55f);vf yr=(yk-vround(yk))*1.55f;vf ti=vabs(vabs(tx)-(ab*.40f)*(1.f-vabs(yr)*(2/1.55f)));vf di=vsqrt(ti*ti*.5f+(tr-ab*.95f)*(tr-ab*.95f))-.007f;vf ar=vmax(vmin(po,di)*.75f,vabs(q.y-10.2f)-4.55f);pon(ar,2);
      vf pl=vmax(vmax(vabs(r-.72f)-.22f,vabs(yr+.0f)-.030f),vabs(q.y-11.4f)-3.4f);vf co=vmax(vabs(r-.74f)-.36f,vabs(q.y-14.75f)-.13f);pon(vmin(pl,co),2);}
    else d=vmin(d,bc+.2f);
    // barda de concreto, y personas de traje blanco
    {vf bx=rep(p.x,.36f);vf b=caja(v3(bx,p.y-.12f,p.z+4.9f),.172f,.13f,.012f,.004f);b=vmax(b,.95f-vabs(p.x-.55f));pon(b*.9f,3);}
    for(int i=0;i<ng;i++){const float E=.185f;V3 u=(p-v(g[i]))*(1/E);vf bb=len(u-v3(0,.5f,0))-.62f;if(any(bb<.4f)){vf e=pers(u,paso_+i*2.1f)*E*.9f;pon(e,6);}else d=vmin(d,(bb+.02f)*E);}
    return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  __attribute__((noinline)) Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf u=vabs(n.x)>.6f?p.z:p.x;vf f=noise3(p*14.f),g=fbm(u*1.3f,p.y*1.3f+3.f,4);vf es=fbm(u*5.f,p.y*.45f,4);
    // placas metálicas y de concreto con juntas y escurrimientos de óxido
    vf ju=vmax(sst(.018f,.004f,vabs(rep(u+3.f,.62f))),sst(.016f,.004f,vabs(rep(p.y,.36f))));V3 pa=mix(rgb(.165f,.17f,.175f),rgb(.36f,.36f,.345f),g*.8f+.25f*f+(h2f(hashi(toi(vfloor((u+3.31f)*(1/.62f))),toi(vfloor((p.y+.18f)*(1/.36f)))))-.5f)*.35f);pa=pa*(1.f-.55f*ju);pa=mixc(pa,rgb(.135f,.078f,.048f),sst(.50f,.70f,es)*.65f);pa=pa*(1.f-.30f*sst(.45f,.65f,fbm(u*2.6f+7.f,p.y*.5f,3)));
    V3 pi=mix(rgb(.075f,.072f,.050f),rgb(.17f,.155f,.105f),fbm(p.x*2.f,p.z*2.f,4)*.6f+.55f*noise(p.x*46.f,p.z*46.f)*noise(p.x*17.f,p.z*17.f)+f*.15f);V3 na=mix(rgb(.30f,.295f,.27f),rgb(.43f,.42f,.385f),g);na=mixc(na,rgb(.05f,.045f,.045f),sst(.10f,.06f,vabs(p.y-2.15f))*(p.x<-3.5f?F(1):F(0))*.85f);
    vf ba=vsin((p.y-6.2f)*(PI/1.55f));V3 ci=sel(ba>0.f,rgb(.52f,.51f,.49f),mix(rgb(.30f,.055f,.035f),rgb(.40f,.17f,.13f),g));ci=ci*(.75f+.4f*es);
    V3 c=sel(id<.5f,pi,sel(id<1.5f,pa,sel(id<2.5f,rgb(.20f,.205f,.21f)*(.7f+.5f*f),sel(id<3.5f,na,sel(id<4.5f,mix(rgb(.22f,.215f,.20f),rgb(.36f,.33f,.28f),es),sel(id<5.5f,ci,rgb(.80f,.80f,.77f)*(.85f+.2f*f)))))));
    Mat M=mate(c,.75f,.04f);vi me=(id>.5f)&(id<1.5f);M.rug=me?F(.48f):M.rug;M.esp=me?F(.10f):M.esp;
    vi de=me&(p.z>-3.19f)&(p.z<-2.4f)&(vabs(p.x-.55f)<.11f)&(p.y<.26f);M.a=sel(de,rgb(.012f,.012f,.014f),M.a);
    vi pr=id>5.5f;if(any(pr)){for(int i=0;i<ng;i++){V3 q=(p-v(this->g[i]))*(1/.185f);vi b=pr&(len(q-v3(0,.5f,0))<.7f);M.a=sel(b&(q.y<.065f),rgb(.03f,.03f,.035f),M.a);M.a=sel(b&(q.z<-.10f)&(q.y>.55f)&(q.y<.81f)&(vabs(q.x)<.09f),rgb(.07f,.08f,.09f),M.a);M.a=sel(b&(q.y>.86f)&(q.z>.045f),rgb(.05f,.055f,.06f),M.a);M.a=sel(b&(q.y>.845f)&(q.y<.86f),M.a*.5f,M.a);M.a=sel(b&(vabs(q.y-.525f)<.014f)&(vabs(q.x)<.15f),M.a*.35f,M.a);}}
    (void)rd;return M;}
  V3 fondo(V3 r)const{vf u=r.x*(1.f/vmax(r.y+.18f,.06f)),w=r.z*(1.f/vmax(r.y+.18f,.06f));vf n=fbm(u*1.1f+T*.02f,w*1.1f+4.f,5);V3 c=mix(rgb(.66f,.68f,.68f),rgb(.24f,.35f,.50f),sst(-.02f,.55f,r.y));return mix(c,rgb(.80f,.79f,.76f),sst(.44f,.66f,n)*.85f*sst(0.f,.12f,r.y));}
};
static void esc_reactor(Buf&B,float t,Cam&c){Sarco e;float k=ss(6.35f,8.6f,t),w=lin(6.5f,10.2f,t);for(int i=0;i<3;i++){float s=-4.75f+1.72f*w-i*.40f+.30f;float z=std::min(s,-2.72f);e.g[i]={.55f+.05f*((i%2)*2-1)*(z<-3.4f?1:0),.004f,z};}e.paso_=t*6.2f;e.luz.lsom=mx(5.f,1.2f,k);e.eps=mx(.004f,.0012f,k);
  float o=t-5.6f;f3 C=mx(f3{4.6f-.45f*o,1.9f,-23.5f+.9f*o},f3{1.02f-.04f*o,.21f,-5.28f+.06f*o},k),A=mx(f3{-.2f,6.6f,0},f3{.50f,.155f,-3.6f},k);c=mira(C,A,mx(44.f,38.f,k),0,.0006f);traza(B,e,c);dof(B,c);}
static void esc_cierre(Buf&B,float t,Cam&c){Muro e;e.co=manchaGrande(1.12f+.10f*ss(55,60,t));for(int i=0;i<16;i++)e.esc_.push_back({f3{-11.f+22.f*azar(i,1),-8.0f+.5f*azar(i,2),-1.5f-9.f*azar(i,3)},f3{.5f+1.3f*azar(i,4),.3f+.7f*azar(i,5),.5f+1.1f*azar(i,6)},f3{azar(i,7)*3,(azar(i,8)-.5f)*1.1f,(azar(i,9)-.5f)*.9f}});
  float k=ss(55.0f,57.6f,t),q=ss(57.7f,59.6f,t);e.foc={.1f,.1f,0};e.fr=mx(11.f,7.8f,k);e.amb=.10f;e.bri=.05f*ss(58.2f,59.1f,t);e.luz.lsom=mx(7.f,4.f,k);f3 C=mx(mx(f3{-3.0f,1.6f,-29.f},f3{-1.2f,-1.4f,-13.f},k),f3{-2.4f,-3.0f,-8.6f},q);C=C+f3{.05f*(t-55),.03f*(t-55),0};c=mira(C,mx(f3{0,2.f,0},f3{.1f,.1f,0},k),50,0,.0025f);traza(B,e,c);if(t>56.4f)vello(B,c,e,20000,7.f,.85f*ss(56.4f,57.2f,t),{0,0,0},.10f*ss(58.2f,59.1f,t));dof(B,c);
  float a=ss(57.9f,58.6f,t);if(a>0)for(int i=0;i<46;i++){int n;float u=ciclo(i,t,1.1f,n);int s=i*61+n*17;float an=azar(s,1)*6.283f,r=4.2f*std::sqrt(azar(s,2));f3 b={r*std::cos(an),r*std::sin(an),-.45f};f3 o=b+f3{-6.f+3.f*azar(s,3),7.f,-9.f};rayo(B,c,o,b,u*1.3f,.25f,.022f,.9f*a);if(u>.77f){float x,y,z;float g=1-lin(.77f,1.f,u);if(proy(c,b,x,y,z))mancha(B,x,y,WD*.014f*(.6f+.4f*g),ORO*(1.5f*g*a),0);}}}
