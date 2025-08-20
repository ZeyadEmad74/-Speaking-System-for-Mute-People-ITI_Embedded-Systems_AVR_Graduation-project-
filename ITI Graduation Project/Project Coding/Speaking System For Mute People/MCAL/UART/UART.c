/*
 * 		File Name: uart.c
 *
 *  	Created on: Oct 12, 2024
 *      Author: Mohamed Newir
 *      Description: Uart Source File
 */

/* used Libraries */
#include "UART.h"


/* function initialize uart peripheral with user Baud Rate */
void UART_init(u32 baud_rate){

	DDRD |= (1 << PD1);  // Set TX (PD1) as Output
	DDRD &= ~(1 << PD0); // Set RX (PD0) as Input

	/* store the value of UBRR register */
	u16 ubrr_value = 0;

	/* for double speed in asynchronous mode */
	UCSRA = (1<<U2X);

	/* enable receiver and transmitter registers */
	UCSRB = (1<<RXEN) | (1<<TXEN);

	/* enable even parity
	 * choose 2 bits stop bit
	 * choose 8 bit character size
	 */
	/*
	UCSRC = (1<<URSEL) | (1<<UPM1) | (1<<USBS) | (1<<UCSZ1) | (1<<UCSZ0);
	*/

	/*
	 * enable 8 bit mode only
	 */
	UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0);

	/* setup user desired baud rate */
	ubrr_value = (u16)(((F_CPU/(baud_rate * 8UL)))-1);
	UBRRH = ubrr_value>>8;
	UBRRL = ubrr_value;
}

/* function responsible for sending 1 byte to to another device */
void UART_sendByte(const u8 data){

	while(BIT_IS_CLEAR(UCSRA,UDRE));
	UDR = data;
}

/* function responsible for receiving 1 byte to to another device */
u8 UART_receiveByte(void){

	while(bit_is_clear(UCSRA,RXC));
	while(bit_is_clear(UCSRA, RXC));
	return UDR;
}

/* function responsible for sending String to to another device */
void UART_sendString(const u8 *str){

	u8 i = 0;
	while( *(str+i) != '\0'){
		UART_sendByte( *(str+i) );
		i++;
	}
	UART_sendByte("#") ;
}

/* function responsible for receiving String to to another device */
void UART_receiveString(u8 *str){

	u8 i =0;
	str[i] = UART_receiveByte();
	while( *(str + i) != '#'){
		i++;
		*(str+i) = UART_receiveByte();
	}
	*(str+i) ='\0';
}
