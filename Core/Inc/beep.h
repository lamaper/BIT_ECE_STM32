#ifndef __BEEP_H
#define __BEEP_H

#include "main.h"
#include "led.h"
// 用于控制红色LED（LED1）

/* ---------- 蜂鸣器硬件配置 ---------- */
#define BEEP_GPIO_PORT        GPIOA                   /* 蜂鸣器GPIO端口 */
#define BEEP_GPIO_PIN         GPIO_PIN_8              /* 蜂鸣器GPIO引脚 */
#define BEEP_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()  /* 蜂鸣器时钟使能 */

/* 蜂鸣器控制宏（高电平触发鸣响） */
#define BEEP_ON  GPIO_PIN_SET
#define BEEP_OFF GPIO_PIN_RESET
#define BEEP_SetState(state) HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_GPIO_PIN, (state))
#define BEEP_On()  BEEP_SetState(BEEP_ON)
#define BEEP_Off() BEEP_SetState(BEEP_OFF)

/* 函数声明 */
void BEEP_Init(void);                    // 蜂鸣器GPIO初始化
void BEEP_AlarmWithLED(uint8_t n);       // 1次短鸣 + 1次长鸣（同步红色LED亮灭）

#endif /* __BEEP_H */