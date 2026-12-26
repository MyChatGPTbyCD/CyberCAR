/**
  ******************************************************************************
  * @file    bsp_motor.c
  * @brief   TB6612FNG 双路直流电机驱动
  *
  * 硬件对应（与 CubeMX 的引脚配置一致）：
  *   左轮 A 路：PWMA=PA0/TIM2_CH1, AIN1=PB12, AIN2=PB13, AO1/AO2 接左电机
  *   右轮 B 路：PWMB=PA1/TIM2_CH2, BIN1=PB14, BIN2=PB15, BO1/BO2 接右电机
  *   STBY=PB0（高电平使能）
  *
  * TIM2: PSC=0, ARR=3599, 72 MHz -> PWM 20 kHz。
  ******************************************************************************
  */

#include "bsp_motor.h"
#include "tim.h"
#include "main.h"

/* ARR=3599，所以比较值写成 3600 (=ARR+1) 时输出恒高，即 100%。 */
#define BSP_MOTOR_PWM_PERIOD 3600u

#define BSP_MOTOR_STBY_PORT GPIOB
#define BSP_MOTOR_STBY_PIN GPIO_PIN_0

/* 若某侧轮子的转向与整车的“前进”相反，把这个宏改 1（或直接对调 AO1/AO2）。 */
#define BSP_MOTOR_LEFT_DIR_INVERT 0
#define BSP_MOTOR_RIGHT_DIR_INVERT 0

typedef struct
{
  GPIO_TypeDef *in1_port;
  uint16_t in1_pin;
  GPIO_TypeDef *in2_port;
  uint16_t in2_pin;
  uint32_t tim_channel;
  uint8_t dir_invert;
} bsp_motor_hw_t;

static const bsp_motor_hw_t s_motor_hw[BSP_MOTOR_COUNT] =
{
  { GPIOB, GPIO_PIN_12, GPIOB, GPIO_PIN_13, TIM_CHANNEL_1, BSP_MOTOR_LEFT_DIR_INVERT },
  { GPIOB, GPIO_PIN_14, GPIOB, GPIO_PIN_15, TIM_CHANNEL_2, BSP_MOTOR_RIGHT_DIR_INVERT }
};

static void motor_coast(bsp_motor_id_t motor)
{
  const bsp_motor_hw_t *hw = &s_motor_hw[motor];

  HAL_GPIO_WritePin(hw->in1_port, hw->in1_pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(hw->in2_port, hw->in2_pin, GPIO_PIN_RESET);
  __HAL_TIM_SET_COMPARE(&htim2, hw->tim_channel, 0u);
}

void bsp_motor_init(void)
{
  /* 先保持 STBY 低，把通道置零后再使能输出。 */
  HAL_GPIO_WritePin(BSP_MOTOR_STBY_PORT, BSP_MOTOR_STBY_PIN, GPIO_PIN_RESET);

  motor_coast(BSP_MOTOR_LEFT);
  motor_coast(BSP_MOTOR_RIGHT);

  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

  HAL_GPIO_WritePin(BSP_MOTOR_STBY_PORT, BSP_MOTOR_STBY_PIN, GPIO_PIN_SET);
}

void bsp_motor_set(bsp_motor_id_t motor, int16_t speed)
{
  const bsp_motor_hw_t *hw;
  int32_t sp = (int32_t)speed;
  uint32_t magnitude;
  uint32_t compare;
  uint8_t forward;

  if (motor >= BSP_MOTOR_COUNT)
  {
    return;
  }

  if (sp > BSP_MOTOR_SPEED_MAX)
  {
    sp = BSP_MOTOR_SPEED_MAX;
  }
  else if (sp < -BSP_MOTOR_SPEED_MAX)
  {
    sp = -BSP_MOTOR_SPEED_MAX;
  }

  if (sp == 0)
  {
    motor_coast(motor);
    return;
  }

  hw = &s_motor_hw[motor];
  magnitude = (uint32_t)(sp < 0 ? -sp : sp);
  compare = (magnitude * BSP_MOTOR_PWM_PERIOD) / BSP_MOTOR_SPEED_MAX;
  forward = (sp > 0) ? 1u : 0u;
  if (hw->dir_invert)
  {
    forward = !forward;
  }

  if (forward)
  {
    HAL_GPIO_WritePin(hw->in1_port, hw->in1_pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(hw->in2_port, hw->in2_pin, GPIO_PIN_RESET);
  }
  else
  {
    HAL_GPIO_WritePin(hw->in1_port, hw->in1_pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(hw->in2_port, hw->in2_pin, GPIO_PIN_SET);
  }

  __HAL_TIM_SET_COMPARE(&htim2, hw->tim_channel, compare);
}

void bsp_motor_stop_all(void)
{
  bsp_motor_set(BSP_MOTOR_LEFT, 0);
  bsp_motor_set(BSP_MOTOR_RIGHT, 0);
}
