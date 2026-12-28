import subprocess,json,numpy as np,sys
O=sys.argv[1]; CFG=json.load(open(sys.argv[2]))
p=subprocess.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=pts_time','-of','csv=p=0',O],text=True).split(); t=np.sort(np.array([float(x.strip(',')) for x in p])); d=np.diff(t)
r=dict(cuadros=len(t),pts_paso_min=round(d.min(),6),pts_paso_max=round(d.max(),6),esperado=round(1/48,6))
raw=subprocess.run(['ffmpeg','-v','error','-i',O,'-vf','scale=270:480','-f','rawvideo','-pix_fmt','gray','-'],capture_output=True).stdout; a=np.frombuffer(raw,np.uint8).reshape(-1,480,270).astype(np.int16)
q=np.array([np.abs(a[i+1]-a[i]).mean() for i in range(len(a)-1)]); m=np.array([np.median(q[max(0,i-8):i+9]) for i in range(len(q))])
r['cuadros_identicos']=int((q==0).sum()); r['dif_minima']=round(float(q.min()),4); r['saltos']=[(round((i+1)/48,2),round(float(q[i]),1)) for i in range(len(q)) if q[i]>3+2.5*m[i]]
e=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-i',O,'-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; r['audio']=[l.strip() for l in e.splitlines() if 'I:' in l or 'Peak:' in l or 'LRA:' in l]
r['formato']=subprocess.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,avg_frame_rate,sample_rate:format=duration,size','-of','json',O],text=True)
r['formato']=json.loads(r['formato']); json.dump(r,open('salida/control.json','w'),indent=1,ensure_ascii=False); print(json.dumps(r,ensure_ascii=False)[:1500])

assert r['cuadros']==CFG['cuadros'],'faltan cuadros'; assert abs(r['pts_paso_max']-1/CFG['fps'])<2e-4,'ritmo irregular'; assert r['cuadros_identicos']<3,'cuadros repetidos'
