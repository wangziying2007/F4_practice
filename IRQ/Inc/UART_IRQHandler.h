#ifndef UART_IRQHandler_H
#define UART_IRQHandler_H

#include "main.h"
#include "usart.h"

void UART_Start_Recieve(void);
extern volatile uint8_t Beep_Trigger;



#endif 