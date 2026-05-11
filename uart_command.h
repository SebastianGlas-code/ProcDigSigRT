#ifndef UART_COMMAND_H
#define UART_COMMAND_H

#include "driverlib.h"
#include "board.h"

#define UART_COMMAND_BUFFER_SIZE 30

typedef struct {
    char xxxx[5];
    char yy[3];
    char R[2];
    char dddddddd[9];
    char eeee[5];
} UART_Command;

void UART_Command_Init(void);
void UART_Command_Send(const char* str);
bool UART_Command_IsCommandAvailable(void);
bool UART_Command_GetCommand(UART_Command* cmd);


#endif