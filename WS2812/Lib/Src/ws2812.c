#include "ws2812.h"

#define Code0 30
#define Code1 60
#define CodeReset 0

uint8_t color[LED_COUNT][3] = { 0 };
uint8_t currentColor[LED_COUNT][3] = { 0 };

void WS2812_Set(int index, uint8_t r, uint8_t g, uint8_t b) {
	color[index][0] = r;
	color[index][1] = g;
	color[index][2] = b;
}

void WS2812_SetAll(uint8_t r, uint8_t g, uint8_t b) {
	for (int i = 0; i < LED_COUNT; i++) {
		WS2812_Set(i, r, g, b);
	}
}

void WS2812_Update() {
	static uint16_t data[LED_COUNT * 3 * 8 + 1] = { 0 };

	for (int i = 0; i < LED_COUNT; i++) {
		uint8_t r = color[i][0];
		uint8_t g = color[i][1];
		uint8_t b = color[i][2];

		for (int j = 0; j < 8; j++) {
			data[24 * i + j] = (g & (0x80 >> j)) ? Code1 : Code0;
			data[24 * i + 8 + j] = (r & (0x80 >> j)) ? Code1 : Code0;
			data[24 * i + 16 + j] = (b & (0x80 >> j)) ? Code1 : Code0;
		}
	}
	data[LED_COUNT * 24] = CodeReset;

	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
	__HAL_TIM_SetCounter(&htim3,0);
	HAL_TIM_PWM_Start_DMA(&htim3, TIM_CHANNEL_1, (uint32_t*) data,	sizeof(data) / sizeof(uint16_t));
	memcpy(currentColor, color, sizeof(color));
}

/**
 * @brief 渐变函数
 * @param step 渐变步数
 * @param delay 每步延时，单位ms
 * @note 该函数会将当前颜色渐变到目标颜色，目标颜色由color数组指定 花费时间为step*delay ms
 */
void WS2812_GradientUpdate(int step, uint8_t delay) {
	uint8_t startColor[LED_COUNT][3] = { 0 }; // 保存每个LED当前起始颜色
	float steps[LED_COUNT][3] = { 0 };        // 保存每个颜色通道（R/G/B）的每步变化量
	// 把当前LED灯的颜色保存到startColor数组
	memcpy(startColor, currentColor, sizeof(startColor));
	// 计算每个LED灯每个颜色通道每步需要变化的量
	for (uint8_t i = 0; i < LED_COUNT; i++) {
		for (uint8_t j = 0; j < 3; j++) {
			steps[i][j] = (float) (color[i][j] - startColor[i][j]) / step;
		}
	}
	for (int s = 1; s <= step; s++) {
		for (uint8_t i = 0; i < LED_COUNT; i++) {
			// 计算第s步时，LED灯的R/G/B值
			uint8_t r = startColor[i][0] + steps[i][0] * s;
			uint8_t g = startColor[i][1] + steps[i][1] * s;
			uint8_t b = startColor[i][2] + steps[i][2] * s;
			WS2812_Set(i, r, g, b);
		}
		WS2812_Update();    // 把更新后的颜色发送到LED灯带
		HAL_Delay(delay);   // 每步之间延时，控制渐变速度
	}
}
