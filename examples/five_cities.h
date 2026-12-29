/*
 * five_cities.h | 最近邻模块的固定测试夹具 | 刘俊豪
 * 对应 0(0,0)、1(3,0)、2(3,4)、3(0,4)、4(6,4)。
 * 0 与 4 的距离是 sqrt(52)。矩阵直接给出，不依赖坐标输入及建图模块。
 */
#ifndef TSP_FIVE_CITIES_H
#define TSP_FIVE_CITIES_H

#include "nearest_neighbor.h"

static const double five_dist[] = {
    0, 3, 5, 4, 7.211102550927978,
    3, 0, 4, 5, 5,
    5, 4, 0, 3, 3,
    4, 5, 3, 0, 6,
    7.211102550927978, 5, 3, 6, 0
};
static const NnGraph five_cities = {5, five_dist, 25};

#endif
