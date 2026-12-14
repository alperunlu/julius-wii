#ifndef PLATFORM_WII_H
#define PLATFORM_WII_H

#ifdef __wii__

#include "SDL.h"
#include "platform/wii/wii_keyboard.h"

#define PLATFORM_ENABLE_INIT_CALLBACK
void platform_init_callback(void);

#define PLATFORM_USE_VIRTUAL_KEYBOARD
void platform_show_virtual_keyboard(void);
void platform_hide_virtual_keyboard(void);

#define PLATFORM_USE_SOFTWARE_CURSOR

void wii_early_init(void);
void wii_log(const char *message);

#endif // __wii__
#endif // PLATFORM_WII_H
