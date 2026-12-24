# IMQL - Makefile de la version PC (MSYS2 UCRT64 + GCC + SDL2)
#
# Ejecutar desde la consola "MSYS2 UCRT64" (ver docs/NOTAS_PC.md).
#
#   make debug          build/debug/imql(.exe)    simbolos, SDL2 dinamica
#   make release        build/release/imql(.exe)  optimizado, enlace estatico
#   make check-release  lista las DLL del release y falla si hay ajenas a Windows
#   make run            compila el debug y lo ejecuta (cursores, Esc sale)
#   make demo           igual, pero con el guion automatico de teclas
#   make test           prueba sin ventana: guion de teclas + imagen PGM
#   make clean
#
#   make ql             PC debug + QL: genera build/ql/imql_bin (via xtc68)
#   make hola           Hola Mundo PC (build/hola/hola.exe) y QL (hola_bin)
#   make todo           debug + release + QL
#   make ql QL_DIR=C:/emu/mdv1   ademas copia los _bin a esa carpeta
#
# La parte QL se compila con xtc68 llamando a xtc68/compilar.bat, asi que solo
# funciona en Windows (desde MSYS2). Ver docs/NOTAS_QL.md. Compilador:
# variable de entorno XTC68 (por defecto C:\xtc68).

CC         ?= gcc
PKG_CONFIG ?= pkg-config

BUILD := build

ifeq ($(OS),Windows_NT)
EXE := .exe
endif

GAME_SRC := game/main.c game/game_loop.c game/sala_loader.c game/jugador.c game/salas_ejemplo.c
PC_SRC   := platform_pc/platform_pc.c
HEADERS  := $(wildcard game/*.h)

# Codigo comun: C89 estricto, porque tambien tiene que compilar con C68.
GAME_WARN := -std=c89 -pedantic -Wall -Wextra \
             -Werror=implicit-function-declaration -Igame
# Capa SDL2: puede usar extensiones; no debe contaminar game/.
PC_WARN   := -std=gnu99 -Wall -Wextra -Igame

DEBUG_OPT   := -g -O0 -DDEBUG
RELEASE_OPT := -O2 -DNDEBUG

# --- SDL2 dinamica (debug) ---------------------------------------------------
SDL_CFLAGS      := $(shell $(PKG_CONFIG) --cflags sdl2)
SDL_LIBS        := $(shell $(PKG_CONFIG) --libs sdl2)
# En debug se prefiere consola (se ven mensajes de error): se quita -mwindows.
DEBUG_LIBS      := $(filter-out -mwindows,$(SDL_LIBS))
ifeq ($(OS),Windows_NT)
DEBUG_LIBS      += -mconsole
endif

# --- SDL2 estatica (release) -------------------------------------------------
# -static hace que el enlazador use libSDL2.a (no la biblioteca de importacion
# libSDL2.dll.a). Las dependencias salen de pkg-config --static.
# PENDIENTE de verificar en UCRT64 real (docs/NOTAS_PC.md, seccion 9).
SDL_STATIC_LIBS := $(shell $(PKG_CONFIG) --static --libs sdl2)
RELEASE_LIBS    := -static $(SDL_STATIC_LIBS)

# DLL que se consideran parte de Windows (no cuentan como dependencia ajena).
SYS_DLLS := ^(kernel32|user32|gdi32|winmm|imm32|ole32|oleaut32|shell32|setupapi|version|advapi32|cfgmgr32|comdlg32|shlwapi|ws2_32|ntdll|bcrypt|crypt32|dwmapi|opengl32|dinput8|ucrtbase|msvcrt|api-ms-win-[a-z0-9-]*)\.dll$$

DBG_DIR := $(BUILD)/debug
REL_DIR := $(BUILD)/release
DBG_BIN := $(DBG_DIR)/imql$(EXE)
REL_BIN := $(REL_DIR)/imql$(EXE)

DBG_OBJS := $(patsubst %.c,$(DBG_DIR)/%.o,$(GAME_SRC) $(PC_SRC))
REL_OBJS := $(patsubst %.c,$(REL_DIR)/%.o,$(GAME_SRC) $(PC_SRC))

# --- reglas por perfil ---------------------------------------------------------
$(DBG_DIR)/game/%.o: game/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(GAME_WARN) $(DEBUG_OPT) -c $< -o $@

$(DBG_DIR)/platform_pc/%.o: platform_pc/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(PC_WARN) $(DEBUG_OPT) $(SDL_CFLAGS) -c $< -o $@

$(REL_DIR)/game/%.o: game/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(GAME_WARN) $(RELEASE_OPT) -c $< -o $@

$(REL_DIR)/platform_pc/%.o: platform_pc/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(PC_WARN) $(RELEASE_OPT) $(SDL_CFLAGS) -c $< -o $@

$(DBG_BIN): $(DBG_OBJS)
	$(CC) $^ -o $@ $(DEBUG_LIBS)

$(REL_BIN): $(REL_OBJS)
	$(CC) $^ -o $@ $(RELEASE_LIBS)

# --- objetivos -----------------------------------------------------------------
.PHONY: demo all todo debug release check-release run test clean ql QL hola hola-pc hola-ql

all: debug

todo: debug release ql

debug: $(DBG_BIN)

release: $(REL_BIN)

check-release: release
	@echo "DLL de las que depende $(REL_BIN):"
	@objdump -p $(REL_BIN) | sed -n 's/^[[:space:]]*DLL Name: //p' | sort -u
	@bad=$$(objdump -p $(REL_BIN) | sed -n 's/^[[:space:]]*DLL Name: //p' \
	        | grep -viE '$(SYS_DLLS)' || true); \
	if [ -n "$$bad" ]; then \
	    echo "ERROR: dependencias ajenas a Windows:"; echo "$$bad"; exit 1; \
	else \
	    echo "OK: solo DLL de Windows. Falta la prueba en un Windows limpio."; \
	fi

run: debug
	$(DBG_BIN)

demo: debug
	$(DBG_BIN) --demo

test: debug
	SDL_VIDEODRIVER=dummy $(DBG_BIN) --demo --dump $(DBG_DIR)/demo.pgm
	@echo "OK: imagen en $(DBG_DIR)/demo.pgm"

clean:
	rm -rf $(BUILD)

# --- QL (xtc68) ------------------------------------------------------------------
ifeq ($(OS),Windows_NT)
QL_BUILD = cmd.exe //c "xtc68\compilar.bat $(1) $(QL_DIR)"
else
QL_BUILD = @echo "ERROR: la compilacion QL (xtc68) solo funciona en Windows" && false
endif

# Compila el juego para QL (el PC debug ya se genera con "make debug").
ql: debug
	$(call QL_BUILD,)

QL: ql

# --- Hola Mundo (prueba de la cadena) -------------------------------------------
hola-pc: hola/hola.c
	@mkdir -p $(BUILD)/hola
	$(CC) -std=c89 -pedantic -Wall -Wextra hola/hola.c -o $(BUILD)/hola/hola$(EXE)
	$(BUILD)/hola/hola$(EXE)

hola-ql:
	$(call QL_BUILD,hola)

hola: hola-pc hola-ql
