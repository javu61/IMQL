#include <qdos.h>
#include <stdio.h>
#include "game.h"
#include "platform.h"
#include "fb.h"

#define SV_CHBASE 0x78
#define SV_CHTOP 0x7C
#define SD_SCRB 0x32
#define DEFAULT_SCREEN_BASE ((u8 *)0x20000L)
#define QL_POLL_MASK 0xFFFFFFFFu
#define QL_ROW_CURSORS 1
#define QL_ROW_MODIFIERS 7
#define QL_DOWN 0x80
#define QL_SPACE 0x40
#define QL_RIGHT 0x10
#define QL_ESC 0x08
#define QL_UP 0x04
#define QL_LEFT 0x02
#define QL_CTRL 0x02

static u8 *screen_base = DEFAULT_SCREEN_BASE;
static char key_params[8] = {9, 1, 0, 0, 0, 0, 0, 2};
static volatile u32 ql_poll_count;
static u32 ql_cycle_start;
static int ql_cycle_aligned;
static QL_LINK_t ql_poll_link;

static void ql_poll(void)
{
    ql_poll_count = (ql_poll_count + 1u) & QL_POLL_MASK;
}

static int ql_poll_before(u32 now, u32 target)
{
    return ((now - target) & QL_POLL_MASK) >= 0x80000000u;
}

static void ql_wait_next_poll(void)
{
    u32 target;

    target = (ql_poll_count + 1u) & QL_POLL_MASK;
    while (ql_poll_before(ql_poll_count, target)) {
    }
}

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

static int read_key_row(char row)
{
    key_params[6] = row;
    return mt_ipcom(key_params);
}

void plat_init(void)
{
    short mode = 8;
    short type = -1;

    mt_dmode(&mode, &type);
    detect_screen_base();
    ql_poll_count = 0;
    ql_poll_link.l_next = 0;
    ql_poll_link.l_rtn = ql_poll;
    mt_lpoll(&ql_poll_link);
    ql_cycle_start = ql_poll_count;
    ql_cycle_aligned = 0;
}

void plat_shutdown(void)
{
    chanid_t channel;
    int written;

    mt_rpoll(&ql_poll_link);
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
    u16 keys;
    int row_cursors;
    int row_modifiers;

    keys = 0;
    row_cursors = read_key_row(QL_ROW_CURSORS);
    if (row_cursors >= 0) {
        if (row_cursors & QL_LEFT) {
            keys |= KEY_LEFT;
        }
        if (row_cursors & QL_RIGHT) {
            keys |= KEY_RIGHT;
        }
        if (row_cursors & QL_UP) {
            keys |= KEY_UP;
        }
        if (row_cursors & QL_DOWN) {
            keys |= KEY_DOWN;
        }
        if (row_cursors & QL_SPACE) {
            keys |= KEY_FIRE;
        }
        if (row_cursors & QL_ESC) {
            keys |= KEY_QUIT;
        }
    }

    row_modifiers = read_key_row(QL_ROW_MODIFIERS);
    if (row_modifiers >= 0 && (row_modifiers & QL_CTRL)) {
        keys |= KEY_FIRE;
    }
    return keys;
}

void plat_cycle_begin(void)
{
    if (!ql_cycle_aligned) {
        ql_wait_next_poll();
    }
    ql_cycle_start = ql_poll_count;
    ql_cycle_aligned = 1;
}

void plat_wait_cycle(void)
{
    u32 target;
    u32 elapsed;
    int waited;

    target = (ql_cycle_start + 1u) & QL_POLL_MASK;
    waited = ql_poll_before(ql_poll_count, target);
    while (ql_poll_before(ql_poll_count, target)) {
    }
    elapsed = (ql_poll_count - ql_cycle_start) & QL_POLL_MASK;
    ql_cycle_aligned = (waited && elapsed == 1u);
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
