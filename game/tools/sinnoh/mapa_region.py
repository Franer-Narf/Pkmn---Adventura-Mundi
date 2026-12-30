#!/usr/bin/env python3
"""Dibuja el mapa de la región de Sinnoh con el estilo de Hoenn, Kanto y Johto.

Escribe map_sinnoh.png, .pal y .bin para el PokéNav, los carteles y Vuelo, y region_map_sinnoh.bin
para la Pokédex. Los marcadores salen de map.png. Las casillas están en region_map_layout_sinnoh.h.
Límites: 256 baldosas de 8 bpp y 48 colores. Requiere numpy y Pillow.
"""
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw
GAME=Path(__file__).resolve().parents[2]
NAV=GAME/'graphics/pokenav/region_map'
DEX=GAME/'graphics/pokedex'
W,H=240,160
def noise(c,seed):
    r=np.random.default_rng(seed); g=r.random((H//c+3,W//c+3)).astype('f4')
    im=Image.fromarray(g,'F').resize(((W//c+3)*c,(H//c+3)*c),Image.BICUBIC)
    return np.asarray(im)[c//2:c//2+H,c//2:c//2+W]*2-1
def poly(pts,rough=1.6,seed=1):
    """Costa suavizada (Chaikin) y con irregularidad natural."""
    p=np.array(pts,float)
    for _ in range(2):
        q=np.roll(p,-1,0); p=np.stack([p*.75+q*.25,p*.25+q*.75],1).reshape(-1,2)
    S=4; im=Image.new('L',(W*S,H*S)); ImageDraw.Draw(im).polygon([tuple(v*S) for v in p],fill=255)
    a=np.asarray(im)>0
    dx=noise(7,seed)*rough+noise(4,seed+50)*rough*.6; dy=noise(7,seed+1)*rough+noise(4,seed+51)*rough*.6
    yy,xx=np.mgrid[0:H,0:W]
    X=np.clip(((xx+.5+dx)*S).astype(int),0,W*S-1); Y=np.clip(((yy+.5+dy)*S).astype(int),0,H*S-1)
    return a[Y,X]
main=[(80,20),(86,11),(98,8),(112,9),(121,13),(124,24),(127,36),(131,47),(141,55),(154,58),(167,59),(176,65),(179,75),(178,87),(176,96),(186,98),(198,99),(204,106),(200,114),(187,118),(177,118),(174,126),(170,133),(158,136),(146,133),(134,137),(120,142),(106,139),(94,142),(82,138),(73,138),(72,128),(66,128),(56,129),(52,136),(45,141),(34,139),(24,135),(16,128),(17,118),(28,115),(38,115),(45,111),(44,98),(43,86),(45,79),(56,79),(58,71),(53,64),(54,56),(62,50),(72,49),(79,43),(76,35),(77,27)]
isles=[
 ([(17,98),(20,90),(28,87),(35,91),(37,101),(35,111),(26,113),(18,108)],3),         # Canal
 ([(21,60),(25,55),(33,54),(41,57),(42,62),(36,66),(26,66)],5),                     # Hierro
 ([(32,76),(35,72),(39,74),(39,79),(35,80)],7),                                    # Luna Llena
 ([(45,75),(48,70),(53,70),(55,75),(53,80),(48,80)],9),                                    # Luna Nueva
 ([(139,24),(146,15),(158,13),(168,8),(180,10),(190,18),(192,30),(196,40),(197,51),(190,59),(181,56),(175,49),(173,39),(163,36),(155,38),(155,47),(147,52),(139,47),(138,35)],11), # Zona de Batalla
 ([(187,71),(193,66),(200,60),(209,60),(213,69),(211,81),(203,90),(192,90),(186,82)],13), # Liga
 ([(199,51),(202,47),(208,47),(211,51),(208,56),(202,56)],15),                       # Paraíso Floral
]
land=poly(main,1.7,1); lm=land.copy()
for p,s in isles: land|=poly(p,1.0,s)
c=lambda x,y:(8+8*x,16+8*y)
land[69:82,55:57]=False; land[69:71,49:56]=False
for x,y in [(6,7),(6,6),(5,8),(2,10),(2,11),(4,14),(8,14),(12,0),(22,11),(23,11),(2,13)]:
    X0,Y0=c(x,y); land[Y0:Y0+8,X0+(2 if (x,y)==(6,7) else 0):X0+8]=True; lm[Y0:Y0+8,X0+1:X0+8]=True
def ell(cx,cy,rx,ry,seed,r=.18):
    yy,xx=np.mgrid[0:H,0:W]; return ((xx+.5-cx)/rx)**2+((yy+.5-cy)/ry)**2 < 1+noise(4,seed)*r
lake=ell(88.5,17.5,4.6,3.4,31)|ell(27.5,124,5,4,32)|ell(156,112,3.9,7.2,33)
isl=ell(28,124,1.2,.8,31,0)|ell(156,111,1.2,1.2,31,0)
lake&=~isl
# distancia a la costa
d=np.zeros((H,W)); m=land.copy()
for i in range(14):
    d+=m; e=m.copy(); e[1:]&=m[:-1]; e[:-1]&=m[1:]; e[:,1:]&=m[:,:-1]; e[:,:-1]&=m[:,1:]; m=e
yy,xx=np.mgrid[0:H,0:W].astype(float)
def b(x,y,sx,sy,h): return h*np.exp(-((xx-x)/sx)**2-((yy-y)/sy)**2)
h=np.minimum(d,9)/9*1.5+noise(20,41)*.7+noise(10,42)*.22-.1
for k in [(94,82,8,9,1.6),(84,122,12,9,1.5),(97,112,9,7,1.0),(128,86,8,9,1.3),(154,72,8,6,1.3),(66,68,7,7,.7),(150,88,6,5,1.3),(172,82,5,10,1.2),(126,60,8,5,1.0),(68,108,5,5,.8),(176,108,9,5,.5),(30,122,5,5,.4),(148,112,16,7,-.45),(130,122,9,6,-.1),(60,88,7,6,-.4),(92,38,9,8,1.6),(116,28,6,9,1.4),(160,22,9,6,1.4),(182,24,7,8,1.2),(186,46,6,6,.8),(200,74,6,8,1.6),(32,60,7,4,1.6),(26,100,6,8,.9),(204,51,3,3,1.0),(36,76,2,2,.8),(50,75,2,2,.8),(80,58,8,4,.6),(105,128,8,7,.9)]: h+=b(*k)
# Monte Corona: cresta con espolones; Montaña Dura y Calle Victoria
wob=noise(9,61)*1.6
ridge=np.where((yy>38)&(yy<97),1,0)*1.0
rd=np.abs(xx-107.5-wob); endf=np.clip((yy-34)/8,0,1)*np.clip((101-yy)/8,0,1)
cor=np.clip(1-rd/11.5,0,1)*endf*(1+.16*np.sin(yy/8*np.pi*2/1.0+1.3)+noise(4,62)*.22)
h+=cor*3.4
def peak(x,y,r,k): return np.clip(1-np.hypot((xx-x),(yy-y)*1.1)/r,0,1)*k
h+=peak(172,17,9,3)+peak(196,84,8,3)
cut=[.75,1.75,2.7,3.6]
lev=np.digitize(h,cut)            # 0..4 verdes
def med(a):
    p=np.pad(a,1,mode='edge'); return np.median(np.stack([p[i:i+H,j:j+W] for i in range(3) for j in range(3)]),0).astype(int)
for _ in range(3): lev=med(lev)
G=[14,13,12,11,10]; RT=[22,20,20,21,19]
extra={29:(104,144,184),30:(152,184,216),31:(184,208,232),32:(216,232,248),33:(248,248,248),
       34:(96,88,104),35:(136,120,128),36:(176,160,152),37:(216,208,200),
       38:(192,64,40),39:(192,128,72),40:(152,88,48),41:(104,56,40),42:(240,192,136),44:(248,216,80),43:(240,152,184)}
SN=[29,30,31,32,33]
img=np.where((np.mgrid[0:H,0:W][0]%2)==0,1,2).astype('u1')
snowline=57+noise(8,71)*4+noise(4,72)*2+np.clip(cor*8,0,7)
snow=(yy<snowline)&lm
g=np.take(G,lev); s=np.take(SN,lev)
img=np.where(land,np.where(snow,s,g),img)
# cordillera: un único macizo de roca con una cresta sinuosa y cumbres nevadas; luz desde el noroeste
rock=np.zeros((H,W),bool)
def cres(y):   # x de la cresta
    return np.interp(y,[p[1] for p in PK]+[PK[-1][1]+11],[p[0] for p in PK]+[PK[-1][0]+1])
def body(y0,y1,seed):
    """Cuerpo común: ladera clara a la izquierda de la cresta y oscura a la derecha, con espolones suaves."""
    nl=noise(6,seed); nr=noise(6,seed+1)
    for y in range(y0,y1):
        k=min((y-y0)/7,1)*min((y1-y)/5,1)**.6; rx=cres(y)
        near=min(abs(y-(p[1]+7)) for p in PK); wv=1.1*np.cos(near/11*np.pi*2)
        l=rx-(8.2+wv+nl[y,100]*1.6)*k; q=rx+(8.6+wv+nr[y,110]*1.6)*k
        for x in range(int(round(l)),int(round(q))+1):
            t=(x-rx)/max(q-rx,1) if x>rx else (rx-x)/max(rx-l,1)
            # sombra gradual y un pliegue corto al pie de cada cumbre
            n=nl[y,min(x,W-1)]*.22
            if x<=rx: v=37 if t+n<.66 else 36
            else: v=35 if t+n<.5 else 34
            f=min((y-(p[1]+8)-abs(x-rx)*.55 for p in PK),key=abs)
            if abs(f)<.55 and .2<t<.8: v=36 if x<=rx else 34
            if -.5<x-rx<=1.2 and y<92: v=33 if x<=rx else 32      # cresta nevada continua
            img[y,x]=v; rock[y,x]=True
def cap(cx,top,hh,seed,cold):
    """Nieve de la cumbre: se deshace en lenguas sobre la roca, sin borde recto."""
    tl=[0,2,-1,1,3,0,1,-1]; 
    for x in range(int(cx-hh*.95),int(cx+hh*.95)+1):
        d=x-cx; y0=top+int(round(abs(d)*.78)); y1=top+hh-int(abs(d)*.25)+tl[(x*3+seed)%8]*(1 if cold else .7)
        for y in range(y0,int(round(y1))+1):
            if rock[y,x] or (y<top+hh*.6 and abs(d)<3.5):
                rid=cx+((y-top)//3%2)*.8
                img[y,x]=33 if x<=rid else (32 if x<=rid+2 else 31); rock[y,x]=True
PK=[(108,36),(106,46),(109,56),(106,66),(109,76),(107,85)]
body(37,97,81)
for n,(x,t) in enumerate(PK): cap(x,t,[8,7,6,6,5,5][n],n,n<2)
def mount(cx,top,hh,k=.72,seed=0):
    r=np.random.default_rng(seed); wl=wr=1.9
    for j in range(hh):
        y=top+j; l=int(cx-wl); q=int(cx+wr); rid=cx+(1 if (j//2)%2 else 0)-.4+j*.08
        for x in range(l,q+1):
            lit=x<=rid; jag=[0,1,-1,1.6][(x*3+seed)%4]
            if j<hh*.46+jag: v=33 if lit else 31
            else: v=(37 if x<rid-j*.33 else 36) if lit else (34 if x==q or x>rid+j*.42 else 35)
            if j<2: v=38 if abs(x-cx)<=1 else 34
            img[y,x]=v; rock[y,x]=True
        wl+=k+r.random()*.16-.08; wr+=k+r.random()*.16-.08
mount(172,10,12,seed=20)
img=np.where(lake,np.where(yy%2==0,4,5),img).astype('u1')
# caminos
E=[]
def path(*p):
    for a,q in zip(p,p[1:]):
        (x0,y0),(x1,y1)=a,q; n=max(abs(x1-x0),abs(y1-y0)); sx=np.sign(x1-x0); sy=np.sign(y1-y0)
        for i in range(n): E.append(((x0+sx*i,y0+sy*i),(x0+sx*(i+1),y0+sy*(i+1))))
path((2,11),(9,11)); path((3,13),(6,13)); path((4,13),(4,14)); path((6,8),(6,14),(8,14))
path((6,8),(8,8),(8,6),(16,6),(16,9)); path((9,6),(9,11)); path((9,10),(15,10),(15,9),(16,9),(16,8)); path((16,7),(19,7),(19,13),(16,13)); path((13,10),(13,13),(16,13))
path((19,11),(23,11),(23,7),(24,7),(24,5)); path((12,3),(10,3),(10,0),(12,0),(12,1))
path((17,3),(17,1),(21,1),(21,3)); path((20,0),(20,1)); path((17,3),(22,3),(22,4))
E={frozenset(e) for e in E}; cells={q for e in E for q in e}
SEAR={(6,14),(7,14),(23,9),(23,10),(18,3),(19,3),(20,3)}
hidden={(12,y) for y in range(3,10)}
base=img.copy()
for (x,y) in cells-hidden:
    px,py=c(x,y); x0,y0,x1,y1=px,py,px+8,py+8
    for dx,dy in((1,0),(-1,0),(0,1),(0,-1)):
        n=(x+dx,y+dy)
        if n in cells and frozenset(((x,y),n)) not in E:
            if dx==1:x1-=1
            if dx==-1:x0+=1
            if dy==1:y1-=1
            if dy==-1:y0+=1
    for j in range(y0,y1):
        for i in range(x0,x1):
            if lake[j,i]: continue
            if (x,y) in SEAR and not land[j,i]: img[j,i]=4 if j%2==0 else 5
            elif not land[j,i]: img[j,i]=18 if j%2==0 else 15
            elif (x,y) in SEAR: pass
            elif not rock[j,i]: img[j,i]=RT[lev[j,i]]
# marcadores del propio juego
M=np.asarray(Image.open(NAV/'map.png')).astype(int)-112
T=open(NAV/'map.bin','rb').read()
def grab(x,y,w,hh):
    return np.block([[M[(T[(y+j)*64+x+i]//16)*8:(T[(y+j)*64+x+i]//16)*8+8,(T[(y+j)*64+x+i]%16)*8:(T[(y+j)*64+x+i]%16)*8+8] for i in range(w)] for j in range(hh)])
HOR,BLUE,RED,VER=grab(9,8,2,1),grab(5,8,1,1),grab(2,11,1,1),grab(1,7,1,2)
def stamp(a,x,y,ox=0,oy=0):
    px,py=c(x,y)
    for j in range(a.shape[0]):
        for i in range(a.shape[1]):
            if a[j,i]>=0 and a[j,i]!=20: img[py+oy+j,px+ox+i]=a[j,i]
D=-1
POI=np.array([[D,28,28,28,28,D],[28,42,39,39,40,28],[28,39,39,39,40,28],[28,39,39,40,40,28],[28,40,40,40,41,28],[D,28,28,28,28,D]])
FLO=np.array([[D,43,D,43,D,D],[43,17,43,D,43,D],[D,43,D,43,44,43],[43,D,D,D,43,D],[17,43,D,43,D,D],[43,D,43,17,43,D]])
for x,y in [(6,7),(6,6),(7,6),(5,8),(7,8),(8,9),(6,10),(8,11),(9,12),(14,9),(15,8),(16,9),(18,9),(14,12),(15,12),(16,12),(19,7),(11,3),(12,1),(21,2),(2,5),(3,5),(3,7),(5,7),(23,8)]: stamp(POI,x,y,0 if (x,y)==(5,7) else 2 if (x,y)==(6,7) else 1,1)
for x,y in [(24,4)]: stamp(FLO,x,y,1,1)
for x,y in [(5,11),(9,6),(13,10),(16,13),(22,11)]: stamp(HOR,x,y)
stamp(VER,2,10)
for x,y in [(9,11),(19,8),(12,0),(17,3),(23,7)]: stamp(RED,x,y)
for x,y in [(4,14),(6,13),(6,8),(16,8),(14,6),(18,1),(22,4)]: stamp(BLUE,x,y)
# paleta
P=[tuple(map(int,l.split())) for l in open(NAV/'map.pal').read().split('\n')[3:] if l.strip()][:29]
P=P+[(0,0,0)]*(48-len(P))
for k,v in extra.items(): P[k]=v
# baldosas
img=img.astype('u1');tiles={};order=[];tm=np.zeros((20,30),int)
sea=img[152:160,0:8].tobytes(); tiles[sea]=0;order.append(img[152:160,0:8])
for ty in range(20):
    for tx in range(30):
        t=img[ty*8:ty*8+8,tx*8:tx*8+8]; k=t.tobytes()
        if k not in tiles: tiles[k]=len(order);order.append(t)
        tm[ty,tx]=tiles[k]
LIM=255
Pp=np.array(P,float); cnt=np.bincount(tm.ravel(),minlength=len(order)); A=np.array(order); C=Pp[A].reshape(len(A),-1); MK=np.isin(A,[17,25,28,27,39]).reshape(len(A),-1).any(1); MK[[tm[y+2,x+1] for x,y in [(8,6),(8,7),(8,8),(9,7),(9,8),(9,9),(15,9),(16,9),(16,8),(10,0)]]]=True; alive=np.ones(len(A),bool); n0=len(A)
D2=((C[:,None]-C[None])**2).sum(-1); D2[np.arange(n0),np.arange(n0)]=1e18
D2[0]=1e18
while alive.sum()>LIM:   # funde las baldosas casi iguales, nunca los marcadores
    cost=D2*np.minimum.outer(cnt,cnt); cost[~alive]=1e18; cost[:,~alive]=1e18; cost[MK]=1e18; cost[:,MK]=1e18; cost[0]=1e18; cost[:,0]=1e18
    i,j=np.unravel_index(np.argmin(cost),cost.shape)
    if cnt[i]>cnt[j]: i,j=j,i
    tm[tm==i]=j; cnt[j]+=cnt[i]; alive[i]=False
print('fundidas',n0-alive.sum(),'peor',round(float(np.sqrt(cost[i,j]/64)),1))
ix=np.cumsum(alive)-1; tm=ix[tm]; order=[order[i] for i in range(n0) if alive[i]]
img=np.block([[order[tm[y,x]] for x in range(30)] for y in range(20)])
print('baldosas',len(order),'colores',len(set(img.ravel())))
if len(order)<=256:
    n=len(order); rows=(n+15)//16; sh=np.full((rows*8,128),112,'u1')
    for i,t in enumerate(order): sh[i//16*8:i//16*8+8,i%16*8:i%16*8+8]=t+112
    im=Image.fromarray(sh,'P'); im.putpalette([0]*336+[v for q in P for v in q]+[0]*(768-336-144)); im.save(NAV/'map_sinnoh.png',bits=8)
    a=np.zeros((64,64),'u1'); a[:20,:30]=tm; a.tofile(NAV/'map_sinnoh.bin')
    e=np.zeros((32,32),'<u2'); e[:20,:30]=tm; e.tofile(DEX/'region_map_sinnoh.bin')
    open(NAV/'map_sinnoh.pal','w',newline='').write('JASC-PAL\r\n0100\r\n48\r\n'+''.join('%d %d %d\r\n'%q for q in P))
