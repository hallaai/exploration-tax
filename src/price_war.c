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
static double PHI=1;
typedef struct{int strict;double w[NMAX],v[NMAX],g[NMAX];}Ses;
static void gen(Ses*x,int M){for(int m=0;m<M;m++){x[m].strict=U()<PHI;for(int i=0;i<n;i++){x[m].w[i]=U();
  x[m].v[i]=sv*sqrt(-2*log(U()))*cos(2*M_PI*U());x[m].g[i]=-log(-log(U()));}}}
typedef struct{int buy,opened;double surplus,logp;int match;}Out;
static inline Out run(const Ses*x,const double*p,double sig,double lam,int want){
  double a[NMAX],k[NMAX];int open[NMAX]={0};Out o={-1,0,0,0,1};double b=0;if(!x->strict){sig=0;lam=1;}
  for(int i=0;i<n;i++){a[i]=q[i]+x->v[i]+r-lam*p[i];k[i]=a[i]+sig*x->g[i];}
  for(;;){int mi=-1,mk=-1;for(int i=0;i<n;i++)if(!open[i]){if(mi<0||a[i]>a[mi])mi=i;if(mk<0||k[i]>k[mk])mk=i;}
    if(mi<0||b>=a[mi])break;
    if(want){double z=0;for(int i=0;i<n;i++)if(!open[i])z+=exp((a[i]-a[mk])/sig);o.logp-=log(z);if(mk!=mi)o.match=0;}
    open[mk]=1;o.opened++;double c=q[mk]+x->v[mk]+x->w[mk]-lam*p[mk];if(c>b){b=c;o.buy=mk;}}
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
  for(int it=0;it<40;it++){double ch=0;for(int j=0;j<n;j++){double b=br(x,M,p,j,sig,lam,it<2),np=it<2?b:.3*p[j]+.7*b;ch=fmax(ch,fabs(np-p[j]));p[j]=np;}if(it>4&&ch<.003)break;}
  double gain=0;for(int j=0;j<n;j+=(n>10?n/5:1)){double e=prof(x,M,p,j,p[j],sig,lam),g=prof(x,M,p,j,br(x,M,p,j,sig,lam,1),sig,lam);
    if(g-e>gain)gain=g-e;}return gain;}
static void eval(const Ses*y,int F,const double*p,double sig,double lam,double*cs,double*op,double*sold,double*mk,double*pi){
  double c[2]={0};long k[2]={0},so=0;*op=*pi=*mk=0;for(int m=0;m<F;m++){Out o=run(y+m,p,sig,lam,0);int t=y[m].strict;c[t]+=o.surplus;k[t]++;*op+=o.opened;if(o.buy>=0){so++;*pi+=p[o.buy]-mc[o.buy];}}
  cs[0]=k[0]?c[0]/k[0]:NAN;cs[1]=k[1]?c[1]/k[1]:NAN;*mk=*pi/so;*op/=F;*sold=(double)so/F;*pi/=F;}

// average profit per seller at price vector p
static double avg(const Ses*x,int M,double*p,double sig,double lam){double t=0;for(int j=0;j<n;j++)t+=prof(x,M,p,j,p[j],sig,lam)/n;return t;}
static double best(const Ses*x,int M,double*p,int j,double sig,double lam,double*bp){double B=-1;for(int t=0;t<=80;t++){double q=mc[j]+.01*t,v=prof(x,M,p,j,q,sig,lam);if(v>B){B=v;*bp=q;}}return B;}
int main(int c,char**v){n=5;s=.02;sv=.2;r=1-sqrt(2*s);S[0]=atoi(v[1])*0x9E3779B97F4A7C15ULL+1;S[1]=atoi(v[1])^0xD1B54A32D192ED03ULL;for(int i=0;i<50;i++)nx();
  for(int i=0;i<n;i++){q[i]=.4*i/(n-1);mc[i]=.7*q[i];}
  int M=40000;Ses*x=malloc(sizeof(Ses)*M),*y=malloc(sizeof(Ses)*4*M);double old[NMAX],p[NMAX],bp;double sig=.3,lam=2.5;
  PHI=0;gen(x,M);eq(x,M,old,0,1);
  puts("strict share | hold | cut alone (gain%, price move) | all moved | hold while rivals moved");
  double ph[]={0,.05,.1,.25,.5,.75,1};for(int k=0;k<7;k++){PHI=ph[k];gen(x,M);gen(y,4*M);double hold=avg(y,4*M,old,sig,lam),cut=0,mv=0,lag=0;
    for(int j=0;j<n;j++){best(x,M,old,j,sig,lam,&bp);cut+=prof(y,4*M,old,j,bp,sig,lam)/n;mv+=(bp-old[j])/n;}
    eq(x,M,p,sig,lam);double all=avg(y,4*M,p,sig,lam);for(int j=0;j<n;j++)lag+=prof(y,4*M,p,j,old[j],sig,lam)/n;
    printf("%.2f | %.4f | %.4f (%+.0f%%, %+.3f) | %.4f | %.4f\n",PHI,hold,cut,100*(cut/hold-1),mv,all,lag);
    // separate price for strict agents: one seller splits, rivals keep the single-price equilibrium
    if(PHI==.25||PHI==.5){double one=0,two=0,lo=0,hi=0;for(int j=0;j<n;j++){one+=prof(y,4*M,p,j,p[j],sig,lam)/n;double b1=-1,b0=-1,q1=0,q0=0;
      for(int t=0;t<=80;t++){double pr=mc[j]+.01*t,o=p[j];p[j]=pr;double a[2]={0};for(int m=0;m<M;m++)if(run(x+m,p,sig,lam,0).buy==j)a[x[m].strict]+=pr-mc[j];p[j]=o;if(a[1]>b1){b1=a[1];q1=pr;}if(a[0]>b0){b0=a[0];q0=pr;}}
      double tw=0,o=p[j];for(int m=0;m<4*M;m++){double pr=y[m].strict?q1:q0;p[j]=pr;if(run(y+m,p,sig,lam,0).buy==j)tw+=pr-mc[j];}p[j]=o;two+=tw/(4*M)/n;lo+=(q1-mc[j])/n;hi+=(q0-mc[j])/n;}
      printf("   split price: single %.4f split %.4f (%+.1f%%), markup agents %.3f ordinary %.3f\n",one,two,100*(two/one-1),lo,hi);}}
  puts("cost disadvantage of the middle seller, all agents strict: best markup, sales share, profit; same under ordinary buyers");
  for(int k=0;k<6;k++){double ex=(double[]){-.1,-.05,0,.05,.1,.2}[k];mc[2]=.14+ex;printf("%+.2f",ex);
    for(int st=1;st>=0;st--){PHI=st;gen(x,M);gen(y,4*M);eq(x,M,p,sig,lam);double e=prof(y,4*M,p,2,p[2],sig,lam);printf(" | %.3f %.3f %.4f",p[2]-mc[2],e/(p[2]-mc[2]),e);}puts("");}
}
