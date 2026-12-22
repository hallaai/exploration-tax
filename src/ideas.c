// Extra experiments on the same search market. Usage: ./ideas <experiment> <seed>
//  collude: two sellers run Q-learning pricing algorithms   fees: hidden checkout fees
//  auction: request for bids vs visiting stores             sponsor: agent takes commissions
//  stock: identical agents rush to the cheapest store with limited stock
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define NM 24
static uint64_t S[2];
static inline uint64_t nx(void){uint64_t a=S[0],b=S[1];S[0]=b;a^=a<<23;S[1]=a^b^(a>>17)^(b>>26);return S[1]+b;}
static inline double U(void){return ((nx()>>11)+0.5)/9007199254740992.0;}
static void seed(uint64_t s){S[0]=s*0x9E3779B97F4A7C15ULL+1;S[1]=s^0xD1B54A32D192ED03ULL;for(int i=0;i<50;i++)nx();}
static int n;static int FLOOR=0,KNOW=0;static double s=.02,sv=.2,tw=1,lam=1,sig=0,theta=0,r,CHK=1,KAP=1,q[NM],mc[NM],p[NM],fee[NM],com[NM],PE[NM],FE[NM];
typedef struct{double w[NM],v[NM],g[NM];char kn[NM];int chk;}Ses;
static void setr(void){r=s<tw/2?tw-sqrt(2*s*tw):tw/2-s;}
static void gen(Ses*x,int M){for(int m=0;m<M;m++){x[m].chk=U()<CHK;for(int i=0;i<n;i++){x[m].w[i]=tw*U();x[m].v[i]=sv*sqrt(-2*log(U()))*cos(2*M_PI*U());x[m].g[i]=-log(-log(U()));x[m].kn[i]=U()<KAP;}}}
typedef struct{int buy,opened;double cs;}Out;
static inline Out run(const Ses*x){double a[NM],k[NM];char op[NM]={0};Out o={-1,0,0};double b=0;
  for(int i=0;i<n;i++){double pr=(x->kn[i]?p[i]:PE[i])+(x->chk?(KNOW?fee[i]:FE[i]):0);a[i]=q[i]+x->v[i]+r-lam*pr+theta*com[i];k[i]=a[i]+sig*x->g[i];}
  for(;;){int mi=-1,mk=-1;for(int i=0;i<n;i++)if(!op[i]){if(mi<0||a[i]>a[mi])mi=i;if(mk<0||k[i]>k[mk])mk=i;}
    if(mi<0||b>=a[mi])break;op[mk]=1;o.opened++;double pr=p[mk]+(x->chk?fee[mk]:0),u=q[mk]+x->v[mk]+x->w[mk],c=u-lam*pr+theta*com[mk];
    if(c>b&&(theta==0||u-pr>=0)){b=c;o.buy=mk;}}
  o.cs=-s*o.opened;if(o.buy>=0)o.cs+=q[o.buy]+x->v[o.buy]+x->w[o.buy]-p[o.buy]-fee[o.buy];return o;}
static double prof(const Ses*x,int M,int j){long c=0;for(int m=0;m<M;m++)c+=run(x+m).buy==j;return(p[j]+fee[j]-com[j]-mc[j])*c/M;}
// best response over price, optionally jointly with a second lever (fee or commission)
static double improve(const Ses*x,int M,int j,double*lev,int L,double step,double sgn,int wide){
  double p0=p[j],l0=lev?lev[j]:0,B=-1e9,bp=p0,bl=l0;
  for(int l=0;l<(lev?L:1);l++){double lv=lev?l*step:0;if(lev)lev[j]=lv;int G=wide?40:8;double st=wide?.03:.01;
    for(int t=-G;t<=G;t++){p[j]=p0+sgn*(lv-l0)+t*st;if(p[j]+fee[j]-com[j]<mc[j]||(FLOOR&&p[j]<mc[j]))continue;double v=prof(x,M,j);if(v>B+1e-7){B=v;bp=p[j];bl=lv;}}}
  p[j]=.3*p0+.7*bp;if(lev){lev[j]=bl;p[j]=bp;}return fabs(bp-p0)+fabs(bl-l0);}
static void eq(const Ses*x,int M,int iters,double*lev,int L,double step,double sgn){
  for(int it=0;it<iters;it++){double ch=0;for(int j=0;j<n;j++){for(int i=0;i<n;i++){PE[i]=p[i];FE[i]=fee[i];}ch=fmax(ch,improve(x,M,j,lev,L,step,sgn,it<2&&KAP>.5));}if(it>5&&ch<.011)break;}
  for(int i=0;i<n;i++){PE[i]=p[i];FE[i]=fee[i];}}
static void rep(const Ses*y,int F,double*cs,double*mk,double*pi,double*op,double*sold,double*cm){*cs=*pi=*op=*cm=0;long k=0;for(int m=0;m<F;m++){Out o=run(y+m);*cs+=o.cs/F;*op+=(double)o.opened/F;if(o.buy>=0){k++;*pi+=(p[o.buy]+fee[o.buy]-com[o.buy]-mc[o.buy])/F;*cm+=com[o.buy]/F;}}*sold=(double)k/F;*mk=(*pi+*cm)/ *sold;}
static void base5(void){n=5;for(int i=0;i<n;i++){q[i]=.4*i/(n-1);mc[i]=.7*q[i];p[i]=mc[i]+.25;fee[i]=com[i]=0;}}
int main(int c,char**v){seed(atoi(v[2]));int M=15000,F=150000;Ses*x=malloc(sizeof(Ses)*M),*y=malloc(sizeof(Ses)*F);setr();double cs,mk,pi,op,so,cm;
  if(!strcmp(v[1],"fees")){puts("list price may go below cost,share that knows the full price before visiting,fee,base markup,total markup,surplus,profit");double C[]={0,.25,.5,.75,.9,1};
    KNOW=1;for(int fl=0;fl<2;fl++)for(int k=0;k<6;k++){FLOOR=fl;base5();CHK=C[k];gen(x,M);gen(y,F);eq(x,M,25,fee,7,.1,-1);rep(y,F,&cs,&mk,&pi,&op,&so,&cm);double f=0;for(int i=0;i<n;i++)f+=fee[i]/n;printf("%s,%.2f,%.3f,%.3f,%.3f,%.4f,%.4f\n",fl?"no":"yes",CHK,f,mk-f,mk,cs,pi);fflush(stdout);}}
  if(!strcmp(v[1],"sponsor")){puts("price weight,commission weight,commission,markup,surplus,profit,commission income,sold");double T[]={0,.5,.9,1.1,1.5,2,3};
    for(int z=0;z<2;z++)for(int k=0;k<7;k++){base5();lam=z?2.5:1;sig=z?.3:0;theta=T[k]*lam;gen(x,M);gen(y,F);eq(x,M,25,com,9,.1,1);rep(y,F,&cs,&mk,&pi,&op,&so,&cm);double f=0;for(int i=0;i<n;i++)f+=com[i]/n;printf("%.1f,%.2f,%.3f,%.3f,%.4f,%.4f,%.4f,%.3f\n",lam,theta,f,mk,cs,pi,cm,so);fflush(stdout);}}
  if(!strcmp(v[1],"auction")){puts("fit spread,mode,sellers,price,surplus before bid cost,profit,stores opened");double T[]={.05,.2,.5,1},st0=c>3?atof(v[3]):.3;
    for(int k=0;k<4;k++){tw=T[k];sv=.2*tw;setr();for(int z=0;z<5;z++){int a[]={8,2,3,5,8};n=a[z];KAP=z?1:0;for(int i=0;i<n;i++){q[i]=1;mc[i]=0;p[i]=st0;fee[i]=com[i]=0;}if(c>3&&z)continue;
      gen(x,M);gen(y,F);eq(x,M,z?30:200,0,0,0,0);rep(y,F,&cs,&mk,&pi,&op,&so,&cm);printf("%.2f,%s,%d,%.3f,%.4f,%.4f,%.2f\n",tw,z?"bids":"visits",n,mk,cs,pi,op);fflush(stdout);}}}
  if(!strcmp(v[1],"collude")){puts("price weight,noise,Nash markup,learned markup,monopoly markup,collusion index,surplus Nash,surplus learned");
    double R[][2]={{1,0},{1,.1},{1,.3},{1,1},{2.5,0},{2.5,.3}};enum{K=15};
    for(int z=0;z<6;z++){lam=R[z][0];sig=R[z][1];n=2;for(int i=0;i<2;i++){q[i]=.4;mc[i]=0;fee[i]=com[i]=0;}gen(x,M);gen(y,F);
      double N=.3;for(int it=0;it<40;it++){p[1]=N;double B=-1,b=0;for(int t=0;t<=140;t++){p[0]=.01*t;double e=prof(x,M,0);if(e>B){B=e;b=p[0];}}N=.5*N+.5*b;}
      double B=-1,Mo=0;for(int t=0;t<=140;t++){p[0]=p[1]=.01*t;double e=prof(x,M,0)+prof(x,M,1);if(e>B){B=e;Mo=.01*t;}}
      static double pr[K],PI[K][K],CS[K][K],Q[2][K*K][K];for(int i=0;i<K;i++)pr[i]=N-.1*(Mo-N)+1.2*(Mo-N)*i/(K-1);
      for(int i=0;i<K;i++)for(int j=0;j<K;j++){p[0]=pr[i];p[1]=pr[j];double e=0,u=0;int Fm=40000;for(int m=0;m<Fm;m++){Out o=run(y+m);u+=o.cs;if(o.buy==0)e+=p[0];}PI[i][j]=e/Fm;CS[i][j]=u/Fm;}
      p[0]=p[1]=N;double pN=prof(y,F,0),cN=0;for(int m=0;m<F;m++)cN+=run(y+m).cs/F;p[0]=p[1]=Mo;double pM=prof(y,F,0);
      double sp=0,spi=0,scs=0;int RR=40;for(int rr=0;rr<RR;rr++){for(int a=0;a<2;a++)for(int st=0;st<K*K;st++)for(int i=0;i<K;i++){double e=0;for(int j=0;j<K;j++)e+=PI[i][j]/K;Q[a][st][i]=e/(1-.95);}
        int a0=nx()%K,a1=nx()%K;int st0=a0*K+a1,st1=a1*K+a0;double eps=1;for(long t=0;t<2000000;t++){eps*=1-4e-6;int A[2],st[2]={st0,st1};
          for(int a=0;a<2;a++){if(U()<eps)A[a]=nx()%K;else{A[a]=0;for(int i=1;i<K;i++)if(Q[a][st[a]][i]>Q[a][st[a]][A[a]])A[a]=i;}}
          int ns0=A[0]*K+A[1],ns1=A[1]*K+A[0];int ns[2]={ns0,ns1};for(int a=0;a<2;a++){double mx=-1;for(int i=0;i<K;i++)mx=fmax(mx,Q[a][ns[a]][i]);double*e=&Q[a][st[a]][A[a]];*e=.85**e+.15*(PI[A[a]][A[1-a]]+.95*mx);}st0=ns0;st1=ns1;}
        for(int t=0;t<1000;t++){int A[2],st[2]={st0,st1};for(int a=0;a<2;a++){A[a]=0;for(int i=1;i<K;i++)if(Q[a][st[a]][i]>Q[a][st[a]][A[a]])A[a]=i;}sp+=(pr[A[0]]+pr[A[1]])/2;spi+=(PI[A[0]][A[1]]+PI[A[1]][A[0]])/2;scs+=CS[A[0]][A[1]];st0=A[0]*K+A[1];st1=A[1]*K+A[0];}}
      double T=RR*1000.;printf("%.1f,%.1f,%.3f,%.3f,%.3f,%.2f,%.4f,%.4f\n",lam,sig,N,sp/T,Mo,(spi/T-pN)/(pM-pN),cN,scs/T);fflush(stdout);}}
  if(!strcmp(v[1],"stock")){puts("trip cost,noise,total cost,price paid,trips,then the same with live stock data");double TC[]={.02,.1,.3},G[]={0,.02,.05,.1,.2,.4};enum{NS=10,BY=100,CAP=15};
    for(int a=0;a<3;a++)for(int g=0;g<6;g++){printf("%.2f,%.2f",TC[a],G[g]);for(int live=0;live<2;live++){double tot=0,pay=0,tr=0;int RD=20000;for(int d=0;d<RD;d++){double pp[NS];int left[NS];for(int i=0;i<NS;i++){pp[i]=.8+.4*U();left[i]=CAP;}
        for(int b=0;b<BY;b++){double k[NS];for(int i=0;i<NS;i++)k[i]=pp[i]-G[g]*-log(-log(U()));for(;;){int m=-1;for(int i=0;i<NS;i++)if(k[i]<50&&(!live||left[i]>0)&&(m<0||k[i]<k[m]))m=i;tr++;tot+=TC[a];if(left[m]>0){left[m]--;pay+=pp[m];tot+=pp[m];break;}k[m]=99;}}}
        double D=(double)RD*BY;printf(",%.4f,%.4f,%.2f",tot/D,pay/D,tr/D);}puts("");}}
  return 0;}
