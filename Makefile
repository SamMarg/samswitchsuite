# =========================
# Sam's Switch Suite
# libnx framebuffer-only build (NO SDL2 / NO EGL / NO GLES / NO OPENGL)
# =========================

APP_TITLE     := Sam's Switch Suite
APP_AUTHOR    := SamMarg
APP_VERSION   := 1.1.1
APP_DESC      := A simple, text-based reboot manager.

TARGET        := switch_app
BUILD         := build
SOURCES       := source
ROMFS         := romfs

ICON          := icon.jpg

# =========================
# Toolchain paths
# =========================

LIBNX_DIR := /c/devkitPro/libnx

# =========================
# Compiler flags
# =========================

CFLAGS := -O2 -Wall -Wextra -fPIE
CFLAGS += -I$(LIBNX_DIR)/include

CFLAGS += -DAPP_TITLE="\"$(APP_TITLE)\""
CFLAGS += -DAPP_AUTHOR="\"$(APP_AUTHOR)\""
CFLAGS += -DAPP_VERSION="\"$(APP_VERSION)\""
CFLAGS += -DAPP_DESC="\"$(APP_DESC)\""

# =========================
# Linker flags
# =========================

LDFLAGS := -specs=$(LIBNX_DIR)/switch.specs -Wl,-pie
LDFLAGS += -L$(LIBNX_DIR)/lib

# =========================
# Libraries (MINIMAL LIBNX STACK)
# =========================

LIBS := \
-lnx \
-lm \
-lstdc++

# =========================
# Build rules
# =========================

.SUFFIXES:

all: $(TARGET).nro

$(TARGET).elf: $(SOURCES)/main.c
	@echo "Building ELF (libnx framebuffer-only)..."
	aarch64-none-elf-gcc $(CFLAGS) $^ -o $@ $(LDFLAGS) $(LIBS)

$(TARGET).nacp:
	@echo "Creating NACP..."
	nacptool --create "$(APP_TITLE)" "$(APP_AUTHOR)" "$(APP_VERSION)" $@

$(TARGET).nro: $(TARGET).elf $(TARGET).nacp $(ICON)
	@echo "Creating NRO..."
	elf2nro $(TARGET).elf $(TARGET).nro --icon=$(ICON) --nacp=$(TARGET).nacp

clean:
	rm -f $(TARGET).elf $(TARGET).nro $(TARGET).nacp
