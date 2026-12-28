// Película genérica: junta las escenas de un shot (src/escenas.h) con su línea de tiempo (src/linea.h), rótulos, brillo y revelado.
// Compilar: motor/cine3d/compila.sh cine3d/<clave>   ·   Uso: papa ancho alto submuestras fps cuadro0 cuadro1 rotulos|- [paso] > rgb24
#include "nucleo.h"
#include "escenas.h"
struct Img{std::string n;int w,h;std::vector<unsigned char>p;float x,y,t0,t1,fi,fo;int modo;};static std::vector<Img> IM;
static void cargar(const char*f){std::ifstream a(f);std::string n;Img g;while(a>>g.n>>g.w>>g.h>>g.x>>g.y>>g.t0>>g.t1>>g.fi>>g.fo>>g.modo){g.p.resize((size_t)g.w*g.h*4);FILE*q=fopen(g.n.c_str(),"rb");if(!q||fread(g.p.data(),1,g.p.size(),q)!=g.p.size()){fprintf(stderr,"falta %s\n",g.n.c_str());exit(2);}fclose(q);IM.push_back(g);}}
static void rotulos(std::vector<float>&o,float t){float e=WD/1080.f;for(auto&g:IM){if(t<g.t0||t>g.t1)continue;float a=std::min(ss(g.t0,g.t0+g.fi,t),1-ss(g.t1-g.fo,g.t1,t));float dy=0;if(g.modo==1)dy=(1-eo(g.t0,g.t0+g.fi*1.3f,t))*14;if(g.modo==2){dy=(1-eo(g.t0,g.t0+.22f,t))*46+ss(g.t1-.2f,g.t1,t)*46;a=std::min(lin(g.t0,g.t0+.12f,t),1-lin(g.t1-.14f,g.t1,t));}
    int X0=(int)((g.x)*e),Y0=(int)((g.y+dy)*e),W2=(int)(g.w*e),H2=(int)(g.h*e);for(int y=0;y<H2;y++){int Y=Y0+y;if(Y<0||Y>=HT)continue;for(int x=0;x<W2;x++){int X=X0+x;if(X<0||X>=WD)continue;const unsigned char*q=&g.p[((size_t)std::min(g.h-1,(int)(y/e))*g.w+std::min(g.w-1,(int)(x/e)))*4];float k=q[3]/255.f*a;if(k<=0)continue;float*c=&o[((size_t)Y*WD+X)*3];for(int j=0;j<3;j++)c[j]=c[j]*(1-k)+q[j]/255.f*k;}}}}
static void bloom(Buf&B){int w=WD/4,h=HT/4;std::vector<float>a((size_t)w*h*3),t2(a.size()),s(a.size());for(int y=0;y<h;y++)for(int x=0;x<w;x++)for(int c=0;c<3;c++){float q=0;for(int j=0;j<4;j++)for(int i=0;i<4;i++)q+=B.at(x*4+i,y*4+j)[c];q/=16;a[(y*w+x)*3+c]=std::min(std::max(q-.9f,0.f),6.f);}
  float sg[3]={3.5f*U(),11*U(),30*U()},pw[3]={.14f,.08f,.05f};for(int k=0;k<3;k++){std::vector<float>b=a;float sig=std::max(.6f,sg[k]);int st=std::max(1,(int)(sig/5));for(int it=0;it<2;it++){int R=(int)(2.4f*sig/st)+1;std::vector<float>g(R+1);float su=0;for(int i=0;i<=R;i++){g[i]=std::exp(-.5f*std::pow(i*st/sig,2.f));su+=i?2*g[i]:g[i];}
      #pragma omp parallel for
      for(int y=0;y<h;y++)for(int x=0;x<w;x++)for(int c=0;c<3;c++){float q=0;for(int i=-R;i<=R;i++){int X=it?x:x+i*st,Y=it?y+i*st:y;if(X<0||Y<0||X>=w||Y>=h)continue;q+=b[((size_t)Y*w+X)*3+c]*g[std::abs(i)];}t2[((size_t)y*w+x)*3+c]=q/su;}b.swap(t2);}for(size_t i=0;i<s.size();i++)s[i]+=b[i]*pw[k];}
  #pragma omp parallel for
  for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float fx=std::min(w-1.001f,std::max(0.f,(x+.5f)/4-.5f)),fy=std::min(h-1.001f,std::max(0.f,(y+.5f)/4-.5f));int X=fx,Y=fy;fx-=X;fy-=Y;float*q=B.at(x,y);for(int c=0;c<3;c++){auto A=[&](int i,int j){return s[((size_t)j*w+i)*3+c];};q[c]+=(A(X,Y)*(1-fx)+A(X+1,Y)*fx)*(1-fy)+(A(X,Y+1)*(1-fx)+A(X+1,Y+1)*fx)*fy;}}}
static float aces(float x){x*=.82f;return std::min(1.f,std::max(0.f,(x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f)));}
typedef void(*Esc)(Buf&,float,Cam&);
struct Tramo{float a,b;Esc f;}; // [a,b]; el fundido es el traslape con el siguiente
#include "linea.h"
int main(int n,char**a){ // ancho alto spp fps f0 f1 rotulos(-) [paso]
  WD=atoi(a[1]);HT=atoi(a[2]);SPP=atoi(a[3]);double fps=atof(a[4]);int f0=atoi(a[5]),f1=atoi(a[6]),paso=n>8?atoi(a[8]):1;if(std::string(a[7])!="-")cargar(a[7]);prepara();std::vector<unsigned char>o((size_t)WD*HT*3);std::vector<float>Lb((size_t)WD*HT*3);
  for(int f=f0;f<f1;f+=paso){float t=f/fps;T=t;BARa=0;Buf A;bool pri=true;for(int i=0;i<(int)(sizeof(TR)/sizeof(TR[0]));i++){if(t<TR[i].a||t>=TR[i].b)continue;if(pri){Cam c;TR[i].f(A,t,c);pri=false;}else{Buf B;Cam c;TR[i].f(B,t,c);float k=ss(TR[i].a,TR[i-1].b,t);for(size_t j=0;j<A.c.size();j++)A.c[j]=mx(A.c[j],B.c[j],k);}}
    bloom(A);float ex=expo(t),fin=ss(T_LOGO-.25f,T_LOGO+.65f,t);
    #pragma omp parallel for
    for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float*q=A.at(x,y);float u=(x+.5f)/WD-.5f,w=(y+.5f)/HT-.5f;float vg=ex*(1-.75f*(u*u*1.1f+w*w*.95f))*(1-.62f*fin);float r=q[0]*vg,g=q[1]*vg,b=q[2]*vg;float lu=.3f*r+.6f*g+.1f*b;r=std::max(0.f,lu+(r-lu)*1.10f);g=std::max(0.f,lu+(g-lu)*1.10f);b=std::max(0.f,lu+(b-lu)*1.10f);float*s=&Lb[((size_t)y*WD+x)*3];float mm=std::max(r,std::max(g,b))+1e-6f,am=aces(mm);float bl=.45f*(1-ss(4.f,20.f,mm));s[0]=std::pow(mx(aces(r),r/mm*am,bl),1/2.2f);s[1]=std::pow(mx(aces(g),g/mm*am,bl),1/2.2f);s[2]=std::pow(mx(aces(b),b/mm*am,bl),1/2.2f);}
    if(BARa>0){float u=U();int x0=(int)(78*u),y0=(int)(1712*u),x1=x0+(int)BARpx,h=std::max(1,(int)(7*u));for(int y=y0-(int)(2*u);y<y0+h+(int)(2*u);y++)for(int x=x0-(int)(2*u);x<x1+(int)(2*u)&&x<WD;x++){bool in=y>=y0&&y<y0+h&&x>=x0&&x<x1;float*q=&Lb[((size_t)y*WD+x)*3];float a=BARa*(in?.95f:.35f);for(int j=0;j<3;j++)q[j]=q[j]*(1-a)+(in?1.f:0.f)*a;}}
    rotulos(Lb,t);
    #pragma omp parallel for
    for(int y=0;y<HT;y++){unsigned h=(y*7919u+f*104729u+1)*2654435761u;for(int x=0;x<WD*3;x++){h=h*1664525u+1013904223u;float g=((h>>16)&255)/255.f-.5f;float v=Lb[(size_t)y*WD*3+x]*255+g*2.2f+.5f;o[(size_t)y*WD*3+x]=(unsigned char)std::min(255.f,std::max(0.f,v));}}
    fwrite(o.data(),1,o.size(),stdout);fflush(stdout);}
}
