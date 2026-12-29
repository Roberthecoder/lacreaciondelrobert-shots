// Ejecutar desde la carpeta del shot con Node 20+. No requiere navegador.
// El generador lee los contornos de la versión de Archivo incluida en el motor.
// El isotipo y el sticker de cierre se reutilizan de la entrega de Irlanda.
import fs from 'node:fs';
import {deflateSync} from 'node:zlib';

const blanco=[255,250,240],oro=[255,207,105],aqua=[156,233,223];
const titulos=[
 ['escala','Este hongo mide',0,1.875,74],
 ['milimetros','unos 2 mm',.10,1.875,96,oro],
 ['disparos','Sus disparos llegan',1.875,4.94,73],
 ['metros','hasta 6 metros',2.02,4.94,91,oro],
 ['mantillo','Mantillo de madera',5.38,8.50,68],
 ['nombre','Sphaerobolus',9.31,11.55,82,oro,true],
 ['tam','Unos 2 mm',11.83,13.61,74],
 ['peridiolo','Peridiolo',16.02,19.06,76,oro],
 ['agua','Absorbe agua',19.41,21.02,67,aqua],
 ['presion','Sube la presión',21.04,22.84,68,aqua],
 ['inversion','La capa se invierte',23.01,24.99,65],
 ['goma','Como un juguete de goma',25.06,26.73,55],
 ['repite','Cámara lenta',27.39,29.03,59,oro],
 ['direccion','Hacia la luz',31.35,33.21,71,oro],
 ['lejos','Hasta unos 6 m de lejos',36.44,38.53,61],
 ['alto','Más de 2 m de alto',38.54,40.22,65],
 ['riesgo','Raspar puede dañar la pintura',42.04,44.87,51,oro],
 ['penn','Penn State · 2004',45.55,47.97,72],
 ['ensayo','27 mantillos',48.19,50.46,76,oro],
 ['anos','Unos 4 años',50.49,52.12,68],
 ['madera','Todos los de madera o corteza',52.14,54.79,51,oro],
 ['viable','Puede vivir más de 10 años',56.13,58.60,56,aqua],
 ['mm','1 mm',9.20,19.10,46],
 ['esquema','Esquema, no a escala',19.25,25.04,46]
];
function componer(bytes,guardar){
    const mascaras=lector(bytes),lista=[];
    for(const [k,txt,a,b,tam,col=blanco,it=false] of titulos){
        const img=placa(mascaras,txt,tam,col,it);
        if(img.w>980||tam<46)throw Error('Margen '+k+' '+img.w);
        guardar(k,img);
        const pie=k==='mm'||k==='esquema';
        const x=k==='mm'?54:Math.round(540-img.w/2);
        const centro=({escala:180,milimetros:328,disparos:180,metros:328})[k]??235;
        const y=pie?1618:Math.round(centro-img.h/2);
        const pon=(u,v)=>lista.push([k,x,y,u,v,.18,.16,pie?0:1]);
        pon(a,b);
        if(k==='mm'){pon(0,1.32);pon(26.74,29);}
        if(k==='esquema'){pon(1.875,4.25);pon(35.82,40.24);pon(45.14,54.70);}
    }
    lista.push(['logo',64,250,63.75,67,.45,.1,1],['robert',413,1400,64.40,65.35,.12,.14,2]);
    return lista;
}

function lector(bytes){
    const view=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength);
    const U=i=>view.getUint16(i),S=i=>view.getInt16(i),L=i=>view.getUint32(i);
    const tablas={};
    for(let i=0;i<U(4);i++){
        const p=12+16*i;
        tablas[String.fromCharCode(...bytes.slice(p,p+4))]=L(p+8);
    }
    const {cmap,loca,glyf,head,hmtx,hhea}=tablas;
    const m=cmap+L(cmap+8),n=U(m+6)/2,fin=m+14,inicio=fin+2*n+2;
    if(U(m)!=4 || U(head+50)!=0)throw Error('Se esperaba Archivo.ttf del motor');
    function indice(c){
        const v=c.codePointAt(0);
        for(let k=0;k<n;k++){
            const p=inicio+2*k;
            if(U(fin+2*k)<v||U(p)>v)continue;
            const r=p+4*n;
            const id=U(r)?U(r+U(r)+2*(v-U(p))):v;
            return (id+S(p+2*n))&65535;
        }
        throw Error('Glifo ausente '+c);
    }
    function contornos(id){
        let pos=glyf+2*U(loca+2*id);
        if(pos===glyf+2*U(loca+2*id+2))return [];
        const total=S(pos);
        pos+=10;
        const lineas=[];
        if(total<0){
            let f;
            do{
                f=U(pos);const hijo=U(pos+2);pos+=4;
                if(!(f&2))throw Error('Anclaje compuesto no soportado');
                const dx=f&1?S(pos):view.getInt8(pos);
                const dy=f&1?S(pos+2):view.getInt8(pos+1);
                pos+=f&1?4:2;
                if(f&200)throw Error('Escala compuesta no soportada');
                for(const sub of contornos(hijo))lineas.push(sub.map(([x,y])=>[x+dx,y+dy]));
            }while(f&32);
            return lineas;
        }
        const fines=Array.from({length:total},(_,i)=>U(pos+2*i));
        pos+=2*total;
        pos+=2+U(pos);
        const banderas=[];
        while(banderas.length<=fines[total-1]){
            const f=bytes[pos++],copias=f&8?bytes[pos++]:0;
            for(let j=0;j<=copias;j++)banderas.push(f);
        }
        function coordenadas(corto,signo){
            let x=0;
            return banderas.map(f=>{
                if(f&corto)x+=(f&signo?1:-1)*bytes[pos++];
                else if(!(f&signo)){x+=S(pos);pos+=2;}
                return x;
            });
        }
        const X=coordenadas(2,16),Y=coordenadas(4,32);
        let primero=0;
        for(const ultimo of fines){
            const a=[];
            for(let i=primero;i<=ultimo;i++){
                const j=i===ultimo?primero:i+1;
                a.push([X[i],Y[i],banderas[i]&1]);
                if(!(banderas[i]&1)&&!(banderas[j]&1))a.push([(X[i]+X[j])/2,(Y[i]+Y[j])/2,1]);
            }
            primero=ultimo+1;
            if(!a[0][2])a.push(a.shift());
            a.push(a[0]);
            const sub=[a[0]];
            for(let i=1;i<a.length;i++){
                if(a[i][2])sub.push(a[i]);
                else{
                    const p=a[i-1],q=a[i],r=a[++i];
                    for(let j=1;j<=8;j++){
                        let t=j/8,s=1-t;
                        sub.push([0,1].map(k=>s*s*p[k]+2*s*t*q[k]+t*t*r[k]));
                    }
                }
            }
            lineas.push(sub);
        }
        return lineas;
    }
    return function mascara(txt,tam,it=false){
        const s=tam/U(head+18),h=Math.ceil(tam*1.53),y0=h/2+tam*.338;
        let avance=0;
        const curvas=[];
        for(const c of txt){
            const g=indice(c);
            for(const sub of contornos(g))curvas.push(sub.map(([x,y])=>[(x+(it?.205:0)*y)*s+avance,y0-y*s]));
            avance+=U(hmtx+4*Math.min(g,U(hhea+34)-1))*s;
        }
        const w=Math.ceil(avance+tam*1.08),m=new Uint8Array(w*h);
        const delta=(w-avance)/2;
        // Cobertura 4 × 4. Intersección con contornos cuadráticos aplanados.
        const filas=Array.from({length:h*4},()=>[]);
        for(const sub of curvas)for(let j=1;j<sub.length;j++){
            let [x,y]=sub[j-1],[u,v]=sub[j];
            if(y===v)continue;
            for(let r=Math.max(0,Math.ceil(4*Math.min(y,v)-.5));r<Math.min(h*4,Math.ceil(4*Math.max(y,v)-.5));r++)
                filas[r].push(Math.round((x+delta+((r+.5)/4-y)*(u-x)/(v-y))*4));
        }
        filas.forEach((fila,r)=>{
            fila.sort((a,b)=>a-b);
            for(let j=1;j<fila.length;j+=2)for(let i=fila[j-1];i<fila[j];i++)m[(r>>2)*w+(i>>2)]++;
        });
        return {w,h,m};
    }
}
function placa(mascara,txt,tam,col,it){
    const {w,h,m}=mascara(txt,tam,it);
    const b=new Uint8Array(w*h*4),r=Math.min(21,h*.23);
    for(let j=0;j<h;j++)for(let i=0;i<w;i++){
        const q=j*w+i;
        const n=Math.max(0,Math.abs(i+.5-w/2)-w/2+r),v=Math.max(0,Math.abs(j+.5-h/2)-h/2+r);
        const alfa=Math.max(0,Math.min(1,r+.5-Math.sqrt(n*n+v*v)));
        if(!alfa)continue;
        const a=Math.min(1,(m[q]+m[q-1]*.19+m[q-w]*.14)/16);
        const fondo=[6,24,27];
        for(let k=0;k<3;k++)b[4*q+k]=Math.round(fondo[k]+a*(col[k]-fondo[k]));
        b[4*q+3]=Math.round(alfa*(230+25*a));
    }
    return {w,h,b};
}

function numero(n){
    const buf=Buffer.alloc(4);
    buf.writeUInt32BE(n>>>0);
    return buf;
}
function bloque(tag,datos){
    const parte=Buffer.concat([Buffer.from(tag),datos]);
    let crc=-1;
    for(const b of parte){
        crc^=b;
        for(let j=0;j<8;j++)crc=(crc>>>1)^((crc&1)*0xedb88320);
    }
    return Buffer.concat([numero(datos.length),parte,numero(~crc)]);
}
function escribe(k,{w,h,b}){
    const datos=Buffer.alloc((4*w+1)*h);
    for(let y=0;y<h;y++)datos.set(b.subarray(y*4*w,(y+1)*4*w),y*(4*w+1)+1);
    const cabecera=Buffer.concat([numero(w),numero(h),Buffer.from([8,6,0,0,0])]);
    fs.writeFileSync('rot/'+k+'.png',Buffer.concat([
        Buffer.from([137,80,78,71,13,10,26,10]),bloque('IHDR',cabecera),
        bloque('IDAT',deflateSync(datos)),bloque('IEND',Buffer.alloc(0))
    ]));
}
fs.mkdirSync('rot',{recursive:true});
const lista=componer(fs.readFileSync('../../motor/cine3d/tipografias/Archivo.ttf'),escribe);
for(const k of ['logo','robert']){
    const path='rot/'+k+'.png';
    if(!fs.existsSync(path))fs.copyFileSync('../fun-25-papa-irlanda/'+path,path);
}
fs.writeFileSync('rot/lista.json',JSON.stringify(lista)+'\n');
