#include "mpu_driver.h"

#define MPU_ADDR         0x68
#define WHO_AM_I_REG     0x75
#define PWR_MGMT_1       0x6B
#define ACCEL_XOUT_H     0x3B
#define GYRO_XOUT_H      0x43

bool mpu_whoami(uint16_t *id) {
  i2c_read_bytes(MPU_ADDR, WHO_AM_I_REG, id, 1);
  return true;
}

void mpu_init(){
     i2c_write_register(MPU_ADDR, PWR_MGMT_1,0x00);
  uint16_t who = 0x00;
  mpu_whoami(&who);
  if(who != 0x70){
    Serial.printf(" MPU not detected who = 0x%02X\n",who);
  }
  else 
  Serial.printf("MPU initialized successfully. 0x%02X", who);
}


bool read_acc_gyro(mpu_data_para_t *data){
uint16_t buff[14];
i2c_read_bytes(MPU_ADDR, ACCEL_XOUT_H, buff, 14);
data->ax = (int16_t)(buff[0]) << 8 | buff[1];
data->ay = (int16_t)(buff[2]) << 8 | buff[3];
data->az = (int16_t)(buff[4]) << 8 | buff[5];
data->gx = (int16_t)(buff[8]) << 8 | buff[9];
data->gy = (int16_t)(buff[10]) << 8 | buff[11];
data->gz = (int16_t)(buff[12]) << 8 | buff[13];

return true;
}