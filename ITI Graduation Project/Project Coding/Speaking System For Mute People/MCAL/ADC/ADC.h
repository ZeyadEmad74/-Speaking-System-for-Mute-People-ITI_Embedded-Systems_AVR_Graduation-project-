#ifndef ADC_H_
#define ADC_H_

#include "../MACROS/std_types.h"
#define ADC_REF_AREF           0
#define ADC_REF_AVCC           1
#define ADC_REF_INTERNAL_2_56V 3

void ADC_init(u8 ref_selection);
void ADC_setReference(u8 ref_selection);
void ADC_startConversion(u8 channel_num);
u16 ADC_readChannel(u8 channel);
extern volatile u16 adc_result;
extern volatile u8 adc_ready_flag;

#endif
