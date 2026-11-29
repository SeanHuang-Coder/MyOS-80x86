#ifndef __LIB_KERNEL_PRINT_H__
#define __LIB_KERNEL_PRINT_H__
#include "stdint.h"

void put_char(uint8_t char_to_put);
void put_str(char *str);
void put_int(uint32_t num);     // 以16进制形式打印整数
#endif