#include "PDSTR_FILTER.h"
#include "uart_functions.h"

/* Per-channel filter state. Each DDS output channel (A and B) needs its own
   FIR delay line and IIR history so the two signals do not corrupt each
   other through shared state. */
typedef struct
{
    float firHistory[PDSTR_FIR_TAPS];  /* ring buffer; newest at firPos */
    uint16_t firPos;
    float iirX1;
    float iirX2;
    float iirY1;
    float iirY2;
} FilterState;

static FilterState filterA;
static FilterState filterB;

static void FilterState_Reset(FilterState *st)
{
    uint16_t i;

    for(i = 0U; i < PDSTR_FIR_TAPS; i++)
    {
        st->firHistory[i] = 0.0f;
    }

    st->firPos = 0U;
    st->iirX1 = 0.0f;
    st->iirX2 = 0.0f;
    st->iirY1 = 0.0f;
    st->iirY2 = 0.0f;
}

void Filter_Reset(void)
{
    FilterState_Reset(&filterA);
    FilterState_Reset(&filterB);
}

static float Fir_ProcessSample(FilterState *st, float x)
{
    uint16_t k;
    uint16_t idx;
    float acc = 0.0f;

    /* Store newest sample, then convolve backwards through the ring:
       coeff[0] multiplies x[n], coeff[k] multiplies x[n-k]. */
    st->firHistory[st->firPos] = x;
    idx = st->firPos;

    for(k = 0U; k < PDSTR_FIR_TAPS; k++)
    {
        acc += fir_config.coeff[k] * st->firHistory[idx];
        idx = (idx == 0U) ? (PDSTR_FIR_TAPS - 1U) : (idx - 1U);
    }

    st->firPos = (st->firPos + 1U) % PDSTR_FIR_TAPS;

    return acc;
}

static float Iir_ProcessSample(FilterState *st, float x)
{
    float y;

    y = (iir_config.b0 * x) +
        (iir_config.b1 * st->iirX1) +
        (iir_config.b2 * st->iirX2) -
        (iir_config.a1 * st->iirY1) -
        (iir_config.a2 * st->iirY2);

    st->iirX2 = st->iirX1;
    st->iirX1 = x;
    st->iirY2 = st->iirY1;
    st->iirY1 = y;

    return y;
}

static float Filter_Apply(FilterState *st, float x)
{
    /* Advance both filters every sample so the selected one is always
       settled (keeps switching between filters seamless), then pick the
       output according to dft_config.filter_select. */
    float firOut = Fir_ProcessSample(st, x);
    float iirOut = Iir_ProcessSample(st, x);

    switch(dft_config.filter_select)
    {
    case 1U:   /* IIR */
        return iirOut;
    case 2U:   /* FIR */
        return firOut;
    default:   /* 0 = no filter (pass-through) */
        return x;
    }
}

float Filter_ProcessSampleA(float x)
{
    return Filter_Apply(&filterA, x);
}

float Filter_ProcessSampleB(float x)
{
    return Filter_Apply(&filterB, x);
}
