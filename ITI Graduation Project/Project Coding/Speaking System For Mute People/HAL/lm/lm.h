/*
 *  File Name: lm.h
 *  Created on: AUG 11, 2025
 *  Author: Kenzy Ragab
 *  Description: BMI160 Accelerometer driver header file
 */

#ifndef SENSORS_HAL_LM_LM_H_
#define SENSORS_HAL_LM_LM_H_

#include <util/delay.h>
#include "../../MCAL/TWI_DRIVER/twi.h"          // Your existing TWI/I2C driver API
#include "../../MCAL/MACROS/std_types.h"        // For fixed-width types: u8, s16, etc.

#ifndef BMI160_I2C_ADDR
// Default I2C address for BMI160:
//   SDO pin low (0) → address 0x68
//   SDO pin high (1) → address 0x69
// Change if your board ties SDO high
#define BMI160_I2C_ADDR  0x68
#endif

/* --------------------------------------------------------------------------
 * BMI160 Register Map (subset of commonly used registers)
 * -------------------------------------------------------------------------- */
#define BMI160_CHIP_ID        0x00  // Chip ID register (should read 0xD1)
#define BMI160_ERR_REG        0x02  // Error status register
#define BMI160_GYR_X_L        0x0C  // Gyroscope X-axis LSB
#define BMI160_ACC_X_L        0x12  // Accelerometer X-axis LSB
#define BMI160_STATUS         0x1B  // Status flags
#define BMI160_CMD            0x7E  // Command register
#define BMI160_ACC_CONF       0x40  // Accelerometer config (ODR, bandwidth)
#define BMI160_ACC_RANGE      0x41  // Accelerometer range (±2g, ±4g, ±8g, ±16g)
#define BMI160_GYR_CONF       0x42  // Gyroscope config (ODR, bandwidth)
#define BMI160_GYR_RANGE      0x43  // Gyroscope range (±125, ±250, ±500, ±1000, ±2000 dps)

/* --------------------------------------------------------------------------
 * BMI160 Command Set
 * -------------------------------------------------------------------------- */
#define BMI160_CMD_SOFT_RESET 0xB6  // Soft-reset the device
#define BMI160_CMD_ACC_NORMAL 0x11  // Set accelerometer to normal mode
#define BMI160_CMD_GYR_NORMAL 0x15  // Set gyroscope to normal mode

/* --------------------------------------------------------------------------
 * Public API Function Prototypes
 * -------------------------------------------------------------------------- */

// Initialize BMI160: reset, configure accelerometer & gyroscope, return chip ID
u8  BMI160_init(void);

// Read raw accelerometer values (X, Y, Z) as signed 16-bit integers
void BMI160_readAccelerometer(s16 *x, s16 *y, s16 *z);

/* --------------------------------------------------------------------------
 * Compatibility Macros:
 * Keep legacy names (LSM6DS3_*) working without changing other files
 * -------------------------------------------------------------------------- */
#define LSM6DS3_init               BMI160_init
#define LSM6DS3_readAccelerometer  BMI160_readAccelerometer

#endif
