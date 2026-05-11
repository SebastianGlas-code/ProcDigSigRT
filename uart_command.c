#include "uart_command.h"
#include <string.h>
#include <stdio.h>

volatile char rxBuffer[UART_COMMAND_BUFFER_SIZE];
volatile uint16_t rxIndex = 0;
volatile bool commandAvailable = false;
volatile UART_Command currentCommand;

void UART_Command_Init(void) {
    rxIndex = 0;
    commandAvailable = false;
}

void UART_Command_Send(const char* str) {
    UART_writeCharArray(UART_LINK_BASE, (uint8_t*)str, strlen(str));
}

bool UART_Command_IsCommandAvailable(void) {
    return commandAvailable;
}

bool UART_Command_GetCommand(UART_Command* cmd) {
    if (commandAvailable) {
        *cmd = currentCommand;
        commandAvailable = false;
        return true;
    }
    return false;
}

//
// UART Receive FIFO ISR
//
__attribute__((interrupt("INT")))
void UART_Command_ISR(void){

    uint32_t ui32Status;
    char c;

    //
    // Get the interrupt status.
    //
    ui32Status = UART_getInterruptStatus(UART_LINK_BASE, UART_RAW_INT);

    //
    // Clear the asserted interrupts.
    //
    UART_clearInterruptStatus(UART_LINK_BASE, ui32Status);

    //
    // Loop while there are characters in the receive FIFO.
    //
    while(UART_isDataAvailable(UART_LINK_BASE)){
        int32_t data = UART_readCharNonBlocking(UART_LINK_BASE);
        if (data != -1) {
            char c = (char)data;
            if (c == '{') {
                rxIndex = 0;
            }
            if (rxIndex < UART_COMMAND_BUFFER_SIZE - 1) {
                rxBuffer[rxIndex] = c;
                rxIndex ++;
                if (c == '}') {
                    rxBuffer[rxIndex] = '\0';
                    // parse
                    if (sscanf((char *)rxBuffer, "{%4[^,],%2[^,],%1[^,],%8[^,],%4[^}]", currentCommand.xxxx, currentCommand.yy, currentCommand.R, currentCommand.dddddddd, currentCommand.eeee) == 5) {
                        commandAvailable = true;
                    }
                    rxIndex = 0;
                }
            } else {
                // buffer overflow, reset
                rxIndex = 0;
            }
        }
    }

    // Clear UART global interrupt flag
    UART_clearGlobalInterruptFlag(UART_LINK_BASE);

}

//
// End of File
//
