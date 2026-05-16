#include <switch.h>
#include <switch/services/bpc.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Set these constants to match the EXACT width and height of your baked binary image!
#define IMG_W 256
#define IMG_H 256

// Allocate a safe 32MB heap window for general application operations
u32 __nx_applet_heap_size = 0x02000000;

/* ---------------- HARDWARE FONT DATA ---------------- */
static const u8 sys_font[128][8] = {
    [' '] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    ['-'] = {0x00,0x00,0x00,0x3c,0x3c,0x00,0x00,0x00},
    ['+'] = {0x00,0x10,0x10,0x7c,0x7c,0x10,0x10,0x00},
    ['|'] = {0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10},
    ['['] = {0x3c,0x30,0x30,0x30,0x30,0x30,0x30,0x3c},
    [']'] = {0x3c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x3c},
    ['('] = {0x0c,0x18,0x30,0x30,0x30,0x30,0x18,0x0c},
    [')'] = {0x30,0x18,0x0c,0x0c,0x0c,0x0c,0x18,0x30},
    ['/'] = {0x04,0x08,0x10,0x20,0x40,0x80,0x00,0x00},
    ['.'] = {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00},
    [':'] = {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00},
    ['!'] = {0x18,0x18,0x18,0x18,0x00,0x00,0x18,0x00},
    ['\''] = {0x18, 0x18, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00},
    ['0'] = {0x3c,0x66,0x6e,0x76,0x66,0x66,0x3c,0x00},
    ['1'] = {0x18,0x38,0x18,0x18,0x18,0x18,0x7e,0x00},
    ['2'] = {0x3c,0x66,0x06,0x0c,0x30,0x60,0x7e,0x00},
    ['3'] = {0x3c,0x66,0x06,0x1c,0x06,0x66,0x3c,0x00},
    ['4'] = {0x1c,0x3c,0x5c,0x9c,0xfe,0x0c,0x1e,0x00},
    ['5'] = {0x7e,0x60,0x7c,0x06,0x06,0x66,0x3c,0x00},
    ['6'] = {0x3c,0x66,0x60,0x7c,0x66,0x66,0x3c,0x00},
    ['7'] = {0x7e,0x66,0x0c,0x18,0x18,0x18,0x18,0x00},
    ['8'] = {0x3c,0x66,0x66,0x3c,0x66,0x66,0x3c,0x00},
    ['9'] = {0x3c,0x66,0x66,0x3e,0x06,0x66,0x3c,0x00},
    ['A'] = {0x18,0x3c,0x66,0x66,0x7e,0x66,0x66,0x00},
    ['B'] = {0x7c,0x66,0x66,0x7c,0x66,0x66,0x7c,0x00},
    ['C'] = {0x3c,0x66,0x60,0x60,0x60,0x66,0x3c,0x00},
    ['D'] = {0x78,0x6c,0x66,0x66,0x66,0x6c,0x78,0x00},
    ['E'] = {0x7e,0x60,0x60,0x7c,0x60,0x60,0x7e,0x00},
    ['F'] = {0x7e,0x60,0x60,0x7c,0x60,0x60,0x60,0x00},
    ['G'] = {0x3c,0x66,0x60,0x6e,0x66,0x66,0x3e,0x00},
    ['H'] = {0x66,0x66,0x66,0x7e,0x66,0x66,0x66,0x00},
    ['I'] = {0x3e,0x08,0x08,0x08,0x08,0x08,0x3e,0x00},
    ['J'] = {0x1f,0x04,0x04,0x04,0x04,0x64,0x38,0x00},
    ['K'] = {0x66,0x6c,0x78,0x70,0x78,0x6c,0x66,0x00},
    ['L'] = {0x60,0x60,0x60,0x60,0x60,0x60,0x7e,0x00},
    ['M'] = {0x63,0x77,0x7f,0x6b,0x63,0x63,0x63,0x00},
    ['N'] = {0x66,0x76,0x7e,0x7e,0x6e,0x66,0x66,0x00},
    ['O'] = {0x3c,0x66,0x66,0x66,0x66,0x66,0x3c,0x00},
    ['P'] = {0x7c,0x66,0x66,0x7c,0x60,0x60,0x60,0x00},
    ['Q'] = {0x3c,0x66,0x66,0x66,0x6e,0x3c,0x0e,0x00},
    ['R'] = {0x7c,0x66,0x66,0x7c,0x6c,0x66,0x66,0x00},
    ['S'] = {0x3c,0x66,0x30,0x18,0x0c,0x66,0x3c,0x00},
    ['T'] = {0x7e,0x18,0x18,0x18,0x18,0x18,0x18,0x00},
    ['U'] = {0x66,0x66,0x66,0x66,0x66,0x66,0x3c,0x00},
    ['V'] = {0x66,0x66,0x66,0x66,0x3c,0x24,0x18,0x00},
    ['W'] = {0x63,0x63,0x63,0x6b,0x7f,0x77,0x63,0x00},
    ['X'] = {0x66,0x66,0x3c,0x18,0x3c,0x66,0x66,0x00},
    ['Y'] = {0x66,0x66,0x3c,0x18,0x18,0x18,0x18,0x00},
    ['Z'] = {0x7e,0x06,0x0c,0x18,0x30,0x60,0x7e,0x00},
    ['a'] = {0x00,0x00,0x3c,0x06,0x3e,0x66,0x3e,0x00},
    ['b'] = {0x60,0x60,0x7c,0x66,0x66,0x66,0x7c,0x00},
    ['c'] = {0x00,0x00,0x3c,0x60,0x60,0x66,0x3c,0x00},
    ['d'] = {0x06,0x06,0x3e,0x66,0x66,0x66,0x3e,0x00},
    ['e'] = {0x00,0x00,0x3c,0x66,0x7e,0x60,0x3c,0x00},
    ['f'] = {0x1c,0x22,0x20,0x78,0x20,0x20,0x20,0x00},
    ['g'] = {0x00,0x00,0x3e,0x66,0x66,0x3e,0x06,0x3c},
    ['h'] = {0x60,0x60,0x7c,0x66,0x66,0x66,0x66,0x00},
    ['i'] = {0x18,0x00,0x38,0x18,0x18,0x18,0x3c,0x00},
    ['j'] = {0x06,0x00,0x06,0x06,0x06,0x06,0x06,0x3c},
    ['k'] = {0x60,0x60,0x66,0x6c,0x78,0x6c,0x66,0x00},
    ['l'] = {0x38,0x18,0x18,0x18,0x18,0x18,0x3c,0x00},
    ['m'] = {0x00,0x00,0x6c,0x92,0x92,0x92,0x92,0x00},
    ['n'] = {0x00,0x00,0x7c,0x66,0x66,0x66,0x66,0x00},
    ['o'] = {0x00,0x00,0x3c,0x66,0x66,0x66,0x3c,0x00},
    ['p'] = {0x00,0x00,0x7c,0x66,0x66,0x7c,0x60,0x60},
    ['q'] = {0x00,0x00,0x3e,0x66,0x66,0x3e,0x06,0x06},
    ['r'] = {0x00,0x00,0x7c,0x66,0x60,0x60,0x60,0x00},
    ['s'] = {0x00,0x00,0x3e,0x60,0x3c,0x06,0x3c,0x00},
    ['t'] = {0x20,0x20,0x78,0x20,0x20,0x22,0x1c,0x00},
    ['u'] = {0x00,0x00,0x66,0x66,0x66,0x66,0x3e,0x00},
    ['v'] = {0x00,0x00,0x66,0x66,0x3c,0x24,0x18,0x00},
    ['w'] = {0x00,0x00,0x63,0x6b,0x7f,0x3e,0x22,0x00},
    ['x'] = {0x00,0x00,0x66,0x3c,0x18,0x3c,0x66,0x00},
    ['y'] = {0x00,0x00,0x66,0x66,0x66,0x3e,0x06,0x3c},
    ['z'] = {0x00,0x00,0x7e,0x0c,0x18,0x30,0x7e,0x00}
};

/* ---------------- GLOBAL STATE ---------------- */
static bool in_reboot_manager = false;
static Framebuffer g_fb;

// Independent, 32-bit aligned backbuffer canvas array (1280 * 720 pixels) in basic RAM
static u32 g_canvas[1280 * 720];

// Safe static array window to hold raw pixel streams mapping exactly to IMG_W * IMG_H
static u32 g_baked_pixels[IMG_W * IMG_H];
static bool g_image_loaded = false;

/* ---------------- COMPOSITING ENGINE ---------------- */

static void load_raw_background(void) {
    FILE* f = fopen("sdmc:/switch/switchsuite/bg_pixels.bin", "rb");
    if (!f) {
        g_image_loaded = false;
        return;
    }

    // Direct memory block flash copy bypassing any complex parsing logic
    size_t elements_read = fread(g_baked_pixels, sizeof(u32), IMG_W * IMG_H, f);
    fclose(f);

    if (elements_read == (IMG_W * IMG_H)) {
        g_image_loaded = true;
    } else {
        g_image_loaded = false;
    }
}

static void render_text_to_canvas(int x, int y, const char* text, u32 color, int scale) {
    if (scale < 1) scale = 1;

    while (*text) {
        unsigned char c = *text++; // Patched to unsigned char to resolve compiler warning
        if (c >= 128) c = ' ';
        
        for (int row = 0; row < 8; row++) {
            u8 bits = sys_font[(int)c][row];
            for (int col = 0; col < 8; col++) {
                if (bits & (0x80 >> col)) {
                    
                    // Layer pixel blocks based on scaling size
                    for (int sy = 0; sy < scale; sy++) {
                        for (int sx = 0; sx < scale; sx++) {
                            int pixel_x = x + (col * scale) + sx;
                            int pixel_y = y + (row * scale) + sy;
                            
                            if (pixel_x >= 0 && pixel_x < 1280 && pixel_y >= 0 && pixel_y < 720) {
                                g_canvas[pixel_y * 1280 + pixel_x] = color;
                            }
                        }
                    }
                }
            }
        }
        x += (8 * scale);
    }
}

static void render_text_centered(int row_y, const char* text, u32 color, int scale) {
    if (scale < 1) scale = 1;
    
    int len = strlen(text);
    int pixel_width = len * 8 * scale;
    int start_x = (1280 - pixel_width) / 2;
    
    if (start_x < 0) start_x = 0;
    render_text_to_canvas(start_x, row_y, text, color, scale);
}

static void draw_ui(void) {
    // Clear out the independent backbuffer canvas safely using RAM blocks
    memset(g_canvas, 0, sizeof(g_canvas));

    if (!in_reboot_manager) {
        /* MAIN MENU LAYOUT COMPOSITING */
        if (g_image_loaded) {
            int start_x = (1280 - IMG_W) / 2;
            int start_y = (720 - IMG_H) / 2;
            
            for (int img_y = 0; img_y < IMG_H; img_y++) {
                int canvas_y = start_y + img_y;
                if (canvas_y < 0 || canvas_y >= 720) continue;

                for (int img_x = 0; img_x < IMG_W; img_x++) {
                    int canvas_x = start_x + img_x;
                    if (canvas_x < 0 || canvas_x >= 1280) continue;

                    u32 pixel = g_baked_pixels[img_y * IMG_W + img_x];
                    if ((pixel >> 24) & 0xFF) { // Alpha transparency validation pass
                        g_canvas[canvas_y * 1280 + canvas_x] = pixel;
                    }
                }
            }
        } else {
            render_text_centered(360, "[ Fallback: bg_pixels.bin missing or truncated ]", RGBA8(255, 80, 80, 255), 2);
        }

        render_text_centered(120, "Sam's Switch Suite", RGBA8(255, 255, 255, 255), 3);
        render_text_centered(650, "[+] Exit App  |  [-] Shutdown Switch  |  [R(O)] Reboot Manager", RGBA8(200, 200, 200, 255), 2);
    } else {
        /* REBOOT MANAGER LAYOUT COMPOSITING */
        render_text_centered(40, "Sam's Switch Suite | Reboot Manager", RGBA8(255, 255, 255, 255), 3);
        render_text_centered(300, "[A] Reboot to Hekate (hekate.bin)", RGBA8(255, 255, 255, 255), 2);
        render_text_centered(360, "[B] Reboot to Atmosphere (fusee.bin)", RGBA8(255, 255, 255, 255), 2);
        render_text_centered(650, "[L] Back to Main Menu", RGBA8(200, 200, 200, 255), 2);
    }

    // Direct pipeline copy operation to transfer our private canvas to physical VRAM
    u32 stride = 0;
    u32* fb_pixels = (u32*)framebufferBegin(&g_fb, &stride);
    if (fb_pixels) {
        u32 stride_pixels = stride / 4;
        for (int y = 0; y < 720; y++) {
            memcpy(&fb_pixels[y * stride_pixels], &g_canvas[y * 1280], 1280 * sizeof(u32));
        }
        framebufferEnd(&g_fb);
    }
}

/* ---------------- POWER FUNCTIONS ---------------- */

static void safe_shutdown(void) {
    framebufferClose(&g_fb);
    viExit();
    audoutExit();

    bpcInitialize();
    bpcShutdownSystem();
    bpcExit();
}

static void reboot_to_payload(const char* path) {
    FILE* src = fopen(path, "rb");
    if (!src) {
        memset(g_canvas, 0, sizeof(g_canvas));
        render_text_centered(400, "Error: Target payload file not found!", RGBA8(255, 0, 0, 255), 2);
        
        u32 stride = 0;
        u32* fb_pixels = (u32*)framebufferBegin(&g_fb, &stride);
        if (fb_pixels) {
            u32 stride_pixels = stride / 4;
            for (int y = 0; y < 720; y++) {
                memcpy(&fb_pixels[y * stride_pixels], &g_canvas[y * 1280], 1280 * sizeof(u32));
            }
            framebufferEnd(&g_fb);
        }
        svcSleepThread(2000000000ULL);
        return;
    }

    FILE* dst = fopen("sdmc:/atmosphere/reboot_payload.bin", "wb");
    if (!dst) {
        fclose(src);
        return;
    }

    char buffer[BUFSIZ];
    size_t size;
    while ((size = fread(buffer, 1, BUFSIZ, src)) > 0) {
        fwrite(buffer, 1, size, dst);
    }

    fclose(src);
    fclose(dst);

    framebufferClose(&g_fb);
    viExit();
    audoutExit();

    bpcInitialize();
    bpcRebootSystem();
    bpcExit();
}

/* ---------------- MAIN ---------------- */

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    // Wake up core system dependencies
    audoutInitialize();
    viInitialize(ViServiceType_Application);
    
    // Allocate dual-buffered linear direct graphics output pipeline
    framebufferCreate(&g_fb, nwindowGetDefault(), 1280, 720, PIXEL_FORMAT_RGBA_8888, 2);
    framebufferMakeLinear(&g_fb);

    // Populate memory block cleanly from flash stream
    load_raw_background();

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);

    PadState pad;
    padInitializeDefault(&pad);

    // Initial draw pass to baseline state
    draw_ui();

    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);
        bool state_changed = false;

        if (!in_reboot_manager) {
            if (k & HidNpadButton_Plus)
                break;

            if (k & HidNpadButton_Minus) {
                safe_shutdown();
            }

            if (k & HidNpadButton_StickR) {
                in_reboot_manager = true;
                state_changed = true;
            }
        } else {
            if (k & HidNpadButton_A) {
                reboot_to_payload("sdmc:/bootloader/update.bin");
            }

            if (k & HidNpadButton_B) {
                reboot_to_payload("sdmc:/fusee.bin");
            }

            if (k & HidNpadButton_L) {
                in_reboot_manager = false;
                state_changed = true;
            }
        }

        if (state_changed) {
            draw_ui();
        }
    }

    // Graceful resources detachment exit hand-off
    framebufferClose(&g_fb);
    viExit();
    audoutExit();
    return 0;
}