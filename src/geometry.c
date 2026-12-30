/* geometry.c | 李想 | 只计算上三角，同一份距离供两种方法使用。 */
#include "geometry.h"
#include <math.h>
#include <stdint.h>

NnStatus distance_matrix(const City *points, size_t n, double *out, size_t count)
{
    if (!points || !out || !n || n > SIZE_MAX / sizeof(double) / n || count != n*n) {
        return NN_BAD_ARGUMENT;
    }
    for (size_t i = 0; i < n; ++i) {
        if (!isfinite(points[i].x) || !isfinite(points[i].y)) {
            return NN_BAD_ARGUMENT;
        }
    }
    for (size_t i = 0; i < n; ++i) {
        out[i*n+i] = 0.0;
        for (size_t j = i+1; j < n; ++j) {
            const double d = hypot(points[i].x - points[j].x,
                                   points[i].y - points[j].y);
            if (!isfinite(d)) {
                return NN_BAD_MATRIX;
            }
            out[i*n+j] = out[j*n+i] = d;
        }
    }
    return NN_OK;
}
