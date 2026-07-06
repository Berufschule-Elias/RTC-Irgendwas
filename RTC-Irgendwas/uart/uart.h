/*
 * uart.h
 *
 * Created: 28.05.2026 13:32:52
 *  Author: eliaslamprecht
 */ 


#ifndef UART_H_
#define UART_H_

void UartConfig(uint32_t bauDrat);
void UartNewLine();
void UartMultiNewLine(uint8_t amount);

void UartWriteByte(uint8_t data);
void UartWriteString(uint8_t* string);

void UartWriteInt(int32_t int32);
void UartWriteDouble(double number, uint8_t precision);

uint8_t UartReadByte();
uint8_t	UartReadStringLength(uint8_t* dataArray, uint8_t maxSize);	// Returns the amount of input chars.		

#endif /* UART_H_ */