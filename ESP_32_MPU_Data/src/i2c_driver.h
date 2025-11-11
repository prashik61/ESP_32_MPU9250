

#ifndef I2C_DRIVER_H
#define I2C_DRIVER_H

#include <Arduino.h>

#define SCL_PIN 22
#define SDA_PIN 21
#define I2C_delay_time 5

static inline void SCL_HIGH();
static inline void SCL_LOW();
static inline void SDA_HIGH();
static inline void SDA_LOW();
static inline bool SDA_READ();
void i2c_init();
void i2c_delay();
void i2c_start();
void i2c_stop();
bool i2c_write_byte(uint8_t data);
uint8_t i2c_read_byte(bool ack);
void i2c_write_register(uint8_t dev_addr, uint8_t reg, uint8_t data);
void i2c_read_bytes(uint8_t dev_addr, uint8_t reg, uint16_t *buf, uint8_t len);


#endif