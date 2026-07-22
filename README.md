# STM32 学习项目集

基于 **STM32F103C8T6**（Blue Pill）的 HAL 库学习项目集合，使用 STM32CubeMX + STM32CubeIDE 开发（DEMO 为 CMake 工程）。

## 硬件平台

- 主控：STM32F103C8T6（ARM Cortex-M3，72MHz）
- 调试/烧录：ST-Link（SWD）
- 外设模块：RGB LED、按键、旋钮编码器、舵机、无源蜂鸣器、AHT20 温湿度传感器、SSD1306 OLED（I2C）、HC-SR04 超声波、WS2812 灯带、DRV8833 电机驱动、蓝牙串口模块

## 项目列表

### 外设学习类

| 项目 | 外设 | 功能说明 |
|---|---|---|
| [BREAK](BREAK/) | GPIO + EXTI | 主循环 4 秒翻转绿灯；KEY1 外部中断翻转绿灯 |
| [tim](tim/) | TIM1 编码器 + USART2 | 编码器模式读取旋钮，换算角度并串口打印 |
| [pwm_LED](pwm_LED/) | TIM3 PWM ×3 | RGB 三通道同步呼吸灯 |
| [tim_servo](tim_servo/) | TIM4 PWM | 舵机角度控制（中 → 左 → 右循环） |
| [titim_buzzer](titim_buzzer/) | TIM PWM | 无源蜂鸣器播放《莫愁乡》 |
| [serial](serial/) | USART2 DMA + GPIO | 不定长串口接收回显；2 字节指令控制 RGB LED |
| [BLE](BLE/) | USART3 DMA + GPIO | 蓝牙透传 + 自定义协议帧（帧头+长度+校验和）控制 RGB 灯 |
| [ADC](ADC/) | ADC1 DMA + USART2 | 4 通道 ADC 连续采样串口输出；含 NTC 热敏电阻温度换算 |

### 综合应用类

| 项目 | 自定义模块 | 功能说明 |
|---|---|---|
| [I2C](I2C/) | `aht20` `oled` | AHT20 温湿度采集，OLED 显示 + 串口输出 |
| [RTC](RTC/) | `d_rtc` | RTC 封装为标准 `struct tm` 接口，每秒读取日期时间 |
| [PWM_elec](PWM_elec/) | `drv8833` | DRV8833 直流电机驱动（正反转/衰减模式/调速），按键控速 |
| [distant](distant/) | `oled` | HC-SR04 超声波测距（输入捕获计时），OLED + 串口输出 |
| [WS2812](WS2812/) | `ws2812` `command` `task_light` | TIM+DMA 驱动灯带，串口指令控制，常亮/闪烁/呼吸/彩虹四种灯效 |
| [canlender](canlender/) | `kk_rtc` `kk_knob` `oled` `task_main` | OLED 日历时钟：旋钮调节时间设置，光标闪烁交互 |

### 其他

| 项目 | 说明 |
|---|---|
| [DEMO](DEMO/) | 空白 CMake 模板工程，可作为新项目的脚手架 |

## 学习路线

```
GPIO/EXTI (BREAK)
    → 定时器基础 (tim → pwm_LED → tim_servo → titim_buzzer)
    → 串口通信 (serial → BLE)
    → ADC 采集 (ADC)
    → I2C 传感器 (I2C) / RTC (RTC)
    → 综合应用 (distant → WS2812 → canlender)
```

## 工程结构约定

每个 CubeIDE 工程的标准目录：

```
<Project>/
├── <Project>.ioc        # CubeMX 配置文件（改引脚/外设后重新生成代码）
├── Core/
│   ├── Inc/             # 头文件
│   └── Src/             # main.c 等源文件（用户代码写在 USER CODE 标记内）
├── Drivers/             # HAL 库与 CMSIS（CubeMX 生成，勿改）
└── Debug/               # 构建输出
```

较复杂的项目采用分层结构：

```
├── App/                 # 应用层任务（如 task_light、task_main）
├── Lib/                 # 自定义驱动库（如 ws2812、kk_knob、oled）
└── Core/                # CubeMX 生成的底层初始化
```

## 使用说明

1. 用 STM32CubeIDE **File → Import → Existing Projects into Workspace** 导入对应项目文件夹；
2. 如需修改引脚/外设配置，打开 `.ioc` 文件在 CubeMX 中调整并重新生成代码（用户代码需写在 `USER CODE BEGIN/END` 标记内才不会被覆盖）；
3. 编译后通过 ST-Link 烧录运行。

## 备注

- `canlender` 为 "calendar" 的拼写变体，即日历项目；
- `distant` 为超声波测距项目（distance）；
- 各项目中的 `oled.c`/`font.c` 为同一套 SSD1306 OLED 驱动的复用。
