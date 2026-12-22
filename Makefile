# IMQL - Makefile para PC (SDL2) y Sinclair QL (cross-compilacion m68k)
#
#   make pc        -> build/pc/imql           (SDL2)
#   make ql        -> build/ql/imql_bin       (binario para el QL)
#   make run-pc    -> compila y ejecuta el PC
#   make test      -> prueba automatica sin ventana (PC)
#   make deploy    -> copia imql_bin y boot a $(QL_DIR) (carpeta del emulador)
#   make clean
#
# Variables utiles:
#   CROSS=m68k-linux-gnu-    prefijo del cross-compilador
#   QL_DIR=/ruta/mdv1        carpeta que ve el emulador como unidad
#   PYTHON=python3

CC      ?= gcc
CROSS   ?= m68k-linux-gnu-
PYTHON  ?= python3
QL_DIR  ?=

BUILD   := build

ifeq ($(OS),Windows_NT)
EXE := .exe
endif

# ---------------------------------------------------------------- PC
PC_BIN    := $(BUILD)/pc/imql$(EXE)
PC_CFLAGS := -O2 -g -Wall -Wextra -Igame $(shell sdl2-config --cflags)
PC_LIBS   := $(shell sdl2-config --libs)

GAME_SRC  := game/fb.c game/game.c
PC_OBJS   := $(patsubst %.c,$(BUILD)/pc/%.o,$(GAME_SRC)) $(BUILD)/pc/platform_pc/platform_pc.o

$(BUILD)/pc/game/%.o: game/%.c $(wildcard game/*.h)
	@mkdir -p $(dir $@)
	$(CC) -std=c89 -pedantic $(PC_CFLAGS) -c $< -o $@

$(BUILD)/pc/platform_pc/%.o: platform_pc/%.c $(wildcard game/*.h)
	@mkdir -p $(dir $@)
	$(CC) -std=gnu99 $(PC_CFLAGS) -c $< -o $@

$(PC_BIN): $(PC_OBJS)
	$(CC) $^ -o $@ $(PC_LIBS)

# ---------------------------------------------------------------- QL
QL_CC     := $(CROSS)gcc
QL_FLAGS  := -m68000 -Os -std=c89 -pedantic -Wall -Wextra -Igame \
             -ffreestanding -fno-pic -fno-pie -fomit-frame-pointer \
             -fno-unwind-tables -fno-asynchronous-unwind-tables \
             -fno-tree-loop-distribute-patterns
QL_EXTRA  := 16384
QL_STACK  := 4096

QL_ELF    := $(BUILD)/ql/imql.elf
QL_BIN    := $(BUILD)/ql/imql_bin
QL_OBJS   := $(patsubst %.c,$(BUILD)/ql/%.o,$(GAME_SRC)) \
             $(BUILD)/ql/platform_ql/platform_ql.o \
             $(BUILD)/ql/platform_ql/rt.o \
             $(BUILD)/ql/platform_ql/crt0.o

$(BUILD)/ql/game/%.o: game/%.c $(wildcard game/*.h)
	@mkdir -p $(dir $@)
	$(QL_CC) $(QL_FLAGS) -c $< -o $@

$(BUILD)/ql/platform_ql/%.o: platform_ql/%.c $(wildcard game/*.h)
	@mkdir -p $(dir $@)
	$(QL_CC) $(QL_FLAGS) -c $< -o $@

$(BUILD)/ql/platform_ql/crt0.o: platform_ql/crt0.S
	@mkdir -p $(dir $@)
	$(QL_CC) -m68000 -c $< -o $@

$(QL_ELF): $(QL_OBJS) platform_ql/ql.ld
	$(QL_CC) -m68000 -nostdlib -static -no-pie -Wl,-q \
	    -Wl,-T,platform_ql/ql.ld -Wl,-Map=$(BUILD)/ql/imql.map \
	    -Wl,--no-warn-rwx-segments -Wl,--build-id=none -Wl,-z,noexecstack -o $@ $(QL_OBJS)

$(QL_BIN): $(QL_ELF) tools/mkql.py
	$(PYTHON) tools/mkql.py $(QL_ELF) $@ --cross $(CROSS) \
	    --extra $(QL_EXTRA) --stack $(QL_STACK)

# ---------------------------------------------------------------- objetivos
.PHONY: all pc ql run-pc test deploy clean

all: pc ql

pc: $(PC_BIN)

ql: $(QL_BIN)

run-pc: pc
	$(PC_BIN)

test: pc
	SDL_VIDEODRIVER=dummy $(PC_BIN) --demo --dump $(BUILD)/pc/demo.pgm
	@echo "OK: imagen en $(BUILD)/pc/demo.pgm"

deploy: ql
	@if [ -z "$(QL_DIR)" ]; then echo "Define QL_DIR=/ruta/a/la/carpeta/del/emulador"; exit 1; fi
	cp $(QL_BIN) "$(QL_DIR)/imql_bin"
	cp ql/boot "$(QL_DIR)/boot"
	@echo "Copiado a $(QL_DIR). En el QL: LRUN mdv1_boot (ajusta la unidad en ql/boot)"

clean:
	rm -rf $(BUILD)
