#include "board.h"
#include "driverlib.h"
#include "device.h"
#include "uart_functions.h"
#include "uart_command.h"
#include "uart_types.h"
#include "PDSTR_EPWM.h"

pwm_config_t pwm_config;
adc_config_t adc_config;

static unsigned long UART_float_to_u32(float value)
{
  union {
    float f;
    uint32_t u32;
  } converter;

  converter.f = value;
  return converter.u32;
}

void UART_init_structures(void)
{
  pwm_config.max_subindex = 4;
  pwm_config.tbprd = 276;
  pwm_config.cmpa = 0;
  pwm_config.cmpb = 0;
  pwm_config.hrpwm_enable = 1;

  adc_config.max_subindex = 4;
  adc_config.average_a = 0.0f;
  adc_config.variance_a = 0.0f;
  adc_config.average_b = 0.0f;
  adc_config.variance_b = 0.0f;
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
        Epwm_DAC_clear_HRPWM();
      } else {
        pwm_config.hrpwm_enable = 0x1u;
        Epwm_DAC_set_HRPWM();
      }

      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else if (cmd->op_type == 'R') {
    switch (cmd->sub_index) {
    case 0x0:
      cmd->data = pwm_config.max_subindex;
      break;
    case 0x1:
      cmd->data = pwm_config.tbprd;
      break;
    case 0x2:
      cmd->data = pwm_config.cmpa;
      break;
    case 0x3:
      cmd->data = pwm_config.cmpb;
      break;
    case 0x4:
      cmd->data = pwm_config.hrpwm_enable;
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else {
    return UART_ERROR_ACTION;
  }

  return UART_NO_ERROR;
}

unsigned int UART_Command_2002(UART_Command *cmd) {

  switch (cmd->sub_index) {
  case 0x0:
  case 0x1:
  case 0x2:
  case 0x3:
  case 0x4:
    break;
  default:
    return UART_ERROR_SUBINDEX;
  }

  if (cmd->op_type != 'R') {
    return UART_ERROR_ACTION;
  }

  switch (cmd->sub_index) {
  case 0x0:
    cmd->data = adc_config.max_subindex;
    break;
  case 0x1:
    cmd->data = UART_float_to_u32(adc_config.average_a);
    break;
  case 0x2:
    cmd->data = UART_float_to_u32(adc_config.variance_a);
    break;
  case 0x3:
    cmd->data = UART_float_to_u32(adc_config.average_b);
    break;
  case 0x4:
    cmd->data = UART_float_to_u32(adc_config.variance_b);
    break;
  default:
    return UART_ERROR_SUBINDEX;
  }

  return UART_NO_ERROR;
}
unsigned int UART_Command_2003(UART_Command *cmd) { return UART_ERROR_DATA; }
