/*
 * fixture_rng.h | 测试专用的 MT19937 序列。
 * 使用单字整数种子和高位拒绝采样，复现实验原始点集，不依赖平台 rand()。
 */
#ifndef TSP_FIXTURE_RNG_H
#define TSP_FIXTURE_RNG_H
#include <stdint.h>

enum { MT_COUNT = 624, MT_OFFSET = 397 };
typedef struct {
    uint32_t state[MT_COUNT];
    unsigned next;
} FixtureRng;

/* 先初始化状态，再按单元素种子数组混合两遍。运算按 32 位无符号整数回绕。 */
static void fixture_seed(FixtureRng *rng, uint32_t seed)
{
    uint32_t *a = rng->state;
    a[0] = 19650218u;
    for (unsigned i = 1; i < MT_COUNT; ++i) {
        uint32_t last = a[i-1];
        a[i] = 1812433253u * (last ^ (last >> 30)) + i;
    }
    unsigned i = 1;
    for (unsigned round = 0; round < 2; ++round) {
        const uint32_t factor = round == 0 ? 1664525u : 1566083941u;
        for (unsigned j = 0; j < MT_COUNT-round; ++j) {
            uint32_t last = a[i-1];
            a[i] ^= (last ^ (last >> 30)) * factor;
            a[i] += round == 0 ? seed : (0u - i);
            if (++i == MT_COUNT) {
                a[0] = a[MT_COUNT-1];
                i = 1;
            }
        }
    }
    a[0] = 0x80000000u;
    rng->next = MT_COUNT;
}

static uint32_t fixture_next(FixtureRng *rng)
{
    uint32_t *a = rng->state;
    if (rng->next == MT_COUNT) {
        for (unsigned i = 0; i < MT_COUNT; ++i) {
            const uint32_t y = (a[i] & 0x80000000u) |
                               (a[(i+1)%MT_COUNT] & 0x7fffffffu);
            a[i] = a[(i+MT_OFFSET)%MT_COUNT] ^ (y >> 1) ^
                   ((y & 1u) ? 0x9908b0dfu : 0u);
        }
        rng->next = 0;
    }
    uint32_t y = a[rng->next++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    return y ^ (y >> 18);
}

/* 仅传入正上界。舍弃超出范围的值，使各坐标等可能。 */
static uint32_t fixture_below(FixtureRng *rng, uint32_t limit)
{
    unsigned bits = 0;
    for (uint32_t v = limit; v; v >>= 1) { ++bits; }
    uint32_t value;
    do { value = fixture_next(rng) >> (32u - bits); } while (value >= limit);
    return value;
}
#endif
