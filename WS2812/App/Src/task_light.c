#include "task_light.h"
#include "math.h"

#define LightMode_Normal	0x01
#define LightMode_Flash		0x02
#define LightMode_Breath	0x03
#define LightMode_Rainbow	0x04

uint8_t colors[LED_COUNT][3] = { 0 };

void LightTaskLoop() {
	static int loopTime;

	static uint8_t command[128];
	uint8_t length = 0;
	static uint8_t type = 0;
	length = Command_GetCommand(command);
	if (length > 0) {
//		if (command[2] == 0x01){
//		if (command[2] == LightMode_Normal){
		type = command[2];
		if (type == LightMode_Normal) {
			for (uint8_t i = 0; i < LED_COUNT; i++) {
				WS2812_Set(i, command[3 + 3 * i], command[3 + 3 * i + 1],
						command[3 + 3 * i + 2]);
			}
			WS2812_Update();
		}

	}

	if (loopTime == HAL_GetTick()) return; // 防止同一毫秒内多次执行下面的程序

	if (type == LightMode_Flash) { // 闪光模式
		loopTime = HAL_GetTick();
		if (loopTime % 1000 == 0) {
			for (uint8_t i = 0; i < LED_COUNT; i++) {
				WS2812_Set(i, command[3 + 3 * i], command[3 + 3 * i + 1], command[3 + 3 * i + 2]);
			}
			WS2812_Update();
		} else if (loopTime % 500 == 0) {
			for (uint8_t i = 0; i < LED_COUNT; i++) {
				WS2812_Set(i, 0x00, 0x00, 0x00);
			}
			WS2812_Update();
		}
	} else if (type == LightMode_Breath) { // 呼吸模式
		for (int i = 0; i < LED_COUNT; i++) {
			WS2812_Set(i, command[3 + 3 * i], command[3 + 3 * i + 1], command[3 + 3 * i + 2]);
		}
		WS2812_GradientUpdate(500, 2);
		for (int i = 0; i < LED_COUNT; i++) {
			WS2812_Set(i, 0, 0, 0);
		}
		WS2812_GradientUpdate(500, 2);
	} else if (type == LightMode_Rainbow){ // 彩虹模式
		loopTime = HAL_GetTick();
		for (int i = 0; i < LED_COUNT; i++) {
			// 为每颗灯计算RGB值，使用sin近似效果，加入相位差和时间差
			// 相位差通过i*30实现每颗灯间隔30度，时间差通过time+i*10实现依次点亮
			uint8_t r = (uint8_t)((sin((loopTime/50 + i * 10) * 0.05 + i * 30 * 0.0174) + 1) * 127);         // 红
			uint8_t g = (uint8_t)((sin((loopTime/50 + i * 10) * 0.05 + i * 30 * 0.0174 + 2.094) + 1) * 127); // 绿，+120度
			uint8_t b = (uint8_t)((sin((loopTime/50 + i * 10) * 0.05 + i * 30 * 0.0174 + 4.188) + 1) * 127); // 蓝，+240度
			WS2812_Set(i, r, g, b); // 设置每颗灯的颜色
		}
		WS2812_Update();
	}
}
