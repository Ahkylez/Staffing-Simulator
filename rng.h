#ifndef RNG_H
#define RNG_H

#include <inttypes.h>

double uniform(double min, double max, uint64_t *state);
uint64_t xorshift64(uint64_t *state);
double exponential(double rate, uint64_t *state);

#endif