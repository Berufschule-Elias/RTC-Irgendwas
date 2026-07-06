/* 
* Twi_RK.h
*
* Created: 06.04.2024 07:50:13
* Author: Ralph Kartnaller
*/


#ifndef __TWI_RK_H__
#define __TWI_RK_H__

#include <avr/io.h>           			// Zugriff auf IO's des Controllers
#include <avr/interrupt.h>				// Zugriff auf Interrupts
#include <util/delay.h>					// Funktionalität für Verzögerungen einbinden
#include <inttypes.h>					// Datentyp Integer einbinden
#include <stdbool.h>					// Datentyp BOOL einbinden

// Betriebsmodus //
enum{Disabled ,MasterTransmit, MasterReceiver, SlaveReceiver, SlaveTransmitter};

//Slave Receive//
#define i2c_buffer_size 130// Größe des Buffers für die empfangenen Daten //??I2C_REG_ANZAHL 254 Hier kann eingestellt werden wieviele Register ausgegeben werden??
#define TWCR_ACK TWCR = (1<<TWEN)|(1<<TWIE)|(1<<TWINT)|(1<<TWEA)|(0<<TWSTA)|(0<<TWSTO)|(0<<TWWC); //ACK nach empfangenen Daten senden/ ACK nach gesendeten Daten erwarten
#define TWCR_NACK TWCR = (1<<TWEN)|(1<<TWIE)|(1<<TWINT)|(0<<TWEA)|(0<<TWSTA)|(0<<TWSTO)|(0<<TWWC); //NACK nach empfangenen Daten senden/ NACK nach gesendeten Daten erwarten
#define TWCR_RESET TWCR = (1<<TWEN)|(1<<TWIE)|(1<<TWINT)|(1<<TWEA)|(0<<TWSTA)|(1<<TWSTO)|(0<<TWWC);//switch to the non adressed slave mode...


#define	    setbit(ADR, BIT) (ADR|=(1<<BIT))            // Makro zum Setzen von Bits
#define 	clearbit(ADR,BIT)	(ADR&=~(1<<BIT))		// Makro zum Löschen von Bits
#define 	getbit(ADR, BIT)	(ADR & (1<<BIT))		// Makro zum Abfragen eines Bits

class Twi_RK
{
//variables
public:
protected:
private:
//functions
public:
	Twi_RK(uint32_t baud);
	~Twi_RK();
	
	
	void read(uint8_t addr, uint8_t* data, uint8_t length);
	void write(uint8_t addr, uint8_t* data, uint8_t length);	
	void write(uint8_t addr, uint8_t data);
	
protected:

private:
	Twi_RK( const Twi_RK &c );
	Twi_RK& operator=( const Twi_RK &c );
	
	uint8_t setBaudrate(uint32_t baud);
	uint8_t writeStart();
	uint8_t writeReceiverAddress(uint8_t addr, uint8_t writeRead);
	uint8_t writeDatabyte(uint8_t data);
	uint8_t writeStop();
	uint8_t getData();
    uint8_t getLastData();
}; //Twi_RK

#endif //__TWI_RK_H__
