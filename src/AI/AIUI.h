#ifndef AI_UI_H
#define AI_UI_H

#include "lvgl/lvgl.h"
#include "lvgl/src/widgets/calendar/lv_calendar.h"
#include "time.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

void car_ui_init(void);

/* 数据更新接口 */
void car_ui_set_speed(int speed);

#endif
