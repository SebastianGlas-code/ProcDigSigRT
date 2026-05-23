#ifndef PDSTR_EPWM_H
#define PDSTR_EPWM_H

#include "board.h"
#include "driverlib.h"
#include "device.h"
#include "sfo_v8.h"

#ifdef __cplusplus
extern "C"
{
#endif

extern int MEP_ScaleFactor;
extern volatile uint32_t ePWM[];
extern volatile uint32_t gHrpwmCal_base;

extern void Epwm_Start(void);
extern void Epwm_Stop(void);
extern void Epwm_DAC_set_compare(uint32_t cmp, HRPWM_CounterCompareModule cmp_module);
extern void Epwm_DAC_set_compare_norm(float cmp, HRPWM_CounterCompareModule cmp_module);
extern void Epwm_DAC_set_period(uint32_t period);
extern void Epwm_DAC_set_HRPWM();
extern void Epwm_DAC_clear_HRPWM();


#ifdef __cplusplus
}
#endif

#endif
