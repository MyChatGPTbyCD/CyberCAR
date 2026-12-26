/**
  ******************************************************************************
  * @file    bsp_time.c
  * @brief   毫秒时间基准（裸机版）
  ******************************************************************************
  */

#include "bsp_time.h"
#include "main.h"

uint32_t bsp_time_ms(void)
{
  return HAL_GetTick();
}

void bsp_time_delay_ms(uint32_t ms)
{
  HAL_Delay(ms);
}
