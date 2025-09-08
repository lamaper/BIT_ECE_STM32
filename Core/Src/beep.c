#include "beep.h"

/* 蜂鸣器GPIO初始化：配置为推挽输出 */
void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能蜂鸣器GPIO时钟 */
    BEEP_GPIO_CLK_ENABLE();

    /* 配置蜂鸣器引脚为推挽输出 */
    GPIO_InitStruct.Pin = BEEP_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   // 推挽输出
    GPIO_InitStruct.Pull = GPIO_NOPULL;           // 无上下拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;  // 低速
    HAL_GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStruct);

    /* 初始状态：蜂鸣器关闭 */
    BEEP_Off();
}

/* 蜂鸣器鸣响+LED同步逻辑：n次短鸣(0.25s) + 1次长鸣(1s) */
void BEEP_AlarmWithLED(uint8_t n)
{
    uint8_t i;

    /* 计算n：n = mod(学号末位,5) + 1 →
     * 我的学号末位为5，即n = 5%5 +1 = 1 */
    n = (n % 5) + 1;

    /* 执行n次“短鸣+间隔” */
    for (i = 0; i < n; i++)
    {
        BEEP_On();   // 蜂鸣器响
        LED1_On();   // 红色LED亮
        HAL_Delay(250);  // 短鸣持续0.25s

        BEEP_Off();  // 蜂鸣器关
        LED1_Off();  // 红色LED灭
        HAL_Delay(1000); // 短鸣间隔1s
    }

    /* 执行1次“长鸣” */
    BEEP_On();
    LED1_On();
    HAL_Delay(1000); // 长鸣持续1s

    /* 结束后关闭蜂鸣器和LED */
    BEEP_Off();
    LED1_Off();
}