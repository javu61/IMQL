/*
 * Plataforma PC (SDL2).
 *
 * Opciones de linea de comandos (utiles para pruebas automaticas):
 *   --demo          ignora el teclado y usa el guion game_demo_keys()
 *   --frames N      termina solo tras N fotogramas
 *   --dump f.pgm    al terminar, guarda la pantalla como imagen PGM
 *   --scale N       tamano de ventana = 512*N x 256*N (por defecto 2)
 */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "platform.h"
#include "fb.h"

static u16 fb_words[FB_SIZE / 2];            /* alineado a 2 */
static Uint32 pixels[FB_W * FB_H];

static SDL_Window   *win;
static SDL_Renderer *ren;
static SDL_Texture  *tex;

static Uint64 next_tick;
static long   frame_count;
static long   max_frames = -1;
static int    quit_flag;
static int    scale = 2;
static int    demo;
static const char *dump_path;
static const char *raw_dump_path;

/* negro, rojo, verde, blanco (0xAARRGGBB) */
static const Uint32 palette[4] = {
    0xFF000000u, 0xFFFF0000u, 0xFF00FF00u, 0xFFFFFFFFu
};

static void convert(void)
{
    const u8 *fb = (const u8 *)fb_words;
    int y, xb, bit;
    Uint32 *dst = pixels;

    for (y = 0; y < FB_H; y++) {
        for (xb = 0; xb < FB_W / 8; xb++) {
            u8 even = fb[y * FB_STRIDE + xb * 2];
            u8 odd  = fb[y * FB_STRIDE + xb * 2 + 1];
            for (bit = 7; bit >= 0; bit--) {
                int c = (((even >> bit) & 1) << 1) | ((odd >> bit) & 1);
                *dst++ = palette[c];
            }
        }
    }
}

void plat_init(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        exit(1);
    }
    win = SDL_CreateWindow("IMQL - Impossible Mission QL (PC)",
                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                           FB_W * scale, FB_H * scale, SDL_WINDOW_RESIZABLE);
    if (!win) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        exit(1);
    }
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_PRESENTVSYNC);
    if (!ren) {
        ren = SDL_CreateRenderer(win, -1, 0);
    }
    if (!ren) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        exit(1);
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");   /* vecino mas cercano */
    SDL_RenderSetLogicalSize(ren, FB_W, FB_H);
    SDL_RenderSetIntegerScale(ren, SDL_TRUE);          /* pixeles cuadrados */
    tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                            SDL_TEXTUREACCESS_STREAMING, FB_W, FB_H);
    if (!tex) {
        fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError());
        exit(1);
    }
    memset(fb_words, 0, sizeof(fb_words));
    next_tick = SDL_GetPerformanceCounter();
}

static void dump_pgm(const char *path)
{
    FILE *f = fopen(path, "wb");
    int i;

    if (!f) {
        fprintf(stderr, "no se puede escribir %s\n", path);
        return;
    }
    convert();
    fprintf(f, "P5\n%d %d\n255\n", FB_W, FB_H);
    for (i = 0; i < FB_W * FB_H; i++) {
        Uint32 p = pixels[i];
        unsigned char g = (unsigned char)(((p >> 16) & 0xFF) * 3 / 10 +
                                          ((p >> 8) & 0xFF) * 6 / 10 +
                                          (p & 0xFF) / 10);
        fputc(g, f);
    }
    fclose(f);
}

static void dump_raw(const char *path)
{
    FILE *f;
    size_t written;

    f = fopen(path, "wb");
    if (!f) {
        fprintf(stderr, "no se puede escribir %s\n", path);
        return;
    }
    written = fwrite((const void *)fb_words, 1, FB_SIZE, f);
    if (written != (size_t)FB_SIZE) {
        fprintf(stderr, "volcado raw incompleto en %s\n", path);
    }
    fclose(f);
}

void plat_shutdown(void)
{
    if (raw_dump_path) {
        dump_raw(raw_dump_path);
    }
    if (dump_path) {
        dump_pgm(dump_path);
    }
    if (raw_dump_path || dump_path) {
        fprintf(stderr, "FB checksum: %lu\n",
                (unsigned long)fb_checksum((const u8 *)fb_words));
    }
    if (tex) SDL_DestroyTexture(tex);
    if (ren) SDL_DestroyRenderer(ren);
    if (win) SDL_DestroyWindow(win);
    SDL_Quit();
}

u8 *plat_fb(void)
{
    return (u8 *)fb_words;
}

void plat_present(void)
{
    convert();
    SDL_UpdateTexture(tex, NULL, pixels, FB_W * (int)sizeof(Uint32));
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, tex, NULL, NULL);
    SDL_RenderPresent(ren);
}

u16 plat_keys(void)
{
    SDL_Event ev;
    const Uint8 *ks;
    u16 k = 0;

    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            quit_flag = 1;
        }
    }
    ks = SDL_GetKeyboardState(NULL);
    if (ks[SDL_SCANCODE_LEFT])  k |= KEY_LEFT;
    if (ks[SDL_SCANCODE_RIGHT]) k |= KEY_RIGHT;
    if (ks[SDL_SCANCODE_UP])    k |= KEY_UP;
    if (ks[SDL_SCANCODE_DOWN])  k |= KEY_DOWN;
    if (ks[SDL_SCANCODE_SPACE] || ks[SDL_SCANCODE_LCTRL]) k |= KEY_FIRE;
    if (ks[SDL_SCANCODE_ESCAPE] || quit_flag) k |= KEY_QUIT;

    if (demo) {
        k = game_demo_keys((u16)frame_count);
    }
    if (max_frames >= 0 && frame_count >= max_frames) {
        k |= KEY_QUIT;
    }
    return k;
}

void plat_wait_frame(void)
{
    Uint64 freq = SDL_GetPerformanceFrequency();
    Uint64 step = freq / 50;
    Uint64 now;

    frame_count++;
    next_tick += step;
    for (;;) {
        now = SDL_GetPerformanceCounter();
        if (now >= next_tick) {
            break;
        }
        if (next_tick - now > freq / 500) {
            SDL_Delay(1);
        }
    }
    if (now > next_tick + 5 * step) {       /* tras una pausa larga, resincroniza */
        next_tick = now;
    }
}

void plat_beep(u16 pitch, u16 frames)
{
    /* PENDIENTE: onda cuadrada con SDL audio. Por ahora no suena nada. */
    (void)pitch;
    (void)frames;
}

int main(int argc, char **argv)
{
    int i;

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--frames") && i + 1 < argc) {
            max_frames = atol(argv[++i]);
        } else if (!strcmp(argv[i], "--demo")) {
            demo = 1;
        } else if (!strcmp(argv[i], "--dump") && i + 1 < argc) {
            dump_path = argv[++i];
        } else if (!strcmp(argv[i], "--dump-raw") && i + 1 < argc) {
            raw_dump_path = argv[++i];
        } else if (!strcmp(argv[i], "--scale") && i + 1 < argc) {
            scale = atoi(argv[++i]);
            if (scale < 1) scale = 1;
        }
    }
    game_run();
    return 0;
}
