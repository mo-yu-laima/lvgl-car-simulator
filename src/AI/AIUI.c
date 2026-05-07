#include "AIUI.h"
#include <stdio.h>

/*================ 全局对象 ================*/
static lv_obj_t *screen;
static lv_obj_t *content;

static lv_obj_t *page_home;
static lv_obj_t *page_music;
static lv_obj_t *page_settings;
static lv_obj_t *page_apps;

static lv_obj_t *speed_label;

/*================ 页面切换 ================*/
static void show_page(lv_obj_t *page)
{
    lv_obj_add_flag(page_home, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(page_music, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(page_settings, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(page_apps, LV_OBJ_FLAG_HIDDEN);

    lv_obj_clear_flag(page, LV_OBJ_FLAG_HIDDEN);
}

/*================ 状态栏 ================*/
static void create_status_bar(lv_obj_t *parent)
{
    lv_obj_t *bar = lv_obj_create(parent);
    lv_obj_set_size(bar, 320, 30);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(bar, lv_color_white(), 0);

    lv_obj_t *time = lv_label_create(bar);
    lv_label_set_text(time, "12:30");
    lv_obj_align(time, LV_ALIGN_LEFT_MID, 5, 0);

    lv_obj_t *status = lv_label_create(bar);
    lv_label_set_text(status, LV_SYMBOL_BLUETOOTH " " LV_SYMBOL_WIFI " " LV_SYMBOL_BATTERY_FULL);
    lv_obj_align(status, LV_ALIGN_RIGHT_MID, -5, 0);
}

/*================ 全局车速栏 ================*/
static void create_speed_bar(lv_obj_t *parent)
{
    lv_obj_t *bar = lv_obj_create(parent);
    lv_obj_set_size(bar, 320, 40);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, 30);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(bar, lv_color_white(), 0);

    speed_label = lv_label_create(bar);
    lv_label_set_text(speed_label, "0 km/h");
    lv_obj_center(speed_label);

    lv_obj_set_style_text_font(speed_label, &lv_font_montserrat_20, 0);
}

/*================ HOME 页面 ================*/
static lv_obj_t* create_home_page(lv_obj_t *parent)
{
    lv_obj_t *page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 120);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *label = lv_label_create(page);
    lv_label_set_text(label, "Drive Info");
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 5);

    lv_obj_t *odo = lv_label_create(page);
    lv_label_set_text(odo, "ODO: 12345 km");
    lv_obj_center(odo);

    return page;
}

/*================ MUSIC 页面 ================*/
static void music_play_cb(lv_event_t *e)
{
    static int playing = 0;
    lv_obj_t *label = lv_event_get_user_data(e);

    playing = !playing;

    if(playing)
        lv_label_set_text(label, LV_SYMBOL_PAUSE " Pause");
    else
        lv_label_set_text(label, LV_SYMBOL_PLAY " Play");
}

static lv_obj_t* create_music_page(lv_obj_t *parent)
{
    lv_obj_t *page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 120);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title = lv_label_create(page);
    lv_label_set_text(title, "Music Player");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 5);

    lv_obj_t *btn = lv_btn_create(page);
    lv_obj_set_size(btn, 120, 40);
    lv_obj_center(btn);

    lv_obj_t *label = lv_label_create(btn);
    lv_label_set_text(label, LV_SYMBOL_PLAY " Play");
    lv_obj_center(label);

    lv_obj_add_event_cb(btn, music_play_cb, LV_EVENT_CLICKED, label);

    return page;
}

/*================ SETTINGS 页面 ================*/
static lv_obj_t* create_settings_page(lv_obj_t *parent)
{
    lv_obj_t *page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 120);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title = lv_label_create(page);
    lv_label_set_text(title, "Settings");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 5);

    lv_obj_t *sw = lv_switch_create(page);
    lv_obj_center(sw);

    return page;
}

/*================ APPS 页面 ================*/
static lv_obj_t* create_apps_page(lv_obj_t *parent)
{
    lv_obj_t *page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 120);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *list = lv_list_create(page);
    lv_obj_set_size(list, 300, 100);
    lv_obj_center(list);

    lv_list_add_btn(list, LV_SYMBOL_GPS, "Navigation");
    lv_list_add_btn(list, LV_SYMBOL_AUDIO, "Music");
    lv_list_add_btn(list, LV_SYMBOL_SETTINGS, "Settings");

    return page;
}

/*================ NAV BAR ================*/
static void nav_cb(lv_event_t *e)
{
    int id = (int)lv_event_get_user_data(e);

    if(id == 0) show_page(page_home);
    if(id == 1) show_page(page_music);
    if(id == 2) show_page(page_settings);
    if(id == 3) show_page(page_apps);
}

static void create_nav_bar(lv_obj_t *parent)
{
    lv_obj_t *bar = lv_obj_create(parent);
    lv_obj_set_size(bar, 320, 50);
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_layout(bar, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bar,
                          LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    const char *names[] = {"Home", "Music", "Set", "Apps"};

    for(int i=0;i<4;i++)
    {
        lv_obj_t *btn = lv_btn_create(bar);
        lv_obj_set_size(btn, 70, 40);

        lv_obj_t *label = lv_label_create(btn);
        lv_label_set_text(label, names[i]);
        lv_obj_center(label);

        lv_obj_add_event_cb(btn, nav_cb, LV_EVENT_CLICKED, (void*)i);
    }
}

/*================ 初始化入口 ================*/
void car_ui_init(void)
{
    screen = lv_obj_create(NULL);
    lv_scr_load(screen);

    create_status_bar(screen);
    create_speed_bar(screen);

    content = lv_obj_create(screen);
    lv_obj_set_size(content, 320, 120);
    lv_obj_align(content, LV_ALIGN_TOP_MID, 0, 70);
    lv_obj_clear_flag(content, LV_OBJ_FLAG_SCROLLABLE);

    page_home     = create_home_page(content);
    page_music    = create_music_page(content);
    page_settings = create_settings_page(content);
    page_apps     = create_apps_page(content);

    show_page(page_home);

    create_nav_bar(screen);
}

/*================ 外部接口 ================*/
void car_ui_set_speed(int speed)
{
    char buf[32];
    sprintf(buf, "%d km/h", speed);
    lv_label_set_text(speed_label, buf);
}
