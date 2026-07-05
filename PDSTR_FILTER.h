#ifndef PDSTR_FILTER_H
#define PDSTR_FILTER_H

#include "board.h"
#include "driverlib.h"
#include "device.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define PDSTR_FIR_TAPS 41U

void Filter_Reset(void);
void Filter_ProcessBuffer(volatile float *input, float *output, uint16_t count);

#ifdef __cplusplus
}
#endif

#endif
