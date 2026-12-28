#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <math.h>
#include <assert.h>

double uniform(double min, double max, uint64_t *state);
uint64_t xorshift64(uint64_t *state);
double exponential(double rate, uint64_t *state);

uint64_t xorshift64(uint64_t *state) {
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;

    *state = x;
    return x;
}

double uniform(double min, double max, uint64_t *state){
    uint64_t x = xorshift64(state);
    double x_norm = (double)(x >> 11) * (1.0 / 9007199254740992.0); 
    double value = min + x_norm * (max - min);
    return value;

}

double exponential(double rate, uint64_t *state){
    if (rate <= 0.0) {assert(rate > 0.0);}

    double u = uniform(0, 1, state);
    double value = -log(1.0 - u)/rate;
    return value;
}


int main() {
    uint64_t seed = 88172645463325252ULL;
    double sum = 0.0;
    double sum_sq = 0.0;
    long N = 10000000;

    for (long i = 0; i < N; i++) {
        //double value = uniform(5,10,&seed);
        double value = exponential(-2.0, &seed);
        sum += value; 
        sum_sq += value * value;
    }
    double mean = sum/N;
    double var = (sum_sq/N) - (mean * mean);

    printf("mean: %f, var: %f", mean, var);
    return 0;
}