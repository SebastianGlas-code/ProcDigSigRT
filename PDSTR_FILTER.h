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
float Filter_ProcessSampleA(float x);
float Filter_ProcessSampleB(float x);

#ifdef __cplusplus
}
#endif

#endif
