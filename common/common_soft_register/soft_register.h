/********************************************************************************************
 * file description: 软件寄存器
 *
 * Version: V1.0.0
 * Copyright (c) 2026, laffey-d459.
 * Licensed under the MIT License.
 *
 * Modify Record:
 * 2026/12/15  laffey-d459  V1.0.0  初始版本
 ********************************************************************************************/
#ifndef __SOFT_REGISTER_H
#define __SOFT_REGISTER_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <string.h>
#include "sreg_def.h"

    SREG_STATE_T is_reg_exist(uint16_t reg_addr);
    SREG_STATE_T sreg_write(uint16_t reg_addr, void *data, size_t data_size);
    SREG_STATE_T sreg_read(uint16_t reg_addr, void *data, size_t data_size);
    SREG_STATE_T sreg_get_mem_size(uint16_t reg_addr, size_t *data_size_buf);

#ifdef __cplusplus
}
#endif

#endif
