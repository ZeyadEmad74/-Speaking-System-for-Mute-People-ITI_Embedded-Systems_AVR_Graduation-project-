################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HAL/DF_PLAYER_MINI/DF_PLAYER_MINI.c 

OBJS += \
./HAL/DF_PLAYER_MINI/DF_PLAYER_MINI.o 

C_DEPS += \
./HAL/DF_PLAYER_MINI/DF_PLAYER_MINI.d 


# Each subdirectory must supply rules for building sources it contributes
HAL/DF_PLAYER_MINI/%.o: ../HAL/DF_PLAYER_MINI/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O0 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


