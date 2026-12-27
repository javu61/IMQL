#include <qdos.h>
#include <stdio.h>

#include "plataforma.h"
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
static QL_LINK_t *ql_poll_link;
static jobid_t ql_job;
static int ql_poll_installed;

static void ql_poll(void)
{
    ql_poll_count = (ql_poll_count + 1u) & QL_POLL_MASK;
}

static void detect_screen_base(void)
{
    char *sysvars;
    long version;
    char *table_base;
    char *table_top;
    char *channel;

    sysvars = 0;
    version = 0;
    mt_inf(&sysvars, &version);
    if (sysvars == 0) {
        return;
    }
    table_base = *(char **)(sysvars + SV_CHBASE);
    table_top = *(char **)(sysvars + SV_CHTOP);
    if (table_base == 0 || table_top == 0 || table_top <= table_base) {
        return;
    }
    channel = *(char **)table_base;
    if (channel == 0) {
        return;
    }
    screen_base = *(u8 **)(channel + SD_SCRB);
    if (screen_base == 0) {
        screen_base = DEFAULT_SCREEN_BASE;
    }
}

static int read_key_row(char row)
{
    key_params[6] = row;
    return mt_ipcom(key_params);
}

static void input_clear(InputState *in)
{
    in->izq = 0;
    in->der = 0;
    in->arriba = 0;
    in->abajo = 0;
    in->salto = 0;
    in->pausa = 0;
    in->salir = 0;
    in->arriba_press = 0;
    in->abajo_press = 0;
    in->salto_press = 0;
}

int plat_init(int argc, char **argv)
{
    short mode;
    short type;
    char *sysvars;
    long version;
    long error;

    (void)argc;
    (void)argv;
    mode = 8;
    type = -1;
    mt_dmode(&mode, &type);
    detect_screen_base();
    ql_poll_count = 0;
    ql_poll_link = 0;
    ql_poll_installed = 0;
    sysvars = 0;
    version = 0;
    ql_job = mt_inf(&sysvars, &version);
    ql_poll_link = (QL_LINK_t *)mt_alchp((long)sizeof(QL_LINK_t), &error, ql_job);
    if (ql_poll_link == 0) {
        return 0;
    }
    ql_poll_link->l_next = 0;
    ql_poll_link->l_rtn = ql_poll;
    mt_lpoll(ql_poll_link);
    ql_poll_installed = 1;
    return 1;
}

void plat_shutdown(void)
{
    chanid_t channel;
    int written;

    if (ql_poll_installed) {
        mt_rpoll(ql_poll_link);
        ql_poll_installed = 0;
    }
    if (ql_poll_link != 0) {
        mt_rechp((char *)ql_poll_link);
        ql_poll_link = 0;
    }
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

unsigned char *plat_fb(void)
{
    return screen_base;
}

void plat_present(void)
{
}

unsigned long plat_get_ticks(void)
{
    return (unsigned long)ql_poll_count;
}

void plat_idle(void)
{
}

void plat_poll_input(InputState *in)
{
    int row_cursors;
    int row_modifiers;

    input_clear(in);
    row_cursors = read_key_row(QL_ROW_CURSORS);
    if (row_cursors >= 0) {
        in->izq = (row_cursors & QL_LEFT) ? 1 : 0;
        in->der = (row_cursors & QL_RIGHT) ? 1 : 0;
        in->arriba = (row_cursors & QL_UP) ? 1 : 0;
        in->abajo = (row_cursors & QL_DOWN) ? 1 : 0;
        in->salto = (row_cursors & QL_SPACE) ? 1 : 0;
        in->salir = (row_cursors & QL_ESC) ? 1 : 0;
    }
    row_modifiers = read_key_row(QL_ROW_MODIFIERS);
    if (row_modifiers >= 0 && (row_modifiers & QL_CTRL)) {
        in->salto = 1;
    }
}

int plat_quit_requested(void)
{
    InputState in;

    plat_poll_input(&in);
    return in.salir;
}

int main(void)
{
    return game_main(0, 0);
}
