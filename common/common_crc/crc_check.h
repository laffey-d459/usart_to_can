/********************************************************************************************
 * file description: crc校验
 *
 * Version: V1.0.0
 * Copyright (c) 2026, laffey-d459.
 * Licensed under the MIT License.
 *
 * Modify Record:
 * 2026/09/17  laffey-d459  V1.0.0  初始版本
 * 2026/12/14  laffey-d459  V1.1.0  添加 CRC-8 SMBus()
 ********************************************************************************************/
#ifndef __CRC_CHECK_H
#define __CRC_CHECK_H

#include <stdint.h>
#include <string.h>

typedef enum
{
    CRC_OK = 0,      // 操作完成
    CRC_INVAL_VALUE, // 无效参数
} CRC_STATE_T;

uint8_t crc8_smbus(const uint8_t *data, size_t len);
CRC_STATE_T crc16_ccitt(uint8_t *data, uint16_t len, uint16_t *out_crc16);
CRC_STATE_T crc16_ccitt_reset(uint16_t *crc16);
CRC_STATE_T crc16_ccitt_dynamic(uint16_t *crc16, uint8_t single_data);

#endif
