#ifndef UART_TYPES_H
#define UART_TYPES_H

typedef struct
{
    unsigned long max_subindex;
    unsigned long tbprd;
    unsigned long cmpa;
    unsigned long cmpb;
    unsigned long hrpwm_enable;
} pwm_config_t;

typedef struct
{
    unsigned long max_subindex;
    float average_a;
    float variance_a;
    float average_b;
    float variance_b;

} adc_config_t;

typedef struct
{
    unsigned long max_subindex;
    float frequency;
    float phase_a;
    float phase_b;
    float amplitude_a;
    float amplitude_b;
    unsigned long enable;

} dds_config_t;

typedef struct
{
    unsigned long max_subindex;
    unsigned long samples;
    float real_accum;
    float imag_accum;
    unsigned long enable;
    unsigned long result_ready;
    unsigned long filter_select;   /* 0=none, 1=IIR, 2=FIR */
} dft_config_t;

typedef struct
{
    unsigned long max_subindex;
    float b0;
    float b1;
    float b2;
    float a1;
    float a2;
} iir_config_t;

typedef struct
{
    unsigned long max_subindex;
    float coeff[41];
} fir_config_t;
#endif
