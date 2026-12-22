/* Payment routing (least-cost routing) as an agentic market.
 *
 * Each payment can be sent through one of R routes. Route j has:
 *   fee[j]      - cost charged to the merchant/customer (as a fraction)
 *   approve[j]  - probability the payment is approved
 * A declined payment costs the customer value V_decline (lost sale / retry),
 * so the TRUE expected cost of a route is:
 *   cost_j = fee[j] + (1 - approve[j]) * V_decline
 *
 * Part A - commission-weight threshold (Proposition 3 analogue).
 * A router ranks routes by a score that weights fee relative to the decline
 * penalty:  score_j = w*fee[j] + (1-w)*(1-approve[j])*V_decline, and picks the
 * min. When w is too high (fee dominates), it routes to cheap-but-declining
 * networks and the customer's true cost rises. We sweep w and measure true
 * customer cost. This mirrors the paper's result that once commissions weigh
 * more than price in the ranking, the outcome stops serving the buyer.
 *
 * Part B - randomized routing for off-policy evaluation.
 * We want to estimate the true cost of a NEW pricing rule (a fee schedule)
 * before deploying it. Two estimators run on logs from the CURRENT policy:
 *   naive  : assumes approval probabilities are unchanged and just re-prices
 *            the routes that were actually taken (the "held-fixed" estimate,
 *            the exploration-tax mistake).
 *   ips    : inverse-propensity-score off-policy estimate, valid because the
 *            logging policy is randomized with known propensities.
 * The logging policy explores: with prob eps it routes uniformly at random,
 * else greedily. We sweep eps and report how far each estimator is from the
 * true cost of the new rule (computed by actually running it).
 *
 * Args: seed N R Vdecline mode w eps
 *   mode=weight : Part A. prints: w true_cost decline_rate avg_fee
 *   mode=ope    : Part B. prints: eps true_newcost naive_est ips_est naive_err ips_err
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

static unsigned long st;
static double u(void){ st^=st<<13; st^=st>>7; st^=st<<17; return (double)(st&0xFFFFFFFFUL)/4294967296.0; }

int main(int argc,char**argv){
    if(argc<8){ fprintf(stderr,"usage: %s seed N R Vdecline mode w eps\n",argv[0]); return 1; }
    st=strtoul(argv[1],0,10); if(!st)st=1;
    long N=atol(argv[2]); int R=atoi(argv[3]); double Vd=atof(argv[4]);
    const char* mode=argv[5]; double w=atof(argv[6]); double eps=atof(argv[7]);

    double *fee=malloc(R*sizeof(double)), *appr=malloc(R*sizeof(double));
    double *fee2=malloc(R*sizeof(double));

    if(strcmp(mode,"weight")==0){
        double tcost=0; long decl=0; double feesum=0;
        for(long i=0;i<N;i++){
            /* draw a transaction's routes: a trade-off between fee and approval.
               cheaper routes tend to approve less. */
            for(int j=0;j<R;j++){
                double base=u();
                fee[j]=0.004+0.020*base;                 /* 0.4%..2.4% */
                appr[j]=0.995 - 0.10*(1.0-base) - 0.03*u(); /* cheap -> lower approval */
                if(appr[j]<0.5)appr[j]=0.5; if(appr[j]>0.999)appr[j]=0.999;
            }
            /* router picks min score with commission weight w */
            int best=0; double bs=1e18;
            for(int j=0;j<R;j++){
                double s=w*fee[j] + (1-w)*(1-appr[j])*Vd;
                if(s<bs){bs=s;best=j;}
            }
            /* realize true cost */
            int approved=(u()<appr[best]);
            double c=fee[best] + (approved?0:Vd);
            tcost+=c; if(!approved)decl++; feesum+=fee[best];
        }
        printf("%.3f %.5f %.5f %.5f\n", w, tcost/N, (double)decl/N, feesum/N);
    } else { /* ope */
        /* New pricing rule: a multiplicative change to fees (scheme fee update).
           We estimate its true cost from logs of the current randomized policy. */
        double newmul=1.25;   /* the rule we want to evaluate: fees +25% on some routes */
        double true_new=0, naive=0, ips=0; long n_naive=0;
        double ips_sum=0, ips_w=0;
        for(long i=0;i<N;i++){
            for(int j=0;j<R;j++){
                double base=u();
                fee[j]=0.004+0.020*base;
                appr[j]=0.995 - 0.10*(1.0-base) - 0.03*u();
                if(appr[j]<0.5)appr[j]=0.5; if(appr[j]>0.999)appr[j]=0.999;
                /* new rule bumps fees on the pricier half (scheme fee change) */
                fee2[j]=fee[j]*(fee[j]>0.012?newmul:1.0);
            }
            /* current (logging) policy: greedy by true cost w.p. 1-eps, else uniform */
            int greedy=0; double bc=1e18;
            for(int j=0;j<R;j++){ double c=fee[j]+(1-appr[j])*Vd; if(c<bc){bc=c;greedy=j;} }
            int taken; double prop;
            if(u()<eps){ taken=(int)(u()*R); if(taken>=R)taken=R-1; prop=eps/R + (taken==greedy?(1-eps):0); }
            else { taken=greedy; prop=eps/R + (1-eps); }

            /* realized outcome under logging policy (uses OLD fees) */
            int approved=(u()<appr[taken]);
            double realized_old = fee[taken] + (approved?0:Vd);

            /* TRUE cost of the NEW rule: the policy that would be greedy under new
               fees, actually run (oracle, for ground truth) */
            int gnew=0; double bcn=1e18;
            for(int j=0;j<R;j++){ double c=fee2[j]+(1-appr[j])*Vd; if(c<bcn){bcn=c;gnew=j;} }
            int appr_new=(u()<appr[gnew]);
            true_new += fee2[gnew] + (appr_new?0:Vd);

            /* NAIVE estimate: assume behaviour unchanged, just re-price the route
               that was actually taken with new fees, keep its realized approval */
            double naive_c = fee2[taken]*(fee[taken]>0.012?1.0:1.0) + (approved?0:Vd);
            /* (re-price taken route; approvals held fixed = the exploration-tax error) */
            naive_c = (fee[taken]>0.012? fee[taken]*newmul : fee[taken]) + (approved?0:Vd);
            naive += naive_c; n_naive++;

            /* IPS estimate of the NEW greedy policy's cost, using known propensity.
               Target policy is deterministic: pick gnew. Indicator / propensity. */
            if(taken==gnew){
                double c_target = (fee[taken]>0.012? fee[taken]*newmul : fee[taken]) + (approved?0:Vd);
                ips_sum += c_target/prop;
                ips_w   += 1.0/prop;
            }
        }
        true_new/=N; naive/=n_naive;
        ips = ips_w>0? ips_sum/ips_w : 0;  /* self-normalized IPS */
        printf("%.3f %.5f %.5f %.5f %.5f %.5f\n",
            eps, true_new, naive, ips, fabs(naive-true_new), fabs(ips-true_new));
    }
    free(fee);free(appr);free(fee2);
    return 0;
}
