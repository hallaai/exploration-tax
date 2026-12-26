/* Financial-services detection market (AML / fraud) with a risk-based model
 * cascade and a correlated ensemble under incomplete ground truth.
 *
 * A stream of N transactions. A fraction `base_rate` are truly illicit (rare).
 * Each transaction has a latent "signal" s in [0,1]; illicit ones have higher
 * expected signal but the two distributions overlap (incomplete separability).
 *
 * Cascade:
 *   Tier 1: an ensemble of E cheap screeners each score the item. Their scores
 *           are correlated (parameter rho): they share a common component plus
 *           idiosyncratic noise. The item is FLAGGED for escalation if the
 *           ensemble's mean score exceeds a threshold `t1`, OR the ensemble
 *           disagreement (spread) is high (ambiguous -> escalate).
 *   Tier 2: flagged items go to one expensive, more accurate reviewer at cost
 *           c2 per item. It decides illicit / clean more accurately.
 *   Tier 3: a sliver (the most uncertain after Tier 2) goes to a human at cost
 *           c3. Here folded into Tier 2 accuracy for simplicity; c3 applies to
 *           the top `human_frac` most uncertain.
 *
 * Incomplete ground truth: we only "learn" the label for items that were
 * escalated or sampled; the Tier-1 gate uses model CONSENSUS as a proxy for
 * truth. When rho is high, the ensemble agrees even when wrong -> shared blind
 * spot -> missed illicit transactions that never get escalated.
 *
 * We report, over the stream:
 *   cost per item, catch rate (recall on truly illicit), false-positive rate,
 *   escalation rate, and the "blind-spot miss" rate (illicit items the whole
 *   ensemble scored low and so were never escalated).
 *
 * Args: seed N base_rate E rho t1 spreadgate c2 c3 human_frac reviewer_acc
 * Prints:
 *   rho t1 cost_per_item catch_rate fpr escal_rate blindspot_miss
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static unsigned long st;
static double u(void){ st^=st<<13; st^=st>>7; st^=st<<17; return (double)(st&0xFFFFFFFFUL)/4294967296.0; }
static double ndev(void){ /* box-muller */
    double a=u(), b=u(); if(a<1e-12)a=1e-12; return sqrt(-2*log(a))*cos(6.283185307*b);
}

int main(int argc,char**argv){
    if(argc<12){ fprintf(stderr,"usage: %s seed N base_rate E rho t1 spreadgate c2 c3 human_frac reviewer_acc\n",argv[0]); return 1; }
    st = strtoul(argv[1],0,10); if(!st)st=1;
    long N = atol(argv[2]);
    double base = atof(argv[3]);
    int E = atoi(argv[4]);
    double rho = atof(argv[5]);        /* ensemble correlation 0..1 */
    double t1 = atof(argv[6]);         /* escalation score threshold */
    double sg = atof(argv[7]);         /* spread gate: escalate if disagreement > sg */
    double c2 = atof(argv[8]);         /* tier-2 reviewer cost */
    double c3 = atof(argv[9]);         /* tier-3 human cost */
    double hf = atof(argv[10]);        /* human fraction of escalated */
    double racc = atof(argv[11]);      /* tier-2 reviewer accuracy on escalated */

    double c1 = 0.01;                  /* cheap screener cost (per ensemble call) */
    long illicit=0, caught=0, fp=0, escal=0, blind=0;
    double cost=0;

    for(long i=0;i<N;i++){
        int bad = (u() < base);
        if(bad) illicit++;
        /* latent signal: illicit higher mean, heavy overlap */
        double mu = bad ? 0.62 : 0.40;
        double common = mu + 0.14*ndev();           /* shared truth-ish component */
        /* ensemble scores: correlated via common component */
        double sum=0, sum2=0;
        for(int e=0;e<E;e++){
            double idio = 0.18*ndev();
            double score = rho*common + (1-rho)*(mu + idio) ;
            if(score<0)score=0; if(score>1)score=1;
            sum+=score; sum2+=score*score;
        }
        cost += E*c1;
        double mean = sum/E;
        double var = sum2/E - mean*mean; if(var<0)var=0;
        double spread = sqrt(var);

        int flagged = (mean > t1) || (spread > sg);
        if(flagged){
            escal++;
            cost += c2;
            /* tier-2 reviewer: accurate but not perfect */
            int t2_bad = bad ? (u()<racc) : (u()>(racc)); /* detects bad w.p. racc; flags clean w.p. 1-racc */
            /* human review on the hardest fraction */
            if(u()<hf){ cost += c3; if(bad) t2_bad = 1; } /* human catches true bad */
            if(t2_bad){ if(bad) caught++; else fp++; }
        } else {
            /* not escalated: if truly bad, it's a miss; if the whole ensemble
               scored it low (mean well below t1), it's a shared blind spot */
            if(bad){ if(mean < t1-0.05) blind++; }
        }
    }
    double per = cost/N;
    double catch_rate = illicit? (double)caught/illicit : 0;
    double fpr = (double)fp/(N - illicit);
    double er = (double)escal/N;
    double bs = illicit? (double)blind/illicit : 0;
    printf("%.3f %.3f %.5f %.4f %.5f %.4f %.4f\n", rho, t1, per, catch_rate, fpr, er, bs);
    return 0;
}
