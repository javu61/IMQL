#include <qdos.h>
#include <stdio.h>
#include "game.h"
#include "platform.h"
#include "fb.h"

#define SV_CHBASE 0x78
#define SV_CHTOP 0x7C
#define SD_SCRB 0x32
#define DEFAULT_SCREEN_BASE ((u8 *)0x20000L)
#define WAIT_LOOPS 2500

static u8 *screen_base = DEFAULT_SCREEN_BASE;
static u16 frame;

static void detect_screen_base(void)
{
    char *sysvars;
    long version;
    char *table_base;
    char *table_top;
    char *channel;

    sysvars = NULL;
    version = 0;
    mt_inf(&sysvars, &version);
    if (sysvars == NULL) {
        return;
    }
    table_base = *(char **)(sysvars + SV_CHBASE);
    table_top = *(char **)(sysvars + SV_CHTOP);
    if (table_base == NULL || table_top == NULL || table_top <= table_base) {
        return;
    }
    channel = *(char **)table_base;
    if (channel == NULL) {
        return;
    }
    screen_base = *(u8 **)(channel + SD_SCRB);
    if (screen_base == NULL) {
        screen_base = DEFAULT_SCREEN_BASE;
    }
}

void plat_init(void)
{
    short mode = 4;
    short type = -1;

    mt_dmode(&mode, &type);
    detect_screen_base();
    frame = 0;
}

void plat_shutdown(void)
{
    chanid_t channel;
    int written;

    channel = io_open("mdv1_imql.raw", NEW_OVER);
    if (channel < 0) {
        printf("No se pudo abrir mdv1_imql.raw\n");
        return;
    }
    written = fs_save(channel, screen_base, FB_SIZE);
    io_close(channel);
    if (written != FB_SIZE) {
        printf("Error al volcar mdv1_imql.raw: %d\n", written);
    }
}

u8 *plat_fb(void)
{
    return screen_base;
}

void plat_present(void)
{
}

u16 plat_keys(void)
{
    return game_demo_keys(frame);
}

void plat_wait_frame(void)
{
    volatile u32 i;

    frame++;
    for (i = 0; i < WAIT_LOOPS; i++) {
    }
}

void plat_beep(u16 pitch, u16 frames)
{
    (void)pitch;
    (void)frames;
}

int main(void)
{
    game_run();
    return 0;
}
