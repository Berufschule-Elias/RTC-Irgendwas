/*
* Twi_RK.cpp
*
* Created: 06.04.2024 07:50:13
* Author: Ralph Kartnaller
*/

#include "Twi_RK.h"

// default constructor
Twi_RK::Twi_RK(uint32_t baud)
{
	setBaudrate(baud);
} //Twi_RK

uint8_t Twi_RK::setBaudrate(uint32_t baud)
{
	clearbit(TWSR,TWPS0);
	clearbit(TWSR,TWPS1);
	
	TWBR = (F_CPU/baud-16)/2;
	return true;
}

uint8_t Twi_RK::writeStart()
{
	TWCR = (1<<TWINT)|
	(1<<TWSTA)|
	(1<<TWEN);
	while(!(TWCR & (1<<TWINT)));
	
	while(TWSR != 0x08);		// Warten bis TWINT gesetzt wurde
	if(TWSR == 0x08)
	{
		return 1;					// Start wurde erfolgreich gesendet
	}
	else return 0;
}

uint8_t Twi_RK::writeReceiverAddress(uint8_t addr, uint8_t writeRead)
{
	if(writeRead > 1) return 0;
	
	if(addr > 127) return 0;
	
	addr = (addr << 1) | writeRead;
	
	TWDR = addr;

	setbit(TWCR, TWEN);
	clearbit(TWCR,TWSTA);
	clearbit(TWCR,TWSTO);
	setbit(TWCR, TWINT);

	while(!(TWCR & (1<<TWINT)));
	return true;
}

//////////////////////////////////////////////////////////////////////////////////
//																				//
// Funktion:			TWI_writeDatabyte(uint_8 Data)							//
//																				//
// Parameter:			Data zu sendendes Byte									//
//																				//
//																				//
//																				//
// Rückgabe:			1				- Byte wurde erfolgreich gesendet		//
//						0				- Fehler								//
//																				//
// Beschreibung: 		Die Funktion schreibt ein Byte auf den Bus				//
//																				//
//////////////////////////////////////////////////////////////////////////////////
uint8_t Twi_RK::writeDatabyte(uint8_t data)
{
	TWDR = data;
	
	setbit(TWCR, TWEN);
	clearbit(TWCR,TWSTA);
	clearbit(TWCR,TWSTO);
	setbit(TWCR, TWINT);
	
	while(!(TWCR & (1<<TWINT)));
	if(TWSR != 0x28) return 0;
	
	return 1;
}

//////////////////////////////////////////////////////////////////////////////////
//																				//
// Funktion:			TWI_writeStop()											//
//																				//
// Parameter:			keine													//
//																				//
//																				//
//																				//
// Rückgabe:			1				- Stop wurde erfolgreich gesendet		//
//						0				- Fehler								//
//																				//
// Beschreibung: 		Schreibt einen Stopbefehl auf den Bus					//
//																				//
//////////////////////////////////////////////////////////////////////////////////
uint8_t Twi_RK::writeStop()
{
	TWCR = (1<<TWINT)|
	(1<<TWEN) |
	(1<<TWSTO);
	while(TWCR & (1<<TWSTO)){}
	return 1;
}

//////////////////////////////////////////////////////////////////////////////////
//																				//
// Funktion:			TWI_getData()											//
//																				//
//																				//
//																				//
//																				//
// Rückgabe:			uint8_t data											//
//																				//
//																				//
// Beschreibung: 		Diese Funktion liest die empfangen Daten				//
//																				//
//////////////////////////////////////////////////////////////////////////////////
uint8_t Twi_RK::getData()
{
	setbit(TWCR,TWINT);
	setbit(TWCR,TWEA);
	while(!(TWCR & (1<<TWINT)));
	return TWDR;
}

//////////////////////////////////////////////////////////////////////////////////
//																				//
// Funktion:			TWI_getLastData()										//
//																				//
// Parameter:			uint8_t buffer Anzahl der Bufferbytes					//
//																				//
//																				//
//																				//
// Rückgabe:			uint8_t data											//
//																				//
//																				//
// Beschreibung: 		Diese Funktion liest die das letzte Datenbyte - wird bei//
//						Master-Read benötigt.									//
//																				//
//////////////////////////////////////////////////////////////////////////////////
uint8_t Twi_RK::getLastData()
{
	TWCR_NACK;
	while(!(TWCR & (1<<TWINT)));
	return TWDR;
}


// default destructor
Twi_RK::~Twi_RK()
{
} //~Twi_RK

void Twi_RK::read(uint8_t addr, uint8_t* data, uint8_t length)
{
	writeStart();
	writeReceiverAddress(addr,1);
	for (int i = 0; i<(length-1); i++)
	{
		*data = getData();
		data = data+1;
	}
	*data = getLastData();
	writeStop();
}

void Twi_RK::write(uint8_t addr, uint8_t* data, uint8_t length)
{
	writeStart();
	writeReceiverAddress(addr,0);
	for(int i = 0; i < length; i++)
	{
		uint8_t tmp = writeDatabyte(*data);
		if(tmp ==0)
		{
			i--;
		}else data = data + 1;
	}
	writeStop();
}


void Twi_RK::write(uint8_t addr, uint8_t data)
{
	writeStart();
	writeReceiverAddress(addr,0);

	uint8_t tmp = writeDatabyte(data);

	writeStop();
}