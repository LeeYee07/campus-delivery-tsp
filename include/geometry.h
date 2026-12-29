/* geometry.h | 李想 | 欧氏完全图和对称回路的两边交换接口 */
#ifndef TSP_GEOMETRY_H
#define TSP_GEOMETRY_H
#include "nearest_neighbor.h"

typedef struct { double x, y; } City;

/* 由调用者提供 n*n 项工作区，成功后可直接用 NnGraph 引用它。 */
NnStatus distance_matrix(const City *points, size_t n, double *out, size_t count);

/*
 * 原地改进一条已闭合回路，调用之前先备份最近邻路径。
 * graph 必须是由 distance_matrix 构造或经 nn_solve 验证的对称图。
 * path_len 包括回到起点的最后一项。成功时写回总长和实际交换次数。
 */
NnStatus two_opt(const NnGraph *graph, size_t start, size_t *path, size_t path_len,
                 double *total, size_t *moves);
#endif
