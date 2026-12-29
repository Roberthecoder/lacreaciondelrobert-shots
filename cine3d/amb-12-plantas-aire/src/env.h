#pragma once
#include "nucleo.h"
// Envoltura para GitHub Actions (x86-64-v3): ahí g++ pierde 64 bytes de pila por pixel en traza() cuando las funciones de la escena reciben V3
// por valor, y el programa se cae. Con esto traza() solo pasa referencias y su pila no crece. En dir.h se llama a traza3 en vez de traza.
// MARG: margen extra (cm) de las esferas de poda mientras se calculan sombra y oclusión; sin él salen cuadritos oscuros
static thread_local float MARG=0;
#define FUERA __attribute__((noinline))
// BARRERA: sin ella g++ puede leer r antes de la llamada y devolver el valor del punto anterior (normales al revés, objetos negros)
#define BARRERA asm volatile("":::"memory");
#define DENTRO __attribute__((always_inline))
template<class E> FUERA static void e_d(const E&e,const V3&p,vf&r){r=e.E::d(p);} template<class E> FUERA static void e_df(const E&e,const V3&p,vf&r){r=e.E::df(p);} template<class E> FUERA static void e_ds(const E&e,const V3&p,vf&r){r=e.E::ds(p);}
template<class E> FUERA static void e_mat(const E&e,const V3&p,const V3&n,const V3&d,Mat&r){r=e.E::mat(p,n,d);MARG=9;} template<class E> FUERA static void e_fo(const E&e,const V3&d,V3&r){r=e.E::fondo(d);} template<class E> FUERA static void e_re(const E&e,const V3&d,V3&r){r=e.E::reflejo(d);MARG=0;}
template<class E> FUERA static void e_vi(const E&e,const V3&p,vf&r){r=e.E::vidrio(p);} template<class E> FUERA static void e_pv(const E&e,const V3&c,const V3&p,const V3&n,const V3&d,const vf&a,const vf&b,const vf&f,const vf&g,V3&r){r=e.E::pasaVidrio(c,p,n,d,a,b,f,g);}
template<class E> struct Env:E{
  DENTRO vf d(const V3&p)const{vf r;e_d<E>(*this,p,r);BARRERA return r;} DENTRO vf df(const V3&p)const{vf r;e_df<E>(*this,p,r);BARRERA return r;}
  DENTRO vf ds(const V3&p)const requires requires(const E&x,V3 q){x.ds(q);}{vf r;e_ds<E>(*this,p,r);BARRERA return r;}
  DENTRO Mat mat(const V3&p,const V3&n,const V3&d)const{Mat r;e_mat<E>(*this,p,n,d,r);BARRERA return r;} DENTRO V3 fondo(const V3&d)const{V3 r;e_fo<E>(*this,d,r);BARRERA return r;} DENTRO V3 reflejo(const V3&d)const{V3 r;e_re<E>(*this,d,r);BARRERA return r;}
  DENTRO vf vidrio(const V3&p)const{vf r;e_vi<E>(*this,p,r);BARRERA return r;} DENTRO V3 pasaVidrio(const V3&c,const V3&p,const V3&n,const V3&d,const vf&a,const vf&b,const vf&f,const vf&g)const{V3 r;e_pv<E>(*this,c,p,n,d,a,b,f,g,r);BARRERA return r;}
};
template<class E> static void traza3(Buf&B,E&e,const Cam&c){traza(B,static_cast<Env<E>&>(e),c);}
