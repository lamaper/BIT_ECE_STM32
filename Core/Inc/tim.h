//
// Created by lamaper on 2025/9/2.
//

#ifndef __TIM_H
#define __TIM_H

#include "stm32f1xx_hal.h"      // HAL 基础
#include "stm32f1xx_hal_tim.h"  // TIM HAL

/* 全局句柄（只声明） */
extern TIM_HandleTypeDef htim3; // PWM (RGB)
extern TIM_HandleTypeDef htim4; // 1s 周期中断

/* 初始化 */
void TIM3_PWM_Init(uint16_t arr, uint16_t psc);
void TIM4_1s_Init(uint16_t arr, uint16_t psc);

/* 设置 RGB 占空比：0~arr（arr=自动重装值） */
void LED_SetRGB(uint16_t r, uint16_t g, uint16_t b);

/* 作业5：七彩灯（1s 切换） */
void Rainbow_Init(void);

/* 作业6：四彩呼吸灯（周期 1.5s） */
void Breath_Init(void);

void LED_ChannelTest(void);

#endif

