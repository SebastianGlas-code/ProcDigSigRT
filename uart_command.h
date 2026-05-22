#ifndef UART_COMMAND_H
#define UART_COMMAND_H

#include "driverlib.h"
#include "board.h"

//
// Error codes
//
#define UART_NO_ERROR 0x0000u
#define UART_ERROR_INDEX 0x1000u
#define UART_ERROR_SUBINDEX 0x1001u
#define UART_ERROR_ACTION 0x1002u
#define UART_ERROR_DATA 0x1003u

#define UART_COMMAND_BUFFER_SIZE 30

typedef struct {
    unsigned int index;
    unsigned int sub_index;
    char op_type;
    unsigned long data;
    unsigned int error;
} UART_Command;

extern void UART_Command_Init(void);
extern void UART_Command_Background();
extern void UART_Command_Send(const char* str);
extern bool UART_Command_IsCommandAvailable(void);
extern bool UART_Command_GetCommand(UART_Command* cmd);
extern unsigned int UART_Command_Process(UART_Command* cmd);


#endif