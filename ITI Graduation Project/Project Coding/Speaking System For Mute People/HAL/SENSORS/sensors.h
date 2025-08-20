/*
 *  File Name: sensors.h
 *  Created on: AUG 11, 2025
 *  Author: Zeyad Emad
 *  Description: Sensors driver header file
 */
 
#ifndef SENSORS_H_ // Gaurd for included files 
#define SENSORS_H_

#define F_CPU 8000000UL // setting AVR targeted frequency to 8 MHZ
#include <avr/io.h> // including standard input - output for AVR
#include "../../MCAL/MACROS/macros.h" // macros file of standerd bit functions
#include "../../MCAL/MACROS/std_types.h" // including predefined standerd data types
#include "../../MCAL/GPIO/gpio.h" // including GPIO header file to use it's functions 
#include "../../MCAL/ADC/ADC.h" // including ADC driver's functions 

// defining pins for IR used sensors 
#define IR1_PIN 0
#define IR2_PIN 1
#define IR3_PIN 2
#define IR4_PIN 0

// defining port to deal with the IR 
#define IR_PORT PORTB_ID

// defining threshold values for the accelerometer 
#define TILT_POS   7000
#define TILT_NEG  -7000

// defining direction pins for the accelerometer 
#define X_AXIS_PIN 3
#define Y_AXIS_PIN 4

// defining enum to replace the certain word with a number for returning process
typedef enum
{
	 Help=1,      // 1
	 Ambulance,   // 2
	 Toilet,      // 3
	 Hungry,      // 4
	 Thirsty,     // 5
	 Tired,       // 6
	 Yes,         // 7
	 No,          // 8
	 Hi,          // 9
	 Thanks,      // 10
	 Please,      // 11
	 Listen,      // 12
	 Sief_khaled, // 13
	 Kenzy_Ragab, // 14
	 Zeyad_Emad,  // 15
	 ITI          // 16
}WORDS;

// declaring structure containing all detail of certain word
typedef struct {
	WORDS word;  // words to be printed
	u8 priority; // the priority of certain word
	u8 reading_value; // the readed value from sensors or accelerometer
} Words_detials;


//====================FUNCTIONS PROTOTYPES=================

// function converts reading of IR into Range
u8 getIRRange(u16 value);

// function converts reading of accelerometer into Range
u8 getAccRange(u16 value);

// function to compare senors reading with the assigned numbers from enum
u8 compare_reading  ();

// function of start-stop IR sensor
u8 Start_Stop_After_Seconds(u8 pin, u8 seconds);

// function link the readed acceleration values from X,Y axis to pre-setted words
WORDS word_from_tilt(s16 ax, s16 ay);

#endif
