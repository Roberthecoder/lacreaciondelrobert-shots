# Volumen de la voz aprobada, una muestra por cuadro (48/s): mueve la mandíbula y las barras del audio.
import numpy as np,subprocess
x=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i','fuente/narracion.mp3','-af','atempo=1.08','-ar','48000','-ac','1','-f','f32le','-'],capture_output=True).stdout,np.float32)
n=3192;e=np.array([np.sqrt(np.mean(x[i*1000:i*1000+1000]**2)) if (i+1)*1000<=len(x) else 0 for i in range(n)]);e=np.convolve(e,[.2,.6,.2],'same');e=np.clip(e/np.percentile(e,96),0,1)**.8
b=np.repeat((e*255).astype(np.uint8)[None],2,0);subprocess.run(['ffmpeg','-y','-v','error','-f','rawvideo','-pix_fmt','gray','-s',f'{n}x2','-i','-','-frames:v','1','-pix_fmt','gray','rot/voz.png'],input=b.tobytes(),check=True)
