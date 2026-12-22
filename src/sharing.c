// Agents arrive one per step and need one item. Prices are hidden until a store is visited (cost s).
// A shared board keeps the last reported price and its age for every store.
// Each step a store's price is redrawn with probability h. With probability d a seller quotes a visitor
// a private price (independent draw) instead of its common price, so a report can mislead.
// Agents follow Pandora's rule given the report: price = report w.p. k, else a fresh draw from U[A,B].
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#define N 20
static uint64_t S[2];
static inline uint64_t nx(void){uint64_t a=S[0],b=S[1];S[0]=b;a^=a<<23;S[1]=a^b^(a>>17)^(b>>26);return S[1]+b;}
static inline double U(void){return ((nx()>>11)+0.5)/9007199254740992.0;}
static const double A=.5,B=1.5,s=.02;
static double R(double p,double k){ // reservation price: expected saving below R equals s
  double lo=A,hi=B+2;for(int i=0;i<34;i++){double z=.5*(lo+hi),f=z<B?(z-A)*(z-A)/2/(B-A):z-(A+B)/2;
    double e=(1-k)*f+(z>p?k*(z-p):0);if(e<s)lo=z;else hi=z;}return .5*(lo+hi);}
int main(int c,char**v){ // seed h d club naive sigma
  uint64_t sd=atoi(v[1]);S[0]=sd*0x9E3779B97F4A7C15ULL+1;S[1]=sd^0xD1B54A32D192ED03ULL;for(int i=0;i<50;i++)nx();
  double h=atof(v[2]),d=atof(v[3]),club=atof(v[4]),sig=atof(v[6]);int naive=atoi(v[5]);
  double p[N],rep[N];long at[N];
  static double HV[N][8];static long HT[N][8];int hc[N]={0}; // last 8 reports per store, for the cross-checking board (naive=2)
  for(int i=0;i<N;i++){p[i]=A+(B-A)*U();at[i]=-1;}
  double R0=R(9,0),tot[2]={0},pay[2]={0},vis[2]={0};long k[2]={0},T=400000;
  for(long t=0;t<T+2000;t++){
    for(int i=0;i<N;i++)if(U()<h)p[i]=A+(B-A)*U();
    int mem=U()<club;double r[N],key[N];
    for(int i=0;i<N;i++){r[i]=R0;if(mem&&at[i]>=0){double w=pow(1-h,t-at[i]);if(naive!=1)w*=(1-d)*(1-d);double pr=rep[i];
      if(naive==2&&d>0){int L=hc[i]<8?hc[i]:8,done=0;for(int a=1;a<=L&&!done;a++)for(int b=a+1;b<=L;b++){int A_=(hc[i]-a)%8,B_=(hc[i]-b)%8;
        if(HV[i][A_]==HV[i][B_]){double rho=pow(1-h,HT[i][(hc[i]-1)%8]-HT[i][A_]+1e-9),like=rho*pow(d,a-1),alt=a>1?(1-rho):0;
          w=pow(1-h,t-HT[i][A_])*(1-d);if(a>1)w=pow(1-h,t-HT[i][(hc[i]-1)%8])*(1-d)*like/(like+alt+1e-300);pr=HV[i][A_];done=1;break;}}}
      r[i]=w<1e-4?R0:R(pr,w);}
      key[i]=r[i]+1e-7*U()-(mem?sig*-log(-log(U())):0);}
    double best=99;int o=0,op[N]={0};
    for(;;){int a=-1;double m=99;for(int i=0;i<N;i++)if(!op[i]){if(a<0||key[i]<key[a])a=i;if(r[i]<m)m=r[i];}
      if(a<0||best<=m)break;op[a]=1;o++;double q=U()<d?A+(B-A)*U():p[a];if(q<best)best=q;if(mem){rep[a]=q;at[a]=t;HV[a][hc[a]%8]=q;HT[a][hc[a]%8]=t;hc[a]++;}}
    if(t>=2000){tot[mem]+=best+s*o;pay[mem]+=best;vis[mem]+=o;k[mem]++;}}
  printf("%g,%g,%g,%d,%g",h,d,club,naive,sig);for(int m=1;m>=0;m--)if(k[m])printf(",%.4f,%.4f,%.2f",tot[m]/k[m],pay[m]/k[m],vis[m]/k[m]);else printf(",,,");puts("");}
