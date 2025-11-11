

#include "i2c_driver.h"


/**********************Low level ***********************/

static inline void SCL_HIGH(){ pinMode(SCL_PIN,INPUT_PULLUP);}
static inline void SCL_LOW(){pinMode(SCL_PIN, OUTPUT); digitalWrite(SCL_PIN,LOW);}

static inline void SDA_HIGH(){pinMode(SDA_PIN, INPUT_PULLUP);}
static inline void SDA_LOW(){pinMode(SDA_PIN, OUTPUT); digitalWrite(SDA_PIN, LOW);}

static inline bool SDA_READ(){return digitalRead(SDA_PIN); }

void i2c_delay(){
    delayMicroseconds(I2C_delay_time);
}


void i2c_init(){
    SDA_HIGH();
    SCL_HIGH();
    delay(5);
}
void i2c_start(){
    SDA_HIGH();
    SCL_HIGH();
    i2c_delay();
    SDA_LOW();
    i2c_delay();
    SCL_LOW();
}

void i2c_stop(){
    SDA_LOW();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SDA_HIGH();
    i2c_delay();
}


// ---------- Byte write / read ----------
bool i2c_write_byte(uint8_t data) {
    bool ack;
    for(int i =0; i < 8;i++){
        if(data & 0x80) SDA_HIGH();else SDA_LOW();
        i2c_delay();
        SCL_HIGH();
        i2c_delay();
        SCL_LOW();
        data <<= 1;
    }
    SDA_HIGH();// ACK bit pullup SDA line
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    ack = !SDA_READ();
    SCL_LOW();
    i2c_delay();
    return ack;

}

uint8_t i2c_read_byte(bool ack){
    uint8_t data;
    SDA_HIGH(); // release SDA for input

    for(int i =0; i<8;i++){
        SCL_HIGH();
        i2c_delay();
        data = data << 1 | (SDA_READ() ? 1:0); 
        SCL_LOW();
        i2c_delay();
    }
    if(ack)SDA_LOW(); else SDA_HIGH();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SCL_LOW();
    i2c_delay();
    SDA_HIGH();
    i2c_delay();

    return data;
}

void i2c_write_register(uint8_t dev_addr, uint8_t reg, uint8_t data){
    i2c_start();
    i2c_write_byte((dev_addr << 1) | 0);
    i2c_write_byte(reg);
    i2c_write_byte(data);
    i2c_stop();
}

void i2c_read_bytes(uint8_t dev_addr, uint8_t reg, uint16_t *buf, uint8_t len){
    i2c_start();
    i2c_write_byte((dev_addr << 1) | 0);
    i2c_write_byte(reg);
// repeated start
    i2c_start();
    i2c_write_byte((dev_addr << 1) | 1);
    for(int i = 0; i<len;i++){
         // ack = true for all but last byte
        buf[i] = i2c_read_byte(i < (len -1));
    }

    i2c_stop();
}