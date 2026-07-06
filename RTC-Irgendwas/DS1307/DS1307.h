/* 
* DS1307.h
*
* Created: 17.06.2026 16:04:37
* Author: eliaslamprecht
*/


#ifndef __DS1307_H__
#define __DS1307_H__

#include "../twi/Twi_RK.h"
#define RTC_ADDRESS  0x68

class DS1307
{
//variables
public:
protected:
	const uint8_t ADDRESS = 0x68;
	Twi_RK twi;
private:
//functions
public:
	DS1307(uint32_t baud = 100000);
	~DS1307();
	
	void SetTime(uint8_t* time);
	void GetTime(uint8_t* time);
	
	void SetDate(uint8_t* date);
	void GetDate(uint8_t* date);
	static uint8_t DecToBCD(uint8_t dec);
	static uint8_t BCDToDec(uint8_t bcd);	
protected:


private:
	DS1307( const DS1307 &c );
	DS1307& operator=( const DS1307 &c );

}; //DS1307

#endif //__DS1307_H__
