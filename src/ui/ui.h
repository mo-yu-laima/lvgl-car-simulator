#ifndef UI_H
#define UI_H

#include "lvgl/lvgl.h"
#include "lvgl/src/widgets/calendar/lv_calendar.h"
#include "time.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*======================
 * UI初始化
 *======================*/
/**
 * @brief UI系统初始化（创建并加载主界面）
 */
void ui_init(void);


/*======================
 * 页面创建接口
 *======================*/
/**
 * @brief 创建主界面（Home）
 *
 * @return lv_obj_t* 返回创建好的屏幕对象
 */
lv_obj_t* ui_create_home(void);

/*======================
    * 状态更新接口
    *======================*/
void ui_set_bt_status(bool connected);
void ui_update_time(void);



#endif
