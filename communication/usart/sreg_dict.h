#ifndef __SREG_DICT_H
#define __SREG_DICT_H

#ifdef __cplusplus
extern "C" {
#endif


/* ====================================== INCLUDE ====================================== */

#include "sreg_def.h"
#include "bsp_config.h"

/* ========================================================================================= */

/* ====================================== EXTERN ====================================== */

extern sreg_struct_t sreg_dict_table[];
extern uint8_t device_addr;
extern SREG_STATE_T sreg_0x0001callback(void *hsreg_table, void *buf, size_t data_size);
extern uint16_t usart_baund;
extern SREG_STATE_T sreg_0x0002callback(void *hsreg_table, void *buf, size_t data_size);
extern CAN_InitTypeDef can_initstruct;
extern SREG_STATE_T sreg_0x0004callback(void *hsreg_table, void *buf, size_t data_size);
extern uint16_t can_bit_time;
extern SREG_STATE_T sreg_0x0005callback(void *hsreg_table, void *buf, size_t data_size);
extern uint16_t refactory;
extern SREG_STATE_T sreg_0x00F0callback(void *hsreg_table, void *buf, size_t data_size);
extern uint16_t rstdevice;
extern SREG_STATE_T sreg_0x00F1callback(void *hsreg_table, void *buf, size_t data_size);

/* ========================================================================================= */

#ifdef __cplusplus
}
#endif

#endif
