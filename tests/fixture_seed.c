#include "fixture_rng.h"

void fixture_seed(FixtureRng *rng, uint32_t seed)
{
    uint32_t *a = rng->state;
    a[0] = 19650218u;
    for (unsigned i = 1; i < MT_COUNT; ++i) {
        uint32_t last = a[i - 1];
        a[i] = 1812433253u * (last ^ (last >> 30)) + i;
    }
    unsigned i = 1;
    for (unsigned round = 0; round < 2; ++round) {
        const uint32_t factor = round == 0 ? 1664525u : 1566083941u;
        for (unsigned j = 0; j < MT_COUNT - round; ++j) {
            uint32_t last = a[i - 1];
            a[i] ^= (last ^ (last >> 30)) * factor;
            a[i] += round == 0 ? seed : (0u - i);
            if (++i == MT_COUNT) {
                a[0] = a[MT_COUNT - 1];
                i = 1;
            }
        }
    }
    a[0] = 0x80000000u;
    rng->next = MT_COUNT;
}
