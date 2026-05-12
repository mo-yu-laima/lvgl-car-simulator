#include "ui.h"

/*====================
* 车速和里程
====================*/
// static lv_obj_t* content = NULL;   // 内容区容器
static lv_obj_t* label_speed = NULL;  // 车速标签
static lv_obj_t* label_mileage = NULL;  // 里程标签

/*======================
 * 状态栏组件（蓝牙、WiFi、电池、时间）
 *======================*/
static bool bt_connected = false;   // 蓝牙连接状态
static lv_obj_t* bt_label = NULL;  // 蓝牙状态标签

static bool wifi_connected = false; // WiFi连接状态
static lv_obj_t* wifi_label = NULL;    // WiFi状态标签
static lv_obj_t* battery_icon = NULL;  // 电池图标标签
static lv_obj_t* battery_text = NULL;  // 电池百分比文本标签
static int battery_percent = 100;   // 电池电量百分比（0-100）

static lv_obj_t* time_label = NULL;  // 时间标签

typedef struct {
    lv_obj_t* calendar;
    lv_obj_t* title;
    int year;
    int month;
} cal_ctx_t;     // 日历上下文结构体，用于存储日历组件的上下文信息


/*======================
 * 底部导航栏组件
 *======================*/
static lv_obj_t* page_app = NULL;
static lv_obj_t* page_set = NULL;

/*======================
 * 应用页面组件
 *======================*/
static lv_obj_t* page_music = NULL;
static lv_obj_t* page_ac = NULL;
static lv_obj_t* page_light = NULL;
static lv_obj_t* page_can = NULL;
static lv_obj_t* page_battery = NULL;
static lv_obj_t* page_env = NULL;

/*======================
 * 音乐页面组件
 *======================*/
static lv_obj_t* music_bar = NULL;
static lv_obj_t* play_label = NULL;
static int music_playing = 0;

/*======================
 * 空调AC页面组件
 *======================*/
static int temp = 22;
static int fan = 3;
static int ac_on = 1;

static lv_obj_t* label_temp;
static lv_obj_t* label_fan;

/*======================
 * 灯光页面组件
 *======================*/
static int light_on = 1;
static int light_value = 60;

static lv_obj_t* slider_light;

/*======================
 * CAN页面组件
 *======================*/
static int can_connected = 1;
static int can_rx = 1200;
static int can_tx = 980;

/*======================
 * 电池页面组件
 *======================*/
static int battery_charging = 0;

/*======================
 * 环境页面组件
 *======================*/
static int env_temp = 26;
static int env_humi = 55;
static int weather_type = 0; // 0=Sunny 1=Cloudy 2=Rain

static lv_obj_t* label_temp = NULL;
static lv_obj_t* label_weather = NULL;
static lv_obj_t* label_humi = NULL;
static lv_obj_t* label_air = NULL;

/*======================
 * 按钮组件样式
 *======================*/
void btn_style(lv_obj_t* btn , lv_color_t border_color , lv_color_t bg_color1 , lv_color_t bg_color2 , lv_color_t shadow_color)
{
    // 添加细边框
    lv_obj_set_style_border_width(btn, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(btn, border_color, LV_PART_MAIN);

    // 使用渐变色增加视觉层次
    lv_obj_set_style_bg_color(btn, bg_color1, LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(btn, bg_color2, LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(btn, LV_GRAD_DIR_VER, LV_PART_MAIN);

    // 添加阴影增加立体感
    lv_obj_set_style_shadow_width(btn, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(btn, shadow_color, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(btn, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(btn, 4, LV_PART_MAIN);
}



/*------------------------------------------------底部导航栏组件事件回调---------------------------------------------------------------*/



/*======================
 * 底部导航栏组件事件回调
 *======================*/
static void show_page(lv_obj_t* page);
static lv_obj_t* create_app_page(lv_obj_t* parent);

static void nav_event_cb(lv_event_t* e)
{
    const char* name = (const char*)lv_event_get_user_data(e);
    // 获取点击的导航栏按钮名称
    lv_obj_t* btn = lv_event_get_target(e);
    lv_obj_t* bar = lv_obj_get_parent(btn);
    lv_obj_t* scr= lv_obj_get_parent(bar);

    if(name == NULL) return;

    printf("[NAV] %s clicked\r\n", name);

    if(strcmp(name, "APP") == 0)
    {
        if(page_app == NULL)
        {
            page_app = create_app_page(scr);
        }
        show_page(page_app);
    }
    else if(btn == page_set)
    {

    }
}



/*------------------------------------------------应用界面及其内部APP的事件回调-------------------------------------------------------*/



/*======================
 * 应用页面组件事件回调
 *======================*/
static lv_obj_t* create_music_page(lv_obj_t* parent);
static lv_obj_t* create_ac_page(lv_obj_t* parent);
static lv_obj_t* create_light_page(lv_obj_t* parent);
static lv_obj_t* create_can_page(lv_obj_t* parent);
static lv_obj_t* create_battery_page(lv_obj_t* parent);
static lv_obj_t* create_env_page(lv_obj_t* parent);

static void app_event_cb(lv_event_t* e)
{
    const char* app = lv_event_get_user_data(e);
    lv_obj_t* btn = lv_event_get_target(e);
    lv_obj_t* page = lv_obj_get_parent(btn);
    lv_obj_t* scr = lv_obj_get_parent(page);

    if(strcmp(app, "music") == 0)
    {
        printf("Music clicked\r\n");

        if(page_music == NULL)
        {
            page_music = create_music_page(scr);
        }

        show_page(page_music);

    }
    else if(strcmp(app, "ac") == 0)
    {
        printf("AC clicked\r\n");

        if(page_ac == NULL)
        {
            page_ac = create_ac_page(scr);
        }

        show_page(page_ac);
    }
    else if(strcmp(app, "light") == 0)
    {
        printf("Light clicked\r\n");

        if(page_light == NULL)
        {
            page_light = create_light_page(scr);
        }

        show_page(page_light);

    }
    else if(strcmp(app, "can") == 0)
    {
        printf("CAN clicked\r\n");
        if(page_can == NULL)
        {
            page_can = create_can_page(scr);
        }
        show_page(page_can);
    }
    else if(strcmp(app, "battery") == 0)
    {
        printf("Battery clicked\r\n");
        if(page_battery == NULL)
        {
            page_battery = create_battery_page(scr);
        }
        show_page(page_battery);
    }
    else if(strcmp(app, "env") == 0)
    {
        printf("Env clicked\r\n");
        if(page_env == NULL)
        {
            page_env = create_env_page(scr);
        }
        show_page(page_env);
    }
    else if(strcmp(app, "close") == 0)
    {
        printf("Close clicked\r\n");
        if(page_app)   lv_obj_add_flag(page_app, LV_OBJ_FLAG_HIDDEN);
    }
}

/*======================
 * 音乐页面组件事件回调
 *======================*/
static void music_event_cb(lv_event_t* e)
{
    const char* name = (const char*)lv_event_get_user_data(e);
    if(name == NULL) return;

    if(strcmp(name, "PLAY") == 0)
    {
        music_playing = !music_playing;

        if(music_playing)
            lv_label_set_text(play_label, LV_SYMBOL_PAUSE);
        else
            lv_label_set_text(play_label, LV_SYMBOL_PLAY);
    }
    else if(strcmp(name, "NEXT") == 0)
    {
        printf("Next clicked\r\n");
    }
    else if(strcmp(name, "PREV") == 0)
    {
        printf("Prev clicked\r\n");
    }
    else if(strcmp(name, "CLOSE") == 0)
    {
        printf("Close clicked\r\n");
        lv_obj_del_async(page_music);
        page_music = NULL;
    }
}

/*======================
 * 空调AC页面组件事件回调
 *======================*/
static void ac_event_cb(lv_event_t* e)
{
    const char* name = (const char*)lv_event_get_user_data(e);
    if(name == NULL) return;

    if(strcmp(name, "ac_toggle") == 0)
    {
        lv_obj_t* btn = lv_event_get_target(e);
        ac_on = !ac_on;

        if(ac_on)
            lv_obj_set_style_bg_color(btn, lv_color_hex(0x3B82F6), 0);
        else
            lv_obj_set_style_bg_color(btn, lv_color_hex(0x9CA3AF), 0);
    }
    else if(strcmp(name, "page_close") == 0)
    {
        printf("AC Close\r\n");
        lv_obj_del_async(page_ac);
        page_ac = NULL;
    }
    else if(strcmp(name, "temp_up") == 0)
    {
        if(temp < 30) temp++;
        char buf[16];
        sprintf(buf, "%d°C", temp);
        lv_label_set_text(label_temp, buf);
    }
    else if(strcmp(name, "temp_down") == 0)
    {
        if(temp > 16) temp--;
        char buf[16];
        sprintf(buf, "%d°C", temp);
        lv_label_set_text(label_temp, buf);
    }
    else if(strcmp(name, "fan_up") == 0)
    {
        if(fan < 5) fan++;

        char buf[32] = "Fan: ";
        for(int i = 0; i < fan; i++)
            strcat(buf, "|");

        lv_label_set_text(label_fan, buf);
    }
    else if(strcmp(name, "fan_down") == 0)
    {
        if(fan > 0) fan--;

        printf("Fan down\r\n", fan);

        char buf[32] = "Fan: ";
        for(int i = 0; i < fan; i++)
            strcat(buf, "|");

        lv_label_set_text(label_fan, buf);
    }

}

/*======================
 * 灯光页面组件事件回调
 *======================*/
static void light_event_cb(lv_event_t* e)
{
    const char* name = (const char*)lv_event_get_user_data(e);
    if(name == NULL) return;

    if(strcmp(name, "page_close") == 0)
    {
        printf("Back to APP\r\n");
        show_page(page_app);
    }
    else if(strcmp(name, "light_switch") == 0)
    {
        lv_obj_t* sw = lv_event_get_target(e);
        light_on = lv_obj_has_state(sw, LV_STATE_CHECKED);

        if(light_on)
        {
            printf("Light ON\r\n");

            lv_obj_clear_state(slider_light, LV_STATE_DISABLED);
        }
        else
        {
            printf("Light OFF\r\n");

            lv_obj_add_state(slider_light, LV_STATE_DISABLED);
        }
    }
    else if(strcmp(name, "light_slider") == 0)
    {
        lv_obj_t* slider = lv_event_get_target(e);
        light_value = lv_slider_get_value(slider);

        printf("Brightness: %d%%\r\n", light_value);
    }
}

/*======================
 * CAN页面组件事件回调
 *======================*/
static void can_event_cb(lv_event_t* e)
{
    printf("Back to APP\r\n");

    show_page(page_app);
}

/*======================
 * 电池页面组件事件回调
 *======================*/
static void battery_event_cb(lv_event_t* e)
{
    printf("Back to APP\r\n");

    show_page(page_app);
}

/*======================
 * 环境页面组件事件回调
 *======================*/
static void env_event_cb(lv_event_t* e)
{
    printf("Back to APP\r\n");

    show_page(page_app);
}



/*------------------------------------------------通知栏组件点击事件回调-------------------------------------------------------*/



/*======================
 * 通知栏时间标签点击事件回调
 *======================*/
static void show_calendar_popup(void);
static void update_calendar(cal_ctx_t* ctx);
static void anim_scale_cb(void* obj, int32_t v);

/*时间标签点击事件回调*/
static void time_event_cb(lv_event_t* e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t* obj = lv_event_get_target(e);

    if(code == LV_EVENT_PRESSED)
    {
        /* 按下 → 缩小 */
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, obj);
        lv_anim_set_values(&a, 100, 90);
        lv_anim_set_time(&a, 80);
        lv_anim_set_exec_cb(&a, anim_scale_cb);
        lv_anim_start(&a);
    }
    else if(code == LV_EVENT_RELEASED)
    {
        /* 松开 → 恢复 */
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, obj);
        lv_anim_set_values(&a, 90, 100);
        lv_anim_set_time(&a, 80);
        lv_anim_set_exec_cb(&a, anim_scale_cb);
        lv_anim_start(&a);

        /* 再弹出日历 */
        show_calendar_popup();
    }
}

/*关闭日历弹窗事件回调*/
static void close_popup_cb(lv_event_t* e)
{
    lv_obj_t* mask = lv_event_get_target(e);    // 获取事件目标对象（蒙版层）
    lv_obj_del_async(mask);    // 删除蒙版层对象
}

/*上一个月点击事件回调*/
static void prev_month_cb(lv_event_t* e)
{
    cal_ctx_t* ctx = lv_event_get_user_data(e);

    ctx->month--;
    if(ctx->month < 1)
    {
        ctx->month = 12;
        ctx->year--;
    }

    update_calendar(ctx);
}

/*下一个月点击事件回调*/
static void next_month_cb(lv_event_t* e)
{
    cal_ctx_t* ctx = lv_event_get_user_data(e);

    ctx->month++;
    if(ctx->month > 12)
    {
        ctx->month = 1;
        ctx->year++;
    }

    update_calendar(ctx);
}

/*====================
 * 日历弹窗动画回调
 *====================*/
/*日历弹窗动画缩放回调*/
static void anim_scale_cb(void* obj, int32_t v)
{
    /* v: 100 → 正常，95 → 缩小 */
    lv_obj_set_style_transform_zoom(obj, v * 256 / 100, 0);
}

/*日历弹窗动画透明度回调*/
static void anim_opa_cb(void* obj, int32_t value)
{
    /* 控制透明度动画 */
    lv_obj_set_style_opa(obj, value, LV_PART_MAIN); //这个value就是前面设置的动画初始值和结束值（这个函数并不是只调用一次，是根据动画的运行时间来调用的）
}

/*日历弹窗动画大小回调*/
static void anim_size_cb(void* obj, int32_t value)

{
    /* 控制缩放动画（保持比例） */
    lv_obj_set_size(obj, value, value * 0.72);  // 保持比例缩放
    lv_obj_center(obj);
}

/*====================
 * 蓝牙状态标签点击事件回调
 *====================*/
static void bl_event_cb(lv_event_t* e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t* obj = lv_event_get_target(e);

    if(code == LV_EVENT_PRESSED)
    {
        /* 按下 → 缩小 */
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, obj);
        lv_anim_set_values(&a, 100, 90);
        lv_anim_set_time(&a, 90);
        lv_anim_set_exec_cb(&a, anim_scale_cb);
        lv_anim_start(&a);
    }
    else if(code == LV_EVENT_RELEASED)
    {
        /* 松开 → 恢复 */
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, obj);
        lv_anim_set_values(&a, 90, 100);
        lv_anim_set_time(&a, 90);
        lv_anim_set_exec_cb(&a, anim_scale_cb);
        lv_anim_start(&a);

        printf("[BL] clicked\r\n");
    }
}

/*====================
 * WiFi状态标签点击事件回调
 *====================*/
static void wifi_event_cb(lv_event_t* e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t* obj = lv_event_get_target(e);

    if(code == LV_EVENT_PRESSED)
    {
        /* 按下 → 缩小 */
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, obj);
        lv_anim_set_values(&a, 100, 90);
        lv_anim_set_time(&a, 90);
        lv_anim_set_exec_cb(&a, anim_scale_cb);
        lv_anim_start(&a);
    }
    else if(code == LV_EVENT_RELEASED)
    {
        /* 松开 → 恢复 */
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, obj);
        lv_anim_set_values(&a, 90, 100);
        lv_anim_set_time(&a, 90);
        lv_anim_set_exec_cb(&a, anim_scale_cb);
        lv_anim_start(&a);

        printf("[BL] clicked\r\n");
    }
}



/*------------------------------------------------通知栏组件界面设计函数-------------------------------------------------------*/



/*======================
 * 状态栏组件
 *======================*/
static lv_obj_t* create_status_bar(lv_obj_t* parent)
{
    // ===== 容器 =====
    lv_obj_t* bar = lv_obj_create(parent);  // 创建状态栏容器
    lv_obj_set_size(bar, 360, 40);  // 设置状态栏尺寸

    // 样式
    lv_obj_set_style_border_width(bar, 0, 0);  // 状态栏无边框
    lv_obj_set_style_radius(bar, 0, 0);  // 状态栏无圆角
    lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);  // 状态栏背景色(灰色)
    lv_obj_set_style_bg_opa(bar, LV_OPA_50, LV_PART_MAIN);  // 状态栏背景透明度为50%

    /*========== 左侧：时间 ==========*/
    time_label = lv_label_create(bar);  // 创建一个表格
    //没有特殊设置就默认位置在0，0，也就是左上角了

    /* 初始显示 */
    lv_label_set_text(time_label, "00:00");  // 设置表格文字内容

    lv_obj_set_style_text_color(time_label, lv_color_black(), 0);    // 设置时间标签文字颜色为黑色
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_14, 0);    // 设置时间标签文字为14px Montserrat 字体

    lv_obj_add_flag(time_label, LV_OBJ_FLAG_CLICKABLE);    // 设置时间标签为可点击
    lv_obj_add_event_cb(time_label, time_event_cb, LV_EVENT_ALL, NULL);    // 添加时间标签点击事件回调

    /*========== 右侧容器（关键）==========*/
    lv_obj_t* right_cont = lv_obj_create(bar);

    // 尺寸 & 对齐
    lv_obj_set_size(right_cont, LV_SIZE_CONTENT, LV_SIZE_CONTENT);  // 设置右侧容器尺寸为内容尺寸
    lv_obj_align(right_cont, LV_ALIGN_RIGHT_MID, -10, 0);  // 右侧容器居中对齐，后向左偏移10px

    // 去样式
    lv_obj_set_style_bg_opa(right_cont, LV_OPA_TRANSP, LV_PART_MAIN);  // 右侧容器背景透明
    lv_obj_set_style_border_width(right_cont, 0, 0);     // 右侧容器无边框

    // ===== 开启 Flex 横向布局 =====
    lv_obj_set_layout(right_cont, LV_LAYOUT_FLEX);  // 设置右侧容器布局为 Flex
    lv_obj_set_flex_flow(right_cont, LV_FLEX_FLOW_ROW); //设置为横向布局

    // 元素间距
    lv_obj_set_style_pad_column(right_cont, 8, 0);   // 设置右侧容器元素列间距为8px

    /*========== 蓝牙 ==========*/
    bt_label = lv_label_create(right_cont); // 创建一个蓝牙状态表格（标签）

    /* 初始状态 */
    lv_label_set_text(bt_label, LV_SYMBOL_BLUETOOTH);   // 设置蓝牙状态表格文字内容为蓝牙符号
    lv_obj_set_style_text_color(bt_label, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN); // 设置蓝牙状态表格文字颜色为红色（未连接状态）

    lv_obj_add_flag(bt_label, LV_OBJ_FLAG_CLICKABLE);    // 设置蓝牙状态表格为可点击
    lv_obj_add_event_cb(bt_label, bl_event_cb, LV_EVENT_ALL, NULL);    // 添加蓝牙状态表格点击事件回调


    /*========== WiFi ==========*/
    wifi_label = lv_label_create(right_cont); // 创建一个WiFi状态表格（标签）
    /* 默认：未连接 */
    lv_label_set_text(wifi_label, LV_SYMBOL_WIFI);   // 设置WiFi状态表格文字内容为WiFi
    lv_obj_set_style_text_color(wifi_label, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN); // 设置WiFi状态表格文字颜色为红色（未连接状态）

    lv_obj_add_flag(wifi_label, LV_OBJ_FLAG_CLICKABLE);    // 设置WiFi状态表格为可点击
    lv_obj_add_event_cb(wifi_label, wifi_event_cb, LV_EVENT_ALL, NULL);    // 添加WiFi状态表格点击事件回调

    /*========== 电池 ==========*/
    battery_icon = lv_label_create(right_cont); // 创建一个电池图标标签
    battery_text = lv_label_create(right_cont); // 创建一个电池百分比文本标签

    /* 初始显示 */
    lv_label_set_text(battery_icon, LV_SYMBOL_BATTERY_FULL);     // 设置初始电池图标为满电符号
    lv_label_set_text(battery_text, "100%");    // 设置初始电池百分比文本内容为100%
    lv_obj_set_style_text_color(battery_text, lv_color_hex(0x90EE90), LV_PART_MAIN);  // 设置初始电池百分比文本颜色为绿色
    lv_obj_set_style_text_color(battery_icon, lv_color_hex(0x90EE90), LV_PART_MAIN);  // 设置初始电池图标颜色为绿色

    return bar;
}

/*======================
 * 获取当前日期(后续移植代码的时候需要改动)
 *======================*/
static void get_today(int* year, int* month, int* day)
{
    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    *year  = t->tm_year + 1900;
    *month = t->tm_mon + 1;
    *day   = t->tm_mday;
}

/*======================
 * 更新日历显示
 *======================*/
static void update_calendar(cal_ctx_t* ctx)
{
    lv_calendar_set_showed_date(ctx->calendar, ctx->year, ctx->month);

    char buf[32];
    sprintf(buf, "%d - %02d", ctx->year, ctx->month);
    lv_label_set_text(ctx->title, buf);
}

/*======================
 * 显示日历弹窗
 *======================*/
static void show_calendar_popup(void)
{
    /*==================== 遮罩层 ====================*/
    lv_obj_t* mask = lv_obj_create(lv_scr_act());   //创建一个蒙版层

    lv_obj_set_size(mask, 320, 240);    // 设置蒙版层尺寸为320x240px
    lv_obj_center(mask);     // 居中对齐蒙版层

    /* 半透明黑背景 */
    lv_obj_set_style_bg_color(mask, lv_color_black(), 0);    // 设置蒙版层背景颜色为黑色
    lv_obj_set_style_bg_opa(mask, LV_OPA_50, 0);    // 设置蒙版层背景透明度为50%

    /* 点击遮罩关闭弹窗 */
    lv_obj_add_flag(mask, LV_OBJ_FLAG_CLICKABLE);    // 设置蒙版层为可点击
    lv_obj_add_event_cb(mask, close_popup_cb, LV_EVENT_CLICKED, NULL);    // 添加蒙版层点击事件回调

    /*==================== 弹窗容器 ====================*/
    lv_obj_t* panel = lv_obj_create(mask);    // 创建一个弹窗容器

    lv_obj_clear_flag(panel, LV_OBJ_FLAG_SCROLLABLE);    // 清除弹窗容器可滚动标志

    /* 最终尺寸（先定好，避免布局错乱） */
    lv_obj_set_size(panel, 260, 190);    // 设置弹窗容器尺寸为260x190px
    lv_obj_center(panel);    // 居中对齐弹窗容器

    /* 样式 */
    lv_obj_set_style_bg_color(panel, lv_color_hex(0x1A5276), LV_PART_MAIN); // 设置弹窗背景颜色
    lv_obj_set_style_radius(panel, 12, 0);    // 设置弹窗容器圆角为12px
    lv_obj_set_style_border_width(panel, 0, 0);    // 设置弹窗容器边框宽度为0px
    lv_obj_set_style_pad_all(panel, 0, 0);   // 去除所有内边距

    /* 初始透明（用于动画） */
    lv_obj_set_style_opa(panel, 0, LV_PART_MAIN);    // 设置弹窗容器透明度为0%

    /*==================== Header（顶部栏） ====================*/
    lv_obj_t* header = lv_obj_create(panel);    // 创建一个顶部栏（显示年月）

    lv_obj_clear_flag(header, LV_OBJ_FLAG_SCROLLABLE);    // 清除顶部栏可滚动标志

    lv_obj_set_size(header, 240, 40);    // 设置顶部栏尺寸为240x40px
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);    // 居中对齐顶部栏

    /* 去背景 */
    lv_obj_set_style_bg_opa(header, LV_OPA_TRANSP, 0);    // 设置顶部栏背景透明度为透明
    lv_obj_set_style_border_width(header, 0, 0);    // 设置顶部栏边框宽度为0px
    lv_obj_set_style_pad_all(header, 0, 0);   // 去除所有内边距

    /* 使用Flex布局自动排版 */
    lv_obj_set_layout(header, LV_LAYOUT_FLEX);    // 设置顶部栏布局为Flex布局
    lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);    // 设置顶部栏Flex布局为行布局
    lv_obj_set_flex_align(header,
                          LV_FLEX_ALIGN_SPACE_BETWEEN,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);    // 设置顶部栏Flex布局为居中对齐

    /*==================== 获取当前时间 ====================*/
    int y, m, d;
    get_today(&y, &m, &d);    // 获取当前日期（后续移植代码的时候需要改动）

    /*==================== 上一月按钮 ====================*/
    lv_obj_t* btn_prev = lv_btn_create(header);    // 创建一个按钮
    lv_obj_set_size(btn_prev, 30, 30);    // 设置按钮尺寸为30x30px

    lv_obj_t* label_prev = lv_label_create(btn_prev);    // 创建一个标签
    lv_label_set_text(label_prev, "<");    // 设置标签文本为"<"
    lv_obj_center(label_prev);    // 居中对齐标签

    /*==================== 标题（年月） ====================*/
    lv_obj_t* title = lv_label_create(header);    // 创建一个标签

    char buf[32];
    sprintf(buf, "%d-%02d", y, m);    // 格式化年月为"YYYY-MM"
    lv_label_set_text(title, buf);    // 设置标签文本为格式化后的年月

    lv_obj_set_style_text_color(title, lv_color_hex(0xF0F0F0), LV_PART_MAIN); // 设置标签文本颜色为白色

    /*==================== 下一月按钮 ====================*/
    lv_obj_t* btn_next = lv_btn_create(header);    // 创建一个按钮
    lv_obj_set_size(btn_next, 30, 30);    // 设置按钮尺寸为30x30px

    lv_obj_t* label_next = lv_label_create(btn_next);    // 创建一个标签
    lv_label_set_text(label_next, ">");    // 设置标签文本为">"
    lv_obj_center(label_next);    // 居中对齐标签

    /*==================== Body（容纳日历组件） ====================*/
    lv_obj_t* body = lv_obj_create(panel);    // 创建一个日历容器

    lv_obj_clear_flag(body, LV_OBJ_FLAG_SCROLLABLE);    // 清除日历容器可滚动标志

    lv_obj_set_size(body, 220, 150);    // 设置日历容器尺寸为220x150px
    lv_obj_align(body, LV_ALIGN_BOTTOM_MID, 0, 0);    // 居中对齐日历容器

    lv_obj_set_style_bg_opa(body, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(body, 0, 0);  // 去除外边框
    lv_obj_set_style_pad_all(body, 0, 0);   //去除内边距

    /*==================== 日历组件 ====================*/
    lv_obj_t* calendar = lv_calendar_create(body);    // 创建一个日历组件
    lv_obj_set_size(calendar, 220, 140);    // 设置日历组件尺寸为220x140px
    lv_obj_center(calendar);    // 居中对齐日历组件

    lv_obj_set_style_bg_color(calendar, lv_color_hex(0x2874A6) , LV_PART_MAIN); // 背景颜色
    lv_obj_set_style_text_color(calendar, lv_color_hex(0xF0F0F0), LV_PART_MAIN); // 文本颜色
    lv_obj_set_style_opa(calendar, LV_OPA_80, LV_PART_MAIN);    // 设置日历组件透明度为80%
    lv_obj_set_style_pad_all(calendar, 0, 0);   // 去除所有内边距

    /* 设置当前日期 */
    lv_calendar_set_showed_date(calendar, y, m);    // 设置日历组件显示日期为当前年月
    lv_calendar_set_today_date(calendar, y, m, d);    // 设置日历组件定位到当前日期（年月日）


    /*==================== 上下文（用于切换月份） ====================*/
    cal_ctx_t* ctx = malloc(sizeof(cal_ctx_t));    // 创建一个上下文结构体
    ctx->calendar = calendar;    // 设置上下文结构体的日历组件为当前日历组件
    ctx->title = title;    // 设置上下文结构体的标题为当前标题
    ctx->year = y;    // 设置上下文结构体的年份为当前年份
    ctx->month = m;    // 设置上下文结构体的月份为当前月份

    /* 绑定按钮事件 */
    lv_obj_add_event_cb(btn_prev, prev_month_cb, LV_EVENT_CLICKED, ctx);    // 绑定上一月按钮点击事件回调函数
    lv_obj_add_event_cb(btn_next, next_month_cb, LV_EVENT_CLICKED, ctx);    // 绑定下一月按钮点击事件回调函数

    /*==================== 动画（最后执行） ====================*/

    /* 淡入 */
    lv_anim_t a1;    // 创建一个动画结构体

    //将必要的数据存入动画结构体中
    lv_anim_init(&a1);    // 初始化动画结构体
    lv_anim_set_exec_cb(&a1, anim_opa_cb);    // 绑定动画的回调函数
    lv_anim_set_var(&a1, panel);    // 添加动画控制对象
    lv_anim_set_values(&a1, 0, 255);    // 设置动画的起始值和结束值
    lv_anim_set_time(&a1, 200);    // 设置动画运行时间

    lv_anim_start(&a1);    // 启动动画

    /* 缩放 */
    lv_anim_t a2;    // 创建一个动画结构体

    //将必要的数据存入动画结构体中
    lv_anim_init(&a2);    // 初始化动画结构体
    lv_anim_set_exec_cb(&a2, anim_size_cb);    // 绑定动画的回调函数
    lv_anim_set_var(&a2, panel);    // 添加动画控制对象
    lv_anim_set_values(&a2, 10, 260);    // 设置动画的起始值和结束值
    lv_anim_set_time(&a2, 500);    // 设置动画运行时间

    lv_anim_start(&a2);    // 启动动画

}

/*=======================
 * 状态栏蓝牙状态更新函数
 *======================*/
void ui_set_bt_status(bool connected)
{
    bt_connected = connected;

    if(bt_label == NULL) return;     // 检查蓝牙状态标签是否存在

    if(bt_connected)     // 如果蓝牙已连接
    {
        /* 已连接 */
        lv_label_set_text(bt_label, LV_SYMBOL_BLUETOOTH);
        lv_obj_set_style_text_color(bt_label, lv_color_hex(0x00C853), LV_PART_MAIN);     // 绿色表示已连接
    }
    else     // 如果蓝牙未连接
    {
        /* 未连接 */
        lv_label_set_text(bt_label, LV_SYMBOL_BLUETOOTH);
        lv_obj_set_style_text_color(bt_label, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);   // 红色表示未连接
    }
}

/*=======================
 * 状态栏WiFi状态更新函数
 *======================*/
void ui_set_wifi_status(bool connected)
{
    wifi_connected = connected;

    if(wifi_label == NULL) return;     // 检查WiFi状态标签是否存在

    if(wifi_connected)     // 如果WiFi已连接
    {
        /* 已连接 */
        lv_label_set_text(wifi_label, LV_SYMBOL_WIFI);
        lv_obj_set_style_text_color(wifi_label, lv_color_hex(0x00C853), LV_PART_MAIN);  // 绿色表示已连接
    }
    else     // 如果WiFi未连接
    {
        /* 未连接 */
        lv_label_set_text(wifi_label, LV_SYMBOL_WIFI);
        lv_obj_set_style_text_color(wifi_label, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN); // 红色表示未连接
    }
}

/*=======================
 * 状态栏电池状态更新函数
 *======================*/
void ui_set_battery(int percent)
{
    battery_percent = percent;

    if(battery_icon == NULL || battery_text == NULL || battery_percent < 0 || battery_percent > 100) return;     // 检查电池图标和文本标签是否存在，并且电池百分比在有效范围内

    char buf[8];
    sprintf(buf, "%d%%", battery_percent);  // 格式化电池百分比(数字)为字符串
    lv_label_set_text(battery_text, buf);

    /* 图标 + 颜色分段 */
    if(battery_percent <= 25)    // 如果电池电量小于等于25%
    {
        lv_label_set_text(battery_icon, LV_SYMBOL_BATTERY_EMPTY);
        lv_obj_set_style_text_color(battery_icon, lv_color_hex(0xD32F2F), LV_PART_MAIN); // 红色表示电池电量低
        lv_obj_set_style_text_color(battery_text, lv_color_hex(0xD32F2F), LV_PART_MAIN); // 红色表示电池电量低
    }
    else if(battery_percent <= 50)    // 如果电池电量小于等于50%
    {
        lv_label_set_text(battery_icon, LV_SYMBOL_BATTERY_1);
        lv_obj_set_style_text_color(battery_icon, lv_color_hex(0xF57C00), LV_PART_MAIN); // 黄色表示电池电量中
        lv_obj_set_style_text_color(battery_text, lv_color_hex(0xF57C00), LV_PART_MAIN); // 黄色表示电池电量中
    }
    else if(battery_percent <= 75)    // 如果电池电量小于等于75%
    {
        lv_label_set_text(battery_icon, LV_SYMBOL_BATTERY_2);
        lv_obj_set_style_text_color(battery_icon, lv_color_hex(0xFBC02D), LV_PART_MAIN); // 橙色表示电池电量高
        lv_obj_set_style_text_color(battery_text, lv_color_hex(0xFBC02D), LV_PART_MAIN); // 橙色表示电池电量高
    }
    else     // 如果电池电量小于等于100%
    {
        lv_label_set_text(battery_icon, LV_SYMBOL_BATTERY_FULL);
        lv_obj_set_style_text_color(battery_text, lv_color_hex(0x90EE90), LV_PART_MAIN);  // 薄荷绿色表示电池电量满
        lv_obj_set_style_text_color(battery_icon, lv_color_hex(0x90EE90), LV_PART_MAIN);  // 薄荷绿色表示电池电量满
    }
}

/*======================
 * 状态栏时间更新函数
 *======================*/
void ui_update_time(void)
{
    if(time_label == NULL) return;     // 检查时间标签是否存在

    time_t now;
    struct tm* t;

    time(&now);
    t = localtime(&now);

    char buf[16];
    sprintf(buf, "%02d:%02d", t->tm_hour, t->tm_min);

    lv_label_set_text(time_label, buf);
}



/*------------------------------------------------导航栏组件界面设计函数------------------------------------------------------------*/



/*======================
 * 导航栏
 *======================*/
static lv_obj_t* create_nav_bar(lv_obj_t* parent)
{
    lv_obj_t* bar = lv_obj_create(parent);  // 创建导航栏容器

    lv_obj_set_size(bar, 320, 60);  // 设置导航栏大小

    // 样式
    lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);  // 导航栏背景色(灰色)
    lv_obj_set_style_bg_opa(bar, LV_OPA_70, LV_PART_MAIN);  // 背景不透明度
    lv_obj_set_style_border_width(bar, 0, 0);  // 去边框

    // Flex布局（横向）
    lv_obj_set_layout(bar, LV_LAYOUT_FLEX);  // 导航栏布局为Flex
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);     // 导航栏按钮布局为横向

    // 平均分布
    lv_obj_set_flex_align(bar,
                          LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    /*========== 按钮 ==========*/
    lv_obj_t* btn_app   = lv_btn_create(bar);
    lv_obj_t* btn_set   = lv_btn_create(bar);

    /*========== 绑定事件 ==========*/
    lv_obj_add_event_cb(btn_app,   nav_event_cb, LV_EVENT_CLICKED, "APP");    // APP按钮点击事件
    lv_obj_add_event_cb(btn_set,   nav_event_cb, LV_EVENT_CLICKED, "Set");    // 设置按钮点击事件

    /*========== APP按钮 ==========*/
    lv_obj_set_size(btn_app,   80, 40);   // APP按钮大小

    btn_style(btn_app, lv_color_hex(0x0066CC),
                       lv_color_hex(0x007AFF),
                       lv_color_hex(0x005588),
                       lv_color_hex(0x404040));

    // 文本
    lv_obj_t* l2 = lv_label_create(btn_app);  // APP按钮文本
    lv_label_set_text(l2, "APP");  // APP按钮文本内容
    lv_obj_center(l2);  // APP按钮文本居中对齐

    /*========== 设置按钮 ==========*/
    lv_obj_set_size(btn_set,   80, 40);    // 设置按钮大小

    btn_style(btn_set, lv_color_hex(0x0066CC),
                       lv_color_hex(0x007AFF),
                       lv_color_hex(0x005588),
                       lv_color_hex(0x404040));

    // 文本
    lv_obj_t* l3 = lv_label_create(btn_set);  // 设置按钮文本
    lv_label_set_text(l3, "Set");  // 设置按钮文本内容
    lv_obj_center(l3);  // 设置按钮文本居中对齐

    return bar;
}



/*------------------------------------------------行车信息页面组件界面设计函数-------------------------------------------------------*/



/*======================
 * 行车信息页面（车速、里程等）
 *======================*/
static lv_obj_t* show_home_page(lv_obj_t* parent)
{
    /*================ 主容器 =================*/
    lv_obj_t* content = lv_obj_create(parent);
    lv_obj_set_size(content, 320, 140);

    lv_obj_clear_flag(content, LV_OBJ_FLAG_SCROLLABLE); // 禁止content滚动

    lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(content, 0, 0);
    lv_obj_clear_flag(content, LV_OBJ_FLAG_SCROLLABLE);

    /*================ 中央容器 =================*/
    lv_obj_t* cont = lv_obj_create(content);
    lv_obj_set_size(cont, 300, 130);

    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE); // 禁止cont滚动

    lv_obj_center(cont);

    lv_obj_set_style_bg_opa(cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(cont, 0, 0);

    /* Flex 垂直布局 */
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(cont,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_set_style_pad_row(cont, 5, 0);

    /*================ 🚗 车速区域 =================*/
    lv_obj_t* speed_cont = lv_obj_create(cont);
    lv_obj_set_size(speed_cont, 280, 60);

    lv_obj_clear_flag(speed_cont, LV_OBJ_FLAG_SCROLLABLE); // 禁止speed_cont滚动

    lv_obj_set_style_bg_opa(speed_cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(speed_cont, 0, 0);

    lv_obj_set_layout(speed_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(speed_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(speed_cont,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_END,
                          LV_FLEX_ALIGN_CENTER);

    /* 车速数值（超大） */
    label_speed = lv_label_create(speed_cont);
    lv_label_set_text(label_speed, "80");

    lv_obj_set_style_text_font(label_speed, &lv_font_montserrat_32, 0);
    lv_obj_set_style_text_color(label_speed, lv_color_black(), 0);

    /* 单位（弱化） */
    lv_obj_t* unit = lv_label_create(speed_cont);
    lv_label_set_text(unit, " km/h");

    lv_obj_set_style_text_font(unit, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(unit, lv_color_hex(0x888888), 0);

    /*================ 分割线 =================*/
    lv_obj_t* line = lv_obj_create(cont);
    lv_obj_set_size(line, 260, 1);

    lv_obj_set_style_bg_color(line, lv_color_hex(0xDDDDDD), 0);
    lv_obj_set_style_border_width(line, 0, 0);

    /*================ 信息区 =================*/
    lv_obj_t* info_cont = lv_obj_create(cont);

    lv_obj_clear_flag(info_cont, LV_OBJ_FLAG_SCROLLABLE); // 禁止info_cont滚动

    lv_obj_set_size(info_cont, 280, 50);

    lv_obj_set_style_bg_opa(info_cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(info_cont, 0, 0);

    lv_obj_set_layout(info_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(info_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(info_cont,
                          LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    /*========== ODO 卡片 ==========*/
    lv_obj_t* odo_box = lv_obj_create(info_cont);

    lv_obj_clear_flag(odo_box, LV_OBJ_FLAG_SCROLLABLE); // 禁止odo_box滚动

    lv_obj_set_size(odo_box, 120, 45);

    lv_obj_set_style_radius(odo_box, 8, 0);
    lv_obj_set_style_bg_color(odo_box, lv_color_hex(0xF5F5F5), 0);
    lv_obj_set_style_border_width(odo_box, 0, 0);

    lv_obj_t* odo_label = lv_label_create(odo_box);
    lv_label_set_text(odo_label, "ODO\n1234 km");
    lv_obj_center(odo_label);

    lv_obj_set_style_text_font(odo_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(odo_label, LV_TEXT_ALIGN_CENTER, 0);

    /*========== RANGE 卡片 ==========*/
    lv_obj_t* range_box = lv_obj_create(info_cont);

    lv_obj_clear_flag(range_box, LV_OBJ_FLAG_SCROLLABLE); // 禁止range_box滚动

    lv_obj_set_size(range_box, 120, 45);

    lv_obj_set_style_radius(range_box, 8, 0);
    lv_obj_set_style_bg_color(range_box, lv_color_hex(0xF5F5F5), 0);
    lv_obj_set_style_border_width(range_box, 0, 0);

    lv_obj_t* range_label = lv_label_create(range_box);
    lv_label_set_text(range_label, "Range\n320 km");
    lv_obj_center(range_label);

    lv_obj_set_style_text_font(range_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(range_label, LV_TEXT_ALIGN_CENTER, 0);

    return content;
}



/*------------------------------------------------应用页面组件界面设计函数-----------------------------------------------------------*/



/*======================
*页面切换函数
 *======================*/
static void show_page(lv_obj_t* page)
{
    //if(page_app)   lv_obj_add_flag(page_app, LV_OBJ_FLAG_HIDDEN);
    if(page_music) lv_obj_add_flag(page_music, LV_OBJ_FLAG_HIDDEN);
    if(page_ac)    lv_obj_add_flag(page_ac, LV_OBJ_FLAG_HIDDEN);
    if(page_light) lv_obj_add_flag(page_light, LV_OBJ_FLAG_HIDDEN);
    if(page_can)   lv_obj_add_flag(page_can, LV_OBJ_FLAG_HIDDEN);
    if(page_battery) lv_obj_add_flag(page_battery, LV_OBJ_FLAG_HIDDEN);
    if(page_env)   lv_obj_add_flag(page_env, LV_OBJ_FLAG_HIDDEN);

    if(page)
        lv_obj_clear_flag(page, LV_OBJ_FLAG_HIDDEN);
}

/*======================
 * 应用页面函数
 *======================*/
/*创建应用页面图标组件*/
static lv_obj_t* create_icon(lv_obj_t* parent,
                             const char* text,
                             const char* id)
{
    lv_obj_t* btn = lv_btn_create(parent);
    lv_obj_set_size(btn, 80, 60);

    lv_obj_set_style_radius(btn, 15, 0);

    btn_style(btn, lv_color_hex(0x0066CC),
                   lv_color_hex(0x4682B4),
                   lv_color_hex(0x003366),
                   lv_color_hex(0x404040));

    lv_obj_set_layout(btn, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(btn,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_t* lb = lv_label_create(btn);
    lv_label_set_text(lb, text);

    lv_obj_set_style_text_font(lb, &lv_font_montserrat_12, 0);

    lv_obj_add_event_cb(btn, app_event_cb, LV_EVENT_CLICKED, (void*)id);

    return btn;
}

/*创建应用页面*/
static lv_obj_t* create_app_page(lv_obj_t* parent)
{
    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_align(page, LV_ALIGN_TOP_MID, 0, 40);  // 状态栏居中对齐，后向下偏移40px

    lv_obj_set_style_radius(page, 0, 0);
    lv_obj_set_style_bg_color(page, lv_color_hex(0x6A9FB5), LV_PART_MAIN);

    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    /*================ 关闭按钮所在的容器 =================*/
    lv_obj_t* close_page = lv_obj_create(page);

    lv_obj_clear_flag(close_page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_size(close_page, 320, 40);
    lv_obj_align(close_page, LV_ALIGN_TOP_MID, 0, -20);
    lv_obj_set_style_border_width(close_page, 0, 0);
    lv_obj_set_style_bg_opa(close_page, LV_OPA_TRANSP, 0);

    lv_obj_set_style_radius(close_page, 0, 0);

    /*================ 关闭按钮 =================*/
    lv_obj_t * close_btn = lv_btn_create(close_page);
    lv_obj_set_size(close_btn, 60, 20);
    lv_obj_set_style_pad_all(close_btn, 0, 0);
    btn_style(close_btn, lv_color_hex(0x0066CC),
                   lv_color_hex(0x4682B4),
                   lv_color_hex(0x003366),
                   lv_color_hex(0x404040));

    lv_obj_t * close_label = lv_label_create(close_btn);
    lv_label_set_text(close_label, "<<");
    lv_obj_center(close_label);

    lv_obj_set_style_text_font(close_label, &lv_font_montserrat_12, 0);

    lv_obj_add_event_cb(close_btn, app_event_cb, LV_EVENT_CLICKED, "close");

    /*================ 横向滚动容器 =================*/
    lv_obj_t* cont = lv_obj_create(page);
    lv_obj_set_size(cont, 320, 140);
    lv_obj_center(cont);

    lv_obj_set_style_bg_opa(cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_radius(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);

    /* 开启横向滚动 */
    lv_obj_set_scroll_dir(cont, LV_DIR_HOR);
    lv_obj_set_scrollbar_mode(cont, LV_SCROLLBAR_MODE_OFF);

    /* 关键：允许自由滚动（不是分页） */
    lv_obj_set_scroll_snap_x(cont, LV_SCROLL_SNAP_NONE);

    /* FLEX横向排列 */
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont,
                          LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_set_style_pad_column(cont, 10, 0);

    /*================ APP 图标 =================*/
    create_icon(cont, "Music", "music");
    create_icon(cont, "AC", "ac");
    create_icon(cont, "Light", "light");
    create_icon(cont, "CAN", "can");
    create_icon(cont, "Battery", "battery");
    create_icon(cont, "Env", "env");

    return page;
}

/*======================
 * 音乐页面创建函数
 *======================*/
static lv_obj_t* create_music_page(lv_obj_t* parent)
{
    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_align(page, LV_ALIGN_TOP_MID, 0, -20);

    /* ===== 背景（柔和灰白）===== */
    lv_obj_set_style_bg_color(page, lv_color_hex(0xF7F8FA), 0);
    lv_obj_set_style_border_width(page, 0, 0);

    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    /*================ 卡片容器 =================*/
    lv_obj_t* card = lv_obj_create(page);
    lv_obj_set_size(card, 300, 140);
    lv_obj_center(card);

    lv_obj_set_style_bg_color(card, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_border_width(card, 0, 0);

    lv_obj_set_style_pad_all(card, 10, 0);

    lv_obj_set_layout(card, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(card,
                        LV_FLEX_ALIGN_START,
                        LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);

    lv_obj_set_style_pad_row(card, 6, 0);
    lv_obj_set_style_pad_top(card, 8, 0);

    /*================ 关闭按钮 =================*/
    lv_obj_t* back_btn = lv_btn_create(page);
    lv_obj_set_size(back_btn, 40, 15);

    /* 左上角 */
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, -10, 0);

    /* 样式 */
    lv_obj_set_style_bg_color(back_btn, lv_color_black(), 0);
    lv_obj_set_style_radius(back_btn, 15, 0);

    /* 图标 */
    lv_obj_t* back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, LV_SYMBOL_LEFT);
    lv_obj_center(back_label);

    lv_obj_add_event_cb(back_btn, music_event_cb, LV_EVENT_CLICKED, "CLOSE");

    /*================ 歌曲信息 =================*/
    lv_obj_t* title = lv_label_create(card);
    lv_label_set_text(title, "Now Playing");
    lv_obj_set_style_text_color(title, lv_color_hex(0x6B7280), 0);

    lv_obj_t* song = lv_label_create(card);
    lv_label_set_text(song, "Midnight Drive");
    lv_obj_set_style_text_font(song, &lv_font_montserrat_16, 0);

    /*================ 进度条 =================*/
    music_bar = lv_bar_create(card);
    lv_obj_set_size(music_bar, 260, 6);
    lv_bar_set_range(music_bar, 0, 100);
    lv_bar_set_value(music_bar, 30, LV_ANIM_OFF);

    lv_obj_set_style_bg_color(music_bar, lv_color_hex(0xE5E7EB), 0);
    lv_obj_set_style_bg_color(music_bar, lv_color_hex(0x3B82F6), LV_PART_INDICATOR);

    /*================ 控制区 =================*/
    lv_obj_t* ctrl = lv_obj_create(card);
    lv_obj_clear_flag(ctrl, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ctrl, 280, 60);
    lv_obj_align(ctrl, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_pad_top(ctrl, 20, 0);

    lv_obj_set_style_bg_opa(ctrl, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(ctrl, 0, 0);

    lv_obj_set_layout(ctrl, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(ctrl, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(ctrl,
                          LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    /*================ 按钮 =================*/
    lv_obj_t* prev = lv_btn_create(ctrl);
    lv_obj_set_size(prev, 40, 40);
    btn_style(prev, lv_color_hex(0x4682B4),
                   lv_color_hex(0x003366),
                   lv_color_hex(0x4682B4),
                   lv_color_hex(0x404040));
    lv_obj_center(prev);
    lv_obj_t* l1 = lv_label_create(prev);
    lv_label_set_text(l1, LV_SYMBOL_PREV);
    lv_obj_center(l1);

    lv_obj_t* play = lv_btn_create(ctrl);
    lv_obj_set_size(play, 50, 50);
    btn_style(play, lv_color_hex(0x4682B4),
                   lv_color_hex(0x003366),
                   lv_color_hex(0x4682B4),
                   lv_color_hex(0x404040));
    lv_obj_center(play);
    play_label = lv_label_create(play);
    lv_label_set_text(play_label, LV_SYMBOL_PLAY);
    lv_obj_center(play_label);

    lv_obj_t* next = lv_btn_create(ctrl);
    lv_obj_set_size(next, 40, 40);
    btn_style(next, lv_color_hex(0x4682B4),
                   lv_color_hex(0x003366),
                   lv_color_hex(0x4682B4),
                   lv_color_hex(0x404040));
    lv_obj_center(next);
    lv_obj_t* l2 = lv_label_create(next);
    lv_label_set_text(l2, LV_SYMBOL_NEXT);
    lv_obj_center(l2);

    lv_obj_add_event_cb(play, music_event_cb, LV_EVENT_CLICKED, "PLAY");
    lv_obj_add_event_cb(next, music_event_cb, LV_EVENT_CLICKED, "NEXT");
    lv_obj_add_event_cb(prev, music_event_cb, LV_EVENT_CLICKED, "PREV");

    return page;
}

/*======================
 * 空调AC页面创建函数
 *======================*/
static lv_obj_t* create_ac_page(lv_obj_t* parent)
{
    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_center(page);

    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(page, lv_color_hex(0xF7F8FA), 0);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_set_style_radius(page, 0, 0);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    /*================ 主容器 =================*/
    lv_obj_t* cont = lv_obj_create(page);
    lv_obj_set_size(cont, 300, 180);
    lv_obj_center(cont);
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(cont, lv_color_white(), 0);
    lv_obj_set_style_radius(cont, 12, 0);
    lv_obj_set_style_border_width(cont, 0, 0);

    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(cont, 10, 0);
    lv_obj_set_style_pad_row(cont, 0, 0);

    /*================ 温度 =================*/
    lv_obj_t * temp_cont = lv_obj_create(cont);
    lv_obj_set_size(temp_cont, 320, 30);
    lv_obj_set_style_bg_opa(temp_cont, LV_OPA_0, 0);
    lv_obj_set_style_border_width(temp_cont, 0, 0);

    label_temp = lv_label_create(temp_cont);
    lv_label_set_text(label_temp, "22°C");
    lv_obj_set_style_text_color(label_temp, lv_color_black(), 0);
    lv_obj_set_style_text_font(label_temp, &lv_font_montserrat_28, 0);
    lv_obj_align(label_temp, LV_ALIGN_CENTER, -20, 0);

    /* 温度控制 */
    lv_obj_t* temp_row = lv_obj_create(cont);
    lv_obj_set_style_bg_opa(temp_row, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(temp_row, 0, 0);
    lv_obj_clear_flag(temp_row, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_layout(temp_row, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(temp_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(temp_row,
                          LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_set_size(temp_row, 280, 40);

    lv_obj_t* btn_down = lv_btn_create(temp_row);
    lv_obj_set_size(btn_down, 50, 35);
    lv_obj_add_event_cb(btn_down, ac_event_cb, LV_EVENT_CLICKED, "temp_down");
    lv_obj_t* l1 = lv_label_create(btn_down);
    lv_label_set_text(l1, "-");
    lv_obj_center(l1);

    lv_obj_t* btn_up = lv_btn_create(temp_row);
    lv_obj_set_size(btn_up, 50, 35);
    lv_obj_add_event_cb(btn_up, ac_event_cb, LV_EVENT_CLICKED, "temp_up");
    lv_obj_t* l2 = lv_label_create(btn_up);
    lv_label_set_text(l2, "+");
    lv_obj_center(l2);

    /*================ 风速 =================*/
    lv_obj_t* fan_row = lv_obj_create(cont);
    lv_obj_set_style_bg_opa(fan_row, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(fan_row, 0, 0);
    lv_obj_clear_flag(fan_row, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_size(fan_row, 320, 50);

    label_fan = lv_label_create(fan_row);
    lv_label_set_text(label_fan, "Fan: |||");

    /* 风速控制 */
    lv_obj_t* fan_ctrl = lv_obj_create(fan_row);
    lv_obj_clear_flag(fan_ctrl, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(fan_ctrl, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(fan_ctrl, lv_color_black(), 0);
    lv_obj_set_style_border_width(fan_ctrl, 0, 0);
    lv_obj_set_size(fan_ctrl, 100, 40);
    lv_obj_align(fan_ctrl, LV_ALIGN_CENTER, -15, -5);


    lv_obj_set_layout(fan_ctrl, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(fan_ctrl, LV_FLEX_FLOW_ROW);

    lv_obj_t* f_down = lv_btn_create(fan_ctrl);
    lv_obj_set_size(f_down, 30, 20);
    lv_obj_add_event_cb(f_down, ac_event_cb, LV_EVENT_CLICKED, "fan_down");
    lv_obj_t* f1 = lv_label_create(f_down);
    lv_label_set_text(f1, "-");
    lv_obj_center(f1);

    lv_obj_t* f_up = lv_btn_create(fan_ctrl);
    lv_obj_set_size(f_up, 30, 20);
    lv_obj_add_event_cb(f_up, ac_event_cb, LV_EVENT_CLICKED, "fan_up");
    lv_obj_t* f2 = lv_label_create(f_up);
    lv_label_set_text(f2, "+");
    lv_obj_center(f2);

    /*================ 底部按钮 =================*/
    lv_obj_t* bottom = lv_obj_create(cont);
    lv_obj_set_style_bg_opa(bottom, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(bottom, 0, 0);
    lv_obj_clear_flag(bottom, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_layout(bottom, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(bottom, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bottom,
                          LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_set_size(bottom, 280, 40);

    lv_obj_t* ac_btn = lv_btn_create(bottom);
    lv_obj_set_size(ac_btn, 80, 35);
    lv_obj_add_event_cb(ac_btn, ac_event_cb, LV_EVENT_CLICKED, "ac_toggle");
    lv_obj_t* ac_l = lv_label_create(ac_btn);
    lv_label_set_text(ac_l, "AC");
    lv_obj_center(ac_l);

    lv_obj_t* auto_btn = lv_btn_create(bottom);
    lv_obj_set_size(auto_btn, 80, 35);
    lv_obj_t* auto_l = lv_label_create(auto_btn);
    lv_label_set_text(auto_l, "AUTO");
    lv_obj_center(auto_l);

    /*================ 返回按钮 =================*/
    lv_obj_t* back_btn = lv_btn_create(page);
    lv_obj_set_size(back_btn, 40, 15);

    /* 左上角 */
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, -10, -10);

    /* 样式 */
    lv_obj_set_style_bg_color(back_btn, lv_color_black(), 0);
    lv_obj_set_style_radius(back_btn, 15, 0);

    /* 图标 */
    lv_obj_t* label = lv_label_create(back_btn);
    lv_label_set_text(label, LV_SYMBOL_LEFT);
    lv_obj_center(label);

    /* 事件 */
    lv_obj_add_event_cb(back_btn, ac_event_cb, LV_EVENT_CLICKED, "page_close");

    return page;
}

/*======================
 * 灯光页面组件
 *======================*/
static lv_obj_t* create_light_page(lv_obj_t* parent)
{

    if(!light_on)
    {
        lv_obj_add_state(slider_light, LV_STATE_DISABLED);
    }

    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(page, lv_color_hex(0xF7F8FA), 0);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_set_style_radius(page, 0, 0);

    lv_obj_center(page);

    /*================ 主卡片 =================*/
    lv_obj_t* card = lv_obj_create(page);
    lv_obj_set_size(card, 300, 160);
    lv_obj_center(card);

    lv_obj_set_style_bg_color(card, lv_color_white(), 0);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_border_width(card, 0, 0);

    lv_obj_set_layout(card, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 10, 0);

    /*================ 灯光开关（Switch） =================*/
    lv_obj_t* sw = lv_switch_create(card);
    lv_obj_add_event_cb(sw, light_event_cb, LV_EVENT_VALUE_CHANGED, "light_switch");

    if(light_on)
        lv_obj_add_state(sw, LV_STATE_CHECKED);

    /*================ 亮度滑块 =================*/
    slider_light = lv_slider_create(card);
    lv_obj_set_width(slider_light, 260);
    lv_slider_set_range(slider_light, 0, 100);
    lv_slider_set_value(slider_light, light_value, LV_ANIM_OFF);

    lv_obj_add_event_cb(slider_light, light_event_cb, LV_EVENT_VALUE_CHANGED, "light_slider");

    /* 滑块样式（车机感） */
    lv_obj_set_style_bg_color(slider_light, lv_color_hex(0xE5E7EB), 0);
    lv_obj_set_style_bg_color(slider_light, lv_color_hex(0xF59E0B), LV_PART_INDICATOR);
    lv_obj_set_style_radius(slider_light, 10, 0);

    /* 禁用状态样式（关键）*/
    lv_obj_set_style_bg_opa(slider_light, 80, LV_STATE_DISABLED);
    lv_obj_set_style_bg_color(slider_light, lv_color_hex(0x9CA3AF), LV_STATE_DISABLED);

    lv_obj_set_style_bg_color(slider_light, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DISABLED);
    lv_obj_set_style_opa(slider_light, 120, LV_STATE_DISABLED);


    /*================ 状态文字 =================*/
    lv_obj_t* label = lv_label_create(card);
    lv_label_set_text(label, "Ambient Light Control");
    lv_obj_set_style_text_color(label, lv_color_hex(0x6B7280), 0);

    /*================ 返回按钮 =================*/
    lv_obj_t* back_btn = lv_btn_create(page);
    lv_obj_set_size(back_btn, 40, 15);

    /* 左上角 */
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, -10, -10);

    /* 样式 */
    lv_obj_set_style_bg_color(back_btn, lv_color_black(), 0);
    lv_obj_set_style_radius(back_btn, 15, 0);

    /* 图标 */
    lv_obj_t* back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, LV_SYMBOL_LEFT);
    lv_obj_center(back_label);

    lv_obj_add_event_cb(back_btn, light_event_cb, LV_EVENT_CLICKED, "page_close");

    return page;
}

/*======================
 * CAN页面组件
 *======================*/
/*CAN页面组件更新函数*/
static void update_can_ui(lv_obj_t* rx, lv_obj_t* tx,
                          lv_obj_t* speed, lv_obj_t* rpm,
                          lv_obj_t* status_label)
{
    char buf[32];

    if(can_connected)
    {
        /*================ 状态 =================*/
        lv_label_set_text(status_label, "CONNECTED");
        lv_obj_set_style_text_color(status_label, lv_color_hex(0x10B981), 0);

        /*================ RX =================*/
        sprintf(buf, "RX: %d frames", can_rx);
        lv_label_set_text(rx, buf);
        lv_obj_set_style_text_color(rx, lv_color_hex(0x111827), 0);

        /*================ TX =================*/
        sprintf(buf, "TX: %d frames", can_tx);
        lv_label_set_text(tx, buf);
        lv_obj_set_style_text_color(tx, lv_color_hex(0x111827), 0);

        /*================ Speed =================*/
        lv_label_set_text(speed, "Speed: 80 km/h");
        lv_obj_set_style_text_color(speed, lv_color_hex(0x111827), 0);

        /*================ RPM =================*/
        lv_label_set_text(rpm, "RPM: 2400");
        lv_obj_set_style_text_color(rpm, lv_color_hex(0x111827), 0);
    }
    else
    {
        /*================ 状态 =================*/
        lv_label_set_text(status_label, "DISCONNECTED");
        lv_obj_set_style_text_color(status_label, lv_color_hex(0xEF4444), 0);

        /*================ RX =================*/
        lv_label_set_text(rx, "RX: XXX");
        lv_obj_set_style_text_color(rx, lv_color_hex(0x9CA3AF), 0);

        /*================ TX =================*/
        lv_label_set_text(tx, "TX: XXX");
        lv_obj_set_style_text_color(tx, lv_color_hex(0x9CA3AF), 0);

        /*================ Speed =================*/
        lv_label_set_text(speed, "Speed: XXX");
        lv_obj_set_style_text_color(speed, lv_color_hex(0x9CA3AF), 0);

        /*================ RPM =================*/
        lv_label_set_text(rpm, "RPM: XXX");
        lv_obj_set_style_text_color(rpm, lv_color_hex(0x9CA3AF), 0);
    }
}

/*CAN页面组件创建函数*/
static lv_obj_t* create_can_page(lv_obj_t* parent)
{
    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(page, lv_color_hex(0xF3F4F6), 0);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_set_style_radius(page, 0, 0);

    lv_obj_center(page);

    /*================ 居中卡片 =================*/
    lv_obj_t* card = lv_obj_create(page);
    lv_obj_set_size(card, 300, 160);
    lv_obj_center(card);

    lv_obj_set_style_bg_color(card, lv_color_white(), 0);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_border_width(card, 0, 0);

    lv_obj_set_layout(card, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 8, 0);

    /*================ 标题 =================*/
    lv_obj_t* title = lv_label_create(card);
    lv_label_set_text(title, "CAN BUS MONITOR");
    lv_obj_set_style_text_color(title, lv_color_hex(0x6B7280), 0);

    /*================ 状态 =================*/
    lv_obj_t* status = lv_label_create(card);

    if(can_connected)
    {
        lv_label_set_text(status, "CONNECTED");
        lv_obj_set_style_text_color(status, lv_color_hex(0x10B981), 0);
    }
    else
    {
        lv_label_set_text(status, "DISCONNECTED");
        lv_obj_set_style_text_color(status, lv_color_hex(0xEF4444), 0);
    }

    /*================ RX/TX =================*/
    lv_obj_t* rx = lv_label_create(card);
    char buf1[32];
    sprintf(buf1, "RX: %d frames", can_rx);
    lv_label_set_text(rx, buf1);

    lv_obj_t* tx = lv_label_create(card);
    char buf2[32];
    sprintf(buf2, "TX: %d frames", can_tx);
    lv_label_set_text(tx, buf2);

    /*================ 模拟信号 =================*/
    lv_obj_t* speed = lv_label_create(card);
    lv_label_set_text(speed, "Speed: 80 km/h");

    lv_obj_t* rpm = lv_label_create(card);
    lv_label_set_text(rpm, "RPM: 2400");

    update_can_ui(rx, tx, speed, rpm, status);

    /*================ 返回按钮 =================*/
    lv_obj_t* back_btn = lv_btn_create(page);
    lv_obj_set_size(back_btn, 40, 15);

    /* 左上角 */
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, -10, -10);

    /* 样式 */
    lv_obj_set_style_bg_color(back_btn, lv_color_black(), 0);
    lv_obj_set_style_radius(back_btn, 15, 0);

    /* 图标 */
    lv_obj_t* back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, LV_SYMBOL_LEFT);
    lv_obj_center(back_label);

    lv_obj_add_event_cb(back_btn, can_event_cb, LV_EVENT_CLICKED, NULL);

    return page;
}

/*======================
 * 电池页面组件更新函数
 *======================*/
/*电池页面组件更新函数*/
static void update_battery_ui(lv_obj_t* level_label,
                              lv_obj_t* state_label,
                              lv_obj_t* range_label,
                              lv_obj_t* volt_label,
                              lv_obj_t* power_label)
{
    char buf[32];

    if(battery_percent > 100 ) battery_percent = 100;
    if(battery_percent < 0) battery_percent = 0;

    /*================ 电量 =================*/
    sprintf(buf, "%d%%", battery_percent);
    lv_label_set_text(level_label, buf);

    /*================ 状态 =================*/
    if(battery_charging)
    {
        lv_label_set_text(state_label, "Charging");
        lv_obj_set_style_text_color(state_label, lv_color_hex(0x22C55E), 0);
    }
    else
    {
        lv_label_set_text(state_label, "Discharging");
        lv_obj_set_style_text_color(state_label, lv_color_hex(0x3B82F6), 0);
    }

    /*================ 续航 =================*/
    sprintf(buf, "Range: %dkm", battery_percent * 3);
    lv_label_set_text(range_label, buf);

    /*================ 电压 =================*/
    sprintf(buf, "Voltage: %.1fV", 12.0 + battery_percent * 0.03);
    lv_label_set_text(volt_label, buf);

    /*================ 功率 =================*/
    sprintf(buf, "Power: %dW", battery_charging ? 120 : -80);
    lv_label_set_text(power_label, buf);
}

/*电池页面组件创建函数*/
static lv_obj_t* create_battery_page(lv_obj_t* parent)
{
    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(page, lv_color_hex(0xF8FAFC), 0);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_set_style_radius(page, 0, 0);

    lv_obj_center(page);

    /*================ 卡片 =================*/
    lv_obj_t* card = lv_obj_create(page);
    lv_obj_set_size(card, 300, 160);
    lv_obj_center(card);

    lv_obj_set_style_bg_color(card, lv_color_white(), 0);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_border_width(card, 0, 0);

    lv_obj_set_layout(card, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    /*================ 大电量 =================*/
    lv_obj_t* level = lv_label_create(card);
    lv_obj_set_style_text_font(level, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(level, lv_color_hex(0x111827), 0);

    /*================ 状态 =================*/
    lv_obj_t* state = lv_label_create(card);

    /*================ 续航 =================*/
    lv_obj_t* range = lv_label_create(card);

    /*================ 电压 =================*/
    lv_obj_t* volt = lv_label_create(card);

    /*================ 功率 =================*/
    lv_obj_t* power = lv_label_create(card);

    /*================ 初始化 =================*/
    update_battery_ui(level, state, range, volt, power);

    /*================ 返回按钮 =================*/
    lv_obj_t* back_btn = lv_btn_create(page);
    lv_obj_set_size(back_btn, 40, 15);

    /* 左上角 */
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, -10, -10);

    /* 样式 */
    lv_obj_set_style_bg_color(back_btn, lv_color_black(), 0);
    lv_obj_set_style_radius(back_btn, 15, 0);

    /* 图标 */
    lv_obj_t* back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, LV_SYMBOL_LEFT);
    lv_obj_center(back_label);

    lv_obj_add_event_cb(back_btn, battery_event_cb, LV_EVENT_CLICKED, NULL);

    return page;
}

/*======================
 * 环境页面组件更新函数
 *======================*/
/*环境页面组件更新函数*/
static void update_env_ui(void)
{
    char buf[32];

    /* 温度 */
    sprintf(buf, "%d°C", env_temp);
    lv_label_set_text(label_temp, buf);

    /* 天气 */
    if(weather_type == 0)
    {
        lv_label_set_text(label_weather, "Sunny");
        lv_obj_set_style_text_color(label_weather, lv_color_hex(0xF59E0B), 0);
    }
    else if(weather_type == 1)
    {
        lv_label_set_text(label_weather, "Cloudy");
        lv_obj_set_style_text_color(label_weather, lv_color_hex(0x6B7280), 0);
    }
    else
    {
        lv_label_set_text(label_weather, "Rain");
        lv_obj_set_style_text_color(label_weather, lv_color_hex(0x3B82F6), 0);
    }

    /* 湿度 */
    sprintf(buf, "Humidity: %d%%", env_humi);
    lv_label_set_text(label_humi, buf);

    /* 空气质量（简单模拟） */
    if(env_humi < 40)
        lv_label_set_text(label_air, "Air: Dry");
    else if(env_humi < 70)
        lv_label_set_text(label_air, "Air: Good");
    else
        lv_label_set_text(label_air, "Air: Humid");
}

/*环境页面组件创建函数*/
static lv_obj_t* create_env_page(lv_obj_t* parent)
{
    lv_obj_t* page = lv_obj_create(parent);
    lv_obj_set_size(page, 320, 200);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(page, lv_color_hex(0xF3F4F6), 0);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_set_style_radius(page, 0, 0);
    lv_obj_center(page);

    /*================ 居中卡片 =================*/
    lv_obj_t* card = lv_obj_create(page);
    lv_obj_set_size(card, 300, 160);
    lv_obj_center(card);

    lv_obj_set_style_bg_color(card, lv_color_white(), 0);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_border_width(card, 0, 0);

    lv_obj_set_layout(card, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(card,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_set_style_pad_row(card, 8, 0);

    /*================ 温度 =================*/
    label_temp = lv_label_create(card);
    lv_obj_set_style_text_font(label_temp, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(label_temp, lv_color_hex(0x111827), 0);

    /*================ 天气 =================*/
    label_weather = lv_label_create(card);

    /*================ 湿度 =================*/
    label_humi = lv_label_create(card);

    /*================ 空气 =================*/
    label_air = lv_label_create(card);

    /*================ 初始化 =================*/
    update_env_ui();

    /*================ 返回按钮 =================*/
    lv_obj_t* back_btn = lv_btn_create(page);
    lv_obj_set_size(back_btn, 40, 15);

    /* 左上角 */
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, -10, -10);

    /* 样式 */
    lv_obj_set_style_bg_color(back_btn, lv_color_black(), 0);
    lv_obj_set_style_radius(back_btn, 15, 0);

    /* 图标 */
    lv_obj_t* back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, LV_SYMBOL_LEFT);
    lv_obj_center(back_label);

    lv_obj_add_event_cb(back_btn, env_event_cb, LV_EVENT_CLICKED, NULL);

    return page;
}



/*------------------------------------------------主界面组件界面设计函数-------------------------------------------------------*/



/*======================
 * 主界面创建函数
 *======================*/
lv_obj_t* ui_create_home(void)
{
    lv_obj_t * scr = lv_screen_active();    // 获取当前主屏幕

    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE); // 禁止scr屏幕滚动
    lv_obj_set_style_bg_color(scr, (lv_color_t)LV_COLOR_MAKE(0xF5, 0xF5, 0xF5), LV_PART_MAIN);    // 设置背景色为浅灰白

    /*========== 顶端状态栏 ==========*/
    lv_obj_t* status = create_status_bar(scr);  // 创建状态栏
    lv_obj_align(status, LV_ALIGN_TOP_MID, 10, 0);  // 状态栏居中对齐，后向右偏移10px
    lv_obj_clear_flag(status, LV_OBJ_FLAG_SCROLLABLE); // 禁止状态栏滚动

    /*========== 行车信息页面（车速、里程等） ==========*/
    lv_obj_t* content = show_home_page(scr);
    lv_obj_align(content, LV_ALIGN_TOP_MID, 0, 40);  // 内容区居中对齐，后向下偏移40px
    lv_obj_clear_flag(content, LV_OBJ_FLAG_SCROLLABLE); // 禁止内容区滚动

    /*========== 底部导航栏 ==========*/
    lv_obj_t* bar = create_nav_bar(scr);     // 创建导航栏
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, 0);  // 导航栏居中对齐
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);  // 禁止导航栏滚动


    //ui_set_wifi_status(true); // 测试：默认WiFi已连接
    //ui_set_bt_status(true); // 测试：默认蓝牙已连接
    ui_set_battery(60); // 测试：默认电池电量为10%

    /* 默认显示 */
    //show_page(page_app);


    return scr;
}



/*--------------------------------------------------UI初始化入口---------------------------------------------------------------*/



/*======================
 * UI初始化入口
 *======================*/
void ui_init(void)
{
    lv_obj_t* home = ui_create_home();  // 创建并且加载主界面（Home）
}
