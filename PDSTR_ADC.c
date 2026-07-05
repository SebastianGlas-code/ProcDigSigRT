#include "PDSTR_ADC.h"
#include "PDSTR_DDS.h"
#include "PDSTR_DFT.h"
#include "PDSTR_FILTER.h"
#include "uart_functions.h"

#define ADC_NORMALIZE_SCALE (1.0f / 65535.0f)

static float dftInputBuffer[PDSTR_ADC_BUFFER_SIZE];

volatile float adcSocABuffer[PDSTR_ADC_BUFFER_COUNT][PDSTR_ADC_BUFFER_SIZE];
volatile float adcSocBBuffer[PDSTR_ADC_BUFFER_COUNT][PDSTR_ADC_BUFFER_SIZE];
static volatile bool adcBufferReady[PDSTR_ADC_BUFFER_COUNT] = {false, false};
static volatile uint16_t adcWriteIndex = 0U;
static volatile uint16_t adcWriteBuffer = 0U;
static volatile uint32_t adcOverrunCount = 0U;

static volatile PDSTR_ADC_Stats adc_stats;

static uint16_t Adc_GetReadyBuffer(void)
{
    uint16_t buffer;

    for(buffer = 0U; buffer < PDSTR_ADC_BUFFER_COUNT; buffer++)
    {
        if(adcBufferReady[buffer])
        {
            return buffer;
        }
    }

    return PDSTR_ADC_BUFFER_COUNT;
}

void Adc_Start(void)
{
    uint16_t buffer;

    adcWriteIndex = 0U;
    adcWriteBuffer = 0U;
    adcOverrunCount = 0U;

    for(buffer = 0U; buffer < PDSTR_ADC_BUFFER_COUNT; buffer++)
    {
        adcBufferReady[buffer] = false;
    }

    ADC_clearInterruptStatus(ADC_DAC_BASE, ADC_INT_NUMBER1);
    ADC_clearInterruptOverflowStatus(ADC_DAC_BASE, ADC_INT_NUMBER1);

    Interrupt_register(ADC_DAC_ADC_INT1, &PDSTR_ADC_ISR);
    Interrupt_enable(ADC_DAC_ADC_INT1);
    EPWM_enableADCTrigger(PWM_ADC_BASE, EPWM_SOC_A);
}

void Adc_Stop(void)
{
    EPWM_disableADCTrigger(PWM_ADC_BASE, EPWM_SOC_A);
    Interrupt_disable(ADC_DAC_ADC_INT1);
}

void Adc_ResetBuffers(void)
{
    uint16_t buffer;

    adcWriteIndex = 0U;
    adcWriteBuffer = 0U;

    for(buffer = 0U; buffer < PDSTR_ADC_BUFFER_COUNT; buffer++)
    {
        adcBufferReady[buffer] = false;
    }
}

bool Adc_ProcessBackground(void)
{
    uint16_t buffer = Adc_GetReadyBuffer();
    float sumA = 0.0f;
    float sumB = 0.0f;
    float varianceA = 0.0f;
    float varianceB = 0.0f;
    uint16_t i;

    if((buffer >= PDSTR_ADC_BUFFER_COUNT))
    {
        return false;
    }

    for(i = 0U; i < PDSTR_ADC_BUFFER_SIZE; i++)
    {
        sumA += adcSocABuffer[buffer][i];
        sumB += adcSocBBuffer[buffer][i];
    }

    adc_config.average_a = sumA / (float)PDSTR_ADC_BUFFER_SIZE;
    adc_config.average_b = sumB / (float)PDSTR_ADC_BUFFER_SIZE;

    for(i = 0U; i < PDSTR_ADC_BUFFER_SIZE; i++)
    {
        float diffA = adcSocABuffer[buffer][i] - adc_config.average_a;
        float diffB = adcSocBBuffer[buffer][i] - adc_config.average_b;

        varianceA += diffA * diffA;
        varianceB += diffB * diffB;
    }

    adc_config.variance_a = varianceA / (float)PDSTR_ADC_BUFFER_SIZE;
    adc_config.variance_b = varianceB / (float)PDSTR_ADC_BUFFER_SIZE;
    adc_stats.samples = PDSTR_ADC_BUFFER_SIZE;
    adc_stats.buffer_index = buffer;
    adc_stats.overrun_count = adcOverrunCount;

    /* Filter channel A continuously so the FIR/IIR stay settled at the
       current steady state; only the DFT accumulation is gated by enable. */
    Filter_ProcessBuffer(adcSocABuffer[buffer], dftInputBuffer, PDSTR_ADC_BUFFER_SIZE);

    if(dft_config.enable)
    {
        DFT_ProcessBuffer(dftInputBuffer);
    }

    adcBufferReady[buffer] = false;

    return true;
}

uint32_t Adc_GetOverrunCount(void)
{
    return adcOverrunCount;
}

__attribute__((interrupt("INT")))
void PDSTR_ADC_ISR(void)
{
    DDS_Process();

    if(!adcBufferReady[adcWriteBuffer])
    {
        adcSocABuffer[adcWriteBuffer][adcWriteIndex] =
            (float)ADC_readResult(ADC_DAC_RESULT_BASE, ADC_SOC_NUMBER0) *
            ADC_NORMALIZE_SCALE;
        adcSocBBuffer[adcWriteBuffer][adcWriteIndex] =
            (float)ADC_readResult(ADC_DAC_RESULT_BASE, ADC_SOC_NUMBER1) *
            ADC_NORMALIZE_SCALE;

        adcWriteIndex++;
        if(adcWriteIndex >= PDSTR_ADC_BUFFER_SIZE)
        {
            uint16_t nextBuffer = adcWriteBuffer ^ 1U;

            adcBufferReady[adcWriteBuffer] = true;
            adcWriteIndex = 0U;

            if(!adcBufferReady[nextBuffer])
            {
                adcWriteBuffer = nextBuffer;
            }
            else
            {
                adcOverrunCount++;
            }
        }
    }
    else
    {
        adcOverrunCount++;
    }

    ADC_clearInterruptStatus(ADC_DAC_BASE, ADC_INT_NUMBER1);

    if(ADC_getInterruptOverflowStatus(ADC_DAC_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(ADC_DAC_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(ADC_DAC_BASE, ADC_INT_NUMBER1);
    }
}
