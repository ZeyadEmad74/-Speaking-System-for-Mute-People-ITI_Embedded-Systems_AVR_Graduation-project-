#include <avr/io.h>
#include <avr/interrupt.h>
#include "../MACROS/macros.h"
#include "adc.h"

volatile u16 adc_result = 0;
volatile u8 adc_ready_flag = 0;

void ADC_init(u8 ref_selection){
	ADMUX = (ref_selection << 6); // set reference voltage
	ADCSRA = (1 << ADEN) | (1 << ADIE) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
	sei(); // Enable global interrupts
}

void ADC_setReference(u8 ref_selection){
	ADMUX = (ADMUX & 0x3F) | (ref_selection << 6); // update REFS1:0
}

void ADC_startConversion(u8 channel_num){
	ADMUX = (ADMUX & 0xE0) | (channel_num & 0x07);
	SET_BIT(ADCSRA, ADSC);
}
u16 ADC_readChannel(u8 channel) {
    adc_ready_flag = 0; // Clear flag
    ADC_startConversion(channel);
    while (!adc_ready_flag); // Wait for conversion complete
    return adc_result;
}


ISR(ADC_vect){
	adc_result = ADC;
	adc_ready_flag = 1;
}
