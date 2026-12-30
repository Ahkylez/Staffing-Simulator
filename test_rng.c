#include "rng.h"
#include <stdio.h>
#include <math.h>
#include <stdint.h>

#define SEED 88172645463325252ULL
#define SAMPLES 1000000L
#define TOL_SE 3.0


static int failures = 0;

static void checkClose(const char *name, double got, double want, double tol){
    int ok = fabs(got - want) <= tol;
    printf("%s %s: got %f, want %f +/- %f\n", ok ? "\033[32mPASS\033[0m" : "\x1b[31mFAIL\x1b[0m", name, got, want, tol);
    if (!ok) failures++;
}

static void testUniformMean(double a, double b, uint64_t *seed){
    double sum = 0.0;
    for (long i = 0; i < SAMPLES; i++) {
        sum += uniform(a,b, seed); 
    }
    double got = sum / SAMPLES;
    double want = (a + b) / 2.0;
    double stdErr = fabs(b - a) / sqrt(12 * SAMPLES);
    checkClose("uniform mean", got, want, stdErr *3);

}


// E[X^2] - (E[X])^2
static void testUniformVar(double a, double b, uint64_t *seed){
    double sum = 0.0;
    double sum_sq = 0.0;
    for (long i = 0; i < SAMPLES; i++){
        double value = uniform(a, b, seed);
        sum += value;
        sum_sq += value * value;
    }
    double mean = sum/SAMPLES;
    double got = (sum_sq/SAMPLES) - (mean * mean);
    double want = pow((b - a),2)/12.0;
    double stdErr = pow(b - a, 2) / sqrt(180.0 * SAMPLES);
    checkClose("uniform variance", got, want, stdErr *3);
}

static void testExpMean(double rate, uint64_t *seed){
    double sum = 0.0;
    for (long i = 0; i < SAMPLES; i++) {
        sum += exponential(rate, seed); 
    }
    double got = sum / SAMPLES;
    double want = 1.0/rate;
    double stdErr = 1.0 / (rate * sqrt(SAMPLES));
    checkClose("exponential mean", got, want, stdErr *3);

}

static void testExpVar(double rate, uint64_t *seed){
    double sum = 0.0;
    double sum_sq = 0.0;
    for (long i = 0; i < SAMPLES; i++){
        double value = exponential(rate, seed);
        sum += value;
        sum_sq += value * value;
    }
    double mean = sum/SAMPLES;
    double got = (sum_sq/SAMPLES) - (mean * mean);
    double want = 1.0/pow(rate, 2);
    double stdErr = want * sqrt(8.0 / SAMPLES);    
    checkClose("exponential variance", got, want, stdErr *3);
}



int main(void) {
    uint64_t seed = SEED;
    testUniformMean(0.0, 1.0, &seed);
    testUniformMean(2.0, 10.0, &seed);
    testUniformVar(0.0, 1.0, &seed);
    testUniformVar(2.0, 10.0, &seed);
    testExpMean(2.0, &seed);
    testExpVar(2.0, &seed);
    return failures > 0;
}