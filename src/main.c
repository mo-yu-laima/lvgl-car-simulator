/**
 * @file main.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#ifndef _DEFAULT_SOURCE
  #define _DEFAULT_SOURCE /* needed for usleep() */
#endif

#include <stdlib.h>
#include <stdio.h>
#ifdef _MSC_VER
  #include <Windows.h>
#else
  #include <unistd.h>
  #include <pthread.h>
#endif
#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"
#include <SDL.h>

#include "hal/hal.h"

#include "ui/ui.h"
#include "AI/AIUI.h"
#include "car_center/car_center_ui.h"


/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();  //lvgl初始化

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(320, 240); //初始化SDL显示与输入设备设置，创建目标屏幕尺寸 240x320

  /* Run the default demo */
  /* To try a different demo or example, replace this with one of: */
  /*lv_demo_benchmark(); //运行的UI界面 */
  /* - lv_demo_stress(); */
  /* - lv_example_label_1(); */
  /* - etc. */
  //ui_init(); //初始化UI界面
  //car_ui_init(); //初始化AIUI界面

  lv_obj_clean(lv_screen_active());
car_center_ui_create(lv_screen_active());






  while(1) {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    uint32_t sleep_time_ms = lv_timer_handler(); //更新UI画面，并且返回下次更新的时间（与FPS相关），还会读取输入设备，触发回调事件（按钮交互后）
    if(sleep_time_ms == LV_NO_TIMER_READY){
	sleep_time_ms =  LV_DEF_REFR_PERIOD;
    }
#ifdef _MSC_VER
    Sleep(sleep_time_ms);  //单片机延迟毫秒
#else
    usleep(sleep_time_ms * 1000);  //window可以延迟微秒
#endif

    //ui_update_time(); //更新时间显示
  }

  return 0;
}


#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/
