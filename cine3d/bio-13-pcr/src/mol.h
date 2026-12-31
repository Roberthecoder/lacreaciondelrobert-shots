#pragma once
#include "vox.h"
// ---- hélice suelta (se calcula una vez) para dibujar muchas copias
static Vox VH;static const int NH=30;
static void armaHelice(){std::vector<Nt>a,b;for(int i=0;i<NH;i++){float y=(i-(NH-1)*.5f)*SU,f=i*GI;f3 p=rad(f,RP,y),q=rad(f+DE,RP,y+1.2f);int l=letra(i+300);Nt n;n.P=p;n.B=mx(p,q,.46f);n.col=i<7?GUIA:NUEVA;n.let=l;n.e=.10f;a.push_back(n);n.P=q;n.B=mx(q,p,.46f);n.col=VIEJA;n.let=pareja(l);b.push_back(n);}std::vector<Pr>o;hebra(o,a);hebra(o,b);VH.llena(o,.034f);}
struct Cop{Pose E;bool orig=true;float e=0;}; // copia de la hélice: orig = conserva la hebra vieja
struct Copias{std::vector<Cop> h; // instancias sueltas
  bool red=false;float Rg=0;f3 cen{0,0,0};static constexpr float CX=3.0f,CY=6.6f; // red de copias que crece desde el centro
  NOI vf una(V3 q,float k)const{return VH.d(q*S)*k;}
  NOI vf dd(V3 p,V3&loc,vf&ori,vf&br)const{vf d=F(8);ori=F(1);br=F(0);loc=p;for(auto&g:h){vf b=len(p-v(g.E.c))-3.0f*(g.E.s/S);if(!any(b<d))continue;vi c=b<.35f*(g.E.s/S);vf x=b+.30f*(g.E.s/S);if(any(c)){V3 q=g.E.l(p);x=c?una(q,g.E.s/S):x;vi m=x<d;loc=sel(m,q*S,loc);ori=m?F(g.orig):ori;br=m?F(g.e):br;}d=vmin(d,x);}
    if(red){V3 r=p-v(cen);vf ix=vround(r.x*(1/CX)),iz=vround(r.z*(1/CX));vi hx=hashi(toi(ix)+91,toi(iz)+17);vf de=h2f(hx);vf iy=vround(r.y*(1/CY)+de);vf cx=ix*CX,cz=iz*CX,cy=(iy-de)*CY;V3 q=v3(r.x-cx,r.y-cy,r.z-cz);vf pared=vmin(CX*.5f-vmax(vabs(q.x),vabs(q.z)),CY*.5f-vabs(q.y))+.28f;vi h1=hashi(hx,toi(iy)+5);vf a=h2f(h1),b=h2f(hashi(h1,h1+3));vf R=vsqrt(cx*cx+cy*cy+cz*cz);vf s=sst(0.f,1.f,(F(Rg)-R-a*3.f)*.45f);vf wz=cz+cen.z;vi viva=(s>.16f)&(h2f(hashi(h1,h1+9))>.34f)&~((vabs(cx+cen.x)<5.6f)&(vabs(cy+cen.y)<8.f)&(wz>-3.f)&(wz<5.f));s=vmax(s,.16f);
      vf an=a*6.28f+T*.35f,c=vcos(an),n=vsin(an);V3 w=rz(q,0);vf ti=(b-.5f)*.44f,ct=vcos(ti),st=vsin(ti);w=v3(q.x*ct-q.y*st,q.y*ct+q.x*st,q.z);w=v3(w.x*c-w.z*n,w.y,w.z*c+w.x*n)*(1.f/s);vf bo=(len(v3(w.x,vmax(vabs(w.y)-2.5f,0.f),w.z))-.72f);vf x=(bo>.3f?bo+.08f:F(0));if(any(bo<=.3f)){vf y=VH.d(w);x=bo>.3f?x:y;}x=viva?x*s:F(9);vf fin=vmin(x,pared);vi m=fin<d;loc=sel(m,w,loc);ori=m?F(0):ori;br=m?F(.10f):br;d=vmin(d,fin);}
    return d;}
  NOI Mat mat(V3 loc,V3 p,vf ori,vf br,vf nv)const{V3 c;vf e;VH.color(loc,c,e);vf am=sst(.12f,.35f,c.x-c.z)*(c.y>c.x*.35f?F(1):F(0))*(c.y<c.x*.68f?F(1):F(0));c=sel((ori<.5f)&(am>.5f),sel(loc.y>(NH*.5f-7.f)*SU*S,v(GUIA),v(NUEVA)),c);Mat m=mate(c,.33f,.055f,.35f);m.emi=e+br+bor(nv,2.f)*.40f;m.ce=c*1.7f+rgb(.05f,.05f,.05f);return m;}
};
struct Enj:Lin{Copias K;float verde=0;Enj(){eps=.03f;lejos=120;pasos=320;}
  V3 fondo(V3 r)const{V3 c=plasma(r,A,Bf);return c+rgb(.02f,.26f,.24f)*(verde*vexp(-dot(r-v3(0,0,1.f),r-v3(0,0,1.f))*1.2f));} V3 reflejo(V3 r)const{return fondo(r)*1.7f+rgb(.24f,.24f,.26f)*sst(.2f,.8f,r.y);}
  vf d(V3 p)const{V3 l;vf o,b;return K.dd(p,l,o,b);} vf df(V3 p)const{return d(p);} Mat mat(V3 p,V3 n,V3 rd)const{V3 l;vf o,b;K.dd(p,l,o,b);return K.mat(l,p,o,b,sat(-dot(n,rd)));}
  vf vidrio(V3)const{return F(1e3f);} V3 pasaVidrio(V3 c,V3,V3,V3,vf,vf,vf,vf)const{return c;}
};
// ---- UN CICLO COMPLETO: la misma molécula se abre, recibe las guías y se copia
static const int NB=46,NG=10;static const float XC=37;
struct Ciclo{float t;float m[NB],w[2][NB],y[2][NB],fB[NB],fr[2],cal;
  static float frente(float t){return NG+7.f*lin(26.75f,28.25f,t)+(NB-NG-7.f)*ei(27.9f,29.75f,t)*.4f+(NB-NG-7.f)*ss(28.1f,29.7f,t)*.6f;}
  static float tInv(float f){float a=26.7f,b=29.8f;for(int i=0;i<18;i++){float c=.5f*(a+b);(frente(c)<f?a:b)=c;}return .5f*(a+b);}
  float pega(int c)const{return c?eo(21.5f,22.95f,t):eo(20.8f,22.55f,t);}
  explicit Ciclo(float t_):t(t_){cal=via(t,{{14.35f,0},{15.1f,1},{19.45f,1},{20.3f,.25f},{25.0f,.25f},{25.7f,.55f},{30.5f,.45f}});
    for(int i=0;i<NB;i++){float a=std::min(std::min(i,NB-1-i)*1.f,std::fabs(i-19.f)*.9f+2.f);float b=15.95f+.75f*a/13.f;m[i]=ss(b,b+1.35f,t);}
    fr[0]=fr[1]=frente(t);for(int c=0;c<2;c++){float q=ss(.72f,1.f,pega(c));float s=0;for(int i=0;i<NB;i++){int k=c?NB-1-i:i;w[c][i]=q*(1-ss(fr[c]-.5f,fr[c]+2.5f,k));float r=3.4f+.75f*m[i]*(1-w[c][i]);y[c][i]=s;s+=r;}for(int i=0;i<NB;i++)y[c][i]-=s*.5f;}
    float f=0;for(int i=0;i<NB;i++){fB[i]=f;f+=GI*(1-m[i]);}float f0=fB[NB/2];for(int i=0;i<NB;i++)fB[i]+=-f0+.5f+.30f*(t-13)*(1-m[i]*0);}
  float sep()const{return 1;}
  f3 tem(int i,int c)const{float a=.25f+1.0f*cal;return f3{std::sin(t*41+i*1.9f+c*3)*.55f+std::sin(t*2.1f+i*.33f+c)*.5f,std::sin(t*47+i*2.7f+c)*.35f,std::sin(t*37+i*3.1f)*.55f}*a;}
  float ycol(int c,float k)const{float x=c?NB-1-k:k;x=std::min(NB-1.001f,std::max(0.f,x));int i=(int)x;float u=x-i;float e=y[c][i]*(1-u)+y[c][std::min(NB-1,i+1)]*u;return e+(k>NB-1?(c?-1:1)*(k-NB+1)*3.4f:0);} // altura del frente
  f3 eje(int c,float yy)const{return f3{(c?XC:-XC)+2.2f*std::sin(t*.8f+yy*.02f+c),yy,(c?9.f:-4.f)};}
  float fnue(int c,int k)const{return 141*PI/180+(k-fr[c]+1)*GI;} // ángulo de la hebra nueva visto desde su enzima
  void par2(int c,int i,f3&Pn,f3&Pm)const{int k=c?NB-1-i:i;float a=fnue(c,k);f3 n=rad(a,RP,0),m2=rad(a+DE,RP,1.2f);if(c){n={-n.x,-n.y,n.z};m2={-m2.x,-m2.y,m2.z};}f3 o=eje(c,y[c][i]);Pn=o+n;Pm=o+m2;}
  Nt molde(int c,int i)const{Nt n;n.col=VIEJA;int l=letra(i);n.let=c?l:pareja(l);n.e=.05f+.05f*cal;f3 b=rad(fB[i],RP,y[c][i]),a=rad(fB[i]+DE,RP,y[c][i]+1.2f);f3 p0=c?b:a,q0=mx(p0,c?a:b,.46f);
    f3 o=eje(c,y[c][i]);float ps=i*.42f+c*1.3f+t*.25f;f3 p1=o+f3{(c?1.f:-1.f)*3.2f+2.6f*std::sin(ps),0,3.0f*std::cos(ps)};f3 q1=p1+nrm(f3{(c?-1.f:1.f),.12f*std::sin(ps*1.3f),-.55f+.35f*std::sin(ps)})*9.6f;f3 Pn,Pm;par2(c,i,Pn,Pm);float u=w[c][i],mm=m[i];f3 vv=tem(i,c);n.P=mx(mx(p0,p1,mm),Pm,u)+vv;n.B=mx(mx(q0,q1,mm),mx(Pm,Pn,.46f),u)+vv;return n;}
  void prims(std::vector<Pr>&o)const{for(int c=0;c<2;c++){std::vector<Nt>h;for(int i=0;i<NB;i++)h.push_back(molde(c,i));hebra(o,h);
      // guía y hebra nueva
      if(t>20.3f){float q=pega(c);f3 de=(c?f3{125,30,-45}:f3{-125,-30,-45})*(1-q);h.clear();int hasta=std::min(NB,(int)std::floor(fr[c]+.02f));for(int k=0;k<hasta;k++){int i=c?NB-1-k:k;f3 Pn,Pm;par2(c,i,Pn,Pm);f3 ce=eje(c,ycol(c,NG*.5f));float gi=(1-q)*(c?2.2f:-2.0f);auto R=[&](f3 x){return ce+gz(x-ce,gi)+de;};Nt n;n.P=R(Pn)+tem(i,c+5);n.B=R(mx(Pn,Pm,.46f))+tem(i,c+5);n.col=k<NG?GUIA:NUEVA;n.let=c?pareja(letra(i)):letra(i);n.e=k<NG?.16f+.5f*pul(t,(c?22.85f:22.45f),.15f,23.7f):.10f+.5f*(1-ss(0,.5f,t-tInv(k+1)));h.push_back(n);}hebra(o,h);
        // letras sueltas que llegan a su lugar
        for(int k=NG;k<NB;k++){float te=tInv(k+1);float u=(t-(te-.55f))/.55f;if(u<=0||t>=te)continue;int i=c?NB-1-k:k;f3 Pn,Pm;par2(c,i,Pn,Pm);f3 a=f3{(azar(k,9)-.5f)*70,(azar(k,8)-.3f)*46*(c?-1:1),-46-20*azar(k,7)};f3 dd=a*((1-u)*(1-u));Nt n;float g=(1-u)*5;f3 br=mx(Pn,Pm,.46f)-Pn;br=gz(gy(br,g),g*.6f);float na=ss(0,.35f,u);n.P=Pn+dd;n.B=n.P+br*na;n.r=.12f+.88f*na;n.col=NUEVA;n.let=c?pareja(letra(i)):letra(i);n.e=.25f;h.assign(1,n);hebra(o,h);}}}
    // letras sueltas en el agua
    for(int i=0;i<26;i++){float X=(azar(i,1)-.5f)*230,Y=std::fmod(azar(i,2)*260+t*(3+3*azar(i,4)),260.f)-130,Z=25+70*azar(i,3);if(i<6){Z=-38;X=X>0?70+X*.25f:-70+X*.25f;}float g=t*(.5f+azar(i,5))+i;Nt n;n.P={X,Y,Z};n.B=n.P+gz(gy(f3{9,0,0},g),g*.7f);n.col=NUEVA;n.let=i%4;n.e=.06f;hebra(o,{n});}}
  Lin::Enz enz(int c)const{Lin::Enz g;g.k=0;g.a=.80f;g.ca=0;g.c={.10f,.46f,.24f};float en=eo(25.75f,26.65f,t),sa=ei(29.45f,30.5f,t);f3 p=eje(c,ycol(c,fr[c]));p=p+(c?f3{120,30,-50}:f3{-120,-20,-50})*(1-en)+(c?f3{60,-160,-60}:f3{-50,170,-60})*sa;p=p+tem(3,c)*.8f;g.E.c=p*S;g.E.z=(c?PI:0)+.9f*(1-en);g.E.y=0;return g;}
};
// ---- cadena de Klenow doblada → desdoblada (u de 0 a 1)
static void klen(std::vector<Pr>&o,float u,f3 c,float y,float z,float t,float tib,f3 col,float seed=0){float f=std::min(KKL-1.001f,std::max(0.f,u*(KKL-1)));int a=(int)f;float q=f-a;const float*A=&KL[(size_t)a*NKL*3],*B=&KL[(size_t)(a+1)*NKL*3];float r=mx(3.9f,1.9f,ss(.02f,.55f,u))*S;std::vector<f3>P(NKL);
  for(int i=0;i<NKL;i++){f3 p=mx(f3{A[i*3],A[i*3+1],A[i*3+2]},f3{B[i*3],B[i*3+1],B[i*3+2]},q);p=p+f3{std::sin(t*39+i*.7f+seed),std::sin(t*43+i*.9f),std::sin(t*36+i*.8f)}*tib;P[i]=c+gz(gy(p*S,y),z);}
  for(int i=0;i+1<NKL;i++){float k=i/(float)NKL;f3 cc=mx(col,col*f3{1,1,1}.x,0)*(.82f+.36f*(.5f+.5f*std::sin(k*19)));o.push_back({P[i],P[i+1],r,r,cc,.05f});}}
