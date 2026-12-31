#pragma once
#include "com.h"
// ---- HILOS (pieza de qui-10): cadenas como cápsulas, con esferas de poda en dos niveles
struct Hilos{ std::vector<f3> p; std::vector<float> r; std::vector<int> id; std::vector<char> rompe; // rompe[i]: no hay unión entre i e i+1
  struct G{int a,b;f3 c;float R;}; std::vector<G> g,s;
  void limpia(){p.clear();r.clear();id.clear();rompe.clear();}
  void mete(f3 q,float ra,int k,bool fin=false){p.push_back(q);r.push_back(ra);id.push_back(k);rompe.push_back(fin);}
  void agrupa(){g.clear();s.clear();int n=p.size();auto esf=[&](int a,int b){f3 lo=p[a],hi=p[a];for(int i=a;i<b;i++){lo={std::min(lo.x,p[i].x),std::min(lo.y,p[i].y),std::min(lo.z,p[i].z)};hi={std::max(hi.x,p[i].x),std::max(hi.y,p[i].y),std::max(hi.z,p[i].z)};}f3 c=(lo+hi)*.5f;float R=0;for(int i=a;i<b;i++){f3 d=p[i]-c;R=std::max(R,std::sqrt(dot(d,d))+r[i]);}return G{a,b,c,R};};
    for(int i=0;i<n;){int b=i;while(b<n-1&&b-i<7&&!rompe[b])b++;g.push_back(esf(i,b+1));i=(b<n-1&&!rompe[b]&&b>i)?b:b+1;}
    for(size_t i=0;i<g.size();i+=6){size_t e=std::min(g.size(),i+6);f3 c{0,0,0};for(size_t j=i;j<e;j++)c=c+g[j].c*(1.f/(e-i));float R=0;for(size_t j=i;j<e;j++){f3 d=g[j].c-c;R=std::max(R,std::sqrt(dot(d,d))+g[j].R);}s.push_back({(int)i,(int)e,c,R});}}
  vf dist(V3 q,vf d,vf&k,float base)const{vf ub=d;static thread_local std::vector<vf> bs;bs.resize(s.size());for(size_t i=0;i<s.size();i++){vf l=len(q-v(s[i].c));bs[i]=l-s[i].R;ub=vmin(ub,l+s[i].R);}
    for(size_t i=0;i<s.size();i++){if(!any(bs[i]<vmin(d,ub)))continue;for(int j=s[i].a;j<s[i].b;j++){const G&h=g[j];vf bo=len(q-v(h.c))-h.R;if(!any(bo<vmin(d,ub)))continue;if(h.b-h.a==1){vf x=len(q-v(p[h.a]))-r[h.a];cual(d,k,x,base+id[h.a]);}for(int m=h.a;m<h.b-1;m++){vf x=cono(q,p[m],p[m+1],r[m],r[m+1]);cual(d,k,x,base+id[m]);}}}return d;}};
