/**
  ******************************************************************************
  * @file    app_car.c
  * @brief   上电演示：等 1s -> 两轮正转 -> 停。反转暂关，先验证正转。
  *
  * 注意：上电或复位后会自己动，第一次测试请先把车轮架空。
  * 演示只调用 BSP 接口；以后接遥控/传感器时改这里即可。
  ******************************************************************************
  */

#include "app_car.h"
#include "bsp_motor.h"
#include "bsp_time.h"

/* 改成 0：只初始化电机并保持停止，不跑演示。 */
#define APP_CAR_DEMO_ENABLE 1

/* 0：第一轮只验证正转；通过后再改成 1 恢复反转。 */
#define APP_CAR_DEMO_REVERSE 0

/* 0..1000，先 60% 占空比；不要一上来就满速。 */
#define APP_CAR_DEMO_SPEED 600

#define APP_CAR_BOOT_WAIT_MS 1000u
#define APP_CAR_RUN_MS       1500u
#define APP_CAR_STOP_MS      800u

typedef enum
{
  APP_CAR_STATE_BOOT = 0,
  APP_CAR_STATE_FORWARD,
  APP_CAR_STATE_STOP_1,
  APP_CAR_STATE_REVERSE,
  APP_CAR_STATE_STOP_2,
  APP_CAR_STATE_DONE
} app_car_state_t;

static app_car_state_t s_state;
static uint32_t s_state_ms;

static void app_car_enter(app_car_state_t next, uint32_t now)
{
  s_state = next;
  s_state_ms = now;
}

void app_car_init(void)
{
  bsp_motor_init();
  bsp_motor_stop_all();

#if APP_CAR_DEMO_ENABLE
  s_state = APP_CAR_STATE_BOOT;
#else
  s_state = APP_CAR_STATE_DONE;
#endif
  s_state_ms = bsp_time_ms();
}

void app_car_tick(void)
{
  uint32_t now = bsp_time_ms();
  uint32_t elapsed = now - s_state_ms;

  switch (s_state)
  {
    case APP_CAR_STATE_BOOT:
      if (elapsed >= APP_CAR_BOOT_WAIT_MS)
      {
        bsp_motor_set(BSP_MOTOR_LEFT, APP_CAR_DEMO_SPEED);
        bsp_motor_set(BSP_MOTOR_RIGHT, APP_CAR_DEMO_SPEED);
        app_car_enter(APP_CAR_STATE_FORWARD, now);
      }
      break;

    case APP_CAR_STATE_FORWARD:
      if (elapsed >= APP_CAR_RUN_MS)
      {
        bsp_motor_stop_all();
#if APP_CAR_DEMO_REVERSE
        app_car_enter(APP_CAR_STATE_STOP_1, now);
#else
        app_car_enter(APP_CAR_STATE_DONE, now);
#endif
      }
      break;

    case APP_CAR_STATE_STOP_1:
      if (elapsed >= APP_CAR_STOP_MS)
      {
        bsp_motor_set(BSP_MOTOR_LEFT, -APP_CAR_DEMO_SPEED);
        bsp_motor_set(BSP_MOTOR_RIGHT, -APP_CAR_DEMO_SPEED);
        app_car_enter(APP_CAR_STATE_REVERSE, now);
      }
      break;

    case APP_CAR_STATE_REVERSE:
      if (elapsed >= APP_CAR_RUN_MS)
      {
        bsp_motor_stop_all();
        app_car_enter(APP_CAR_STATE_STOP_2, now);
      }
      break;

    case APP_CAR_STATE_STOP_2:
      if (elapsed >= APP_CAR_STOP_MS)
      {
        app_car_enter(APP_CAR_STATE_DONE, now);
      }
      break;

    case APP_CAR_STATE_DONE:
    default:
      break;
  }
}
