#include <Arduino.h>
#include "i2c_driver.h"


void mpu_init();

bool mpu_whoami(uint8_t *id);

typedef struct{
    uint16_t ax,ay,az;
    uint16_t gx,gy,gz;
}mpu_data_para_t;

bool read_acc_gyro(mpu_data_para_t *data);