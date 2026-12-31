struct Cuerpo{float rasca=0,tono=0; // rasca: el brazo derecho se dobla y se rasca la espalda
  static vf hueso(V3 q,f3 a,f3 b,float r0,float r1){return cono(q,a,b,r0,r1);}
  // partes: 0 piel, 1 pantalón corto, 2 pelo
  vf d(V3 p,vf&id,float t,bool det)const{
    V3 s=v3(vabs(p.x),p.y,p.z);
    vf d=elip(s-v3(0,1.265f,.005f),.158f,.215f,.108f);d=smin(d,elip(s-v3(0,1.07f,.0f),.128f,.16f,.092f),.09f);d=smin(d,elip(s-v3(0,.94f,.005f),.158f,.125f,.112f),.08f);
    d=smin(d,elip(s-v3(.072f,1.33f,-.035f),.085f,.115f,.062f),.05f); // omóplatos
    d=smin(d,cap(s,{0,1.425f,.0f},{.150f,1.405f,.0f},.052f),.07f);d=smin(d,cono(s,{.085f,1.425f,-.005f},{.018f,1.530f,.005f},.050f,.046f),.05f); // hombros y trapecio
    vf cu=cap(s,{0,1.46f,.005f},{0,1.60f,.022f},.060f);d=smin(d,cu,.045f);
    {vf r=vmax(vabs(s.y-1.18f)-.10f,0.f)*.35f;vf ca=vsqrt(p.x*p.x*1.0f+r*r*.5f);vf z=sst(.02f,-.05f,p.z);d=d+z*.0135f*vexp(-ca*ca*(1/(.024f*.024f)));d=d+z*.004f*vexp(-(s.x-.05f)*(s.x-.05f)*900.f)*sst(.12f,.02f,vabs(s.y-1.12f));}
    // piernas
    vf g=elip(s-v3(.078f,.915f,-.045f),.088f,.098f,.082f);vf pi=cono(s,{.088f,.90f,.0f},{.098f,.50f,.002f},.092f,.056f);pi=smin(pi,elip(s-v3(.100f,.365f,-.022f),.053f,.125f,.055f),.05f);pi=smin(pi,cono(s,{.098f,.50f,.0f},{.104f,.085f,.0f},.050f,.034f),.045f);pi=smin(pi,cap(s,{.106f,.035f,-.030f},{.125f,.030f,.150f},.034f),.04f);
    vf ba=smin(d,smin(g,pi,.04f),.05f);
    // brazos: el izquierdo cuelga; el derecho puede doblarse
    auto brazo=[&](V3 q,f3 h,f3 c,f3 m,f3 mano,float cu2){vf b=cono(q,h,c,.054f,.040f);b=smin(b,elip(q-v(h),.060f,.070f,.060f),.03f);b=smin(b,elip(q-v(mx(h,c,.45f)),.047f,.105f,.050f),.03f);f3 mc=mx(c,m,.28f);b=smin(b,cono(q,c,mc,.040f,.043f),.02f);b=smin(b,cono(q,mc,m,.042f,.0265f),.02f);
      f3 dm=nrm(mano-m),la=nrm(cruz(dm,f3{0,0,1}));f3 pal=m+dm*.055f;b=smin(b,cono(q,m+dm*.02f,pal,.028f,.036f),.02f);if(det)for(int i=0;i<4;i++){float ab=cu2>.9f?(i-1.5f)*.20f:(i-1.5f)*.05f;f3 df=nrm(dm+la*ab);f3 a=pal+la*((i-1.5f)*.0190f)+dm*.028f;float L=.042f-.004f*std::fabs(i-1.3f);f3 b1=a+df*L+f3{0,0,cu2>.9f?-.004f:.008f},c1=b1+df*(L*(cu2>.9f?.45f:.75f))+f3{0,0,cu2>.9f?.034f:.015f};b=smin(b,vmin(cono(q,a,b1,.0098f,.0088f),cono(q,b1,c1,.0088f,.0072f)),.007f);}
      f3 pu=m+dm*.035f-la*.030f;b=smin(b,cono(q,pu,pu+dm*.045f-la*.022f,.012f,.009f),.012f);return b;};
    vf bi=brazo(p,{-.192f,1.385f,0},{-.250f,1.115f,-.012f},{-.272f,.875f,.045f},{-.280f,.70f,.065f},.7f);
    f3 h={.192f,1.385f,0};float k=rasca;f3 os={.012f*std::sin(t*17.f)*k,.016f*std::sin(t*17.f+.6f)*k,0};f3 c=mx(f3{.250f,1.115f,-.012f},f3{.345f,1.150f,-.085f},k)+os*.4f,ar=f3{.10f,0,-.13f}*std::sin(PI*k),m=mx(f3{.272f,.875f,.045f},f3{.190f,1.045f,-.180f},k)+os+ar,ma=mx(f3{.280f,.70f,.065f},f3{.02f,1.115f,-.172f},k)+os+ar*1.2f;
    if(k>0&&k<1){f3 e=h+nrm(c-h)*.277f;c=e;m=c+nrm(m-c)*.250f;}vf bd=brazo(p,h,c,m,ma,k>.5f?1.f:.7f);
    vf br=vmin(bi,bd);vf piel=smin(ba,br,.030f);id=F(0);
    // pantalón corto de tela
    vf so=smin(smin(d,g,.05f),pi-.012f,.04f)-.010f;vf an=vatan2(p.z,p.x);so=so-.003f*vsin(an*9.f+p.y*22.f)*sst(1.0f,.7f,p.y);vf te=smax(so,vmax(p.y-1.005f,.615f-p.y),.008f)*.9f;id=te<piel?F(1):id;vf r=vmin(piel,te);
    // cabeza y pelo
    vf ca=elip(p-v3(0,1.662f,.030f),.073f,.108f,.092f);ca=smin(ca,elip(p-v3(0,1.597f,.052f),.058f,.055f,.060f),.03f);ca=smin(ca,elip(s-v3(.078f,1.645f,.026f),.010f,.030f,.018f),.010f);vf pe=elip(p-v3(0,1.678f,.024f),.0805f,.108f,.098f);if(det)pe=pe-noise3(p*v3(150.f,46.f,150.f))*.0035f;pe=smax(pe,smax(1.585f+vabs(p.x)*.55f-p.y,(p.z-.05f)-(p.y-1.69f)*.9f,.02f),.030f);id=pe<vmin(r,ca)?F(2):id;id=(ca<r)&(ca<pe)?F(0):id;r=smin(r,ca,.020f);return vmin(r,pe)*.80f;}
};
