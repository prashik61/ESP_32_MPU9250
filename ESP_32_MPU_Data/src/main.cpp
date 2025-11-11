#include <Arduino.h>
#include "i2c_driver.h"
#include "mpu_driver.h"

typedef struct {
  mpu_data_para_t data;
  uint32_t timestamp;
} sensor_sample_t;

void setup(){
  Serial.begin(115200);
  Serial.println("I2c functions for mpu testing\n");
  i2c_init();
  mpu_init();

}

void loop(){
  sensor_sample_t sample;
  read_acc_gyro(&sample.data);
  Serial.printf("T:%lu Ax:%d Ay:%d Az:%d Gx:%d Gy:%d Gz:%d\n",
                    sample.timestamp, sample.data.ax, sample.data.ay,
                    sample.data.az, sample.data.gx, sample.data.gy, sample.data.gz);
delay(1000);
}