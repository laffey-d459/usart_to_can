#ifndef __SREG_CALLBACK_0X0000_H
#define __SREG_CALLBACK_0X0000_H

#include "soft_register.h"

SREG_STATE_T sreg_0x0001callback(void *hsreg_table, void *buf, size_t data_size);
SREG_STATE_T sreg_0x0002callback(void *hsreg_table, void *buf, size_t data_size);
SREG_STATE_T sreg_0x0004callback(void *hsreg_table, void *buf, size_t data_size);
SREG_STATE_T sreg_0x0005callback(void *hsreg_table, void *buf, size_t data_size);
SREG_STATE_T sreg_0x00F0callback(void *hsreg_table, void *buf, size_t data_size);
SREG_STATE_T sreg_0x00F1callback(void *hsreg_table, void *buf, size_t data_size);

#endif
