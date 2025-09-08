//
// Created by lamaper on 2025/9/2.
//

#include "tim.h"
#include "math.h"

TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* ---------- 模式选择 ---------- */
typedef enum { MODE_NONE = 0, MODE_RAINBOW, MODE_BREATH } TimerMode_t;
static TimerMode_t g_mode = MODE_NONE;

/** --------------------------------------------------------------------------
 * TIM3：PWM 输出 (RGB)
 * - 部分重映射：CH2->PB5 (R), CH3->PB0 (G), CH4->PB1 (B)
 * - 示例参数：ARR=999, PSC=7 → 1kHz
 * - 本板为“低电平点亮”，故 PWM 极性设为“有效低”
 * -------------------------------------------------------------------------- */
void TIM3_PWM_Init(uint16_t arr, uint16_t psc)
{
    __HAL_RCC_TIM3_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();

    /* TIM3 部分重映射: CH2->PB5, CH3->PB0, CH4->PB1 */
    __HAL_AFIO_REMAP_TIM3_PARTIAL();

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    /* R/G/B 对应引脚 */
    GPIO_InitStruct.Pin = GPIO_PIN_5; HAL_GPIO_Init(GPIOB, &GPIO_InitStruct); // CH2 → PB5 → R
    GPIO_InitStruct.Pin = GPIO_PIN_0; HAL_GPIO_Init(GPIOB, &GPIO_InitStruct); // CH3 → PB0 → G
    GPIO_InitStruct.Pin = GPIO_PIN_1; HAL_GPIO_Init(GPIOB, &GPIO_InitStruct); // CH4 → PB1 → B

    /* TIM3 基本参数 */
    htim3.Instance = TIM3;
    htim3.Init.Prescaler         = psc;
    htim3.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim3.Init.Period            = arr;
    htim3.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_PWM_Init(&htim3);

    /* 三路 PWM 通道配置：有效低（低电平点亮，数值越大越亮） */
    TIM_OC_InitTypeDef sOC = {0};
    sOC.OCMode     = TIM_OCMODE_PWM1;
    sOC.Pulse      = 0;
    sOC.OCPolarity = TIM_OCPOLARITY_LOW;      // ★ 有效低
    sOC.OCFastMode = TIM_OCFAST_DISABLE;

    HAL_TIM_PWM_ConfigChannel(&htim3, &sOC, TIM_CHANNEL_2); // R
    HAL_TIM_PWM_ConfigChannel(&htim3, &sOC, TIM_CHANNEL_3); // G
    HAL_TIM_PWM_ConfigChannel(&htim3, &sOC, TIM_CHANNEL_4); // B

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
}

/** --------------------------------------------------------------------------
 * TIM4：基础定时（节拍器）
 * PSC=7999, ARR=999 → 1s；PSC=7999, ARR=99 → 0.1s
 * -------------------------------------------------------------------------- */
void TIM4_Base_Init(uint16_t arr, uint16_t psc)
{
    __HAL_RCC_TIM4_CLK_ENABLE();

    htim4.Instance = TIM4;
    htim4.Init.Prescaler         = psc;
    htim4.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim4.Init.Period            = arr;
    htim4.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&htim4);

    HAL_TIM_Base_Start_IT(&htim4);
    HAL_NVIC_SetPriority(TIM4_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM4_IRQn);
}

/** --------------------------------------------------------------------------
 * 公共：设置 RGB 占空比（0..ARR）
 * 一一对应：CH2=R, CH3=G, CH4=B
 * 有效低已在通道极性中处理，这里“数值越大越亮”
 * -------------------------------------------------------------------------- */
void LED_SetRGB(uint16_t r, uint16_t g, uint16_t b)
{
    const uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim3);

    if (r > ARR) r = ARR;
    if (g > ARR) g = ARR;
    if (b > ARR) b = ARR;

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, r); // R -> PB5
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, g); // G -> PB0
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, b); // B -> PB1
}

/* ==========================================================================
 * 作业5：七彩灯（1s 切换，红→橙→黄→绿→青→蓝→紫）
 * ========================================================================== */
static uint8_t rainbow_state = 0;

void Rainbow_Init(void)
{
    TIM4_Base_Init(999, 7999);  // 1s 节拍
    rainbow_state = 0;
    g_mode = MODE_RAINBOW;
}

static void Rainbow_Update(void)
{
    const uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim3);

    switch (rainbow_state)
    {
        case 0: LED_SetRGB(ARR,   0,   0); break;        // 红
        case 1: LED_SetRGB(ARR, ARR/2, 0); break;        // 橙 = 红 + 半绿
        case 2: LED_SetRGB(ARR, ARR,   0); break;        // 黄 = 红 + 绿
        case 3: LED_SetRGB(  0, ARR,   0); break;        // 绿
        case 4: LED_SetRGB(  0, ARR, ARR); break;        // 青 = 绿 + 蓝
        case 5: LED_SetRGB(  0,   0, ARR); break;        // 蓝
        case 6: LED_SetRGB(ARR,   0, ARR); break;        // 紫 = 红 + 蓝
    }
    rainbow_state = (rainbow_state + 1) % 7;
}

/* ==========================================================================
 * 作业6：四彩呼吸灯（周期 1.x s，示例：1.5s；步长 ≤0.2s，示例：0.1s）
 * ========================================================================== */
#define BREATH_PERIOD 1.5f
#define BREATH_DT     0.1f

static uint16_t breath_step  = 0;
static uint8_t  breath_color = 0;

void Breath_Init(void)
{
    TIM4_Base_Init(99, 7999);  // 0.1s 节拍
    breath_step  = 0;
    breath_color = 0;
    g_mode = MODE_BREATH;
}

static void Breath_Update(void)
{
    const uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim3);
    const uint16_t steps_per_cycle = (uint16_t)(BREATH_PERIOD / BREATH_DT); // 例如1.5/0.1=15

    float x    = (float)breath_step / (float)steps_per_cycle;       // 0..1
    float duty = (1.0f - cosf(2.0f * (float)M_PI * x)) * 0.5f;      // 余弦曲线 0..1
    uint16_t v = (uint16_t)(duty * ARR);

    switch (breath_color)
    {
        case 0: LED_SetRGB(v, 0, 0);           break;  // 红
        case 1: LED_SetRGB(0, v, 0);           break;  // 绿
        case 2: LED_SetRGB(0, 0, v);           break;  // 蓝
        case 3: LED_SetRGB(v, v, v);           break;  // 白
        default: break;
    }

    breath_step++;
    if (breath_step >= steps_per_cycle)
    {
        breath_step  = 0;
        breath_color = (breath_color + 1) % 4; // 红→绿→蓝→白
    }
}

/* --------------------------------------------------------------------------
 * 唯一的 HAL 回调：根据模式分发
 * -------------------------------------------------------------------------- */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM4) return;

    switch (g_mode)
    {
        case MODE_RAINBOW: Rainbow_Update(); break;
        case MODE_BREATH:  Breath_Update();  break;
        default: break;
    }
}

/* --------------------------------------------------------------------------
 * 单色/混色自检：确认三通道映射与极性
 * -------------------------------------------------------------------------- */
void LED_ChannelTest(void)
{
    const uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim3);

    LED_SetRGB(ARR, 0,   0);   HAL_Delay(800); // 红
    LED_SetRGB(0,   ARR, 0);   HAL_Delay(800); // 绿
    LED_SetRGB(0,   0,   ARR); HAL_Delay(800); // 蓝

    LED_SetRGB(ARR, ARR, 0);   HAL_Delay(800); // 黄
    LED_SetRGB(0,   ARR, ARR); HAL_Delay(800); // 青
    LED_SetRGB(ARR, 0,   ARR); HAL_Delay(800); // 紫
    LED_SetRGB(ARR, ARR, ARR); HAL_Delay(800); // 白
    LED_SetRGB(0,   0,   0);   HAL_Delay(800); // 灭
}
