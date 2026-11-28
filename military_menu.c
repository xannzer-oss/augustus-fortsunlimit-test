#include "military_menu.h"

#include "city/view.h"
#include "figure/formation.h"
#include "graphics/generic_button.h"
#include "graphics/lang_text.h"
#include "graphics/panel.h"
#include "graphics/window.h"
#include "input/input.h"
#include "map/grid.h"
#include "widget/sidebar/military.h"
#include "window/city.h"

#define MENU_X_OFFSET 170
#define MENU_Y_OFFSET 72
#define MENU_ITEM_HEIGHT 24
#define MENU_CLICK_MARGIN 20
#define MAX_MENU_LEGIONS 30

static struct {
    int active_buttons;
    int focus_button_id;
} data;

static void button_menu_item(int index, int param2);

static generic_button menu_buttons[] = {
    {0, 0, 160, 24, button_menu_item, button_none, 1, 0},
    {0, 24, 160, 24, button_menu_item, button_none, 2, 0},
    {0, 48, 160, 24, button_menu_item, button_none, 3, 0},
    {0, 72, 160, 24, button_menu_item, button_none, 4, 0},
    {0, 96, 160, 24, button_menu_item, button_none, 5, 0},
    {0, 120, 160, 24, button_menu_item, button_none, 6, 0},
    {0, 144, 160, 24, button_menu_item, button_none, 7, 0},
    {0, 168, 160, 24, button_menu_item, button_none, 8, 0},
    {0, 192, 160, 24, button_menu_item, button_none, 9, 0},
    {0, 216, 160, 24, button_menu_item, button_none, 10, 0},
    {0, 240, 160, 24, button_menu_item, button_none, 11, 0},
    {0, 264, 160, 24, button_menu_item, button_none, 12, 0},
    {0, 288, 160, 24, button_menu_item, button_none, 13, 0},
    {0, 312, 160, 24, button_menu_item, button_none, 14, 0},
    {0, 336, 160, 24, button_menu_item, button_none, 15, 0},
    {0, 360, 160, 24, button_menu_item, button_none, 16, 0},
    {0, 384, 160, 24, button_menu_item, button_none, 17, 0},
    {0, 408, 160, 24, button_menu_item, button_none, 18, 0},
    {0, 432, 160, 24, button_menu_item, button_none, 19, 0},
    {0, 456, 160, 24, button_menu_item, button_none, 20, 0},
    {0, 480, 160, 24, button_menu_item, button_none, 21, 0},
    {0, 504, 160, 24, button_menu_item, button_none, 22, 0},
    {0, 528, 160, 24, button_menu_item, button_none, 23, 0},
    {0, 552, 160, 24, button_menu_item, button_none, 24, 0},
    {0, 576, 160, 24, button_menu_item, button_none, 25, 0},
    {0, 600, 160, 24, button_menu_item, button_none, 26, 0},
    {0, 624, 160, 24, button_menu_item, button_none, 27, 0},
    {0, 648, 160, 24, button_menu_item, button_none, 28, 0},
    {0, 672, 160, 24, button_menu_item, button_none, 29, 0},
    {0, 696, 160, 24, button_menu_item, button_none, 30, 0},
};

static int get_sidebar_x_offset(void)
{
    int view_x, view_y, view_width, view_height;
    city_view_get_viewport(&view_x, &view_y, &view_width, &view_height);
    return view_x + view_width;
}

static int get_max_menu_items(void)
{
    int view_x, view_y, view_width, view_height;
    city_view_get_viewport(&view_x, &view_y, &view_width, &view_height);
    int max_items = (view_height - MENU_Y_OFFSET) / MENU_ITEM_HEIGHT;
    if (max_items > MAX_MENU_LEGIONS) {
        max_items = MAX_MENU_LEGIONS;
    }
    if (max_items < 1) {
        max_items = 1;
    }
    return max_items;
}

static void draw_background(void)
{
    window_city_draw_panels();
}

static void draw_foreground(void)
{
    window_city_draw();
    int num_legions = formation_get_num_legions();
    int max_items = get_max_menu_items();
    if (num_legions > max_items) {
        num_legions = max_items;
    }
    int x_offset = get_sidebar_x_offset();

    for (int i = 0; i < num_legions; i++) {
        const formation *m = formation_get(formation_for_legion(i + 1));
        label_draw(x_offset - 170, 74 + 24 * i, 10, data.focus_button_id == i + 1 ? 1 : 2);
        lang_text_draw_centered(138, m->legion_id, x_offset - 170, 77 + 24 * i, 160, FONT_NORMAL_GREEN);
    }
    data.active_buttons = num_legions;
}

static int click_outside_menu(const mouse *m, int x_offset)
{
    return m->left.went_up &&
          (m->x < x_offset - MENU_X_OFFSET - MENU_CLICK_MARGIN ||
           m->x > x_offset + MENU_CLICK_MARGIN ||
           m->y < MENU_Y_OFFSET - MENU_CLICK_MARGIN ||
           m->y > MENU_Y_OFFSET + MENU_CLICK_MARGIN + MENU_ITEM_HEIGHT * data.active_buttons);
}


static void handle_input(const mouse *m, const hotkeys *h)
{
    int x_offset = get_sidebar_x_offset();
    if (generic_buttons_handle_mouse(m, x_offset - MENU_X_OFFSET, MENU_Y_OFFSET,
        menu_buttons, data.active_buttons, &data.focus_button_id)) {
        return;
    }
    if (input_go_back_requested(m, h)) {
        window_go_back();
        return;
    }
    if (click_outside_menu(m, x_offset)) {
        window_go_back();
    }
}

static void button_menu_item(int index, int param2)
{
    int formation_id = formation_for_legion(index);
    const formation *m = formation_get(formation_id);
    city_view_go_to_grid_offset(map_grid_offset(m->x_home, m->y_home));
    window_city_military_show(formation_id);
}

void window_military_menu_show(void)
{
    window_type window = {
        WINDOW_MILITARY_MENU,
        draw_background,
        draw_foreground,
        handle_input,
        0
    };
    window_show(&window);
}
