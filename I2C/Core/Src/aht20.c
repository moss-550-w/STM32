#include "aht20.h"

/**
 * @brief  手册5.4步骤1：上电初始化
 * 1. 上电等待40ms
 * 2. 发0x71读状态字，检查Bit3校准位
 * 3. 未校准则发0xBE+0x08+0x00初始化
 */
void AHT20_Init(void)
{
    uint8_t status_byte;
    uint8_t cmd = AHT20_CMD_GET_STATUS;
    HAL_StatusTypeDef res;

    // 步骤1：上电强制等待40ms（手册硬性要求）
    HAL_Delay(AHT20_POWER_ON_WAIT_MS);

    // 先软复位，清空芯片异常状态
    AHT20_SoftReset();

    // 步骤2：发0x71指令，读取1字节状态字
    res = HAL_I2C_Master_Transmit(&hi2c1, AHT20_WRITE_ADDR, &cmd, 1, 100);
    if(res != HAL_OK) return;
    res = HAL_I2C_Master_Receive(&hi2c1, AHT20_READ_ADDR, &status_byte, 1, 100);
    if(res != HAL_OK) return;

    // 步骤3：判断Bit3校准位，不为1则执行初始化
    if( (status_byte & AHT20_STATUS_CAL_EN) == 0 )
    {
        // 发送0xBE初始化指令 + 2个固定参数（手册5.4明确要求）
        uint8_t init_buf[3] = {AHT20_CMD_INIT, AHT20_INIT_PARAM1, AHT20_INIT_PARAM2};
        HAL_I2C_Master_Transmit(&hi2c1, AHT20_WRITE_ADDR, init_buf, 3, 100);
        HAL_Delay(20); // 等待初始化完成
    }
}

/**
 * @brief  手册5.5软复位
 */
void AHT20_SoftReset(void)
{
    uint8_t reset_cmd = AHT20_CMD_SOFT_RESET;
    HAL_I2C_Master_Transmit(&hi2c1, AHT20_WRITE_ADDR, &reset_cmd, 1, 100);
    HAL_Delay(AHT20_RESET_WAIT_MS);
}

/**
 * @brief  手册5.4步骤2：触发测量
 * 发送0xAC指令 + 0x33、0x00两个参数
 */
void AHT20_TriggerMeasure(void)
{
    // 触发测量指令帧：0xAC + 0x33 + 0x00（手册5.4步骤2、时序图）
    uint8_t meas_buf[3] = {AHT20_CMD_TRIG_MEAS, AHT20_MEAS_PARAM1, AHT20_MEAS_PARAM2};
    HAL_I2C_Master_Transmit(&hi2c1, AHT20_WRITE_ADDR, meas_buf, 3, 100);
}

/**
 * @brief  手册5.4步骤3、4：读取数据+换算
 * 1. 等待≥75ms，发0x71读状态，确认Bit7=0
 * 2. 发0x71，读取6字节完整数据
 * 3. 拆分20bit温湿度，代入手册公式计算
 */
HAL_StatusTypeDef AHT20_ReadData(AHT20_DataTypeDef *data)
{
    uint8_t status_byte;
    uint8_t recv_buf[6];  // 手册要求读取6字节
    uint8_t cmd = AHT20_CMD_GET_STATUS;
    uint32_t timeout = 0;
    HAL_StatusTypeDef res;

    // 步骤1：强制等待≥75ms（手册注明确要求）
    HAL_Delay(AHT20_MEAS_WAIT_MS);

    // 步骤2：轮询状态位Bit7，直到0（数据就绪）
    while(1)
    {
        // 发0x71读状态字
        res = HAL_I2C_Master_Transmit(&hi2c1, AHT20_WRITE_ADDR, &cmd, 1, 100);
        if(res != HAL_OK) return HAL_ERROR;
        res = HAL_I2C_Master_Receive(&hi2c1, AHT20_READ_ADDR, &status_byte, 1, 100);
        if(res != HAL_OK) return HAL_ERROR;

        // Bit7=0，数据就绪，退出轮询
        if( (status_byte & AHT20_STATUS_BUSY) == 0 ) break;

        // 超时保护，避免死循环
        timeout += 5;
        if(timeout >= 100) return HAL_TIMEOUT;
        HAL_Delay(5);
    }

    // 步骤3：发0x71，读取6字节完整数据（手册5.4步骤3明确要求）
    res = HAL_I2C_Master_Transmit(&hi2c1, AHT20_WRITE_ADDR, &cmd, 1, 100);
    if(res != HAL_OK) return HAL_ERROR;
    res = HAL_I2C_Master_Receive(&hi2c1, AHT20_READ_ADDR, recv_buf, 6, 100);
    if(res != HAL_OK) return HAL_ERROR;

    // 步骤4：严格按照手册时序图拆分20bit原始数据
    // recv_buf[0]：状态字节
    // recv_buf[1]、recv_buf[2]、recv_buf[3]高4位 → 湿度20bit S_RH
    // recv_buf[3]低4位、recv_buf[4]、recv_buf[5] → 温度20bit S_T
    uint32_t S_RH = ( (uint32_t)recv_buf[1] << 12 ) | ( (uint32_t)recv_buf[2] << 4 ) | ( recv_buf[3] >> 4 );
    uint32_t S_T  = ( (uint32_t)(recv_buf[3] & 0x0F) << 16 ) | ( (uint32_t)recv_buf[4] << 8 ) | recv_buf[5];

    // 步骤5：1:1套用手册6.1、6.2的换算公式
    // 湿度公式：RH[%] = (S_RH / 2^20) * 100%
    data->humidity = ( (float)S_RH / (1UL << 20) ) * 100.0f;
    // 温度公式：T[℃] = (S_T / 2^20) * 200 - 50
    data->temperature = ( (float)S_T / (1UL << 20) ) * 200.0f - 50.0f;

    return HAL_OK;
}
