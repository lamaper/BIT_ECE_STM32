#ifndef __KEY_H
#define __KEY_H

#include "main.h"

/* 按键引脚定义（野火指南者开发板） */
// KEY1 -> PC13
#define KEY1_GPIO_PORT    GPIOC
#define KEY1_GPIO_PIN     GPIO_PIN_13
#define KEY1_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()

// KEY2 -> PA0
#define KEY2_GPIO_PORT    GPIOA
#define KEY2_GPIO_PIN     GPIO_PIN_0
#define KEY2_CLK_ENABLE() __HAL_RCC_GPIOC_CLK_ENABLE()

/* 函数声明 */
void KEY_Init(void);
uint8_t KEY_Scan(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

#endif /* __KEY_H */
    