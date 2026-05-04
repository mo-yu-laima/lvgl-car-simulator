#include "ui.h"
#include "time.h"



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


/*======================
 * 底部导航栏组件事件回调
 *======================*/
static void nav_event_cb(lv_event_t* e)
{
    const char* name = (const char*)lv_event_get_user_data(e);  // 获取事件用户数据（按钮名称）

    if(name == NULL) return;

    printf("[NAV] %s clicked\r\n", name);    // 打印点击的按钮名称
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

    lv_obj_set_style_text_color(time_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_14, 0);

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


    /*========== WiFi ==========*/
    wifi_label = lv_label_create(right_cont); // 创建一个WiFi状态表格（标签）
    /* 默认：未连接 */
    lv_label_set_text(wifi_label, LV_SYMBOL_WIFI);   // 设置WiFi状态表格文字内容为WiFi
    lv_obj_set_style_text_color(wifi_label, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN); // 设置WiFi状态表格文字颜色为红色（未连接状态）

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

    /*========== 设置名字（关键）==========*/
    // lv_obj_set_user_data(btn_music, "Music");    // 音乐按钮用户数据
    // lv_obj_set_user_data(btn_car,   "Car Info");    // 车信息按钮用户数据
    // lv_obj_set_user_data(btn_set,   "Setting");    // 设置按钮用户数据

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
