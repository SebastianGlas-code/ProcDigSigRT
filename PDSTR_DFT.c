#include "PDSTR_DFT.h"
#include "PDSTR_DDS.h"
#include "PDSTR_ADC.h"
#include "uart_functions.h"

static uint32_t dft_phase_accum = 0U;
static uint32_t dft_sample_count = 0U;

void DFT_Start(void)
{
    /* Seed the correlation phase with the current DDS phase so the
       reference sine/cosine are aligned with the generated signal. */
    dft_phase_accum = DDS_GetPhase();
    dft_sample_count = 0U;
    dft_config.real_accum = 0.0f;
    dft_config.imag_accum = 0.0f;
    dft_config.result_ready = 0U;

    /* Restart ADC capture so samples are collected from this moment on,
       keeping the buffer data aligned with the seeded reference phase.
       The FIR/IIR filter is intentionally NOT reset here: it runs
       continuously so it is already settled at the signal's steady state
       when the correlation window opens. Resetting it would inject the
       filter's turn-on transient (a step response to the ~0.5 DC offset of
       the unipolar ADC signal) into the DFT window and corrupt the result. */
    Adc_ResetBuffers();

    dft_config.enable = 1U;
}

void DFT_ProcessBuffer(volatile float *buffer)
{
    uint32_t phaseStep;
    uint32_t samplesToProcess;
    uint32_t i;

    if(dft_config.enable == 0U)
    {
        return;
    }

    /* Phase increment per sample for the target frequency:
       phase_step = (f / Fs) * 2^32  (same Q32 representation as DDS) */
    phaseStep = (uint32_t)((dds_config.frequency / PDSTR_DDS_SAMPLE_RATE_HZ) * DDS_PHASE_SCALE);

    /* Process only as many samples as needed to reach dft_config.samples */
    samplesToProcess = PDSTR_ADC_BUFFER_SIZE;
    if((dft_sample_count + samplesToProcess) > dft_config.samples)
    {
        samplesToProcess = dft_config.samples - dft_sample_count;
    }

    for(i = 0U; i < samplesToProcess; i++)
    {
        float sample = buffer[i];

        /* DDS_lookup returns sin; adding 0x40000000 shifts by pi/2 giving cos */
        float sinVal = DDS_lookup(dft_phase_accum);
        float cosVal = DDS_lookup(dft_phase_accum + 0x40000000U);

        dft_config.real_accum += sample * cosVal;
        dft_config.imag_accum += sample * sinVal;

        dft_phase_accum += phaseStep;
    }

    dft_sample_count += samplesToProcess;

    if(dft_sample_count >= dft_config.samples)
    {
        dft_config.enable = 0U;
        dft_config.result_ready = 1U;
        dft_phase_accum = 0U;
        dft_sample_count = 0U;
    }
}
