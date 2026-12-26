/* Retail energy market with AI scheduling agents.
 *
 * Day = H hourly slots. N households. Each household has a flexible load that
 * must be served once during the day (e.g. EV charge, dishwasher, water heater)
 * and may be placed in any slot within a flexibility window. There is also an
 * exogenous inflexible base load b[h].
 *
 * Supplier sets a price per slot. Marginal cost of serving slot h rises with the
 * load in that slot (convex): c(L) = c0 + k*L. The supplier best-responds with a
 * markup, but the realized slot price the household pays also rises with
 * congestion (a scarcity/peak term), so synchronization is directly costly.
 *
 * A fraction `adopt` of households use an AI agent that schedules the flexible
 * load into the cheapest expected slot. With probability depending on noise
 * level sigma, the agent instead samples a slot from a softmax over -price, which
 * desynchronizes agents. Non-adopters place the flexible load at a fixed
 * habitual slot (spread across the population).
 *
 * We iterate: given agent placements, slot loads and prices form; given prices,
 * agents re-place; repeat to a fixed point (with damping). We report peak load,
 * average household bill, and the supplier's price level, as functions of
 * adoption and sigma.
 *
 * Args: seed H N adopt sigma kcost scarcity flexwin days
 * Prints one line:
 *   adopt sigma peak_load mean_bill supplier_price agent_bill nonagent_bill gini_slots
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

static unsigned long rng_state;
static double urand(void){ /* xorshift */
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 7; rng_state ^= rng_state << 17;
    return (double)(rng_state & 0xFFFFFFFFUL) / 4294967296.0;
}

int main(int argc, char** argv){
    if(argc < 10){ fprintf(stderr,"usage: %s seed H N adopt sigma kcost scarcity flexwin days\n",argv[0]); return 1; }
    unsigned long seed = strtoul(argv[1],0,10);
    int H = atoi(argv[2]);
    int N = atoi(argv[3]);
    double adopt = atof(argv[4]);
    double sigma = atof(argv[5]);
    double kcost = atof(argv[6]);     /* marginal cost slope in load */
    double scarcity = atof(argv[7]);  /* peak/congestion price slope */
    int flexwin = atoi(argv[8]);      /* half-width of flexibility window */
    int days = atoi(argv[9]);
    rng_state = seed ? seed : 1;

    double c0 = 0.10;                 /* base marginal cost */
    /* inflexible base load: two humps (morning, evening) */
    double *base = malloc(H*sizeof(double));
    for(int h=0; h<H; h++){
        double morn = exp(-0.5*pow((h-8.0)/2.0,2));
        double eve  = exp(-0.5*pow((h-19.0)/2.0,2));
        base[h] = 0.3 + 1.2*morn + 1.8*eve;
    }

    /* households: flexibility center (habit), whether they use an agent */
    int *center = malloc(N*sizeof(int));
    int *isagent = malloc(N*sizeof(int));
    int *place = malloc(N*sizeof(int));     /* chosen slot */
    double *fload = malloc(N*sizeof(double));
    for(int i=0;i<N;i++){
        center[i] = (int)(urand()*H);
        isagent[i] = (urand() < adopt) ? 1 : 0;
        fload[i] = 0.5 + urand();            /* size of the flexible load */
        place[i] = center[i];                /* start at habit */
    }

    double *load = malloc(H*sizeof(double));
    double *price = malloc(H*sizeof(double));

    double acc_peak=0, acc_bill=0, acc_price=0, acc_abill=0, acc_nbill=0, acc_gini=0;
    int nacc=0;

    for(int d=0; d<days; d++){
        /* fixed-point iteration for one day */
        for(int it=0; it<60; it++){
            /* 1. form slot loads from current placements */
            for(int h=0;h<H;h++) load[h]=base[h];
            for(int i=0;i<N;i++) load[place[i]] += fload[i];
            /* 2. supplier price: marginal cost + congestion scarcity term.
                  Supplier adds a markup proportional to how inelastic demand is
                  in that slot; here we fold it into a simple best-response: the
                  price rises with load through both cost and scarcity. */
            for(int h=0;h<H;h++){
                double mc = c0 + kcost*load[h];
                double peak = scarcity*load[h]*load[h];   /* convex congestion */
                price[h] = mc + peak;
            }
            /* 3. agents re-place flexible load within their window */
            int changed=0;
            for(int i=0;i<N;i++){
                if(!isagent[i]) continue;               /* habit, fixed */
                int lo = center[i]-flexwin, hi = center[i]+flexwin;
                int besth = place[i]; double bestp = 1e18;
                /* softmax exploration with weight 1/sigma when sigma>0 */
                if(sigma > 1e-9){
                    /* sample a slot from softmax over -price in the window */
                    double z=0, w[64]; int idx=0, slots[64];
                    for(int h=lo; h<=hi; h++){
                        int hh=((h%H)+H)%H;
                        double v = exp(-price[hh]/sigma);
                        w[idx]=v; slots[idx]=hh; z+=v; idx++;
                    }
                    double r=urand()*z, cum=0; besth=slots[0];
                    for(int j=0;j<idx;j++){ cum+=w[j]; if(r<=cum){ besth=slots[j]; break; } }
                } else {
                    for(int h=lo; h<=hi; h++){
                        int hh=((h%H)+H)%H;
                        if(price[hh]<bestp){ bestp=price[hh]; besth=hh; }
                    }
                }
                if(besth!=place[i]){ place[i]=besth; changed++; }
            }
            if(changed==0 && it>2) break;
        }
        /* measure this day (after warmup) */
        if(d >= days/3){
            for(int h=0;h<H;h++) load[h]=base[h];
            for(int i=0;i<N;i++) load[place[i]] += fload[i];
            for(int h=0;h<H;h++){
                double mc=c0+kcost*load[h];
                double peak=scarcity*load[h]*load[h];
                price[h]=mc+peak;
            }
            double peak=0, psum=0; for(int h=0;h<H;h++){ if(load[h]>peak)peak=load[h]; psum+=price[h]; }
            /* bills */
            double bill=0, abill=0, nbill=0; int na=0,nn=0;
            for(int i=0;i<N;i++){
                double b = fload[i]*price[place[i]];
                bill += b;
                if(isagent[i]){ abill+=b; na++; } else { nbill+=b; nn++; }
            }
            /* gini-ish concentration of flexible load across slots */
            double tot=0; for(int h=0;h<H;h++) tot+=load[h];
            double mad=0; for(int h=0;h<H;h++) for(int g=0;g<H;g++) mad+=fabs(load[h]-load[g]);
            double gini = mad/(2.0*H*tot);
            acc_peak+=peak; acc_bill+=bill/N; acc_price+=psum/H;
            acc_abill += na?abill/na:0; acc_nbill += nn?nbill/nn:0;
            acc_gini+=gini; nacc++;
        }
    }
    printf("%.3f %.3f %.4f %.5f %.5f %.5f %.5f %.4f\n",
        adopt, sigma, acc_peak/nacc, acc_bill/nacc, acc_price/nacc,
        acc_abill/nacc, acc_nbill/nacc, acc_gini/nacc);
    free(base);free(center);free(isagent);free(place);free(fload);free(load);free(price);
    return 0;
}
