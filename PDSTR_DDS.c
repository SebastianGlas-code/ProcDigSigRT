#include "PDSTR_DDS.h"
#include "PDSTR_EPWM.h"
#include "PDSTR_FILTER.h"
#include "uart_functions.h"
#include <math.h>

#define DDS_TWO_PI 6.2831853071795864769f

static int32_t ddsSineTable[PDSTR_DDS_TABLE_SIZE];
static uint32_t ddsPhaseAccumulator = 0U;
static bool ddsTableReady = false;
float output_A = 0.0f;
float output_B = 0.0f;

static float DDS_clamp(float value, float minValue, float maxValue)
{
    if(value < minValue)
    {
        return minValue;
    }
    if(value > maxValue)
    {
        return maxValue;
    }

    return value;
}

static uint32_t DDS_degrees_to_phase(float phaseDegrees)
{
    phaseDegrees = DDS_clamp(phaseDegrees, 0.0f, 360.0f);
    return (uint32_t)((phaseDegrees / 360.0f) * DDS_PHASE_SCALE);
}

float DDS_lookup(uint32_t phase)
{
    uint32_t index = phase >> 23;
    return (float)ddsSineTable[index] / PDSTR_DDS_Q30_SCALE;
}

void DDS_Init(void)
{
    uint16_t i;

    for(i = 0U; i < PDSTR_DDS_TABLE_SIZE; i++)
    {
        float angle = (DDS_TWO_PI * (float)i) / (float)PDSTR_DDS_TABLE_SIZE;
        ddsSineTable[i] = (int32_t)(sinf(angle) * PDSTR_DDS_Q30_SCALE);
    }

    ddsPhaseAccumulator = 0U;
    ddsTableReady = true;
}

void DDS_Start(void)
{
    if(!ddsTableReady)
    {
        DDS_Init();
    }

    dds_config.enable = 1U;
}

void DDS_Stop(void)
{
    dds_config.enable = 0U;
}

void DDS_ResetPhase(void)
{
    ddsPhaseAccumulator = 0U;
}

uint32_t DDS_GetPhase(void)
{
    return ddsPhaseAccumulator;
}

void DDS_Process(void)
{
    float frequency;
    uint32_t phaseStep;
    float amplitudeA;
    float amplitudeB;
    float outputA;
    float outputB;

    if(!dds_config.enable)
    {
        return;
    }

    if(!ddsTableReady)
    {
        DDS_Init();
    }

    frequency = DDS_clamp(dds_config.frequency, 0.0f, PDSTR_DDS_SAMPLE_RATE_HZ * 0.5f);
    phaseStep = (uint32_t)((frequency / PDSTR_DDS_SAMPLE_RATE_HZ) * DDS_PHASE_SCALE);
    ddsPhaseAccumulator += phaseStep;

    amplitudeA = DDS_clamp(dds_config.amplitude_a, 0.0f, 1.0f);
    amplitudeB = DDS_clamp(dds_config.amplitude_b, 0.0f, 1.0f);

    outputA = 0.5f + (0.5f * amplitudeA *
                      DDS_lookup(ddsPhaseAccumulator +
                                 DDS_degrees_to_phase(dds_config.phase_a)));
    outputB = 0.5f + (0.5f * amplitudeB *
                      DDS_lookup(ddsPhaseAccumulator +
                                 DDS_degrees_to_phase(dds_config.phase_b)));

    /* Apply the selected filter (IIR/FIR/none) to each DDS output sample,
       with independent per-channel state, before driving the PWM DAC. */
    outputA = Filter_ProcessSampleA(outputA);
    outputB = Filter_ProcessSampleB(outputB);

    Epwm_DAC_set_compare_norm(outputA, HRPWM_COUNTER_COMPARE_A);
    Epwm_DAC_set_compare_norm(outputB, HRPWM_COUNTER_COMPARE_B);

    output_A = outputA;
    output_B = outputB;
}
