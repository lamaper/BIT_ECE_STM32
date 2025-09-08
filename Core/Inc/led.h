#ifndef __LED_H
#define __LED_H
/**
 * @author lamaper(Guo Jun Qi 1120241725)
 */

#include "main.h"

/* ---------- LED引脚与时钟定义 ---------- */
// 红色LED（LED1）
#define LED1_GPIO_PORT    GPIOB
#define LED1_GPIO_PIN     GPIO_PIN_5
#define LED1_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()

// 绿色LED（LED2）
#define LED2_GPIO_PORT    GPIOB
#define LED2_GPIO_PIN     GPIO_PIN_0
#define LED2_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()

// 蓝色LED（LED3）
#define LED3_GPIO_PORT    GPIOB
#define LED3_GPIO_PIN     GPIO_PIN_1
#define LED3_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()


/* ---------- LED控制宏（低电平点亮） ---------- */
#define LED_ON  GPIO_PIN_RESET  // 低电平点亮
#define LED_OFF GPIO_PIN_SET    // 高电平熄灭

// 基础控制宏
#define LED1_SetState(state) HAL_GPIO_WritePin(LED1_GPIO_PORT, LED1_GPIO_PIN, (state))
#define LED2_SetState(state) HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_GPIO_PIN, (state))
#define LED3_SetState(state) HAL_GPIO_WritePin(LED3_GPIO_PORT, LED3_GPIO_PIN, (state))

// 快捷操作宏
#define LED1_On()  LED1_SetState(LED_ON)
#define LED1_Off() LED1_SetState(LED_OFF)
#define LED1_Toggle() HAL_GPIO_TogglePin(LED1_GPIO_PORT, LED1_GPIO_PIN)

#define LED2_On()  LED2_SetState(LED_ON)
#define LED2_Off() LED2_SetState(LED_OFF)
#define LED2_Toggle() HAL_GPIO_TogglePin(LED2_GPIO_PORT, LED2_GPIO_PIN)

#define LED3_On()  LED3_SetState(LED_ON)
#define LED3_Off() LED3_SetState(LED_OFF)
#define LED3_Toggle() HAL_GPIO_TogglePin(LED3_GPIO_PORT, LED3_GPIO_PIN)

/* ---------- 组合颜色宏 ---------- */
#define LED_Red()    do { LED1_On();  LED2_Off(); LED3_Off(); } while(0)
#define LED_Green()  do { LED1_Off(); LED2_On();  LED3_Off(); } while(0)
#define LED_Blue()   do { LED1_Off(); LED2_Off(); LED3_On();  } while(0)
#define LED_Yellow() do { LED1_On();  LED2_On();  LED3_Off(); } while(0)
#define LED_Purple() do { LED1_On();  LED2_Off(); LED3_On();  } while(0)
#define LED_Cyan()   do { LED1_Off(); LED2_On();  LED3_On();  } while(0)
#define LED_White()  do { LED1_On();  LED2_On();  LED3_On();  } while(0)
#define LED_RGBOff() do { LED1_Off(); LED2_Off(); LED3_Off(); } while(0)

/* ---------- 函数声明 ---------- */
void LED_Init(void);


#endif /* __LED_H */