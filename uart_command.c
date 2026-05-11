#include "uart_command.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

volatile char rxBuffer[UART_COMMAND_BUFFER_SIZE];
volatile uint16_t rxIndex = 0;
volatile bool commandAvailable = false;
volatile UART_Command currentCommand;

// Forward declarations of command handler functions
unsigned int UART_Command_Handler_Index0(UART_Command* cmd);
unsigned int UART_Command_Handler_Index1(UART_Command* cmd);
unsigned int UART_Command_Handler_Index2(UART_Command* cmd);
unsigned int UART_Command_Handler_Index3(UART_Command* cmd);
unsigned int UART_Command_Handler_Index4(UART_Command* cmd);
unsigned int UART_Command_Handler_Index5(UART_Command* cmd);
unsigned int UART_Command_Handler_Index6(UART_Command* cmd);
unsigned int UART_Command_Handler_Index7(UART_Command* cmd);
unsigned int UART_Command_Handler_Index8(UART_Command* cmd);
unsigned int UART_Command_Handler_Index9(UART_Command* cmd);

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

// Command processing function with switch statement for each index
unsigned int UART_Command_Process(UART_Command* cmd) {
    if (cmd == NULL) {
        return 0x1000;
    }

    switch (cmd->index) {
        case 0:
            return UART_Command_Handler_Index0(cmd);
        case 1:
            return UART_Command_Handler_Index1(cmd);
        case 2:
            return UART_Command_Handler_Index2(cmd);
        case 3:
            return UART_Command_Handler_Index3(cmd);
        case 4:
            return UART_Command_Handler_Index4(cmd);
        case 5:
            return UART_Command_Handler_Index5(cmd);
        case 6:
            return UART_Command_Handler_Index6(cmd);
        case 7:
            return UART_Command_Handler_Index7(cmd);
        case 8:
            return UART_Command_Handler_Index8(cmd);
        case 9:
            return UART_Command_Handler_Index9(cmd);
        default:
            return 0x1000;
    }
}

// Command handler functions (empty implementations for now)
unsigned int UART_Command_Handler_Index0(UART_Command* cmd) {
    // TODO: Implement handler for index 0
    return 0x0100;
}

unsigned int UART_Command_Handler_Index1(UART_Command* cmd) {
    // TODO: Implement handler for index 1
    return 0x1000;
}

unsigned int UART_Command_Handler_Index2(UART_Command* cmd) {
    // TODO: Implement handler for index 2
    return 0x1000;
}

unsigned int UART_Command_Handler_Index3(UART_Command* cmd) {
    // TODO: Implement handler for index 3
    return 0x1000;
}

unsigned int UART_Command_Handler_Index4(UART_Command* cmd) {
    // TODO: Implement handler for index 4
    return 0x1000;
}

unsigned int UART_Command_Handler_Index5(UART_Command* cmd) {
    // TODO: Implement handler for index 5
    return 0x1000;
}

unsigned int UART_Command_Handler_Index6(UART_Command* cmd) {
    // TODO: Implement handler for index 6
    return 0x1000;
}

unsigned int UART_Command_Handler_Index7(UART_Command* cmd) {
    // TODO: Implement handler for index 7
    return 0x1000;
}

unsigned int UART_Command_Handler_Index8(UART_Command* cmd) {
    // TODO: Implement handler for index 8
    return 0x1000;
}

unsigned int UART_Command_Handler_Index9(UART_Command* cmd) {
    // TODO: Implement handler for index 9
    return 0x1000;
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
                    
                    // Parse the command: {xxxx,yy,R,dddddddd,eeee}
                    char index_str[5] = {0};
                    char sub_index_str[3] = {0};
                    char op_type[2] = {0};
                    char data_str[9] = {0};
                    char reserved_str[5] = {0};
                    
                    if (sscanf((char *)rxBuffer, "{%4[^,],%2[^,],%1[^,],%8[^,],%4[^}]}", 
                               index_str, sub_index_str, op_type, data_str, reserved_str) == 5) {
                        
                        // Convert hex strings to unsigned integers and store in structure
                        currentCommand.index = strtoul(index_str, NULL, 16);
                        currentCommand.sub_index = strtoul(sub_index_str, NULL, 16);
                        currentCommand.op_type = op_type[0];
                        currentCommand.data = strtoul(data_str, NULL, 16);
                        currentCommand.error = strtoul(reserved_str, NULL, 16);
                        
                        // Mark command as available for main loop processing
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
