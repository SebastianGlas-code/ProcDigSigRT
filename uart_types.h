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

#endif