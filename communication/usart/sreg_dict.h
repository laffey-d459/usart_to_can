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
extern uint16_t can_filter_enable;
extern SREG_STATE_T sreg_0x1000callback(void *hsreg_table, void *buf, size_t data_size);
extern canid_filter_config_t can_filter_config[];
extern SREG_STATE_T sreg_0x1001callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1002callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1003callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1004callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1005callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1006callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1007callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1008callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1009callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x100Acallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x100Bcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x100Ccallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x100Dcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x100Ecallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x100Fcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1010callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1011callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1012callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1013callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1014callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1015callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1016callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1017callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1018callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1019callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x101Acallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x101Bcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x101Ccallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x101Dcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x101Ecallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x101Fcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1020callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1021callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1022callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1023callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1024callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1025callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1026callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1027callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1028callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1029callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x102Acallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x102Bcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x102Ccallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x102Dcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x102Ecallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x102Fcallback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1030callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1031callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1032callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1033callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1034callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1035callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1036callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1037callback(void *hsreg_table, void *buf, size_t data_size);
extern SREG_STATE_T sreg_0x1038callback(void *hsreg_table, void *buf, size_t data_size);

/* ========================================================================================= */

#ifdef __cplusplus
}
#endif

#endif
