#ifndef PDSTR_ADC_H
#define PDSTR_ADC_H

#include "board.h"
#include "driverlib.h"
#include "device.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define PDSTR_ADC_BUFFER_SIZE 256U
#define PDSTR_ADC_BUFFER_COUNT 2U

#ifndef ADC_DAC_BASE
#define ADC_DAC_BASE ADCA_BASE
#endif

#ifndef ADC_DAC_RESULT_BASE
#define ADC_DAC_RESULT_BASE ADCARESULT_BASE
#endif

#ifndef ADC_DAC_ADC_INT1
#define ADC_DAC_ADC_INT1 INT_ADCA1
#endif

typedef struct
{
    uint16_t samples;
    uint16_t buffer_index;
    uint32_t overrun_count;
} PDSTR_ADC_Stats;

void Adc_Start(void);
void Adc_Stop(void);
void Adc_ResetBuffers(void);
bool Adc_ProcessBackground(void);
uint32_t Adc_GetOverrunCount(void);

__attribute__((interrupt("INT"))) void PDSTR_ADC_ISR(void);

#ifdef __cplusplus
}
#endif

#endif
