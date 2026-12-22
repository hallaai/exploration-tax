// Randomized committed search by a buyer agent, with sellers best-responding in prices.
// Posted prices are visible; match value w is hidden until the store is opened (cost s).
// Committed index a_i = q_i + v_i + r - lam*p_i ; order = argsort(a_i + sigma*Gumbel);
// stop when best committed utility in hand >= best unperturbed index still unopened.
// sigma=0, lam=1 is exactly Weitzman's rule.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#define NMAX 64
static uint64_t S[2];
static inline uint64_t nx(void){uint64_t a=S[0],b=S[1];S[0]=b;a^=a<<23;S[1]=a^b^(a>>17)^(b>>26);return S[1]+b;}
static inline double U(void){return ((nx()>>11)+0.5)/9007199254740992.0;}
static int n; static double s,r,sv; static double q[NMAX],mc[NMAX];
static int OJ=-1;static long VC=0;static double PHI=1,KAP=1,PE[64];
typedef struct{int strict;char kn[64];double w[NMAX],v[NMAX],g[NMAX];}Ses;
static void gen(Ses*x,int M){for(int m=0;m<M;m++){x[m].strict=1;for(int i=0;i<n;i++)x[m].kn[i]=U()<KAP;for(int i=0;i<n;i++){x[m].w[i]=U();
  x[m].v[i]=sv*sqrt(-2*log(U()))*cos(2*M_PI*U());x[m].g[i]=-log(-log(U()));}}}
typedef struct{int buy,opened;double surplus,logp;int match;}Out;
static inline Out run(const Ses*x,const double*p,double sig,double lam,int want){
  double a[NMAX],k[NMAX];int open[NMAX]={0};Out o={-1,0,0,0,1};double b=0;if(!x->strict){sig=0;lam=1;}
  for(int i=0;i<n;i++){a[i]=q[i]+x->v[i]+r-lam*(x->kn[i]?p[i]:PE[i]);k[i]=a[i]+sig*x->g[i];}
  for(;;){int mi=-1,mk=-1;for(int i=0;i<n;i++)if(!open[i]){if(mi<0||a[i]>a[mi])mi=i;if(mk<0||k[i]>k[mk])mk=i;}
    if(mi<0||b>=a[mi])break;
    if(want){double z=0;for(int i=0;i<n;i++)if(!open[i])z+=exp((a[i]-a[mk])/sig);o.logp-=log(z);if(mk!=mi)o.match=0;}
    open[mk]=1;if(mk==OJ)VC++;o.opened++;double c=q[mk]+x->v[mk]+x->w[mk]-lam*p[mk];if(c>b){b=c;o.buy=mk;}}
  o.surplus=-s*o.opened;if(o.buy>=0)o.surplus+=q[o.buy]+x->v[o.buy]+x->w[o.buy]-p[o.buy];return o;}
static double prof(const Ses*x,int M,double*p,int j,double pj,double sig,double lam){
  double old=p[j];p[j]=pj;long c=0;for(int m=0;m<M;m++)c+=run(x+m,p,sig,lam,0).buy==j;p[j]=old;return (pj-mc[j])*c/M;}
static double br(const Ses*x,int M,double*p,int j,double sig,double lam,int global){
  double lo,hi;int G;if(global){lo=mc[j];hi=mc[j]+1.6;G=33;}else{lo=fmax(mc[j],p[j]-.08);hi=p[j]+.08;G=13;}
  double X[40],Y[40];int bi=0;for(int t=0;t<G;t++){X[t]=lo+(hi-lo)*t/(G-1);Y[t]=prof(x,M,p,j,X[t],sig,lam);if(Y[t]>Y[bi])bi=t;}
  if(global)return X[bi];
  // least-squares parabola around the peak to average out Monte Carlo noise
  int A=bi-4<0?0:bi-4,B=bi+4>G-1?G-1:bi+4;double M_[3][4]={{0}};
  for(int t=A;t<=B;t++){double d=(X[t]-X[bi])*20,e[3]={1,d,d*d};for(int u=0;u<3;u++){for(int z=0;z<3;z++)M_[u][z]+=e[u]*e[z];M_[u][3]+=e[u]*Y[t]*100;}}
  for(int c=0;c<3;c++)for(int u=0;u<3;u++)if(u!=c){double f=M_[u][c]/M_[c][c];for(int z=0;z<4;z++)M_[u][z]-=f*M_[c][z];}
  double b1=M_[1][3]/M_[1][1],b2=M_[2][3]/M_[2][2];if(b2>=0)return X[bi];
  double d=X[bi]-b1/(2*b2)/20;return d<lo?lo:d>hi?hi:d;}

static double eq(const Ses*x,int M,double*p,double sig,double lam){
  for(int i=0;i<n;i++)p[i]=mc[i]+.3/lam;
  for(int it=0;it<40;it++){double ch=0;for(int j=0;j<n;j++){for(int i=0;i<n;i++)PE[i]=p[i];double b=br(x,M,p,j,sig,lam,it<2),np=it<2?b:.3*p[j]+.7*b;ch=fmax(ch,fabs(np-p[j]));p[j]=np;}if(it>4&&ch<.003)break;}
  double gain=0;for(int i=0;i<n;i++)PE[i]=p[i];for(int j=0;j<n;j+=(n>10?n/5:1)){double e=prof(x,M,p,j,p[j],sig,lam),g=prof(x,M,p,j,br(x,M,p,j,sig,lam,1),sig,lam);
    if(g-e>gain)gain=g-e;}return gain;}
static void eval(const Ses*y,int F,const double*p,double sig,double lam,double*cs,double*op,double*sold,double*mk,double*pi){
  double c[2]={0};long k[2]={0},so=0;*op=*pi=*mk=0;for(int m=0;m<F;m++){Out o=run(y+m,p,sig,lam,0);int t=y[m].strict;c[t]+=o.surplus;k[t]++;*op+=o.opened;if(o.buy>=0){so++;*pi+=p[o.buy]-mc[o.buy];}}
  cs[0]=k[0]?c[0]/k[0]:NAN;cs[1]=k[1]?c[1]/k[1]:NAN;*mk=*pi/so;*op/=F;*sold=(double)so/F;*pi/=F;}

// A store announces one price and charges another on arrival. Each visit exposes the lie with probability v
// (a report with proof). An exposed store is skipped for T buyer arrivals. K = v*T is the strength of verification.
int main(int c,char**v){n=5;s=.02;sv=.2;r=1-sqrt(2*s);S[0]=atoi(v[1])*0x9E3779B97F4A7C15ULL+1;S[1]=atoi(v[1])^0xD1B54A32D192ED03ULL;for(int i=0;i<50;i++)nx();
  double sig=atof(v[2]),lam=atof(v[3]);for(int i=0;i<n;i++){q[i]=.4*i/(n-1);mc[i]=.7*q[i];}
  int M=20000;Ses*x=malloc(sizeof(Ses)*M),*y=malloc(sizeof(Ses)*8*M);double p[NMAX];KAP=1;gen(x,M);eq(x,M,p,sig,lam);KAP=0;gen(x,M);gen(y,8*M);
  static double PL[5][30][50],V[5][30][50];double H[5];for(int j=0;j<n;j++){for(int i=0;i<n;i++)PE[i]=p[i];H[j]=prof(y,8*M,p,j,p[j],sig,lam);OJ=j;
    for(int a=0;a<30;a++){double an=p[j]-.01*a;if(an<mc[j])an=mc[j];PE[j]=an;for(int b=0;b<50;b++){VC=0;PL[j][a][b]=prof(x,M,p,j,an+.02*b,sig,lam);V[j][a][b]=(double)VC/M;}}}
  double Ks[]={0,.05,.1,.15,.2,.25,.3,.4,.5,1};for(int k=0;k<10;k++){double K=Ks[k],g=0,li=0,sim=0;int ly=0;for(int j=0;j<n;j++){double B=H[j];int A=-1,Bb=0;
      for(int a=0;a<30;a++)for(int b=1;b<50;b++){double w=PL[j][a][b]/(1+K*V[j][a][b]);if(w>B*1.01){B=w;A=a;Bb=b;}}
      g+=B/H[j]/n;if(A>=0){ly++;li+=.02*Bb;
        // direct check of the long-run formula with v=0.2, session by session
        double vv=.2;long T=lround(K/vv),ban=0;double tot=0;OJ=j;for(int i=0;i<n;i++)PE[i]=p[i];double an=p[j]-.01*A;if(an<mc[j])an=mc[j];PE[j]=an;double o=p[j];p[j]=an+.02*Bb;long N=1200000;
        for(long t=0;t<N;t++){if(ban>0){ban--;continue;}VC=0;int buy=run(y+nx()%(8*M),p,sig,lam,0).buy;if(buy==j)tot+=p[j]-mc[j];if(VC&&U()<vv)ban=T;}p[j]=o;sim+=tot/N/H[j]/n;}else sim+=1./n;}
    printf("%g,%g,%g,%d,%.3f,%.3f,%.3f\n",sig,lam,K,ly,g,sim,ly?li/ly:0);}
}