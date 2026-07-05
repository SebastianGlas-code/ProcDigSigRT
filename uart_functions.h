#ifndef UART_FUNCTIONS_H
#define UART_FUNCTIONS_H

#include "driverlib.h"
#include "board.h"
#include "uart_command.h"
#include "uart_types.h"

extern pwm_config_t pwm_config;
extern adc_config_t adc_config;
extern dds_config_t dds_config;
extern dft_config_t dft_config;
extern iir_config_t iir_config;
extern fir_config_t fir_config;

extern void UART_init_structures(void);
extern unsigned int UART_Command_2001(UART_Command* cmd);
extern unsigned int UART_Command_2002(UART_Command* cmd);
extern unsigned int UART_Command_2003(UART_Command* cmd);
extern unsigned int UART_Command_2004(UART_Command* cmd);
extern unsigned int UART_Command_2005(UART_Command* cmd);
extern unsigned int UART_Command_2006(UART_Command* cmd);

#endif