/*
 *  File Name: lcd.c
 *
 *  Created on: Sep 28, 2024
 *  Author: Mohamed Newir
 *  Description: LCD driver source file
 */
#include "lcd.h"


/*
 * function purpose is to initialize LCD: pin direction
 *  , setup lcd data mode 4-bits or 8-bits
 */

// intialization function of LCD whether 4bit or 8bit
// Ana A7ded fe #define we el function hatozbot nafsaha
void LCD_init(void)
{

	GPIO_setupPinDirection(LCD_RS_PORT_ID,LCD_RS_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_E_PORT_ID,LCD_E_PIN_ID,PIN_OUTPUT);
	_delay_ms(20);


#if (LCD_DATA_BITS_MODE == 4)

	GPIO_setupPinDirection(LCD_DATA_PORT,LCD_DB4_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_DATA_PORT,LCD_DB5_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_DATA_PORT,LCD_DB6_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_DATA_PORT,LCD_DB7_PIN_ID,PIN_OUTPUT);

	LCD_sendCommand(LCD_TWO_LINES_4_BITS_MODE_INT1);
	LCD_sendCommand(LCD_TWO_LINES_4_BITS_MODE_INT2);
	LCD_sendCommand(LCD_TWO_LINES_4_BITS_MODE);

#elif  (LCD_DATA_BITS_MODE == 8)

	GPIO_setupPortDirection(LCD_DATA_PORT,PORT_OUTPUT);
	LCD_sendCommand(LCD_TWO_LINES_8_BITS_MODE);

#endif

	LCD_sendCommand(LCD_CURSOR_OFF);
	LCD_sendCommand(LCD_CLEAR_COMMAND);

}


/*
 * function purpose is to send commands to LCD
 */
// from the defined command above, we send it to LCD
void LCD_sendCommand(u8 command)
{

	GPIO_writePin(LCD_RS_PORT_ID,LCD_RS_PIN_ID,LOW);
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,HIGH);
	_delay_ms(1);
#if (LCD_DATA_BITS_MODE == 4)

	GPIO_writePin(LCD_DATA_PORT,LCD_DB4_PIN_ID,GET_BIT(command,4));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB5_PIN_ID,GET_BIT(command,5));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB6_PIN_ID,GET_BIT(command,6));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB7_PIN_ID,GET_BIT(command,7));
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOW);
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,HIGH);
	_delay_ms(1);
	GPIO_writePin(LCD_DATA_PORT,LCD_DB4_PIN_ID,GET_BIT(command,0));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB5_PIN_ID,GET_BIT(command,1));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB6_PIN_ID,GET_BIT(command,2));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB7_PIN_ID,GET_BIT(command,3));

#elif (LCD_DATA_BITS_MODE == 8)

	GPIO_writePort(LCD_DATA_PORT,command);

#endif
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOW);
	_delay_ms(1);
}


/*
 * function purpose is to display single char on LCD
 */
void LCD_displayChar(u8 character){
	GPIO_writePin(LCD_RS_PORT_ID,LCD_RS_PIN_ID,HIGH);
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,HIGH);
	_delay_ms(1);
#if (LCD_DATA_BITS_MODE == 4)

	GPIO_writePin(LCD_DATA_PORT,LCD_DB4_PIN_ID,GET_BIT(character,4));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB5_PIN_ID,GET_BIT(character,5));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB6_PIN_ID,GET_BIT(character,6));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB7_PIN_ID,GET_BIT(character,7));
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOW);
	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,HIGH);
	_delay_ms(1);
	GPIO_writePin(LCD_DATA_PORT,LCD_DB4_PIN_ID,GET_BIT(character,0));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB5_PIN_ID,GET_BIT(character,1));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB6_PIN_ID,GET_BIT(character,2));
	GPIO_writePin(LCD_DATA_PORT,LCD_DB7_PIN_ID,GET_BIT(character,3));

#elif (LCD_DATA_BITS_MODE == 8)

	GPIO_writePort(LCD_DATA_PORT,character);

#endif

	_delay_ms(1);
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOW);
	_delay_ms(1);
}


/*
 * function purpose is to display strings on LCD
 */
void LCD_displayString(const u8 *str){
	u8 i = 0;
	while( *(str + i) != '\0' ){
		LCD_displayChar( *(str + i) );
		i++;
	}
}

/*
 * function purpose is to move cursor to specfic location
 * on screen
 */
void LCD_moveCursor(u8 row,u8 col){
	u8 LCD_memoryAddress;
	switch(row){
	case 0:
		LCD_memoryAddress = col ;
		break;
	case 1:
		LCD_memoryAddress = col +0x40 ;
		break;
	case 2:
		LCD_memoryAddress = col +0x10;
		break;
	case 3:
		LCD_memoryAddress = col +0x50;
		break;
	}
	LCD_sendCommand(LCD_memoryAddress | LCD_SET_CURSOR_LOCATION);
}


/*
 * function purpose is to display strings on LCD specific row/column
 */
void LCD_displayStringRowColumn(u8 row,u8 col,const u8 *str){
	LCD_moveCursor(row,col);
	LCD_displayString(str);
}


/*
 * function purpose is to display integers on screen
 */
void LCD_integerToString(u16 data){

	u8 buff[16];
	itoa(data,buff,10);
	LCD_displayString(buff);
}
void LCD_FLOATToString(f32 data) {
    char buff[16];  // Use a char array to store the string
    dtostrf(data, 6, 2, buff);  // Convert float to string with 2 decimal places
    LCD_displayString(buff);  // Display on LCD
}


/*
 * function purpose is send command to clear screen
 */
void LCD_clearScreen(void){
	LCD_sendCommand(LCD_CLEAR_COMMAND);
}
