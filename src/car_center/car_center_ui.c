#include "car_center_ui.h"

enum {
    COLOR_BG        = 0x10151b,
    COLOR_PANEL     = 0x19212a,
    COLOR_PANEL_2   = 0x202b36,
    COLOR_LINE      = 0x2d3a46,
    COLOR_TEXT      = 0xf2f6f8,
    COLOR_MUTED     = 0x8d9aa8,
    COLOR_ACCENT    = 0x19d6c2,
    COLOR_ACCENT_2  = 0x2fa7ff,
    COLOR_WARN      = 0xffa53d,
    COLOR_DANGER    = 0xff5d5d
};

static lv_style_t st_root;
static lv_style_t st_panel;
static lv_style_t st_panel_soft;
static lv_style_t st_text;
static lv_style_t st_muted;
static lv_style_t st_accent_text;
static lv_style_t st_button;
static lv_style_t st_button_checked;
static lv_style_t st_small_button;
static lv_style_t st_route_line;
static lv_style_t st_route_shadow;
static bool styles_ready;

static const lv_point_precise_t route_shadow_points[] = {
    { 18, 92 }, { 56, 62 }, { 90, 76 }, { 121, 38 }
};

static const lv_point_precise_t route_points[] = {
    { 18, 92 }, { 56, 62 }, { 90, 76 }, { 121, 38 }
};

static void init_styles(void)
{
    if(styles_ready) return;
    styles_ready = true;

    lv_style_init(&st_root);
    lv_style_set_bg_color(&st_root, lv_color_hex(COLOR_BG));
    lv_style_set_bg_opa(&st_root, LV_OPA_COVER);
    lv_style_set_pad_all(&st_root, 0);
    lv_style_set_border_width(&st_root, 0);

    lv_style_init(&st_panel);
    lv_style_set_bg_color(&st_panel, lv_color_hex(COLOR_PANEL));
    lv_style_set_bg_opa(&st_panel, LV_OPA_COVER);
    lv_style_set_radius(&st_panel, 7);
    lv_style_set_border_width(&st_panel, 1);
    lv_style_set_border_color(&st_panel, lv_color_hex(COLOR_LINE));
    lv_style_set_pad_all(&st_panel, 6);

    lv_style_init(&st_panel_soft);
    lv_style_set_bg_color(&st_panel_soft, lv_color_hex(COLOR_PANEL_2));
    lv_style_set_bg_opa(&st_panel_soft, LV_OPA_COVER);
    lv_style_set_radius(&st_panel_soft, 6);
    lv_style_set_border_width(&st_panel_soft, 0);
    lv_style_set_pad_all(&st_panel_soft, 4);

    lv_style_init(&st_text);
    lv_style_set_text_color(&st_text, lv_color_hex(COLOR_TEXT));
    lv_style_set_text_opa(&st_text, LV_OPA_COVER);

    lv_style_init(&st_muted);
    lv_style_set_text_color(&st_muted, lv_color_hex(COLOR_MUTED));
    lv_style_set_text_opa(&st_muted, LV_OPA_COVER);

    lv_style_init(&st_accent_text);
    lv_style_set_text_color(&st_accent_text, lv_color_hex(COLOR_ACCENT));
    lv_style_set_text_opa(&st_accent_text, LV_OPA_COVER);

    lv_style_init(&st_button);
    lv_style_set_bg_color(&st_button, lv_color_hex(0x26313d));
    lv_style_set_bg_opa(&st_button, LV_OPA_COVER);
    lv_style_set_radius(&st_button, 6);
    lv_style_set_border_width(&st_button, 1);
    lv_style_set_border_color(&st_button, lv_color_hex(0x344454));
    lv_style_set_pad_all(&st_button, 2);
    lv_style_set_text_color(&st_button, lv_color_hex(COLOR_TEXT));

    lv_style_init(&st_button_checked);
    lv_style_set_bg_color(&st_button_checked, lv_color_hex(COLOR_ACCENT));
    lv_style_set_border_color(&st_button_checked, lv_color_hex(COLOR_ACCENT));
    lv_style_set_text_color(&st_button_checked, lv_color_hex(0x061111));

    lv_style_init(&st_small_button);
    lv_style_set_bg_color(&st_small_button, lv_color_hex(0x25303a));
    lv_style_set_bg_opa(&st_small_button, LV_OPA_COVER);
    lv_style_set_radius(&st_small_button, LV_RADIUS_CIRCLE);
    lv_style_set_border_width(&st_small_button, 0);
    lv_style_set_pad_all(&st_small_button, 0);
    lv_style_set_text_color(&st_small_button, lv_color_hex(COLOR_TEXT));

    lv_style_init(&st_route_shadow);
    lv_style_set_line_width(&st_route_shadow, 9);
    lv_style_set_line_color(&st_route_shadow, lv_color_hex(0x2a3b48));
    lv_style_set_line_rounded(&st_route_shadow, true);
    lv_style_set_line_opa(&st_route_shadow, LV_OPA_COVER);

    lv_style_init(&st_route_line);
    lv_style_set_line_width(&st_route_line, 4);
    lv_style_set_line_color(&st_route_line, lv_color_hex(COLOR_ACCENT));
    lv_style_set_line_rounded(&st_route_line, true);
    lv_style_set_line_opa(&st_route_line, LV_OPA_COVER);
}

static lv_obj_t * label(lv_obj_t * parent, const char * text, lv_style_t * style,
                        lv_coord_t w, lv_align_t align, lv_coord_t x, lv_coord_t y)
{
    lv_obj_t * obj = lv_label_create(parent);
    lv_label_set_text(obj, text);
    lv_label_set_long_mode(obj, LV_LABEL_LONG_MODE_DOTS);
    if(w > 0) lv_obj_set_width(obj, w);
    if(style) lv_obj_add_style(obj, style, 0);
    lv_obj_align(obj, align, x, y);
    return obj;
}

static lv_obj_t * panel(lv_obj_t * parent, lv_coord_t x, lv_coord_t y,
                        lv_coord_t w, lv_coord_t h)
{
    lv_obj_t * obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_add_style(obj, &st_panel, 0);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_pos(obj, x, y);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    return obj;
}

static lv_obj_t * tiny_badge(lv_obj_t * parent, const char * text, lv_color_t color,
                             lv_coord_t x, lv_coord_t y, lv_coord_t w)
{
    lv_obj_t * obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_add_style(obj, &st_panel_soft, 0);
    lv_obj_set_style_bg_color(obj, color, 0);
    lv_obj_set_size(obj, w, 18);
    lv_obj_set_pos(obj, x, y);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * txt = label(obj, text, &st_text, w - 6, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_align(txt, LV_TEXT_ALIGN_CENTER, 0);
    return obj;
}

static lv_obj_t * control_button(lv_obj_t * parent, const char * icon, const char * caption,
                                 lv_coord_t x, lv_coord_t y, bool checked)
{
    lv_obj_t * btn = lv_button_create(parent);
    lv_obj_remove_style_all(btn);
    lv_obj_add_style(btn, &st_button, 0);
    lv_obj_add_style(btn, &st_button_checked, LV_STATE_CHECKED);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_size(btn, 42, 32);
    lv_obj_set_pos(btn, x, y);
    if(checked) lv_obj_add_state(btn, LV_STATE_CHECKED);

    lv_obj_t * icon_label = label(btn, icon, NULL, 36, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_align(icon_label, LV_TEXT_ALIGN_CENTER, 0);

    lv_obj_t * cap = label(btn, caption, NULL, 38, LV_ALIGN_BOTTOM_MID, 0, -2);
    lv_obj_set_style_text_align(cap, LV_TEXT_ALIGN_CENTER, 0);
    return btn;
}

static lv_obj_t * round_button(lv_obj_t * parent, const char * icon, lv_coord_t x, lv_coord_t y)
{
    lv_obj_t * btn = lv_button_create(parent);
    lv_obj_remove_style_all(btn);
    lv_obj_add_style(btn, &st_small_button, 0);
    lv_obj_set_size(btn, 22, 22);
    lv_obj_set_pos(btn, x, y);

    lv_obj_t * txt = label(btn, icon, NULL, 18, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_align(txt, LV_TEXT_ALIGN_CENTER, 0);
    return btn;
}

static void make_top_bar(lv_obj_t * root)
{
    label(root, "09:42", &st_text, 45, LV_ALIGN_TOP_LEFT, 8, 5);
    label(root, LV_SYMBOL_WIFI " 4G", &st_muted, 50, LV_ALIGN_TOP_LEFT, 58, 5);
    label(root, "AUTO", &st_accent_text, 42, LV_ALIGN_TOP_MID, 0, 5);
    label(root, LV_SYMBOL_BATTERY_3 " 76%", &st_text, 62, LV_ALIGN_TOP_RIGHT, -8, 5);
}

static void make_nav_panel(lv_obj_t * root)
{
    lv_obj_t * nav = panel(root, 6, 25, 190, 152);
    lv_obj_set_style_bg_color(nav, lv_color_hex(0x121b23), 0);

    label(nav, LV_SYMBOL_GPS " Central Ave", &st_text, 156, LV_ALIGN_TOP_LEFT, 4, 2);
    label(nav, "2.4 km  |  8 min", &st_accent_text, 100, LV_ALIGN_TOP_LEFT, 4, 20);

    lv_obj_t * grid_a = lv_line_create(nav);
    static const lv_point_precise_t grid_a_pts[] = { { 10, 116 }, { 170, 30 } };
    lv_line_set_points(grid_a, grid_a_pts, 2);
    lv_obj_set_style_line_width(grid_a, 1, 0);
    lv_obj_set_style_line_color(grid_a, lv_color_hex(0x22313d), 0);

    lv_obj_t * grid_b = lv_line_create(nav);
    static const lv_point_precise_t grid_b_pts[] = { { 34, 128 }, { 182, 70 } };
    lv_line_set_points(grid_b, grid_b_pts, 2);
    lv_obj_set_style_line_width(grid_b, 1, 0);
    lv_obj_set_style_line_color(grid_b, lv_color_hex(0x22313d), 0);

    lv_obj_t * shadow = lv_line_create(nav);
    lv_line_set_points(shadow, route_shadow_points, 4);
    lv_obj_add_style(shadow, &st_route_shadow, 0);

    lv_obj_t * route = lv_line_create(nav);
    lv_line_set_points(route, route_points, 4);
    lv_obj_add_style(route, &st_route_line, 0);

    lv_obj_t * car = lv_obj_create(nav);
    lv_obj_remove_style_all(car);
    lv_obj_set_size(car, 13, 13);
    lv_obj_set_style_radius(car, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(car, lv_color_hex(COLOR_ACCENT), 0);
    lv_obj_set_style_border_width(car, 2, 0);
    lv_obj_set_style_border_color(car, lv_color_hex(0xffffff), 0);
    lv_obj_set_pos(car, 50, 56);

    lv_obj_t * dest = lv_obj_create(nav);
    lv_obj_remove_style_all(dest);
    lv_obj_set_size(dest, 11, 11);
    lv_obj_set_style_radius(dest, 2, 0);
    lv_obj_set_style_bg_color(dest, lv_color_hex(COLOR_WARN), 0);
    lv_obj_set_pos(dest, 116, 33);

    tiny_badge(nav, "N", lv_color_hex(0x243241), 154, 4, 24);
    tiny_badge(nav, "ETA 09:50", lv_color_hex(0x273642), 8, 120, 70);
    tiny_badge(nav, "Turn R", lv_color_hex(COLOR_ACCENT_2), 106, 120, 60);
}

static void make_vehicle_panel(lv_obj_t * root)
{
    lv_obj_t * car = panel(root, 202, 25, 112, 152);
    lv_obj_set_style_pad_all(car, 5, 0);

    label(car, "Vehicle", &st_text, 70, LV_ALIGN_TOP_LEFT, 0, 0);
    label(car, "READY", &st_accent_text, 42, LV_ALIGN_TOP_RIGHT, 0, 0);

    lv_obj_t * speed = label(car, "68", &st_text, 42, LV_ALIGN_TOP_LEFT, 4, 24);
    lv_obj_set_style_text_align(speed, LV_TEXT_ALIGN_RIGHT, 0);
    label(car, "km/h", &st_muted, 35, LV_ALIGN_TOP_LEFT, 50, 31);

    label(car, "Range", &st_muted, 42, LV_ALIGN_TOP_LEFT, 4, 52);
    label(car, "316 km", &st_text, 52, LV_ALIGN_TOP_RIGHT, -2, 52);

    lv_obj_t * bar = lv_bar_create(car);
    lv_obj_set_size(bar, 96, 8);
    lv_obj_set_pos(bar, 3, 72);
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, 76, LV_ANIM_OFF);
    lv_obj_set_style_radius(bar, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(0x2c3844), LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(COLOR_ACCENT), LV_PART_INDICATOR);

    control_button(car, LV_SYMBOL_POWER, "Lock", 3, 91, true);
    control_button(car, LV_SYMBOL_EYE_OPEN, "Lamp", 56, 91, false);
}

static void make_bottom_bar(lv_obj_t * root)
{
    lv_obj_t * bottom = panel(root, 6, 184, 308, 50);
    lv_obj_set_style_pad_all(bottom, 5, 0);

    label(bottom, LV_SYMBOL_AUDIO, &st_accent_text, 18, LV_ALIGN_TOP_LEFT, 2, 1);
    label(bottom, "Night Drive", &st_text, 82, LV_ALIGN_TOP_LEFT, 24, 0);
    label(bottom, "FM 98.6", &st_muted, 58, LV_ALIGN_TOP_LEFT, 24, 20);

    round_button(bottom, LV_SYMBOL_PREV, 116, 10);
    round_button(bottom, LV_SYMBOL_PLAY, 144, 10);
    round_button(bottom, LV_SYMBOL_NEXT, 172, 10);

    label(bottom, "22C", &st_text, 34, LV_ALIGN_TOP_LEFT, 212, 3);
    label(bottom, LV_SYMBOL_VOLUME_MID, &st_muted, 20, LV_ALIGN_TOP_LEFT, 248, 3);
    label(bottom, "A/C", &st_accent_text, 30, LV_ALIGN_TOP_RIGHT, -4, 3);

    lv_obj_t * fan = lv_bar_create(bottom);
    lv_obj_set_size(fan, 84, 6);
    lv_obj_align(fan, LV_ALIGN_BOTTOM_RIGHT, -5, -5);
    lv_bar_set_range(fan, 0, 5);
    lv_bar_set_value(fan, 3, LV_ANIM_OFF);
    lv_obj_set_style_radius(fan, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(fan, lv_color_hex(0x303b46), LV_PART_MAIN);
    lv_obj_set_style_bg_color(fan, lv_color_hex(COLOR_ACCENT_2), LV_PART_INDICATOR);
}

lv_obj_t * car_center_ui_create(lv_obj_t * parent)
{
    init_styles();

    if(parent == NULL) {
        parent = lv_screen_active();
    }

    lv_obj_t * root = lv_obj_create(parent);
    lv_obj_remove_style_all(root);
    lv_obj_add_style(root, &st_root, 0);
    lv_obj_set_size(root, CAR_CENTER_UI_WIDTH, CAR_CENTER_UI_HEIGHT);
    lv_obj_set_pos(root, 0, 0);
    lv_obj_clear_flag(root, LV_OBJ_FLAG_SCROLLABLE);

    make_top_bar(root);
    make_nav_panel(root);
    make_vehicle_panel(root);
    make_bottom_bar(root);

    return root;
}
