/**
 * @file: rng.c
 *  @author: Isaic Cruse
 *
 *  This file contains functions for generating pesduorandom numbers
 *  from different probability distributions such as the uniform
 *  distribution and the exponential distribution. 
*/

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <math.h>
#include <assert.h>

double uniform(double min, double max, uint64_t *state);
uint64_t xorshift64(uint64_t *state);
double exponential(double rate, uint64_t *state);

/*
 * Function:  xorshift64 
 * --------------------
 * Uses Marsaglia's xorshift random number generator.
 *
 *  *state: The current state of generators seed, must be modified each call
 *          or else the generator will always produce the same value. 
 *
 *  returns: A presduo random unsigned 64 bit int value.
 */
uint64_t xorshift64(uint64_t *state) {
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;

    *state = x;
    return x;
}

/*
 * Function:  uniform 
 * --------------------
 * A generic uniform distribution. Given a min and max generate a random
 * number between those values. Where the probability of each value is 
 * eqaul. 
 *
 *  min: The lower bound of the random number.
 *  max: The upper bound of the random number.
 *
 *  *state: The current state of generators seed, must be modified each call
 *          or else the generator will always produce the same value. 
 *
 *  returns: A random double value between min and max. 
 */
double uniform(double min, double max, uint64_t *state){
    uint64_t x = xorshift64(state);
    double x_norm = (double)(x >> 11) * (1.0 / 9007199254740992.0); 
    double value = min + x_norm * (max - min);
    return value;

}

/*
 * Function:  exponential 
 * --------------------
 * A generic exponential distribution that uses Inverse Transform Sampling.
 *
 *  rate: the lambda the scales the exponential distribution. 
 *
 *  *state: The current state of generators seed, must be modified each call
 *          or else the generator will always produce the same value. 
 *
 *  returns: A random double value from the exponential distribution.
 */
double exponential(double rate, uint64_t *state){
    assert(rate > 0.0);
    double u = uniform(0, 1, state);
    double value = -log(1.0 - u)/rate;
    return value;
}


int main() {
    uint64_t seed = 88172645463325252ULL;
    double sum = 0.0;
    double sum_sq = 0.0;
    long N = 10;

    for (long i = 0; i < N; i++) {
        //double value = uniform(5,10,&seed);
        double value = exponential(100, &seed);
        printf("%f\n", value);
        sum += value; 
        sum_sq += value * value;
    }
    double mean = sum/N;
    double var = (sum_sq/N) - (mean * mean);

    printf("mean: %f, var: %f", mean, var);
    return 0;
}