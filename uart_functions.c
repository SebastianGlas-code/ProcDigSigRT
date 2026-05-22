#include "board.h"
#include "driverlib.h"
#include "device.h"
#include "uart_functions.h"
#include "uart_command.h"
#include "uart_types.h"
#include "PDSTR_EPWM.h"

pwm_config_t pwm_config;

void UART_init_structures(void)
{
  pwm_config.max_subindex = 4;
  pwm_config.tbprd = 254;
  pwm_config.cmpa = 0;
  pwm_config.cmpb = 0;
  pwm_config.hrpwm_enable = 1;

}

// PWM Configuration
unsigned int UART_Command_2001(UART_Command *cmd) {

  if (cmd->op_type == 'W') {
    switch (cmd->sub_index) {
    case 0x0:
      return UART_ERROR_ACTION;
    case 0x1:
      if ((cmd->data > 100) && (cmd->data < 20000)) {
        pwm_config.tbprd = cmd->data;
        Epwm_DAC_set_period(pwm_config.tbprd);

      } else {
        return UART_ERROR_DATA;
      }
      break;
    case 0x2:
      if ((cmd->data <= (pwm_config.tbprd << 8))) {
        pwm_config.cmpa = cmd->data;
        Epwm_DAC_set_compare(pwm_config.cmpa, HRPWM_COUNTER_COMPARE_A);
      } else {
        return UART_ERROR_DATA;
      }
      break;
    case 0x3:
      if ((cmd->data <= (pwm_config.tbprd << 8))) {
        pwm_config.cmpb = cmd->data;
        Epwm_DAC_set_compare(pwm_config.cmpb, HRPWM_COUNTER_COMPARE_B);
      } else {
        return UART_ERROR_DATA;
      }
      break;
    case 0x4:
      if (cmd->data == 0) {
        pwm_config.hrpwm_enable = 0x0u;
      } else {
        pwm_config.hrpwm_enable = 0x1u;
      }

      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else {
  }

  return UART_NO_ERROR;
}

unsigned int UART_Command_2002(UART_Command *cmd) { return UART_ERROR_ACTION; }
unsigned int UART_Command_2003(UART_Command *cmd) { return UART_ERROR_DATA; }