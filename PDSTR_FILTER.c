#include "PDSTR_FILTER.h"
#include "PDSTR_ADC.h"
#include "uart_functions.h"

/* FIR delay line: firHistory[firPos] holds the most recent sample x[n],
   older samples wrap backwards through the ring. */
static float firHistory[PDSTR_FIR_TAPS];
static uint16_t firPos = 0U;

/* IIR (Direct Form I) state: input and output history. */
static float iirX1 = 0.0f;
static float iirX2 = 0.0f;
static float iirY1 = 0.0f;
static float iirY2 = 0.0f;

void Filter_Reset(void)
{
    uint16_t i;

    for(i = 0U; i < PDSTR_FIR_TAPS; i++)
    {
        firHistory[i] = 0.0f;
    }

    firPos = 0U;
    iirX1 = 0.0f;
    iirX2 = 0.0f;
    iirY1 = 0.0f;
    iirY2 = 0.0f;
}

static float Fir_ProcessSample(float x)
{
    uint16_t k;
    uint16_t idx;
    float acc = 0.0f;

    /* Store newest sample, then convolve backwards through the ring:
       coeff[0] multiplies x[n], coeff[k] multiplies x[n-k]. */
    firHistory[firPos] = x;
    idx = firPos;

    for(k = 0U; k < PDSTR_FIR_TAPS; k++)
    {
        acc += fir_config.coeff[k] * firHistory[idx];
        idx = (idx == 0U) ? (PDSTR_FIR_TAPS - 1U) : (idx - 1U);
    }

    firPos = (firPos + 1U) % PDSTR_FIR_TAPS;

    return acc;
}

static float Iir_ProcessSample(float x)
{
    float y;

    y = (iir_config.b0 * x) +
        (iir_config.b1 * iirX1) +
        (iir_config.b2 * iirX2) -
        (iir_config.a1 * iirY1) -
        (iir_config.a2 * iirY2);

    iirX2 = iirX1;
    iirX1 = x;
    iirY2 = iirY1;
    iirY1 = y;

    return y;
}

void Filter_ProcessBuffer(volatile float *input, float *output, uint16_t count)
{
    uint16_t i;

    for(i = 0U; i < count; i++)
    {
        float sample = input[i];

        //
        sample = Fir_ProcessSample(sample);
        sample = Iir_ProcessSample(sample);

        output[i] = sample;
    }
}
     