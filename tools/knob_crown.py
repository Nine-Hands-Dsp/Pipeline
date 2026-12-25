import numpy as np, cv2, sys, os
from PIL import Image
S=2048; C=S/2; k=S/1024
R_OUT=426*k; R_IN=289*k; N=90; FR=16
yy,xx=np.mgrid[:S,:S].astype(np.float32)+0.5
dx=xx-C; dy=yy-C; r=np.hypot(dx,dy); th=np.arctan2(dy,dx)
Rm=(R_OUT+R_IN)/2; pitch=2*np.pi*Rm/N
L=np.array([-1,-1,1.35],np.float32); L/=np.linalg.norm(L); V=np.array([0,0,1],np.float32); H=L+V; H/=np.linalg.norm(H)
def tri(x): f=x-np.floor(x); return 1-2*np.abs(f-0.5)
def frame(a):
    s=(th-a)*N/(2*np.pi); t=r/pitch
    u=s+t; v=s-t
    a_=2*(u-np.floor(u)-0.5); b_=2*(v-np.floor(v)-0.5)
    m_=np.maximum(np.abs(a_),np.abs(b_)); q_=np.sqrt(a_*a_+b_*b_)/1.4142
    h=np.clip(1-(0.55*m_+0.45*q_),0,1)**0.55     # pointes de diamant arrondies, gorges profondes
    depth=0.40*pitch
    # profil de l'anneau : arrondi exterieur et interieur
    e_out=np.clip((R_OUT-r)/(0.06*(R_OUT-R_IN)),0,1); e_in=np.clip((r-R_IN)/(0.05*(R_OUT-R_IN)),0,1)
    prof=np.sqrt(np.clip(e_out,0,1))*np.sqrt(np.clip(e_in,0,1))
    Z=(h*depth)*np.minimum(e_out,e_in)**0.5 + prof*pitch*0.9
    gx=cv2.Sobel(Z,cv2.CV_32F,1,0,ksize=3)/8; gy=cv2.Sobel(Z,cv2.CV_32F,0,1,ksize=3)/8
    n=np.dstack([-gx,-gy,np.ones_like(Z)]); n/=np.linalg.norm(n,axis=2,keepdims=True)
    nl=np.clip(n@L,0,1); nh=np.clip(n@H,0,1)
    ao=0.15+0.85*h**0.7
    base=0.006
    col=base+0.035*nl**2*ao + 0.95*nh**60*ao + 0.045*nh**10*ao
    # leger reflet d'ambiance du haut a gauche (anneau)
    amb=np.clip(-(dx+dy)/(np.sqrt(2)*R_OUT),-1,1)
    col*=1.0+0.5*amb
    col=np.clip(col,0,1)
    g=(col**(1/2.2)*255)
    rgb=np.dstack([g*0.98,g*0.99,g*1.02])
    alpha=np.clip((R_OUT-r)/1.5+0.5,0,1)*np.clip((r-R_IN)/1.5+0.5,0,1)
    out=np.dstack([np.clip(rgb,0,255),alpha*255]).astype(np.float32)
    pm=out.copy(); pm[...,:3]*=pm[...,3:4]/255
    pm=cv2.resize(pm,(512,512),interpolation=cv2.INTER_AREA)
    al=np.maximum(pm[...,3:4],1e-3); pm[...,:3]=np.where(pm[...,3:4]>0.5,pm[...,:3]*255/al,0)
    return np.clip(pm,0,255).astype(np.uint8)
P=2*np.pi/N
frames=[frame(i*P/FR) for i in range(FR)]
strip=np.vstack(frames)
Image.fromarray(strip,'RGBA').save(sys.argv[1])
Image.fromarray(frames[0],'RGBA').save('crown0.png')
