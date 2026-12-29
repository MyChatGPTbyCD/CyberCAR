/**
  ******************************************************************************
  * @file    app_car.c
  * @brief   反转诊断：等 1s -> 两轮反转 5s -> 停 3s -> 循环。
  *
  * 当前验证阶段：APP_CAR_DEMO_DIRECTION = -1，只反转。
  * 正转已验证通过；反转验证通过后再恢复普通演示。
  *
  * 注意：上电或复位后会自己动，测试前请先把车轮架空。
  * 演示只调用 BSP 接口；以后接遥控/传感器时改这里即可。
  ******************************************************************************
  */

#include "app_car.h"
#include "bsp_motor.h"
#include "bsp_time.h"

/* 改成 0：只初始化电机并保持停止，不跑演示。 */
#define APP_CAR_DEMO_ENABLE 1

/* +1：只正转；-1：只反转。每次只验证一个方向。 */
#define APP_CAR_DEMO_DIRECTION (-1)

/* 0..1000，先 60% 占空比；不要一上来就满速。 */
#define APP_CAR_DEMO_SPEED 600

#define APP_CAR_BOOT_WAIT_MS 1000u
#define APP_CAR_RUN_MS       5000u
#define APP_CAR_REPEAT_WAIT_MS 3000u

typedef enum
{
  APP_CAR_STATE_BOOT = 0,
  APP_CAR_STATE_RUN,
  APP_CAR_STATE_DONE
} app_car_state_t;

static app_car_state_t s_state;
static uint32_t s_state_ms;

static void app_car_demo_drive(void)
{
  bsp_motor_set(BSP_MOTOR_LEFT,
                (int16_t)(APP_CAR_DEMO_DIRECTION * APP_CAR_DEMO_SPEED));
  bsp_motor_set(BSP_MOTOR_RIGHT,
                (int16_t)(APP_CAR_DEMO_DIRECTION * APP_CAR_DEMO_SPEED));
}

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
        app_car_demo_drive();
        app_car_enter(APP_CAR_STATE_RUN, now);
      }
      break;

    case APP_CAR_STATE_RUN:
      if (elapsed >= APP_CAR_RUN_MS)
      {
        bsp_motor_stop_all();
        app_car_enter(APP_CAR_STATE_DONE, now);
      }
      break;

    case APP_CAR_STATE_DONE:
      if (elapsed >= APP_CAR_REPEAT_WAIT_MS)
      {
        app_car_demo_drive();
        app_car_enter(APP_CAR_STATE_RUN, now);
      }
      break;

    default:
      break;
  }
}
