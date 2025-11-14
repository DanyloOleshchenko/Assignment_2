/**
 * @file rng.h
 * @brief Simple RNG wrapper for deterministic tests.
 */
#ifndef RNG_H
#define RNG_H

#include <stddef.h>

void rng_seed(unsigned seed);
unsigned rng_next(void);
size_t rng_range(size_t lo, size_t hi);

#endif /* RNG_H */
