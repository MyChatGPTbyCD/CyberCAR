/**
  ******************************************************************************
  * @file    bsp_motor.h
  * @brief   TB6612FNG 双路直流电机驱动（左轮=A 路，右轮=B 路）
  ******************************************************************************
  */
#ifndef __BSP_MOTOR_H
#define __BSP_MOTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* 速度量程：±BSP_MOTOR_SPEED_MAX 对应 ±100% 占空比。 */
#define BSP_MOTOR_SPEED_MAX 1000

typedef enum
{
  BSP_MOTOR_LEFT = 0,
  BSP_MOTOR_RIGHT = 1,
  BSP_MOTOR_COUNT
} bsp_motor_id_t;

void bsp_motor_init(void);

/* speed > 0 前进，speed < 0 后退，0 = 停止（滑行）。超量程会自动限幅。 */
void bsp_motor_set(bsp_motor_id_t motor, int16_t speed);

void bsp_motor_stop_all(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_MOTOR_H */
