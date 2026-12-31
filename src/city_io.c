/* 李逸 | 按行读取点集，区分缺行、记录损坏和字段错误。 */
#include "city_io.h"
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static char *skip_space(char *p)
{
    while (isspace((unsigned char)*p)) ++p;
    return p;
}

/* 最后一行可以没有 LF。任何错误都终止本次读取。 */
static int read_line(FILE *in, char *line, size_t row, char *error, size_t cap)
{
    size_t used = 0;
    int ch;
    while ((ch = fgetc(in)) != EOF && ch != '\n') {
        if (ch == 0) {
            snprintf(error, cap, "第 %zu 行含空字节。", row);
            return 0;
        }
        if (used == CITY_LINE_LIMIT) {
            snprintf(error, cap, "第 %zu 行超过 %d 字节。", row, CITY_LINE_LIMIT);
            return 0;
        }
        line[used++] = (char)ch;
    }
    if (ferror(in)) {
        snprintf(error, cap, "第 %zu 行读取失败。", row);
        return 0;
    }
    if (ch == EOF && !used) {
        snprintf(error, cap, "缺少第 %zu 行。", row);
        return 0;
    }
    line[used] = '\0';
    return 1;
}

static int index_value(char **cursor, size_t *value)
{
    char *p = skip_space(*cursor), *end;
    if (!isdigit((unsigned char)*p)) return 0;
    errno = 0;
    unsigned long x = strtoul(p, &end, 10);
    if (errno || x > CITY_LIMIT || (*end && !isspace((unsigned char)*end))) return 0;
    *value = (size_t)x;
    *cursor = end;
    return 1;
}

static int coordinate(char **cursor, double *value)
{
    char *p = skip_space(*cursor), *end;
    errno = 0;
    double x = strtod(p, &end);
    if (p == end || errno || !isfinite(x) || fabs(x) > COORD_LIMIT ||
        (*end && !isspace((unsigned char)*end))) return 0;
    *value = x;
    *cursor = end;
    return 1;
}

int read_instance(FILE *in, int strict, Instance *out, char *error, size_t capacity)
{
    if (!in || !out || !error || !capacity) return 0;
    char line[CITY_LINE_LIMIT + 1];
    if (!read_line(in, line, 1, error, capacity)) return 0;
    char *p = line;
    if (strncmp(p, "\xef\xbb\xbf", 3) == 0) p += 3;
    if (!index_value(&p, &out->n) || !out->n ||
        !index_value(&p, &out->start) || out->start >= out->n || *skip_space(p)) {
        snprintf(error, capacity, "第 1 行应为 n start，1 <= n <= %d，0 <= start < n。", CITY_LIMIT);
        return 0;
    }
    for (size_t i = 0; i < out->n; ++i) {
        if (!read_line(in, line, i + 2, error, capacity)) return 0;
        p = line;
        if (!coordinate(&p, &out->points[i].x) ||
            !coordinate(&p, &out->points[i].y) || *skip_space(p)) {
            snprintf(error, capacity, "第 %zu 行应为两个有限坐标，绝对值不能超过 %g。", i + 2, COORD_LIMIT);
            return 0;
        }
    }
    if (strict) {
        size_t row = out->n + 2;
        int ch;
        while ((ch = fgetc(in)) != EOF) {
            if (!isspace((unsigned char)ch)) {
                snprintf(error, capacity, "第 %zu 行有多余数据。", row);
                return 0;
            }
            if (ch == '\n') ++row;
        }
        if (ferror(in)) {
            snprintf(error, capacity, "第 %zu 行读取失败。", row);
            return 0;
        }
    }
    error[0] = '\0';
    return 1;
}
