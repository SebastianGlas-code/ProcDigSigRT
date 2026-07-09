#include "board.h"
#include "driverlib.h"
#include "device.h"
#include "uart_functions.h"
#include "uart_command.h"
#include "uart_types.h"
#include "PDSTR_EPWM.h"
#include "PDSTR_DDS.h"
#include "PDSTR_DFT.h"
#include "PDSTR_FILTER.h"

pwm_config_t pwm_config;
adc_config_t adc_config;
dds_config_t dds_config;
dft_config_t dft_config;
iir_config_t iir_config;
fir_config_t fir_config;

static unsigned long UART_float_to_u32(float value)
{
  union {
    float f;
    uint32_t u32;
  } converter;

  converter.f = value;
  return converter.u32;
}

static float UART_u32_to_float(unsigned long value)
{
  union {
    uint32_t u32;
    float f;
  } converter;

  converter.u32 = (uint32_t)value;
  return converter.f;
}

void UART_init_structures(void)
{
  pwm_config.max_subindex = 4;
  pwm_config.tbprd = 0xFF;
  pwm_config.cmpa = 0;
  pwm_config.cmpb = 0;
  pwm_config.hrpwm_enable = 1;

  adc_config.max_subindex = 4;
  adc_config.average_a = 0.0f;
  adc_config.variance_a = 0.0f;
  adc_config.average_b = 0.0f;
  adc_config.variance_b = 0.0f;

  dds_config.max_subindex = 6;
  dds_config.frequency = 50.0f;
  dds_config.phase_a = 0.0f;
  dds_config.phase_b = 0.0f;
  dds_config.amplitude_a = 0.0f;
  dds_config.amplitude_b = 0.0f;
  dds_config.enable = 0;

  dft_config.max_subindex = 6;
  dft_config.samples = 1000;
  dft_config.real_accum = 0.0f;
  dft_config.imag_accum = 0.0f;
  dft_config.enable = 0;
  dft_config.result_ready = 0;
  dft_config.filter_select = 0;   // 0=none, 1=IIR, 2=FIR

  // IIR biquad: identity (pass-through) coefficients
  iir_config.max_subindex = 5;
  iir_config.b0 = 1.0f;
  iir_config.b1 = 0.0f;
  iir_config.b2 = 0.0f;
  iir_config.a1 = 0.0f;
  iir_config.a2 = 0.0f;

  // FIR order 40: identity (pass-through) tap set
  {
    unsigned int i;
    fir_config.max_subindex = PDSTR_FIR_TAPS;
    fir_config.coeff[0] = 1.0f;
    for (i = 1U; i < PDSTR_FIR_TAPS; i++) {
      fir_config.coeff[i] = 0.0f;
    }
  }

  DDS_Init();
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
unsigned int UART_Command_2003(UART_Command *cmd) {

  switch (cmd->sub_index) {
  case 0x0:
  case 0x1:
  case 0x2:
  case 0x3:
  case 0x4:
  case 0x5:
  case 0x6:
    break;
  default:
    return UART_ERROR_SUBINDEX;
  }

  if (cmd->op_type == 'W') {
    switch (cmd->sub_index) {
    case 0x0:
      return UART_ERROR_ACTION;
    case 0x1: {
      float frequency = UART_u32_to_float(cmd->data);
      if ((frequency >= 0.0f) && (frequency <= 5000.0f)) {
        dds_config.frequency = frequency;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    }
    case 0x2: {
      float phase = UART_u32_to_float(cmd->data);
      if ((phase >= 0.0f) && (phase <= 360.0f)) {
        dds_config.phase_a = phase;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    }
    case 0x3: {
      float phase = UART_u32_to_float(cmd->data);
      if ((phase >= 0.0f) && (phase <= 360.0f)) {
        dds_config.phase_b = phase;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    }
    case 0x4: {
      float amplitude = UART_u32_to_float(cmd->data);
      if ((amplitude >= 0.0f) && (amplitude <= 1.0f)) {
        dds_config.amplitude_a = amplitude;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    }
    case 0x5: {
      float amplitude = UART_u32_to_float(cmd->data);
      if ((amplitude >= 0.0f) && (amplitude <= 1.0f)) {
        dds_config.amplitude_b = amplitude;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    }
    case 0x6:
      if (cmd->data == 0U) {
        DDS_Stop();
      } else if (cmd->data == 1U) {
        DDS_Start();
      } else {
        return UART_ERROR_DATA;
      }
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else if (cmd->op_type == 'R') {
    switch (cmd->sub_index) {
    case 0x0:
      cmd->data = dds_config.max_subindex;
      break;
    case 0x1:
      cmd->data = UART_float_to_u32(dds_config.frequency);
      break;
    case 0x2:
      cmd->data = UART_float_to_u32(dds_config.phase_a);
      break;
    case 0x3:
      cmd->data = UART_float_to_u32(dds_config.phase_b);
      break;
    case 0x4:
      cmd->data = UART_float_to_u32(dds_config.amplitude_a);
      break;
    case 0x5:
      cmd->data = UART_float_to_u32(dds_config.amplitude_b);
      break;
    case 0x6:
      cmd->data = dds_config.enable;
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else {
    return UART_ERROR_ACTION;
  }

  return UART_NO_ERROR;
}

// DFT Configuration
unsigned int UART_Command_2004(UART_Command *cmd) {

  switch (cmd->sub_index) {
  case 0x0:
  case 0x1:
  case 0x2:
  case 0x3:
  case 0x4:
  case 0x5:
  case 0x6:
    break;
  default:
    return UART_ERROR_SUBINDEX;
  }

  if (cmd->op_type == 'W') {
    switch (cmd->sub_index) {
    case 0x0:
      return UART_ERROR_ACTION;
    case 0x1: {
      unsigned long samples = cmd->data;
      if (samples > 0UL) {
        dft_config.samples = samples;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    }
    case 0x2:
    case 0x3:
      return UART_ERROR_ACTION;
    case 0x4:
      if (cmd->data == 0U) {
        dft_config.enable = 0U;
      } else if (cmd->data == 1U) {
        DFT_Start();
      } else {
        return UART_ERROR_DATA;
      }
      break;
    case 0x5:
      return UART_ERROR_ACTION;
    case 0x6:
      if (cmd->data <= 2U) {
        dft_config.filter_select = cmd->data;
      } else {
        return UART_ERROR_DATA;
      }
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else if (cmd->op_type == 'R') {
    switch (cmd->sub_index) {
    case 0x0:
      cmd->data = dft_config.max_subindex;
      break;
    case 0x1:
      cmd->data = dft_config.samples;
      break;
    case 0x2:
      cmd->data = UART_float_to_u32(dft_config.real_accum);
      break;
    case 0x3:
      cmd->data = UART_float_to_u32(dft_config.imag_accum);
      break;
    case 0x4:
      cmd->data = dft_config.enable;
      break;
    case 0x5:
      cmd->data = dft_config.result_ready;
      break;
    case 0x6:
      cmd->data = dft_config.filter_select;
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else {
    return UART_ERROR_ACTION;
  }

  return UART_NO_ERROR;
}

// IIR Filter Configuration (2nd-order biquad)
unsigned int UART_Command_2005(UART_Command *cmd) {

  switch (cmd->sub_index) {
  case 0x0:
  case 0x1:
  case 0x2:
  case 0x3:
  case 0x4:
  case 0x5:
    break;
  default:
    return UART_ERROR_SUBINDEX;
  }

  if (cmd->op_type == 'W') {
    switch (cmd->sub_index) {
    case 0x0:
      return UART_ERROR_ACTION;
    case 0x1:
      iir_config.b0 = UART_u32_to_float(cmd->data);
      break;
    case 0x2:
      iir_config.b1 = UART_u32_to_float(cmd->data);
      break;
    case 0x3:
      iir_config.b2 = UART_u32_to_float(cmd->data);
      break;
    case 0x4:
      iir_config.a1 = UART_u32_to_float(cmd->data);
      break;
    case 0x5:
      iir_config.a2 = UART_u32_to_float(cmd->data);
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else if (cmd->op_type == 'R') {
    switch (cmd->sub_index) {
    case 0x0:
      cmd->data = iir_config.max_subindex;
      break;
    case 0x1:
      cmd->data = UART_float_to_u32(iir_config.b0);
      break;
    case 0x2:
      cmd->data = UART_float_to_u32(iir_config.b1);
      break;
    case 0x3:
      cmd->data = UART_float_to_u32(iir_config.b2);
      break;
    case 0x4:
      cmd->data = UART_float_to_u32(iir_config.a1);
      break;
    case 0x5:
      cmd->data = UART_float_to_u32(iir_config.a2);
      break;
    default:
      return UART_ERROR_SUBINDEX;
    }
  } else {
    return UART_ERROR_ACTION;
  }

  return UART_NO_ERROR;
}

// FIR Filter Configuration (order 40, 41 taps)
unsigned int UART_Command_2006(UART_Command *cmd) {

  if (cmd->sub_index > PDSTR_FIR_TAPS) {
    return UART_ERROR_SUBINDEX;
  }

  if (cmd->op_type == 'W') {
    if (cmd->sub_index == 0x0) {
      return UART_ERROR_ACTION;
    }
    fir_config.coeff[cmd->sub_index - 1U] = UART_u32_to_float(cmd->data);
  } else if (cmd->op_type == 'R') {
    if (cmd->sub_index == 0x0) {
      cmd->data = fir_config.max_subindex;
    } else {
      cmd->data = UART_float_to_u32(fir_config.coeff[cmd->sub_index - 1U]);
    }
  } else {
    return UART_ERROR_ACTION;
  }

  return UART_NO_ERROR;
}
