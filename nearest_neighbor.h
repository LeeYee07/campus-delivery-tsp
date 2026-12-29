/*
 * nearest_neighbor.h | 选题 9 旅行商近似算法 | 刘俊豪负责的接口
 * C11。矩阵、路径与总长由调用方提供，三者的存储区不得重叠。
 */
#ifndef TSP_NEAREST_NEIGHBOR_H
#define TSP_NEAREST_NEIGHBOR_H

#include <stddef.h>

typedef struct {
    size_t n;                 /* 城市数，编号 0 到 n-1 */
    const double *dist;       /* 连续行优先数组，dist[i*n+j] 为 i 到 j 的距离 */
    size_t count;             /* dist 的元素个数，必须等于 n*n */
} NnGraph;

typedef enum {
    NN_OK = 0,
    NN_BAD_ARGUMENT,          /* 空指针、城市数、矩阵长度或起点有误 */
    NN_BAD_MATRIX,            /* 非有限、负数、对角非零或不对称 */
    NN_BUFFER_TOO_SMALL,      /* 输出数组不足 n+1 项 */
    NN_BAD_TOUR,              /* 路径长度、端点、编号或唯一性有误 */
    NN_NO_MEMORY,
    NN_LENGTH_OVERFLOW
} NnStatus;

/*
 * 构造闭环。先检查完整矩阵，再从 start 开始选最近的未访问城市。
 * 等距取编号较小者。path_capacity 按 size_t 元素计，至少为 n+1。
 * 成功时写出 path[0..n] 和含返程的 total。失败时不要使用输出。
 */
NnStatus nn_solve(const NnGraph *graph, size_t start,
                  size_t *path, size_t path_capacity, double *total);

/*
 * 在已经通过矩阵检查的同一张图上，检查一条候选回路并独立重算里程。
 * path_len 是实际路径项数，必须为 n+1。只读取路径上的边，耗时 O(n)。
 * 不要求路径遵循最近邻顺序，因此也能检查后续优化产生的回路。
 */
NnStatus nn_check_tour(const NnGraph *graph, size_t start,
                       const size_t *path, size_t path_len, double *total);

#endif
