"""Three smaller models: fake reviews, waiting for discounts, and disclosure of buyer value."""
import numpy as np
rng=np.random.default_rng(1)
# --- fake reviews: rating = quality + error + boost; the agent puts weight w on ratings (logit choice, scale tau)
def reviews(w,verify=0.,n=5,tau=.15,sq=.2,se=.2,D=2000):
    q=sq*rng.normal(size=(D,n));R=q+se*rng.normal(size=(D,n))
    k=np.array([.05,.1,.2,.4,.8])           # stores differ in how costly faking is
    fix=.005;B=np.concatenate([[0],np.geomspace(.03,8,34)]);p=np.full(n,.2);b=np.zeros(n)
    def share(p,b):
        z=(w*(R+b*(1-verify))-p)/tau;z-=z.max(1,keepdims=True);e=np.exp(z);return e/e.sum(1,keepdims=True)
    cost=lambda b,j:(fix if b>0 else 0)+.5*k[j]*b*b
    for it in range(40):
        ch=0
        for j in range(n):
            best=(-9,);
            for bb in B:
                b2=b.copy();b2[j]=bb;pj=p[j]
                for _ in range(4):
                    p2=p.copy();p2[j]=pj;s=share(p2,b2)[:,j];pj=tau*s.mean()/(s*(1-s)).mean()
                p2=p.copy();p2[j]=pj;v=pj*share(p2,b2)[:,j].mean()-cost(bb,j)
                if v>best[0]+1e-6:best=(v,bb,pj)
            ch=max(ch,abs(b[j]-best[1])+abs(p[j]-best[2]));b[j]=best[1];p[j]=.5*p[j]+.5*best[2]
        if ch<1e-3:break
    P=share(p,b);cs=((P*(q-p)).sum(1)-tau*(P*np.log(P+1e-300)).sum(1)).mean()
    return dict(w=w,fakers=int((b>0).sum()),boost=b.mean(),spend=sum(cost(b[j],j) for j in range(n)),price=(P*p).sum(1).mean(),cs=cs)
print("REVIEWS rating weight | stores faking | mean boost | spend | price | buyer surplus | surplus if nobody could fake")
for w in (0,.1,.2,.3,.5,.75,1): 
    rng=np.random.default_rng(1);a=reviews(w);rng=np.random.default_rng(1);h=reviews(w,1.)
    rng=np.random.default_rng(1);v=reviews(w,.7)
    print(f"{w:.2f} | {a['fakers']} | {a['boost']:.2f} | {a['spend']:.4f} | {a['price']:.3f} | {a['cs']:.4f} | {h['cs']:.4f} | with 70% of fakes removed: fakers {v['fakers']} spend {v['spend']:.4f} surplus {v['cs']:.4f}")
# --- waiting for discounts: people shop at fixed hours; night shoppers are more price sensitive. Agents can shift hours.
H=24;h=np.arange(H);vol=.4+.6*np.sin(np.pi*np.clip((h-6)/17,0,1));vol/=vol.sum()
sens=np.where((h<6)|(h>22),20.,8.);nst=5
def timing(al,noise,wait=.002,days=400,la=8.):
    m=np.full(H,.15);A=al*np.ones(H)/H;hist=[];pay=[]
    for d in range(days):
        N=(1-al)*vol;m=(N+A)/((N*sens+A*la)*(1-1/nst))   # each hour's competitive markup given yesterday's visitors
        arr=np.zeros(H);cost=0
        for a in range(H):                              # agents arrive evenly, look at today's schedule, act tomorrow on it
            dl=(h-a)%H;c=m+wait*dl
            w=(c<=c.min()+1e-12).astype(float) if noise==0 else np.exp(-(c-c.min())/noise)
            w/=w.sum();arr+=al/H*w;cost+=(w*(wait*dl)).sum()/H
            if a==0:Wt=np.zeros((H,H))
            Wt[a]=w
        if d>=200:
            hist.append(m.copy())
            if hist[1:]: # agents who chose on the previous schedule pay today's prices
                pay.append((prev*(m+wait*((h-np.arange(H)[:,None])%H))).sum()/H)
        prev=Wt;A=arr
    hist=np.array(hist);return m,hist.std(0).mean(),np.mean(pay),(hist*vol).sum(1).mean(),hist.min(1).mean(),(hist.max(1)-hist.min(1)).mean()
print("TIMING agent share | choice noise | daily price swing | agents pay incl. waiting | people pay | lowest markup | gap between hours")
for la in (8.,20.):
  print("agents' own price sensitivity",la,"(people: 8 by day, 20 at night)")
  for al in (.01,.1,.3,.6):
    for nz in (0,.005,.02):
        r=timing(al,nz,la=la);print(f"{al:.2f} | {nz} | {r[1]:.4f} | {r[2]:.4f} | {r[3]:.4f} | {r[4]:.4f} | {r[5]:.4f}")
# --- disclosure: a loyal buyer brings future profit F. Competing stores pass it on as a discount to whoever they believe is loyal.
print("DISCLOSURE share loyal | check chance | honest loyal discount, no proof possible | liars among ordinary buyers | discount for claimants | with signed proof")
F=.2
for pi in (.1,.3,.6):
    for c in (0,.1,.3,.5):
        P=.2 # loss to a caught liar
        # ordinary buyers lie until (1-c)*discount = c*P ; discount = F*Pr(loyal | claim)
        D=F if c==1 else c*P/(1-c)
        if D<=F*pi: x=1.;D=F*pi/(pi+(1-pi)*(1-c)) if c else F*pi
        elif D>=F: x=0.;D=F
        else: x=(F*pi/D-pi)/((1-pi)*(1-c));x=min(x,1.)
        if x>=1: x=1.;D=F*pi/(pi+(1-pi)*(1-c))
        print(f"{pi:.1f} | {c:.1f} | pooled {F*pi:.3f} | {x:.2f} | {D:.3f} | {F:.3f} | proof worth {F-D:.3f}")
