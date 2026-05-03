#include "ui.h"




static void btn_event_cb(lv_event_t * e)
{
    //1. 获取按钮的用户数据
    char * str = lv_event_get_user_data(e); //获取按钮的用户数据
    lv_obj_t * btn = lv_event_get_target(e); //获取按钮的事件目标对象

    printf("btn_event_cb,%s\n",str);

    //获取按钮的父类
    lv_obj_t * parent = lv_obj_get_parent(btn);
    lv_obj_t * slider = lv_obj_get_child(parent, 1); //获取父类的第二个子对象（滑块）

    //将滑块的位置设置成5
    lv_slider_set_value(slider, lv_slider_get_value(slider)+10, LV_ANIM_ON);

    //给滑块发送事件
    lv_obj_send_event(slider, LV_EVENT_VALUE_CHANGED, NULL);

}

static void slider_event_cb(lv_event_t * e)
{
    //1. 获取滑块的用户数据
    lv_obj_t * slider = lv_event_get_target(e);
    int value = lv_slider_get_value(slider);

    printf("slider_event_cb,%d\n",value);
}
/**
 * @brief 初始化UI界面
 *
 */
void ui_init(void)
{
    /* 基础属性介绍

    // 在大多数情况下，LVGL 控件的 API 函数结构如下：
    // lv_ + <widget_name> + create(parent)
    // lv_ + <widget_name> + set + <property>(widget, value)
    // lv_ + <widget_name> + get + <property>(widget)
    // lv_ + <widget_name> + add + <property>(widget)

    //1.获取显示区域
    lv_obj_t * scr = lv_screen_active();

    //2.创建一个新屏幕 => 有默认大小100*100和默认样式边框和圆角
    lv_obj_t * new_scr = lv_obj_create(scr); //参数scr说明这个新屏幕是scr的子对象，scr是父对象

    //3.创建一个按钮
    lv_obj_t * btn = lv_button_create(new_scr);

    //3.1 通用（obj）控件的属性设置（obj就是各种控件的通用属性）
    lv_obj_set_pos(btn, 20, 30);  //按钮btn位置设置
    lv_obj_set_size(btn, 40, 20); //按钮btn大小设置

    //3.2 某些控件的特殊属性设置（不同控件之间有自己独有的属性设置）


    //4. 创建一个滑块
    lv_obj_t * slider = lv_slider_create(new_scr);

    //4.1 设置滑块的通用属性
    lv_obj_set_pos(slider, 10, 60);  //滑块slider位置设置
    lv_obj_set_size(slider, 80, 10); //滑块slider大小设置

    //4.2 设置滑块的特殊属性
    lv_slider_set_range(slider, 0, 10);   //将滑块设置成11个刻度（刻度越大越丝滑）
    lv_slider_set_value(slider, 5, LV_ANIM_ON);  //将滑块默认位置设置成5,LV_ANIM_ON表示开启动画,在启动是时候会看到滑块移动到5的位置，LV_ANIM_OFF表示不开启动画

    //5.删除组件
    //删除组件是会动态释放被删除组件的空间，适合进行有限资源管理的情况
    //lv_obj_delete(slider);   //直接删除组件，但是有时候不会立即生效（因为该组件可能正在被使用）
    lv_obj_delete_delayed(slider, 3000); // 延时3秒删除组件
    //lv_obj_delete_async(slider); // 异步删除组件，不会阻塞主线程,会在下次刷新UI时删除组件
    //lv_obj_clean(new_scr); // 清除组件内的所有子对象
    lv_obj_null_on_delete(&slider); // 将组件对应的lv_obj_t指针设置为NULL,防止指针悬空，便于检查组件是否还存在（该API并不会删除组件，需要和前面的delete配合使用）

    */

    /*图层介绍
    //1.获取显示区域 => 创建一个父级
    lv_obj_t * scr = lv_screen_active();

    //2.创建一个新屏幕 => 有默认大小100*100和默认样式边框和圆角 => 创建第一个子级
    lv_obj_t * new_scr1 = lv_obj_create(scr); //参数scr说明这个新屏幕是scr的子对象，scr是父对象
    lv_obj_set_pos(new_scr1, 20, 20);
    lv_obj_set_size(new_scr1, 100, 200);

    //3.创建第二个屏幕 => 第二个子级
    lv_obj_t * new_scr2 = lv_obj_create(scr);
    lv_obj_set_pos(new_scr2, 30, 30);
    lv_obj_set_size(new_scr2, 100, 300);

    //4.创建第三个屏幕 => 第三个子级
    lv_obj_t * new_scr3 = lv_obj_create(scr);
    lv_obj_set_pos(new_scr3, 40, 40);

    //越年轻默认图层就越靠顶，父级在最底层

    //5.通过编号获取父级的子对象
    lv_obj_t * child = lv_obj_get_child(scr, 0);   //获取scr的第一个子对象
    if(child != NULL)
    {
        lv_obj_set_pos(child, 50, 50);  //更改第一个子对象的属性
    }

    //6.改变子级顺序
    //lv_obj_swap(new_scr3, child);    //交换，new_scr3会成为scr的第一个子对象，new_scr1会成为scr的第二个子对象，new_scr2会成为scr的第三个子对象
    lv_obj_move_to_index(new_scr3, 0);    //移动，new_scr3会成为scr的第一个子对象，new_scr1会成为scr的第二个子对象，new_scr2会成为scr的第三个子对象
    */

    /*位置和大小
    //1.获取显示区域
    lv_obj_t * scr = lv_screen_active();

    //2.创建一个新屏幕 => 有默认大小100*100和默认样式边框和圆角
    lv_obj_t * new_scr = lv_obj_create(scr); //参数scr说明这个新屏幕是scr的子对象，scr是父对象
    lv_obj_set_pos(new_scr, 50, 50);
    //3.设置新屏幕的属性(类似于前端的盒模型)
    //3.1. 设置屏幕的边框厚度
    lv_obj_set_style_border_width(new_scr, 0, LV_PART_MAIN);    //设置屏幕的边框厚度为0

    //3.2. 设置屏幕的圆角
    lv_obj_set_style_radius(new_scr, 0, LV_PART_MAIN);    //设置屏幕的圆角为0

    //3.3. 设置屏幕的内边距
    lv_obj_set_style_pad_all(new_scr, 0, LV_PART_MAIN);    //设置屏幕的内边距为0
    // lv_obj_set_style_pad_left(new_scr, 0, LV_PART_MAIN);    //单独设置屏幕的左边距为0
    // lv_obj_set_style_pad_right(new_scr, 0, LV_PART_MAIN);    //单独设置屏幕的右边距为0
    // lv_obj_set_style_pad_top(new_scr, 0, LV_PART_MAIN);    //单独设置屏幕的上边距为0
    // lv_obj_set_style_pad_bottom(new_scr, 0, LV_PART_MAIN);    //单独设置屏幕的下边距为0

    //4.创建一个按钮
    lv_obj_t * btn = lv_button_create(new_scr);

    //4.1 设置按钮的位置
    //lv_obj_set_pos(btn,0,0);    //子元素的位置坐标是相对于父元素的坐标
    //lv_obj_align(btn,LV_ALIGN_CENTER, 0, 0); //将按钮btn居中对齐到新屏幕new_scr,后面的两个0分别是x,y的偏移量,就是在原居中上的偏移
    lv_obj_set_align(btn, LV_ALIGN_CENTER); //没有x,y的偏移量,就是居中对齐
    //4.2 设置按钮的大小
    lv_obj_set_size(btn, lv_pct(50), lv_pct(50)); //lv_pct(50)表示按钮btn的宽度和高度都是父元素的50%  (常用的大小设置方法)
    */

    /*样式介绍
    //1.获取显示区域
    lv_obj_t * scr = lv_screen_active();

    //2.创建一个新屏幕 => 有默认大小100*100和默认样式边框和圆角
    lv_obj_t * new_scr = lv_obj_create(scr); //参数scr说明这个新屏幕是scr的子对象，scr是父对象

    //2.1 修改屏幕不同部件的样式
    lv_obj_set_style_bg_color(new_scr, lv_palette_main(LV_PALETTE_BLUE_GREY), LV_PART_MAIN);    //设置屏幕的背景颜色为蓝色灰色
    lv_obj_set_style_bg_color(new_scr, lv_palette_main(LV_PALETTE_RED), LV_PART_SCROLLBAR);    //设置屏幕的背景颜色为蓝色


    //3. 创建一个超出屏幕限制的按键
    lv_obj_t * btn = lv_button_create(new_scr);
    lv_obj_set_pos(btn, 1000, 1000);

    //4. 在主屏幕上创建一个滑块
    lv_obj_t * slider = lv_slider_create(scr);

    //4.1 修改滑块的样式颜色
    lv_obj_set_pos(slider, 100, 200);
    lv_obj_set_size(slider,10,100); //滑块会竖起来
    lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_AMBER), LV_PART_MAIN); //设置滑块主体（滑槽）颜色为黄色
    lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR); //设置滑块的滑动部件（滑动后的滑槽）为绿色
    lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_RED), LV_PART_KNOB); //设置滑块的旋钮部件为红色

    //同一个组件在不同状态下可以有不同的样式、
    //5. 创建一个按钮
    lv_obj_t * btn1 = lv_button_create(scr);

    //5.1 设置按钮的位置和大小
    lv_obj_set_pos(btn1,150,200);
    lv_obj_set_size(btn1,50,20);

    //5.2 设置按钮的样式
    lv_obj_set_style_bg_color(btn1, lv_palette_main(LV_PALETTE_GREEN),LV_PART_MAIN); //按钮主体颜色为绿色（默认未触发状态）
    lv_obj_set_style_bg_color(btn1, lv_palette_main(LV_PALETTE_RED), LV_STATE_PRESSED); //按钮被按下后显示为红色
    */

    //1.获取显示区域
    lv_obj_t * scr = lv_screen_active();

    //2. 创建一个按钮
    lv_obj_t * btn = lv_button_create(scr);

    //3. 按钮位置和大小
    lv_obj_set_pos(btn,LV_PCT(50),LV_PCT(50));
    lv_obj_set_size(btn,50,20);

    //4. 添加按钮的事件
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, "hello world!");

    //5. 创建一个滑块
    lv_obj_t * slider = lv_slider_create(scr);

    //5.1 设置滑块的位置和大小
    lv_obj_set_pos(slider, 100, 200);
    lv_obj_set_size(slider,100,10);

    //5.2 添加滑块的事件
    lv_obj_add_event_cb(slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, slider);

}
