CC         ?= gcc
PKG_CONFIG ?= pkg-config

BUILD := build

ifeq ($(OS),Windows_NT)
EXE := .exe
endif

GAME_SRC := game/main.c game/game_loop.c game/jugador.c game/sala_loader.c \
            game/salas_ejemplo.c game/render.c game/fb.c game/entorno.c game/robots.c
PC_SRC   := platform_pc/platform_pc.c platform_pc/main.c
QL_SRC   := $(GAME_SRC) platform_ql/platform_ql.c platform_ql/main.c
SCROLLER_SRC := game/tower_scroller.c game/tower_scroller_main.c game/fb.c
SCROLLER_PC_SRC := $(SCROLLER_SRC) platform_pc/platform_pc.c platform_pc/scroller_main.c
SCROLLER_QL_SRC := $(SCROLLER_SRC) platform_ql/platform_ql.c platform_ql/scroller_main.c
HEADERS  := $(wildcard game/*.h)

GAME_WARN := -std=c89 -pedantic -Wall -Wextra \
             -Werror=implicit-function-declaration -Igame
PC_WARN   := -std=gnu99 -Wall -Wextra -Igame

DEBUG_OPT   := -g -O0 -DDEBUG
RELEASE_OPT := -O2 -DNDEBUG

SDL_CFLAGS      = $(shell $(PKG_CONFIG) --cflags sdl2)
SDL_LIBS        = $(shell $(PKG_CONFIG) --libs sdl2)
DEBUG_LIBS      = $(filter-out -mwindows,$(SDL_LIBS))
ifeq ($(OS),Windows_NT)
DEBUG_LIBS      += -mconsole
endif

SDL_STATIC_LIBS = $(shell $(PKG_CONFIG) --static --libs sdl2)
RELEASE_LIBS    = -static $(SDL_STATIC_LIBS)

SYS_DLLS := ^(kernel32|user32|gdi32|winmm|imm32|ole32|oleaut32|shell32|setupapi|version|advapi32|cfgmgr32|comdlg32|shlwapi|ws2_32|ntdll|bcrypt|crypt32|dwmapi|opengl32|dinput8|ucrtbase|msvcrt|api-ms-win-[a-z0-9-]*)\.dll$$

DBG_DIR := $(BUILD)/debug
REL_DIR := $(BUILD)/release
DBG_BIN := $(DBG_DIR)/imql$(EXE)
REL_BIN := $(REL_DIR)/imql$(EXE)
QL_BIN  := $(BUILD)/ql/imql_bin
SCROLLER_DBG_BIN := $(DBG_DIR)/tower_scroller$(EXE)
SCROLLER_QL_BIN := $(BUILD)/ql/tower_scroller_bin

DBG_OBJS := $(patsubst %.c,$(DBG_DIR)/%.o,$(GAME_SRC) $(PC_SRC))
REL_OBJS := $(patsubst %.c,$(REL_DIR)/%.o,$(GAME_SRC) $(PC_SRC))
SCROLLER_DBG_OBJS := $(patsubst %.c,$(DBG_DIR)/%.o,$(SCROLLER_PC_SRC))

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

$(SCROLLER_DBG_BIN): $(SCROLLER_DBG_OBJS)
	$(CC) $^ -o $@ $(DEBUG_LIBS)

$(REL_BIN): $(REL_OBJS)
	$(CC) $^ -o $@ $(RELEASE_LIBS)

.PHONY: all pc todo debug release check-release run demo test clean ql QL hola hola-pc hola-ql scroller scroller-pc scroller-ql scroller-test

all: debug

pc: debug release

todo: debug release ql scroller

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
	SDL_VIDEODRIVER=dummy $(DBG_BIN) --demo --frames 30 --dump $(DBG_DIR)/demo.pgm --dump-raw $(DBG_DIR)/demo.raw
	@echo "OK: imagen y raw en $(DBG_DIR)"

clean:
	rm -rf $(BUILD)

ifeq ($(OS),Windows_NT)
QL_BUILD = cmd.exe //c "xtc68\compilar.bat $(1) $(QL_DIR)"
else
QL_BUILD = @echo "ERROR: la compilacion QL (xtc68) solo funciona en Windows" && false
endif

$(QL_BIN): $(QL_SRC) $(HEADERS) xtc68/compilar.bat xtc68/Convert-QDOS.ps1
	$(call QL_BUILD,)

ql: $(QL_BIN)

scroller: scroller-pc scroller-ql

scroller-pc: $(SCROLLER_DBG_BIN)

scroller-ql: $(SCROLLER_QL_BIN)

scroller-test: $(SCROLLER_DBG_BIN)
	SDL_VIDEODRIVER=dummy $(SCROLLER_DBG_BIN) --demo --frames 30 --dump $(DBG_DIR)/scroller.pgm --dump-raw $(DBG_DIR)/scroller.raw
	@echo "OK: imagen y raw del scroller en $(DBG_DIR)"

$(SCROLLER_QL_BIN): $(SCROLLER_QL_SRC) $(HEADERS) xtc68/compilar.bat xtc68/Convert-QDOS.ps1
	$(call QL_BUILD,scroller)

QL: ql

hola-pc: hola/hola.c
	@mkdir -p $(BUILD)/hola
	$(CC) -std=c89 -pedantic -Wall -Wextra hola/hola.c -o $(BUILD)/hola/hola$(EXE)
	$(BUILD)/hola/hola$(EXE)

hola-ql:
	$(call QL_BUILD,hola)

hola: hola-pc hola-ql
