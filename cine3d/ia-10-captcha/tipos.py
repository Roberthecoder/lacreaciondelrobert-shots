import numpy as np;from PIL import Image;from scipy.ndimage import distance_transform_edt as D
a=np.array(Image.open('tmp/atlas0.png').convert('L'))
o=np.zeros_like(a)
for k in range(12):
    f=a[k*256:k*256+256]>127; d=D(f)-D(~f); o[k*256:k*256+256]=np.clip(127.5+d*127.5/48,0,255)
Image.fromarray(o).save('rot/atlas.png')
