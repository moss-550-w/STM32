#ifndef __AHT20_H
#define __AHT20_H

#include "stm32f1xx_hal.h"
#include "i2c.h"

// ######################## 1:1匹配手册I2C地址 ########################
// 手册时序图明确：写地址=0x70(0b01110000)，读地址=0x71(0b01110001)
#define AHT20_WRITE_ADDR   0x70  // 手册I2C address + write
#define AHT20_READ_ADDR    0x71  // 手册I2C address + read

// ######################## 手册所有指令定义 ########################
#define AHT20_CMD_GET_STATUS    0x71    // 读状态字指令（手册5.4步骤1、3）
#define AHT20_CMD_INIT          0xBE    // 初始化校准指令（手册5.4步骤1）
#define AHT20_CMD_TRIG_MEAS     0xAC    // 触发测量指令（手册5.4步骤2）
#define AHT20_CMD_SOFT_RESET    0xBA    // 软复位指令（手册5.5）

// ######################## 手册状态位掩码 ########################
#define AHT20_STATUS_BUSY       (1 << 7) // Bit7：忙标志 1=忙 0=数据就绪（手册注）
#define AHT20_STATUS_CAL_EN     (1 << 3) // Bit3：校准使能 1=校准完成（手册5.4步骤1）

// ######################## 手册指令固定参数 ########################
#define AHT20_INIT_PARAM1       0x08    // 初始化指令第1个参数（手册5.4）
#define AHT20_INIT_PARAM2       0x00    // 初始化指令第2个参数
#define AHT20_MEAS_PARAM1       0x33    // 触发测量指令第1个参数（手册5.4）
#define AHT20_MEAS_PARAM2       0x00    // 触发测量指令第2个参数

// ######################## 手册强制时序延时 ########################
#define AHT20_MEAS_WAIT_MS      75      // 触发测量后必须等待≥75ms（手册注）
#define AHT20_POWER_ON_WAIT_MS  40      // 上电必须等待40ms（手册5.4步骤1）
#define AHT20_RESET_WAIT_MS     20      // 软复位最大等待20ms（手册5.5）

// 温湿度数据结构体
typedef struct {
    float temperature;  // 温度(℃)
    float humidity;     // 相对湿度(%RH)
} AHT20_DataTypeDef;

// 函数声明
void AHT20_Init(void);
void AHT20_SoftReset(void);
void AHT20_TriggerMeasure(void);
HAL_StatusTypeDef AHT20_ReadData(AHT20_DataTypeDef *data);

#endif
