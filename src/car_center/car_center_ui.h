#ifndef CAR_CENTER_UI_H
#define CAR_CENTER_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

#define CAR_CENTER_UI_WIDTH  320
#define CAR_CENTER_UI_HEIGHT 240

/**
 * Create a compact 320x240 car center-console page.
 *
 * Pass lv_screen_active() or any LVGL container as parent. If parent is NULL,
 * the active screen is used. The returned object is the page root.
 */
lv_obj_t * car_center_ui_create(lv_obj_t * parent);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* CAR_CENTER_UI_H */
