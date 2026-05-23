#include "PDSTR_EPWM.h"

#include "math.h"
#include "uart_functions.h"

int MEP_ScaleFactor; // Global variable used by the SFO library
                     // Result can be used for all HRPWM channels
                     // This variable is also copied to HRMSTEP
                     // register by SFO() function.

volatile uint32_t ePWM[] =
    {0, PWM_DAC_BASE};
extern volatile uint32_t gHrpwmCal_base;

static uint16_t epwmSfoStatus = SFO_INCOMPLETE;

static void Epwm_CalibrateSFO(void)
{
    gHrpwmCal_base = HRPWMCAL1_BASE;

    while(epwmSfoStatus == SFO_INCOMPLETE)
    {
        epwmSfoStatus = SFO();
    }
}

void Epwm_Start(void)
{
    Epwm_CalibrateSFO();
    HRPWM_setTimeBaseCounterMode(PWM_DAC_BASE, EPWM_COUNTER_MODE_UP);
    Epwm_DAC_set_period(pwm_config.tbprd);
    Epwm_DAC_set_compare(pwm_config.cmpa, HRPWM_COUNTER_COMPARE_A);
    Epwm_DAC_set_compare(pwm_config.cmpb, HRPWM_COUNTER_COMPARE_B);
}

void Epwm_Stop(void)
{
    HRPWM_setTimeBaseCounterMode(PWM_DAC_BASE, EPWM_COUNTER_MODE_STOP_FREEZE);
}



void Epwm_DAC_set_compare(uint32_t cmp, HRPWM_CounterCompareModule cmp_module)
{
    HRPWM_setCounterCompareValue(PWM_DAC_BASE, cmp_module, cmp);
}

//
// Write CMP
// cmp: value between -1.0 and 1.0
//
void Epwm_DAC_set_compare_norm(float cmp, HRPWM_CounterCompareModule cmp_module)
{
    cmp = fminf(cmp, 1.0f);
    cmp = fmaxf(cmp, -1.0f);

    float period = (float) HRPWM_getTimeBasePeriod(PWM_DAC_BASE);
    uint32_t comp_value = (uint32_t) ((cmp + 1.0f) * 0.5f * period);
    HRPWM_setCounterCompareValue(PWM_DAC_BASE, cmp_module, comp_value);
}

void Epwm_DAC_set_period(uint32_t period)
{
    HRPWM_setTimeBasePeriod(PWM_DAC_BASE, (period << 8));
}

void Epwm_DAC_set_HRPWM()
{
    HRPWM_setMEPEdgeSelect(PWM_DAC_BASE, HRPWM_CHANNEL_A, HRPWM_MEP_CTRL_FALLING_EDGE);
    HRPWM_setMEPEdgeSelect(PWM_DAC_BASE, HRPWM_CHANNEL_B, HRPWM_MEP_CTRL_FALLING_EDGE);
}
void Epwm_DAC_clear_HRPWM()
{
    HRPWM_setMEPEdgeSelect(PWM_DAC_BASE, HRPWM_CHANNEL_A, HRPWM_MEP_CTRL_DISABLE);
    HRPWM_setMEPEdgeSelect(PWM_DAC_BASE, HRPWM_CHANNEL_B, HRPWM_MEP_CTRL_DISABLE);
}
