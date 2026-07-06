/* 
* DS1307.cpp
*
* Created: 17.06.2026 16:04:36
* Author: eliaslamprecht
*/

#include "DS1307.h"

// default constructor
DS1307::DS1307(uint32_t baud) : twi(baud)
{
}

// default destructor
DS1307::~DS1307()
{
	
} //~DS1307

void DS1307::GetTime(uint8_t* time)
{
	uint8_t startAddress = 0x0;
	twi.write(ADDRESS, startAddress);
	twi.read(ADDRESS, time, 3);
	
	time[0] = BCDToDec(time[0]);
	time[1] = BCDToDec(time[1]);
	time[2] = BCDToDec(time[2] &= ~((1 << 7) | (1 << 6))); // remove the time config bit & the useless 7th bit
}

void DS1307::GetDate(uint8_t* date)
{
	uint8_t startAddress = 0x3;
	twi.write(ADDRESS, startAddress);
	twi.read(ADDRESS, date, 4);
	
	date[0] = BCDToDec(date[0]);
	date[1] = BCDToDec(date[1]);
	date[2] = BCDToDec(date[2] &= ~((1 << 7) | (1 << 6) | (1 << 5))); // remove century and useless bits
	date[3] = BCDToDec(date[3]);
}

void DS1307::SetTime(uint8_t* time)
{
	time[0] = 0x0;
	time[1] = DecToBCD(time[1]);
	time[2] = DecToBCD(time[2]);
	time[3] = DecToBCD(time[3]);
	
	twi.write(ADDRESS, time, 4);
}

void DS1307::SetDate(uint8_t* date)
{
	date[0] = 0x3;	
	date[1] = DecToBCD(date[1]);
	date[2] = DecToBCD(date[2]);
	date[3] = DecToBCD(date[3]);
	date[4] = DecToBCD(date[4]);
	
	twi.write(ADDRESS, date, 5);
}

uint8_t DS1307::DecToBCD(uint8_t dec)
{
    uint8_t tens = dec / 10;
    uint8_t ones = dec % 10;

    return (tens << 4) | ones;
}

uint8_t DS1307::BCDToDec(uint8_t bcd)
{
	uint8_t tens = bcd >> 4;
	uint8_t ones = bcd & 0x0F;

	return tens * 10 + ones;
}
