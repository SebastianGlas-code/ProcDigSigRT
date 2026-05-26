#ifndef PDSTR_DDS_H
#define PDSTR_DDS_H

#include "board.h"
#include "driverlib.h"
#include "device.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define PDSTR_DDS_TABLE_SIZE 512U
#define PDSTR_DDS_SAMPLE_RATE_HZ 10000.0f
#define PDSTR_DDS_Q30_SCALE 1073741824.0f

void DDS_Init(void);
void DDS_Start(void);
void DDS_Stop(void);
void DDS_Process(void);
void DDS_ResetPhase(void);

#ifdef __cplusplus
}
#endif

#endif
