#include "platform/wii/wii_keyboard.h"
#include "platform/wii/wii.h"

#include "graphics/color.h"
#include "graphics/font.h"
#include "graphics/graphics.h"
#include "graphics/screen.h"
#include "graphics/text.h"
#include "input/keyboard.h"
#include "input/mouse.h"

#include <stdint.h>

#define KB_PADDING 8
#define KB_KEY_W 40
#define KB_KEY_H 24
#define KB_GAP 4
#define KB_ROWS 5
#define KB_PANEL_W (10 * KB_KEY_W + 9 * KB_GAP + 2 * KB_PADDING)
#define KB_PANEL_H (KB_ROWS * KB_KEY_H + (KB_ROWS - 1) * KB_GAP + 2 * KB_PADDING)

typedef enum {
    KEY_CHAR,
    KEY_SHIFT,
    KEY_BACKSPACE,
    KEY_SPACE,
    KEY_OK,
    KEY_CLOSE
} key_type;

typedef struct {
    int x;
    int y;
    int w;
    int h;
    key_type type;
    char lower;
    char upper;
    const char *label;
} kb_key;

static struct {
    int visible;
    int shift;
} vkbd;

static void get_panel_origin(int *px, int *py)
{
    *px = (screen_width() - KB_PANEL_W) / 2;
    *py = screen_height() - KB_PANEL_H - 8;
    if (*px < 0) {
        *px = 0;
    }
    if (*py < 0) {
        *py = 0;
    }
}

static int build_keys(kb_key *keys, int max_keys)
{
    static const char *row0 = "1234567890";
    static const char *row1_l = "qwertyuiop";
    static const char *row1_u = "QWERTYUIOP";
    static const char *row2_l = "asdfghjkl";
    static const char *row2_u = "ASDFGHJKL";
    static const char *row3_l = "zxcvbnm";
    static const char *row3_u = "ZXCVBNM";

    int px, py;
    get_panel_origin(&px, &py);
    int n = 0;

    // Row 0: 1..0
    int y = py + KB_PADDING;
    int x = px + KB_PADDING;
    for (int i = 0; i < 10 && n < max_keys; i++) {
        keys[n++] = (kb_key) { x, y, KB_KEY_W, KB_KEY_H, KEY_CHAR, row0[i], row0[i], 0 };
        x += KB_KEY_W + KB_GAP;
    }

    // Row 1: q..p
    y += KB_KEY_H + KB_GAP;
    x = px + KB_PADDING;
    for (int i = 0; i < 10 && n < max_keys; i++) {
        keys[n++] = (kb_key) { x, y, KB_KEY_W, KB_KEY_H, KEY_CHAR, row1_l[i], row1_u[i], 0 };
        x += KB_KEY_W + KB_GAP;
    }

    // Row 2: a..l (centered)
    y += KB_KEY_H + KB_GAP;
    x = px + KB_PADDING + (KB_KEY_W + KB_GAP) / 2;
    for (int i = 0; i < 9 && n < max_keys; i++) {
        keys[n++] = (kb_key) { x, y, KB_KEY_W, KB_KEY_H, KEY_CHAR, row2_l[i], row2_u[i], 0 };
        x += KB_KEY_W + KB_GAP;
    }

    // Row 3: Shift + z..m + Del
    y += KB_KEY_H + KB_GAP;
    x = px + KB_PADDING;
    int wide_w = KB_KEY_W + (KB_KEY_W + KB_GAP) / 2;
    if (n < max_keys) {
        keys[n++] = (kb_key) { x, y, wide_w, KB_KEY_H, KEY_SHIFT, 0, 0, "Shift" };
    }
    x += wide_w + KB_GAP;
    for (int i = 0; i < 7 && n < max_keys; i++) {
        keys[n++] = (kb_key) { x, y, KB_KEY_W, KB_KEY_H, KEY_CHAR, row3_l[i], row3_u[i], 0 };
        x += KB_KEY_W + KB_GAP;
    }
    if (n < max_keys) {
        int del_w = (px + KB_PANEL_W - KB_PADDING) - x;
        keys[n++] = (kb_key) { x, y, del_w, KB_KEY_H, KEY_BACKSPACE, 0, 0, "Del" };
    }

    // Row 4: Space + OK + Hide
    y += KB_KEY_H + KB_GAP;
    x = px + KB_PADDING;
    int inner_w = KB_PANEL_W - 2 * KB_PADDING;
    int ok_w = 88;
    int close_w = 72;
    int space_w = inner_w - ok_w - close_w - 2 * KB_GAP;
    if (n < max_keys) {
        keys[n++] = (kb_key) { x, y, space_w, KB_KEY_H, KEY_SPACE, ' ', ' ', "Space" };
    }
    x += space_w + KB_GAP;
    if (n < max_keys) {
        keys[n++] = (kb_key) { x, y, ok_w, KB_KEY_H, KEY_OK, 0, 0, "OK" };
    }
    x += ok_w + KB_GAP;
    if (n < max_keys) {
        keys[n++] = (kb_key) { x, y, close_w, KB_KEY_H, KEY_CLOSE, 0, 0, "Hide" };
    }

    return n;
}

static int point_in_rect(int px, int py, int rx, int ry, int rw, int rh)
{
    return px >= rx && px < rx + rw && py >= ry && py < ry + rh;
}

void wii_keyboard_show(void)
{
    vkbd.visible = 1;
    // Start with uppercase if the text box is currently empty
    const uint8_t *text = keyboard_get_text();
    vkbd.shift = (!text || text[0] == 0) ? 1 : 0;
    SDL_StartTextInput();
}

void wii_keyboard_hide(void)
{
    vkbd.visible = 0;
    SDL_StopTextInput();
}

void platform_show_virtual_keyboard(void)
{
    wii_keyboard_show();
}

void platform_hide_virtual_keyboard(void)
{
    wii_keyboard_hide();
}

void wii_keyboard_draw(void)
{
    if (!vkbd.visible) {
        return;
    }
    if (!keyboard_is_capturing()) {
        vkbd.visible = 0;
        return;
    }

    int px, py;
    get_panel_origin(&px, &py);

    graphics_reset_clip_rectangle();

    // Panel background and border
    graphics_fill_rect(px, py, KB_PANEL_W, KB_PANEL_H, COLOR_TOOLTIP);
    graphics_draw_rect(px, py, KB_PANEL_W, KB_PANEL_H, COLOR_INSET_LIGHT);
    graphics_draw_rect(px + 1, py + 1, KB_PANEL_W - 2, KB_PANEL_H - 2, COLOR_BLACK);

    kb_key keys[48];
    int count = build_keys(keys, 48);
    const mouse *m = mouse_get();

    for (int i = 0; i < count; i++) {
        const kb_key *k = &keys[i];
        int hovered = point_in_rect(m->x, m->y, k->x, k->y, k->w, k->h);
        color_t fill = COLOR_SIDEBAR;
        if (k->type == KEY_SHIFT && vkbd.shift) {
            fill = COLOR_FONT_YELLOW;
        } else if (k->type == KEY_OK) {
            fill = COLOR_MINIMAP_LIGHT;
        }
        if (hovered) {
            fill = COLOR_WHITE;
        }

        graphics_fill_rect(k->x, k->y, k->w, k->h, fill);
        graphics_draw_rect(k->x, k->y, k->w, k->h, hovered ? COLOR_BLACK : COLOR_INSET_DARK);

        uint8_t label_buf[16];
        if (k->label) {
            int j = 0;
            while (k->label[j] && j < 15) {
                label_buf[j] = (uint8_t) k->label[j];
                j++;
            }
            label_buf[j] = 0;
        } else {
            label_buf[0] = (uint8_t) (vkbd.shift ? k->upper : k->lower);
            label_buf[1] = 0;
        }

        text_draw_centered(label_buf, k->x, k->y + 5, k->w, FONT_NORMAL_BLACK, COLOR_BLACK);
    }
}

int wii_keyboard_handle_mouse_button(int x, int y, int is_left, int is_down)
{
    if (!vkbd.visible) {
        return 0;
    }
    if (!keyboard_is_capturing()) {
        vkbd.visible = 0;
        return 0;
    }

    int px, py;
    get_panel_origin(&px, &py);
    if (!point_in_rect(x, y, px, py, KB_PANEL_W, KB_PANEL_H)) {
        return 0;
    }

    // Consume all clicks inside the keyboard panel so they don't click through to the game
    if (!is_down) {
        return 1;
    }
    if (!is_left) {
        keyboard_backspace();
        return 1;
    }

    kb_key keys[48];
    int count = build_keys(keys, 48);
    for (int i = 0; i < count; i++) {
        const kb_key *k = &keys[i];
        if (!point_in_rect(x, y, k->x, k->y, k->w, k->h)) {
            continue;
        }
        switch (k->type) {
            case KEY_CHAR: {
                char buf[2] = { vkbd.shift ? k->upper : k->lower, 0 };
                keyboard_text(buf);
                if (vkbd.shift) {
                    vkbd.shift = 0;
                }
                break;
            }
            case KEY_SPACE:
                keyboard_text(" ");
                break;
            case KEY_SHIFT:
                vkbd.shift = !vkbd.shift;
                break;
            case KEY_BACKSPACE:
                keyboard_backspace();
                break;
            case KEY_OK:
                vkbd.visible = 0;
                keyboard_return();
                break;
            case KEY_CLOSE:
                vkbd.visible = 0;
                break;
        }
        break;
    }
    return 1;
}
