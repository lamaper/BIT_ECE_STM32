#include "key.h"

/**
 * @brief 初始化按键GPIO
 */
void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 使能按键对应GPIO时钟
    KEY1_CLK_ENABLE();
    KEY2_CLK_ENABLE();

    // 配置KEY1（PA0，上拉输入）
    GPIO_InitStruct.Pin = KEY1_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;  // 上拉输入，按键按下为低电平
    HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);

    // 配置KEY2（PC13，上拉输入）
    GPIO_InitStruct.Pin = KEY2_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;  // 上拉输入，按键按下为低电平
    HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);
}

/**
 * @brief 按键扫描（带消抖，使用HAL_Delay）
 * @param GPIOx: 按键GPIO端口
 * @param GPIO_Pin: 按键GPIO引脚
 * @retval 1: 按键按下（已消抖），0: 未按下
 */
uint8_t KEY_Scan(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
    static uint8_t key_up = 1;  // 按键松开标志

    if (key_up && (HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET))
    {
        HAL_Delay(20);  // 消抖延时（使用HAL库延迟）
        if (HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
        {
            key_up = 0;  // 标记按键按下
            return 1;    // 返回按下状态
        }
    }
    else if (HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_SET)
    {
        HAL_Delay(20);  // 消抖延时
        if (HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_SET)
        {
            key_up = 1;  // 标记按键松开
        }
    }
    return 0;  // 未按下
}
    