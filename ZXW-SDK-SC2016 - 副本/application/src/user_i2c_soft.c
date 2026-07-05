#include "all.h"

#if ENABLE_USER_I2C_SOFT

#define SDA     (0)//(settings_in_ram.iicm[0].pin&0x0F)
#define SCL     (1)//(settings_in_ram.iicm[0].pin>>4)

#define PIN_OUTPUT0(PIN) (GPIO->OUT &= ~BIT(PIN))
// #define PIN_OUTPUT1(PIN)  (GPIO->OUT &= ~BIT(PIN))
#define PIN_SET(PIN)    (GPIO->OEN &= ~BIT(PIN))
#define PIN_CLR(PIN)    (GPIO->OEN |= BIT(PIN))
#define PIN_GET(PIN)    (GPIO->IN & BIT(PIN))

#define I2C_SOFT_IRQ_EN   __enable_irq(); 
#define I2C_SOFT_IRQ_DIS  __disable_irq(); 

/**
 *  4: 2.6us
 *  6: 3.4us
 * 10: 5us
 * 20: 7us
 * 24: 8us
 * 30: 10us
 * 40: 13us
 * 50: 17us
 * 60: 19us
 * 70: 22us
 * 74: 23us
 * 76: 24us
 * 80: 25us
 */
#define DELAY_PERIOD    5

uint8_t slave_addr;

// 启动I2C总线
static inline void start(void) {
    PIN_OUTPUT0(SCL);
    PIN_OUTPUT0(SDA);
    PIN_SET(SDA);
    DELAY(DELAY_PERIOD);
    PIN_SET(SCL);
    DELAY(DELAY_PERIOD); // 在SCL为高时拉低SDA线，即为起始信号
    PIN_CLR(SDA);
    DELAY(DELAY_PERIOD);
    PIN_CLR(SCL);
    // DELAY(DELAY_PERIOD);
}

// 停止I2C总线
static inline void stop(void) {
    DELAY(DELAY_PERIOD);
    PIN_CLR(SDA);
    DELAY(DELAY_PERIOD);
    PIN_SET(SCL);
    DELAY(DELAY_PERIOD);
    PIN_SET(SDA); // 在SCL为高电平时拉高SDA线，即为停止信号，此时SDA和SCL均为高
    DELAY(DELAY_PERIOD);
}

static inline void ack(void) {
    // PIN_OUTPUT(SDA); // SDA切换为OUTPUT
    PIN_CLR(SDA);
    DELAY(DELAY_PERIOD);
    PIN_SET(SCL);
    DELAY(DELAY_PERIOD);
    PIN_CLR(SCL);
    DELAY(DELAY_PERIOD);
    PIN_SET(SDA);
}

static inline void nack(void) {
    PIN_SET(SDA);
    DELAY(DELAY_PERIOD);
    PIN_SET(SCL);
    DELAY(DELAY_PERIOD);
    PIN_CLR(SCL);
    PIN_CLR(SDA);
    // DELAY(DELAY_PERIOD);
}

// I2C总线应答子函数
static inline void wait_ack(void) {
    uint8_t i = 0;

    PIN_SET(SDA);
    PIN_SET(SCL);
    // PIN_INPUT(SDA); // SDA切换为INPUT
    DELAY(DELAY_PERIOD);

    while (PIN_GET(SDA)) {
        // 在这里检测SDA的电平变化，若SDA被拉低，即收到应答信号，则退出while循环，
        // 若i=100，则按超时处理，同样退出循环
        if (i++ >= 100) {
            PIN_CLR(SCL);
            DELAY(DELAY_PERIOD);
            stop();
        }
    }

    PIN_CLR(SCL);
    DELAY(DELAY_PERIOD);
    // PIN_OUTPUT(SDA); // SDA切换为OUTPUT
    PIN_SET(SDA);
}

// 向IIC总线上写8位，循环8次，每次发送一位数据
static inline void write_data(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        PIN_CLR(SCL);
        DELAY(DELAY_PERIOD);
        if ((data << i) & 0x80) {
            PIN_SET(SDA);
        } else {
            PIN_CLR(SDA);
        }
        DELAY(DELAY_PERIOD);
        PIN_SET(SCL);
        DELAY(DELAY_PERIOD);
    }

    PIN_CLR(SCL);
    DELAY(DELAY_PERIOD);
    PIN_SET(SDA);
    // PIN_INPUT(SDA); // SDA切换为INPUT 开始为IIC设备的应答ACK做准备
}

static inline uint8_t read_data(void) { // 从IIC总线读8位
    uint8_t i, j, k = 0;

    PIN_CLR(SCL);
    DELAY(DELAY_PERIOD);
    PIN_SET(SDA);

    // PIN_INPUT(SDA);       // SDA切换为INPUT
    for (i = 0; i < 8; i++) {
        DELAY(DELAY_PERIOD);
        PIN_SET(SCL);
        DELAY(DELAY_PERIOD);
        if (PIN_GET(SDA))
            j = 1;
        else
            j = 0;
        k = (k << 1) | j;
        PIN_CLR(SCL);
    }
    DELAY(DELAY_PERIOD);
    return (k);
}

void i2c_soft_init(uint8_t dev) {
    // 首先把时钟线拉高
    // PIN_OUTPUT(SCL);
    // PIN_OUTPUT(SDA);
    PIN_SET(SCL);
    DELAY(DELAY_PERIOD);
    // 在SCL为高的情况下把SDA拉高，实际上是在I2C总线上发送了一个停止信号
    PIN_SET(SDA);
    DELAY(200);
    slave_addr = dev << 1;
}

void i2c_soft_addr(uint8_t dev) {
    slave_addr = dev << 1;
}

// 从24c02的地址address中读取一个字节数据
uint8_t i2c_soft_read(uint8_t reg_addr) {
    uint8_t i;

    I2C_SOFT_IRQ_DIS;
    start();
    write_data(slave_addr);
    wait_ack();
    write_data(reg_addr);
    wait_ack();
    start();
    write_data(slave_addr + 1);
    wait_ack();
    i = read_data();
    ack();
    stop();
    DELAY(DELAY_PERIOD);
    DELAY(DELAY_PERIOD);
    DELAY(DELAY_PERIOD);
    I2C_SOFT_IRQ_EN;

    return (i);
}

// 向slave_addr的reg_addr地址中写入一个字节数据
int8_t i2c_soft_write(uint8_t reg_addr, uint8_t data) {
    I2C_SOFT_IRQ_DIS;
    start();
    write_data(slave_addr);
    wait_ack();
    write_data(reg_addr);
    wait_ack();
    write_data(data);
    wait_ack();
    stop();
    DELAY(DELAY_PERIOD);
    DELAY(DELAY_PERIOD);
    DELAY(DELAY_PERIOD);
    I2C_SOFT_IRQ_EN;

    return true;
}

/*
 * return : 1 complete
 *         -1 timeout err
 * */
int8_t i2c_soft_transfer(uint8_t* wdata, uint8_t wlen, uint8_t* rdata, uint8_t rlen) {
    I2C_SOFT_IRQ_DIS;
    start();
    write_data(slave_addr);
    wait_ack();
    for (uint8_t i = 0; i < wlen; i++) {
        write_data(*wdata++);
        wait_ack();
    }

    if (rlen) {
        stop();
        start();
        write_data(slave_addr + 1);
        wait_ack();
        for (uint8_t i = 0; i < rlen; i++) {
            *rdata++ = read_data();
            if(i >= (rlen-1))
            {
                nack();
            }
            else
            {
                ack();
            }
            
        }
    }
    stop();
    DELAY(DELAY_PERIOD);
    DELAY(DELAY_PERIOD);
    DELAY(DELAY_PERIOD);
    I2C_SOFT_IRQ_EN;

    return 1;
}
#endif
