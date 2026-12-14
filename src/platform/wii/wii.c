#include "platform/wii/wii.h"

#include "game/system.h"
#include "graphics/screen.h"
#include "input/mouse.h"

#include <fat.h>
#include <ogc/system.h>
#include <sys/stat.h>
#include <unistd.h>

static int dir_has_c3_data(const char *path)
{
    struct stat st;
    char check_path[256];
    SDL_snprintf(check_path, sizeof(check_path), "%s/c3.eng", path);
    if (stat(check_path, &st) == 0) {
        return 1;
    }
    SDL_snprintf(check_path, sizeof(check_path), "%s/C3.ENG", path);
    return stat(check_path, &st) == 0;
}

static void center_mouse_cursor(void)
{
    int x = screen_width() / 2;
    int y = screen_height() / 2;
    system_set_mouse_position(&x, &y);
    mouse_set_position(x, y);
}

void wii_early_init(void)
{
    if (!fatInitDefault()) {
        SYS_Report("Julius Wii: fatInitDefault() failed\n");
        return;
    }

    if (!dir_has_c3_data(".")) {
        static const char *fallback_dirs[] = {
            "sd:/apps/julius",
            "usb:/apps/julius",
        };
        for (size_t i = 0; i < sizeof(fallback_dirs) / sizeof(fallback_dirs[0]); i++) {
            if (chdir(fallback_dirs[i]) == 0 && dir_has_c3_data(".")) {
                SYS_Report("Julius Wii: switched working dir to %s\n", fallback_dirs[i]);
                return;
            }
        }
        // Still prefer sd:/apps/julius for julius-log.txt if it exists
        chdir("sd:/apps/julius");
    }
}

void wii_log(const char *message)
{
    SYS_Report("Julius: %s\n", message);
}

void platform_init_callback(void)
{
    center_mouse_cursor();
}
