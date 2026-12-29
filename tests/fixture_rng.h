#ifndef TSP_FIXTURE_RNG_H
#define TSP_FIXTURE_RNG_H

#include <stdint.h>

enum { MT_COUNT = 624, MT_OFFSET = 397 };

typedef struct {
    uint32_t state[MT_COUNT];
    unsigned next;
} FixtureRng;

void fixture_seed(FixtureRng *rng, uint32_t seed);
uint32_t fixture_next(FixtureRng *rng);
uint32_t fixture_below(FixtureRng *rng, uint32_t limit);

#endif
