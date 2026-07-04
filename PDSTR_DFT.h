#ifndef PDSTR_DFT_H
#define PDSTR_DFT_H

#include "board.h"
#include "driverlib.h"
#include "device.h"

#ifdef __cplusplus
extern "C"
{
#endif

void DFT_Start(void);
void DFT_ProcessBuffer(volatile float *buffer);

#ifdef __cplusplus
}
#endif

#endif
