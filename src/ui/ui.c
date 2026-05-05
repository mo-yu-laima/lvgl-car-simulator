#include "ui.h"


/*====================
* 车速和里程
====================*/
//static lv_obj_t* content = NULL;   // 内容区容器
static lv_obj_t* label_speed = NULL;  // 车速标签
static lv_obj_t* label_mileage = NULL;  // 里程标签

/*======================
 * 状态栏组件（蓝牙、WiFi、电池、时间）
 *======================*/
static bool bt_connected = false;   // 蓝牙连接状态
static lv_obj_t* bt_label;  // 蓝牙状态标签

static bool wifi_connected = false; // WiFi连接状态
static lv_obj_t* wifi_label;    // WiFi状态标签
static lv_obj_t* battery_icon;  // 电池图标标签
static lv_obj_t* battery_text;  // 电池百分比文本标签
static int battery_percent = 100;   // 电池电量百分比（0-100）

static lv_obj_t* time_label;  // 时间标签
typedef struct {
    lv_obj_t* calendar;
    lv_obj_t* title;
    int year;
    int month;
} cal_ctx_t;     // 日历上下文结构体，用于存储日历组件的上下文信息


/*======================
 * 底部导航栏组件事件回调
 *======================*/
static void nav_event_cb(lv_event_t* e)
{
    const char* name = (const char*)lv_event_get_user_data(e);  // 获取事件用户数据（按钮名称）

    if(name == NULL) return;

    printf("[NAV] %s clicked\r\n", name);    // 打印点击的按钮名称
}

/*====================
 * 日历弹窗动画缩放回调
 *====================*/
static void anim_scale_cb(void* obj, int32_t v)
{
    /* v: 100 → 正常，95 → 缩小 */
    lv_obj_set_style_transform_zoom(obj, v * 256 / 100, 0);
}

/*====================
 * 时间标签点击事件回调
 *====================*/
static void show_calendar_popup(void);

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

/*======================
 * 关闭日历弹窗事件回调
 *======================*/
static void close_popup_cb(lv_event_t* e)
{
    lv_obj_t* mask = lv_event_get_target(e);    // 获取事件目标对象（蒙版层）
    lv_obj_del_async(mask);    // 删除蒙版层对象
}

/*======================
 * 日历弹窗动画回调
 *======================*/
static void anim_opa_cb(void* obj, int32_t value)
{
    /* 控制透明度动画 */
    lv_obj_set_style_opa(obj, value, LV_PART_MAIN); //这个value就是前面设置的动画初始值和结束值（这个函数并不是只调用一次，是根据动画的运行时间来调用的）
}

static void anim_size_cb(void* obj, int32_t value)
{
    /* 控制缩放动画（保持比例） */
    lv_obj_set_size(obj, value, value * 0.72);  // 保持比例缩放
    lv_obj_center(obj);
}


/*======================
 * 日历组件更新回调
 *======================*/
static void update_calendar(cal_ctx_t* ctx);

// 上一个月按钮点击事件回调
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

// 下一个月按钮点击事件回调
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
 * 1. 状态栏蓝牙状态更新函数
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
 * 2. 状态栏WiFi状态更新函数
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
 * 3. 状态栏电池状态更新函数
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
 * 4. 状态栏时间更新函数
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
    lv_obj_t* btn_music = lv_btn_create(bar);
    lv_obj_t* btn_car   = lv_btn_create(bar);
    lv_obj_t* btn_set   = lv_btn_create(bar);

    /*========== 绑定事件 ==========*/
    lv_obj_add_event_cb(btn_music, nav_event_cb, LV_EVENT_CLICKED, "Music");    // 音乐按钮点击事件
    lv_obj_add_event_cb(btn_car,   nav_event_cb, LV_EVENT_CLICKED, "Car Info");    // 车信息按钮点击事件
    lv_obj_add_event_cb(btn_set,   nav_event_cb, LV_EVENT_CLICKED, "Setting");    // 设置按钮点击事件

    // 设置大小
    lv_obj_set_size(btn_music, 80, 40);    // 音乐按钮大小
    lv_obj_set_size(btn_car,   80, 40);   // 车信息按钮大小
    lv_obj_set_size(btn_set,   80, 40);    // 设置按钮大小

    // 文本
    lv_obj_t* l1 = lv_label_create(btn_music);  // 音乐按钮文本
    lv_label_set_text(l1, "Music");  // 音乐按钮文本内容
    lv_obj_center(l1);  // 音乐按钮文本居中对齐

    lv_obj_t* l2 = lv_label_create(btn_car);  // 车信息按钮文本
    lv_label_set_text(l2, "Car Info");  // 车信息按钮文本内容
    lv_obj_center(l2);  // 车信息按钮文本居中对齐

    lv_obj_t* l3 = lv_label_create(btn_set);  // 设置按钮文本
    lv_label_set_text(l3, "Setting");  // 设置按钮文本内容
    lv_obj_center(l3);  // 设置按钮文本居中对齐

    return bar;
}


/*======================
 * 行车信息页面（车速、里程等）
 *======================*/
static lv_obj_t* show_home_page(lv_obj_t* parent)
{

    lv_obj_t* content = lv_obj_create(parent);  // 创建行车页面（主页面）容器

    lv_obj_set_size(content, 320, 140);  // 设置行车页面（主页面）大小

    lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, 0);  // 行车页面（主页面）背景不透明度
    lv_obj_set_style_border_width(content, 0, 0);    // 去边框

    /*========== 容器（用于居中布局）==========*/
    lv_obj_t* cont = lv_obj_create(content);     // 创建内容区容器
    lv_obj_set_size(cont, 320, 140);    // 设置内容区容器大小（与父容器相同)  方便后续添加其他组件
    lv_obj_center(cont);     // 内容区容器居中对齐

    lv_obj_set_style_bg_opa(cont, LV_OPA_TRANSP, 0);  // 内容区容器背景不透明度
    lv_obj_set_style_border_width(cont, 0, 0);    // 去边框

    // Flex布局（竖直）
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);     // 内容区容器布局为Flex
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);     // 内容区容器布局为竖直

    lv_obj_set_flex_align(cont,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);     // 内容区容器居中对齐

    lv_obj_set_style_pad_row(cont, 10, 0);     // 内容区容器行间距为10px

    /*========== 车速（大号）==========*/
    label_speed = lv_label_create(cont);     // 创建一个车速标签（标签）
    lv_label_set_text(label_speed, "80 km/h");     // 设置车速标签内容为80 km/h

    // 放大字体（关键）
    lv_obj_set_style_text_font(label_speed, &lv_font_montserrat_28, 0);     // 设置车速标签字体为Montserrat-28px
    lv_obj_set_style_text_color(label_speed, lv_color_black(), 0);     // 设置车速标签字体颜色为黑色

    /*========== 里程（小号）==========*/
    label_mileage = lv_label_create(cont);   // 创建一个里程标签（标签）
    lv_label_set_text(label_mileage, "1234 km");     // 设置里程标签内容为1234 km

    lv_obj_set_style_text_font(label_mileage, &lv_font_montserrat_16, 0);     // 设置里程标签字体为Montserrat-16px
    lv_obj_set_style_text_color(label_mileage, lv_color_hex(0x555555), 0);     // 设置里程标签字体颜色为深灰色

    return content;
}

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
    ui_set_battery(110); // 测试：默认电池电量为10%


    return scr;
}


/*======================
 * 6. UI初始化入口
 *======================*/
void ui_init(void)
{
    lv_obj_t* home = ui_create_home();  // 创建并且加载主界面（Home）
}
