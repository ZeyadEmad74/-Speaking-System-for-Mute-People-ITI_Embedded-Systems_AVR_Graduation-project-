/*
 *  File Name: sensors.c
 *  Created on: AUG 11, 2025
 *  Author: Zeyad Emad
 *  Description: Sensors driver source file
 */
 
#include "sensors.h" // including Sensors header files for objects and functions 
#include"../LCD_dRIVER/lcd.h" // including LCD driver for printing functions 
#include <util/delay.h> // including standerd file for delay function

// defining needed macros
#define SAMPLE_INTERVAL_MS 50 // intermediate period between readings 
#define STABLE_COUNT 10 // no. of counts to check if reading is stable 
#define MAX_CANDIDATES 16 // max number of linked words

// =======================FUNCTIONS IMPLEMENTATIONS========================

// function converts reading of IR into Range
u8 getIRRange(u16 value)
{
	if (value <= 850 && value > 300)
		return 1; // first range "not closely neer"
	else if (value <= 1023 && value > 850)
		return 2; // second range "if closely near"
	else
		return 0; // case out of range 
}

// function converts reading of accelerometer into Range
u8 getAccRange(u16 value)
{
	if (value < 400 && value > 0)
		return 1; // low range 
	else if (value > 600)
		return 2; // high range 
	else
		return 0; // out of range 
}

// function link the readed acceleration values from X,Y axis to pre-setted words
WORDS word_from_tilt(s16 ax, s16 ay)
{
    if (ax >  TILT_POS)  return Sief_khaled; // return the matching number of this word
    if (ax <  TILT_NEG)  return Kenzy_Ragab;
    if (ay >  TILT_POS)  return Zeyad_Emad;
    if (ay <  TILT_NEG)  return ITI;
    return 0; // if nothing matched 
}

// function of start-stop IR sensor
u8 Start_Stop_After_Seconds(u8 pin, u8 seconds)
{
    u32 high_time = 0; // declaring variable to carry the time the sensor is active 
    while (1)
    {
        if (GPIO_readPin(IR_PORT, pin) == 0) // case sensor is reading 
        {
            _delay_ms(1);
            high_time++; // incrementing high time to calc. it's period
            if (high_time >= seconds * 1000) // if the sensor is reading a signal for time exceeding seconds argument
              return 1;
        }
        else
        {
            high_time = 0; // setting high time to zero for another reading period 
        }
    }
    return 0;
}

// function to compare senors reading with the assigned numbers from enum
u8 compare_reading()
{
    /* Array to hold raw sensor readings:
     raw[0..5] -> ADC channels, raw[6..8] -> accelerometer (X, Y, Z) */
	u16 raw[9];
	
	// Store previous range values for each sensor (0 = no range detected)
	u8 prev_range[7] = {0,0,0,0,0,0};
	
	// Store the number of consecutive samples in the same range for each sensor
	u16 stable_count[7] = {0,0,0,0,0,0};
	
	// Store the current range values for each sensor
	u8 ranges[7];

    // Set PORTA pins 0..6 as input for analog sensors
	for (u8 i = 0; i < 7; i++) {
		GPIO_setupPinDirection(PORTA_ID, i, PIN_INPUT);
	}

    // Array to store detected word candidates
	Words_detials candidates[MAX_CANDIDATES];
	u8 count = 0; // Number of valid candidates
	u8 stable_found = 0; // Flag : at least one sensor stable enough

    // Loop until a stable sensor reading is found
	while (1)
	{
		// Read all analog sensors from ADC channels 0..5
		raw[0] = ADC_readChannel(0);
		raw[1] = ADC_readChannel(1);
		raw[2] = ADC_readChannel(2);
		raw[3] = ADC_readChannel(3);
		raw[4] = ADC_readChannel(4);
		raw[5] = ADC_readChannel(5);
		
		// Read accelerometer values into raw[6..8]
		BMI160_readAccelerometer(&raw[6], &raw[7],&raw[8]);
		
		// Clear LCD for potential debugging display
		LCD_clearScreen();
		
        // Convert raw sensor readings into discrete ranges (0, 1, 2)
        // IR sensors on ADC0..ADC3
		ranges[0] = getIRRange(1023 - raw[0]);
		ranges[1] = getIRRange(1023 - raw[1]);
		ranges[2] = getIRRange(1023 - raw[2]);
		ranges[3] = getIRRange(1023 - raw[3]);
		
		// Analog accelerometer or tilt sensors on ADC4..ADC5
		ranges[4] = getAccRange(1023 - raw[4]);
		ranges[5] = getAccRange(1023 - raw[5]);
		
		// Map accelerometer tilt (X, Y) to a WORDS enum value
		WORDS  w = word_from_tilt(1023-raw[6],1023- raw[7]);
		ranges[6]=w;

        // Check stability for all 7 sensors (4 IR, 2 analog tilt, 1 digital tilt)
		for (u8 i = 0; i < 7; i++)
		{
			//LCD_clearScreen();
			if (ranges[i] != 0 && ranges[i] == prev_range[i])
			{
				// Same non-zero range as previous reading -> increment stability counter
				if (stable_count[i] < 0xFFFF) stable_count[i]++;//over flow
			}
			else if (ranges[i] != 0)
			{
				// New non-zero range detected -> reset stability counter to 1
				stable_count[i] = 1;
			}
			else
			{
				// No range detected -> reset stability counter to 0
				stable_count[i] = 0;
			}
			
			// Update previous range
			prev_range[i] = ranges[i];
            
			// If any sensor stable long enough, set flag
			if (stable_count[i] >= STABLE_COUNT)
			{
				stable_found = 1;
			//	break;
			}
			
		}
		
        // Exit loop if stability condition met
		if (stable_found) break;
		
		// Wait before next sample
		_delay_ms(SAMPLE_INTERVAL_MS);
	}

	// ---- BUILD_CANDIDATES ----
	count = 0;
	
	/* Each stable sensor & range combination maps to a possible word candidate
       Format: {WORD, priority, sensor_reading_value} */
	   
	// IR sensor 0  
	if (stable_count[0] >= STABLE_COUNT && prev_range[0] == 1) candidates[count++] = (Words_detials){Hi, 9, raw[0]};
	if (stable_count[0] >= STABLE_COUNT && prev_range[0] == 2) candidates[count++] = (Words_detials){Thanks, 10, raw[0]};

    // IR sensor 1 
	if (stable_count[1] >= STABLE_COUNT && prev_range[1] == 1) candidates[count++] = (Words_detials){Please, 11, raw[1]};
	if (stable_count[1] >= STABLE_COUNT && prev_range[1] == 2) candidates[count++] = (Words_detials){Hungry, 3, raw[1]};

    // IR sensor 2 
	if (stable_count[2] >= STABLE_COUNT && prev_range[2] == 1) candidates[count++] = (Words_detials){Thirsty, 4, raw[2]};
	if (stable_count[2] >= STABLE_COUNT && prev_range[2] == 2) candidates[count++] = (Words_detials){Tired, 5, raw[2]};

    // IR sensor 3  
	if (stable_count[3] >= STABLE_COUNT && prev_range[3] == 1) candidates[count++] = (Words_detials){Listen, 12, raw[3]};
	if (stable_count[3] >= STABLE_COUNT && prev_range[3] == 2) candidates[count++] = (Words_detials){Help, 1, raw[3]};

    // Joy Stick 4 
	if (stable_count[4] >= STABLE_COUNT && prev_range[4] == 1) candidates[count++] = (Words_detials){Yes, 7, raw[4]};
	if (stable_count[4] >= STABLE_COUNT && prev_range[4] == 2) candidates[count++] = (Words_detials){No, 8, raw[4]};

    // Joy Stick 5  
	if (stable_count[5] >= STABLE_COUNT && prev_range[5] == 1) candidates[count++] = (Words_detials){Ambulance, 2, raw[5]};
	if (stable_count[5] >= STABLE_COUNT && prev_range[5] == 2) candidates[count++] = (Words_detials){Toilet, 6, raw[5]};

    // Tilt detection from accelerometer (word_from_tilt result)
	if (stable_count[6] >= STABLE_COUNT && prev_range[6] == Sief_khaled) candidates[count++] = (Words_detials){Sief_khaled, 1, raw[6]};
	if (stable_count[6] >= STABLE_COUNT && prev_range[6] == Kenzy_Ragab) candidates[count++] = (Words_detials){Kenzy_Ragab, 2, raw[6]};
	if (stable_count[6] >= STABLE_COUNT && prev_range[6] == Zeyad_Emad) candidates[count++] = (Words_detials){Zeyad_Emad, 1, raw[6]};
    if (stable_count[6] >= STABLE_COUNT && prev_range[6] == ITI) candidates[count++] = (Words_detials){ITI, 2, raw[6]};

    // If no candidates found, return 0
	if (count == 0) return 0;

    /* Select best candidate:
       - Lowest priority number wins
       - If priority ties, highest sensor reading wins */
	Words_detials selected = candidates[0];

	for (u8 i = 1; i < count; i++)
	{
		if (candidates[i].priority < selected.priority ||
			(candidates[i].priority == selected.priority && candidates[i].reading_value > selected.reading_value))
		{
			selected = candidates[i];
		}
	}

    // Return the selected word
	return selected.word;
}
