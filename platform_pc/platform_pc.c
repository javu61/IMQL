#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plataforma.h"
#include "fb.h"

static u8 framebuffer[FB_SIZE];
static Uint32 pixels[FB_W * FB_H];
static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex;
static Uint64 start_counter;
static Uint64 counter_frequency;
static int scale = 2;
static int demo;
static int quit_flag;
static long max_frames = -1;
static const char *dump_path;
static const char *raw_dump_path;
static unsigned long demo_frame;

static const Uint32 palette[8] = {
    0xFF000000u, 0xFF0000FFu, 0xFFFF0000u, 0xFFFF00FFu,
    0xFF00FF00u, 0xFF00FFFFu, 0xFFFFFF00u, 0xFFFFFFFFu
};

static void convert(void)
{
    int x;
    int y;
    Uint32 *dst;

    dst = pixels;
    for (y = 0; y < FB_H; ++y) {
        for (x = 0; x < FB_W; ++x) {
            *dst++ = palette[fb_getpixel(framebuffer, (i16)x, (i16)y)];
        }
    }
}

static void dump_pgm(const char *path)
{
    FILE *f;
    int i;
    unsigned char g;
    Uint32 p;

    f = fopen(path, "wb");
    if (f == 0) {
        fprintf(stderr, "No se pudo crear %s\n", path);
        return;
    }
    convert();
    fprintf(f, "P5\n%d %d\n255\n", FB_W, FB_H);
    for (i = 0; i < FB_W * FB_H; ++i) {
        p = pixels[i];
        g = (unsigned char)((((p >> 16) & 0xFF) * 3 / 10 +
                            ((p >> 8) & 0xFF) * 6 / 10 +
                            (p & 0xFF) / 10));
        fputc(g, f);
    }
    fclose(f);
}

static void dump_raw(const char *path)
{
    FILE *f;
    size_t written;

    f = fopen(path, "wb");
    if (f == 0) {
        fprintf(stderr, "No se pudo crear %s\n", path);
        return;
    }
    written = fwrite(framebuffer, 1, FB_SIZE, f);
    if (written != (size_t)FB_SIZE) {
        fprintf(stderr, "Volcado raw incompleto: %s\n", path);
    }
    fclose(f);
}

int plat_init(int argc, char **argv)
{
    int i;

    for (i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--demo")) {
            demo = 1;
        } else if (!strcmp(argv[i], "--frames") && i + 1 < argc) {
            max_frames = atol(argv[++i]);
        } else if (!strcmp(argv[i], "--dump") && i + 1 < argc) {
            dump_path = argv[++i];
        } else if (!strcmp(argv[i], "--dump-raw") && i + 1 < argc) {
            raw_dump_path = argv[++i];
        } else if (!strcmp(argv[i], "--scale") && i + 1 < argc) {
            scale = atoi(argv[++i]);
            if (scale < 1) {
                scale = 1;
            }
        }
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 0;
    }
    win = SDL_CreateWindow("IMQL", SDL_WINDOWPOS_CENTERED,
                           SDL_WINDOWPOS_CENTERED, FB_W * scale, FB_H * scale,
                           SDL_WINDOW_RESIZABLE);
    if (win == 0) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        return 0;
    }
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_PRESENTVSYNC);
    if (ren == 0) {
        ren = SDL_CreateRenderer(win, -1, 0);
    }
    if (ren == 0) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        return 0;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    SDL_RenderSetLogicalSize(ren, FB_W, FB_H);
    SDL_RenderSetIntegerScale(ren, SDL_TRUE);
    tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                            SDL_TEXTUREACCESS_STREAMING, FB_W, FB_H);
    if (tex == 0) {
        fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError());
        return 0;
    }
    fb_clear(framebuffer);
    start_counter = SDL_GetPerformanceCounter();
    counter_frequency = SDL_GetPerformanceFrequency();
    return 1;
}

void plat_shutdown(void)
{
    if (raw_dump_path != 0) {
        dump_raw(raw_dump_path);
    }
    if (dump_path != 0) {
        dump_pgm(dump_path);
    }
    if (raw_dump_path != 0 || dump_path != 0) {
        fprintf(stderr, "FB checksum: %lu\n", (unsigned long)fb_checksum(framebuffer));
    }
    if (tex != 0) {
        SDL_DestroyTexture(tex);
    }
    if (ren != 0) {
        SDL_DestroyRenderer(ren);
    }
    if (win != 0) {
        SDL_DestroyWindow(win);
    }
    SDL_Quit();
}

unsigned char *plat_fb(void)
{
    return framebuffer;
}

unsigned long plat_get_ticks(void)
{
    Uint64 elapsed;

    if (counter_frequency == 0) {
        return 0;
    }
    elapsed = SDL_GetPerformanceCounter() - start_counter;
    return (unsigned long)((elapsed * 50u) / counter_frequency);
}

void plat_idle(void)
{
    SDL_Delay(1);
}

void plat_poll_input(InputState *in)
{
    SDL_Event ev;
    const Uint8 *ks;
    unsigned long frame;

    memset(in, 0, sizeof(*in));
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            quit_flag = 1;
        }
    }
    ks = SDL_GetKeyboardState(0);
    in->izq = ks[SDL_SCANCODE_LEFT] ? 1 : 0;
    in->der = ks[SDL_SCANCODE_RIGHT] ? 1 : 0;
    in->arriba = ks[SDL_SCANCODE_UP] ? 1 : 0;
    in->abajo = ks[SDL_SCANCODE_DOWN] ? 1 : 0;
    in->salto = (ks[SDL_SCANCODE_SPACE] || ks[SDL_SCANCODE_LCTRL]) ? 1 : 0;
    in->pausa = ks[SDL_SCANCODE_P] ? 1 : 0;
    in->salir = (ks[SDL_SCANCODE_ESCAPE] || quit_flag) ? 1 : 0;

    frame = demo_frame;
    if (demo) {
        in->izq = 0;
        in->der = 0;
        in->arriba = 0;
        in->abajo = 0;
        in->salto = 0;
        in->pausa = 0;
        if (frame < 20) {
            in->der = 1;
        } else if (frame == 20) {
            in->salto = 1;
        } else if (frame < 50) {
            in->der = 1;
        } else if (frame < 70) {
            in->izq = 1;
        }
        if (frame >= 120) {
            in->salir = 1;
        }
    }
    if (max_frames >= 0 && frame >= (unsigned long)max_frames) {
        in->salir = 1;
    }
    demo_frame++;
}

int plat_quit_requested(void)
{
    return quit_flag;
}

void plat_present(void)
{
    if (ren == 0 || tex == 0) {
        return;
    }
    convert();
    SDL_UpdateTexture(tex, 0, pixels, FB_W * (int)sizeof(Uint32));
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, tex, 0, 0);
    SDL_RenderPresent(ren);
}

int main(int argc, char **argv)
{
    return game_main(argc, argv);
}
