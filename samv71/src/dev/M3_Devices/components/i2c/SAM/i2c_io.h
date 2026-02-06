/*
 * i2c.h
 *
 *  Created on: Oct 11, 2025
 *      Author: Admin
 */

#ifndef _I2C_IO_H_
#define _I2C_IO_H_
// #include "osSemphr.h"
#include <stdint.h>

#define I2C_TIMEOUT_MS 1000u

typedef enum
{
    I2C_IDLE,
    I2C_BUSY,
    I2C_ERROR
} i2c_state_t;


typedef struct
{
    uint32_t count;
    uint8_t *data;
    uint8_t slave_addr;
} i2c_transfer_t;

typedef enum
{
    I2C_ERROR_NONE,
    I2C_ERROR_BUSY,
    I2C_ERROR_TIMEOUT,
    I2C_ERROR_NACK,
    I2C_ERROR_BUS
} i2c_error_t;

// CORE DRIVER CONTEXT
typedef struct
{
    i2c_state_t state;
    i2c_error_t last_error;
    uint32_t i2c_port;  // i2c_io_t của api
} i2c_context_t;

typedef struct i2c_io_t{
	uint32_t 			ui32I2cPort;
    i2c_context_t      *pI2cCtx;  // static
} i2c_io_t;

uint32_t i2c_io_init(i2c_io_t *me);
uint32_t i2c_io_send(struct i2c_io_t *me, uint8_t ui8SlaveAddr, const char *buf, int count);
uint32_t i2c_io_recv(struct i2c_io_t *client, uint8_t ui8SlaveAddr,  char *buf, int count);

#endif /* DRIVERS_COMPONENTS_I2C_I2C_H_ */
