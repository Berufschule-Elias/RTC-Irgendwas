/*
 * RTC-Irgendwas.cpp
 *
 * Created: 17.06.2026 15:53:41
 * Author : eliaslamprecht
 */ 

#include "general.h"
#include "DS1307/DS1307.h"

extern "C" 
{
	#include "uart/uart.h"
	#include "lcd_tools/lcd_tools.h"
}

int main(void)
{
	DS1307 Uhr(100000);
	UartConfig(9600);
	
	uint8_t presetTime[4];
	presetTime[1] = 55;	//Sekunden
	presetTime[2] = 55;	//Minuten
	presetTime[3] = 15;	//Stunden
	Uhr.SetTime(presetTime);
	
	uint8_t presetDate[5];
	presetDate[1] = 1;	// Wochentag
	presetDate[2] = 15;	// Tag
	presetDate[3] = 5;	// Monat
	presetDate[4] = 72;	// Jahr
	Uhr.SetDate(presetDate);
	
	uint8_t TimeArray[3];
	uint8_t SekundenOutputText[] = "Sekunden: ";
	uint8_t MinutenOutputText[] = "Minuten: ";
	uint8_t StundenOutputText[] = "Stunden: ";
		
	uint8_t DateArray[4];
	uint8_t WochenTagOutputText[] = "Wochentag: ";
	uint8_t TagOutputText[] = "Tag: ";
	uint8_t MonatOutputText[] = "Monat: ";
	uint8_t JahrOutputText[] = "Jahr: ";
		
    while (1) 
    {
		UartMultiNewLine(2);
		
 		Uhr.GetTime(TimeArray);
		 
		UartWriteString(SekundenOutputText);
		UartWriteInt(TimeArray[0]);
		UartNewLine();

		UartWriteString(MinutenOutputText);
		UartWriteInt(TimeArray[1]);
		UartNewLine();

		UartWriteString(StundenOutputText);
		UartWriteInt(TimeArray[2]);
		UartMultiNewLine(2);
		
		Uhr.GetDate(DateArray);
		
		UartWriteString(WochenTagOutputText);
		UartWriteInt(DateArray[0]);
		UartNewLine();

		UartWriteString(TagOutputText);
		UartWriteInt(DateArray[1]);
		UartNewLine();

		UartWriteString(MonatOutputText);
		UartWriteInt(DateArray[2]);
		UartNewLine();

		UartWriteString(JahrOutputText);
		UartWriteInt(DateArray[3]);
		UartNewLine();

		_delay_ms(1000);
    }
}