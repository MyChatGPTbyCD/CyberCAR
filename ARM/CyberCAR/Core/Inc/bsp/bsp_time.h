/**
  ******************************************************************************
  * @file    bsp_time.h
  * @brief   毫秒时间基准（裸机版用 HAL_GetTick）
  ******************************************************************************
  */
#ifndef __BSP_TIME_H
#define __BSP_TIME_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* 32 位毫秒计数，回绕安全（比较用 (now - last) >= x）。 */
uint32_t bsp_time_ms(void);

/* 只在初始化阶段用的忙等。 */
void bsp_time_delay_ms(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_TIME_H */
