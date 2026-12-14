#ifndef PLATFORM_WII_KEYBOARD_H
#define PLATFORM_WII_KEYBOARD_H

#ifdef __wii__

void wii_keyboard_show(void);
void wii_keyboard_hide(void);
void wii_keyboard_draw(void);
int wii_keyboard_handle_mouse_button(int x, int y, int is_left, int is_down);

#endif // __wii__
#endif // PLATFORM_WII_KEYBOARD_H
