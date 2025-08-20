/*
 *  File Name: main.c
 *  Created on: AUG 11, 2025
 *  Author: Zeyad Emad
 *  Description: main app in "Speaking System For Mute People" Project
 */

#include "../HAL/LCD_DRIVER/lcd.h"
#include "../HAL/SENSORS/sensors.h"
#include "../HAL/DF_PLAYER_MINI/DF_PLAYER_MINI.h"

#include"../HAL/DF_PLAYER_MINI//DF_PLAYER_MINI.h"
#include <util/delay.h>
#include "../HAL/LCD_DRIVER/lcd.h"
#include "../HAL/SENSORS/sensors.h"
#include "../HAL/DF_PLAYER_MINI/DF_PLAYER_MINI.h"
#include "../MCAL/TWI_DRIVER/twi.h"
#include"../HAL/lm/lm.h"

#define VOL  30   // Default speaker volume (0..30)


// Array of string representations for each WORD ID (index = WORD enum value)
const u8* WORDS_STRINGS[] = {
		"",            // 0: No word
		"Help",        // 1
		"Ambulance",   // 2
		"Toilet",      // 3
		"Hungry",      // 4
		"Thirsty",     // 5
		"Tired",       // 6
	    "Yes",         // 7
		"No",          // 8
		"Hi",          // 9
		"Thanks",      // 10
		"Please",      // 11
		"LOOK",        // 12
		"Sief khaled", // 13
		"Kenzy Ragab", // 14
		"Zeyad Emad",  // 15
		"ITI"          // 16
};

// Array of DFPlayer Mini command frames for each word index (8-byte protocol)
const u8 RECORDS_STRINGS[17][8] = {
		{}, // 0: empty
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x01, 0xEF}, // 1
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x02, 0xEF}, // 2
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x03, 0xEF}, // 3
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x04, 0xEF}, // 4
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x05, 0xEF}, // 5
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x06, 0xEF}, // 6
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x07, 0xEF}, // 7
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x08, 0xEF}, // 8
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x09, 0xEF}, // 9
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0A, 0xEF}, // 10
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0B, 0xEF}, // 11
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0C, 0xEF}, // 12
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0D, 0xEF}, // 13
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0E, 0xEF}, // 14
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x0F, 0xEF}, // 15
		{0x7E, 0xFF, 0x06, 0x03, 0x00, 0x00, 0x10, 0xEF}, // 16
};

int main(void)
{
	LCD_init();                   // Initialize LCD
    LCD_clearScreen();            // Clear LCD display
    LCD_displayString("Waiting *_*"); // Show startup message
	UART_init(9600);               // Init UART at 9600 bps (for DFPlayer Mini)
	_delay_ms(2000);               // Small delay for DFPlayer boot

	set_speaker_volume(VOL);       // Set DFPlayer Mini volume
	TWI_init();                    // Initialize I2C/TWI (for BMI160)
	_delay_ms(2000);               // Delay for I2C devices to be ready

	u8 chip = BMI160_init();       // Initialize BMI160 accelerometer (read ID, set modes)

	ADC_init(ADC_REF_AVCC);        // Initialize ADC with AVCC reference

	GPIO_setupPinDirection(IR_PORT, IR4_PIN, PIN_INPUT); // Set IR4 pin as input

	LCD_clearScreen();
	LCD_displayString("Gesture System"); // Display system name
	_delay_ms(500);
	LCD_clearScreen();

	u8 last_word = 0;        // Last spoken word ID
	u8 program_active = 0;   // Flag to indicate if system is active
	u8 ir4_high_counter = 0; // Counter for IR sensor hold duration
	//u16 x,y,z;              // (optional) raw accel values

	while (1)
	{
		// Example debug block (commented out):
//		LCD_clearScreen();
//		BMI160_readAccelerometer(&x,&y,&z);
//		play_record(RECORDS_STRINGS[x]);
//		WORDS w = word_from_tilt(x, y);
//		LCD_displayString(WORDS_STRINGS[w]);
//		_delay_ms(2000);

		if (!program_active)
		{
			// System is idle: prompt user to hold back of hand to IR sensor
			LCD_clearScreen();
			LCD_displayString("Hold on your");
			LCD_moveCursor(1,0);
			LCD_displayString("BackHand!!!");

			// Wait until IR4 is held for 3 seconds to start system
			if (Start_Stop_After_Seconds(IR4_PIN, 3))
			{
				program_active = 1;
				LCD_clearScreen();
				LCD_displayString("System ON");
				_delay_ms(1000);
				LCD_clearScreen();
			}
		}
		else
		{
			// System active: detect current gesture/word
			u8 current_word = compare_reading();

			LCD_clearScreen();
			LCD_displayString("Word:");
			// Could display numeric ID here if needed

			if (current_word != 0 && current_word != last_word)
			{
				// If a new valid word is detected
				LCD_clearScreen();
				play_record(RECORDS_STRINGS[current_word]); // Play corresponding audio
				LCD_displayString(WORDS_STRINGS[current_word]); // Show text on LCD
				_delay_ms(2000);
				last_word = current_word; // Update last word
			}

			_delay_ms(300); // Small delay between detections

			// Optional block to turn system off if IR4 held for certain time
			/*		
			if (GPIO_readPin(IR_PORT, IR4_PIN) == 0)
			{
				ir4_high_counter++;
				_delay_ms(100);
				if (ir4_high_counter >= 10) // ~1 second hold
				{
					program_active = 0;
					LCD_clearScreen();
					LCD_displayString("System OFF");
					_delay_ms(1000);
					LCD_clearScreen();
					last_word = 0;
					ir4_high_counter = 0;
				}
			}
			else
			{
				ir4_high_counter = 0;
			}
			*/
		}
	}
}
