#ifndef UART_COMMAND_H
#define UART_COMMAND_H

#include "driverlib.h"
#include "board.h"

#define UART_COMMAND_BUFFER_SIZE 30

typedef struct {
    unsigned int index;
    unsigned int sub_index;
    char op_type;
    unsigned long data;
    unsigned int error;
} UART_Command;

void UART_Command_Init(void);
void UART_Command_Send(const char* str);
bool UART_Command_IsCommandAvailable(void);
bool UART_Command_GetCommand(UART_Command* cmd);
unsigned int UART_Command_Process(UART_Command* cmd);


#endif