/*
 * uart.c
 *
 * Created: 28.05.2026 13:35:23
 *  Author: eliaslamprecht
 */ 

#include <avr/io.h>
#include "uart.h"
#include "../general.h"

void UartConfig(uint32_t baud)
{
	UBRR0 = F_CPU/16/baud - 1;					// calculate of the division operator for the baudrat
	UCSR0B |= (1 << RXEN0) | (1 << TXEN0);		// active Send and Receive.
	UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);	// DataFrame 8 Data bits (1 Stoppbit)
}

void UartWriteByte(uint8_t data)
{
	while (!(UCSR0A & (1 << UDRE0))) { } // wait while the previous write is done
	UDR0 = data;						// send the byte
}

uint8_t UartReadByte()
{
	uint8_t byte = 0;					// create a 8Bit variable to store the received byte
	while( !(UCSR0A & (1 << RXC0)));	// wait until a byte is received successfully
	byte = UDR0;						// read the received byte (same register as sending).
	return byte;
}

void UartWriteString(uint8_t* string)
{
	while(*string)				// run until pointer stops pointing to values (array items -> 0)
	{
		if(*string == '\n' || *string == '\r')
		{
			break;
		}
		UartWriteByte(*string); // write current array value.
		string++;				// increase pointer to next array item.
	}
}

// Gives back how long the string actually is (actual size or if too long max).
uint8_t UartReadStringLength(uint8_t* dataArray, uint8_t maxSize)
{
	for(uint8_t i = 1; i < maxSize; i++)
	{
		if (dataArray[i] == '\r' || dataArray[i] == '\n')
		{
			return i;
		}
	}
	return maxSize;
}

void UartWriteInt(int32_t number)
{
	if (number == 0)
	{
		UartWriteByte('0');
		return;
	}

	uint8_t index = 0;
	uint8_t numberArray[11];

	if (number < 0)
	{
		UartWriteByte('-');
		number = -number;
	}

	while (number != 0)
	{
		numberArray[index++] = number % 10;
		number /= 10;
	}

	for (int8_t i = index; i > 0; i--)
	{
		UartWriteByte(numberArray[i - 1] + '0');
	}
}

void UartWriteDouble(double number, uint8_t precision)
{
	// Write value before comma
	int32_t IntegerPart = (int32_t)number;
	UartWriteInt(IntegerPart);
	
	UartWriteByte(',');
	
	number = number - IntegerPart;
	
	int32_t commaPart = number;
	
	// Multiply to get remove comma until the precision is reached and cast to int32 to remove the now useless commas.
	for (int8_t i = precision; i > 0; i--)
	{
		commaPart = number * 10;
	}
	
	if (commaPart < 0)
	{
		commaPart = commaPart * (-1);
	}
	
	// if comma is 0, print so many 0s as precision is big.
	if (commaPart == 0)
	{
		for (int8_t i = precision; i > 0; i--)
		{
			UartWriteByte('0');
		}
	}
	
	UartWriteInt(commaPart);
}

void UartNewLine()
{
	UartWriteByte(10); // LF (Line Feed)
	UartWriteByte(13); // CR (Carriage Return)
}

void UartMultiNewLine(uint8_t amount)
{
	for(uint8_t i = 0; i < amount; i++)
	{
		UartNewLine();
	}
}