/* 李逸：坐标输入模块的 C11 接口。 */
#ifndef TSP_CITY_IO_H
#define TSP_CITY_IO_H

#include <stddef.h>
#include <stdio.h>

#ifdef TSP_INPUT_ONLY
/* 仅用于独立编译输入模块。联调时由 geometry.h 统一定义 City。 */
typedef struct { double x, y; } City;
#else
#include "geometry.h"
#endif

#define CITY_LIMIT 2000
#define COORD_LIMIT 1e9
#define CITY_LINE_LIMIT 255  /* 每行最多的字节数，不含 LF 和字符串结束符 */

typedef struct {
    size_t n;                  /* 1 到 CITY_LIMIT，包含起始城市 */
    size_t start;              /* 0 <= start < n */
    City points[CITY_LIMIT];   /* 仅前 n 项有效，编号为输入顺序 */
} Instance;

/*
 * 首行 n start，随后 n 行 x y。strict 非零时拒绝尾部非空白数据，
 * 为零时读完最后一对坐标即返回。调用方负责关闭输入流。
 * in、out、error 均须有效，capacity 为错误缓冲区字节数且大于 0。
 * 成功返回 1，清空错误消息。失败返回 0，不得使用 out 中的部分结果。
 * 参数有效时，输入错误会写入以空字符结尾的消息，空间不足时截断。
 */
int read_instance(FILE *in, int strict, Instance *out, char *error, size_t capacity);

#endif
