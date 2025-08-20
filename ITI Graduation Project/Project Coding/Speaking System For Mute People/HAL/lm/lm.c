/*
 *  File Name: lm.c
 *  Created on: AUG 11, 2025
 *  Author: Kenzy Ragab
 *  Description: BMI160 Accelerometer driver source file
 */

#include "lm.h"

/* ========================================================================
 * Tiny I2C helpers:
 * - i2c_write_reg(reg, val): write a single byte 'val' into BMI160 register 'reg'
 * - i2c_read_bytes(start_reg, buf, len): read 'len' bytes starting at 'start_reg'
 *   using a repeated START to switch from write (set address pointer) to read.
 * ======================================================================== */

/* ---- tiny I2C helpers ---- */
static void i2c_write_reg(u8 reg, u8 val)
{
    // Send START condition on the I2C bus
    TWI_start();
    // Send device address with write bit (LSB=0)
    TWI_writeByte((BMI160_I2C_ADDR << 1) | 0);  // write
    // Send target register address inside BMI160
    TWI_writeByte(reg);
    // Send the value to be written into that register
    TWI_writeByte(val);
    // Send STOP condition to release the bus
    TWI_stop();
}

static void i2c_read_bytes(u8 start_reg, u8 *buf, u8 len){
    // 1) WRITE phase to set the internal register pointer
    TWI_start();
    // Address BMI160 with write bit
    TWI_writeByte((BMI160_I2C_ADDR << 1) | 0);  // write
    // Provide the starting register address to read from
    TWI_writeByte(start_reg);

    // 2) Repeated START to switch to READ without releasing the bus
    TWI_start();
    // Address BMI160 with read bit (LSB=1)
    TWI_writeByte((BMI160_I2C_ADDR << 1) | 1);  // read

    // 3) Read 'len' bytes; ACK all but the last, NACK the last to end transfer
    for(u8 i=0;i<len;i++){
        if(i < (len-1)) buf[i] = TWI_readByteWithACK();   // More bytes to come
        else            buf[i] = TWI_readByteWithNACK();  // Last byte
    }
    // 4) STOP condition to finish the transaction
    TWI_stop();
}

/* ========================================================================
 * Public API:
 * - BMI160_init():
 *     * Reads chip ID (sanity check).
 *     * Issues soft-reset, then sets accelerometer & gyro to normal mode.
 *     * Configures output data rate/bandwidth and measurement ranges.
 *     * Returns the read 'id' (expected 0xD1 for BMI160), caller may verify.
 *
 * - BMI160_readAccelerometer(&x, &y, &z):
 *     * Reads 6 consecutive bytes (X_L, X_H, Y_L, Y_H, Z_L, Z_H)
 *       and assembles them into signed 16-bit raw acceleration samples.
 * ======================================================================== */

/* ---- public API ---- */
u8 BMI160_init(void)
{
    u8 id;

    // Read and return the chip ID from BMI160 (should be 0xD1 typically)
    i2c_read_bytes(BMI160_CHIP_ID, &id, 1);

    // Issue a soft reset command to the BMI160
    i2c_write_reg(BMI160_CMD, BMI160_CMD_SOFT_RESET);
    // Small delay to allow reset to complete (per datasheet timing)
    _delay_ms(2);

    // Put accelerometer into normal (active) power mode
    i2c_write_reg(BMI160_CMD, BMI160_CMD_ACC_NORMAL);
    // Wait for accelerometer to become ready after mode change
    _delay_ms(5);

    // Put gyroscope into normal (active) power mode
    i2c_write_reg(BMI160_CMD, BMI160_CMD_GYR_NORMAL);
    // Gyro requires a longer startup time; allow it to stabilize
    _delay_ms(80);

    // ACC_CONF: bandwidth / output data rate configuration (0x28 chosen preset)
    i2c_write_reg(BMI160_ACC_CONF, 0x28);
    // ACC_RANGE: ±4g full-scale range (0x03 per BMI160 register map)
    i2c_write_reg(BMI160_ACC_RANGE, 0x03); // ±4g

    // GYR_CONF: bandwidth / ODR for the gyroscope (0x28 chosen preset)
    i2c_write_reg(BMI160_GYR_CONF, 0x28);
    // GYR_RANGE: full-scale range; 0x00 typically corresponds to ±2000 dps
    i2c_write_reg(BMI160_GYR_RANGE, 0x00);

    // Return the detected chip ID so the caller can verify the device
    return id;
}

void BMI160_readAccelerometer(s16 *x, s16 *y,s16*z)
{
    u8 d[6];

    // Read 6 bytes starting from ACC_X_L:
    // d[0]=X_L, d[1]=X_H, d[2]=Y_L, d[3]=Y_H, d[4]=Z_L, d[5]=Z_H
    i2c_read_bytes(BMI160_ACC_X_L, d, 6);

    // Assemble little-endian bytes into signed 16-bit values:
    // Note: BMI160 outputs raw acceleration data as 16-bit two's complement.
    *x = (s16)((((s16)d[1]) << 8) | d[0]);
    *y = (s16)((((s16)d[3]) << 8) | d[2]);
    *z = (s16)((((s16)d[5]) << 8) | d[4]);
}
