





#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <shellapi.h>
#include <objidl.h>
#include <gdiplus/gdiplus.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <wchar.h>

#include "resource.h"




#ifndef HX_PLAYER_H
#define HX_PLAYER_H

#include <windows.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define HX_MAX_CHANNELS 32
#define HX_MAX_PATTERNS 256
#define HX_MAX_INSTRUMENTS 128
#define HX_MAX_SAMPLES 16
#define HX_SCOPE_SAMPLES 128
#define HX_MIX_SAMPLES 1024
#define HX_OUTPUT_RATE 48000u

typedef struct HxNote {
uint8_t note;
uint8_t instrument;
uint8_t volume;
uint8_t effect;
uint8_t parameter;
} HxNote;

typedef struct HxPattern {
uint16_t rows;
HxNote *cells;
} HxPattern;

typedef struct HxSample {
char name[23];
uint32_t source_bytes;
uint32_t length;
uint32_t loop_start;
uint32_t loop_length;
uint8_t volume;
uint8_t panning;
int8_t finetune;
int8_t relative_note;
uint8_t loop_type;
uint8_t bit_depth;
float peak_window_level;
uint16_t peak_amplitude;
int16_t *pcm;
} HxSample;

typedef struct HxInstrument {
char name[23];
uint8_t note_to_sample[96];
uint16_t volume_envelope[12][2];
uint16_t panning_envelope[12][2];
uint8_t volume_points;
uint8_t panning_points;
uint8_t volume_sustain;
uint8_t volume_loop_start;
uint8_t volume_loop_end;
uint8_t panning_sustain;
uint8_t panning_loop_start;
uint8_t panning_loop_end;
uint8_t volume_type;
uint8_t panning_type;
uint8_t vibrato_type;
uint8_t vibrato_sweep;
uint8_t vibrato_depth;
uint8_t vibrato_rate;
uint16_t fadeout;
uint8_t sample_count;
HxSample samples[HX_MAX_SAMPLES];
} HxInstrument;

typedef struct HxModule {
char title[21];
char tracker[21];
wchar_t file_path[MAX_PATH];
wchar_t file_name[MAX_PATH];
uint16_t version;
uint16_t song_length;
uint16_t restart_position;
uint16_t channel_count;
uint16_t pattern_count;
uint16_t instrument_count;
uint16_t initial_speed;
uint16_t initial_bpm;
bool linear_periods;
uint8_t orders[256];
HxPattern patterns[HX_MAX_PATTERNS];
HxInstrument instruments[HX_MAX_INSTRUMENTS];
} HxModule;

typedef struct HxChannelSnapshot {
uint8_t note;
uint8_t instrument;
uint8_t sample;
uint8_t volume;
uint8_t panning;
uint8_t effect;
uint8_t parameter;
bool active;
bool muted;
bool soloed;
uint32_t sample_position;
uint32_t trigger_serial;
float scope_scale;
int16_t scope[HX_SCOPE_SAMPLES];
} HxChannelSnapshot;

typedef struct HxPlaybackSnapshot {
bool loaded;
bool playing;
bool paused;
bool repeat_song;
bool repeat_pattern;
uint16_t order;
uint16_t pattern;
uint16_t row;
uint16_t tick;
uint16_t speed;
uint16_t bpm;
uint16_t global_volume;
uint16_t master_volume;
uint16_t volume_boost;
uint16_t channel_count;
uint64_t elapsed_frames;
uint32_t audio_serial;
float mix_level;
int16_t mix_mono[HX_MIX_SAMPLES];
HxChannelSnapshot channels[HX_MAX_CHANNELS];
} HxPlaybackSnapshot;

bool hx_player_init(HWND notify_window, wchar_t *error_text, size_t error_count);
void hx_player_shutdown(void);
bool hx_player_load(const wchar_t *path, wchar_t *error_text, size_t error_count);
const HxModule *hx_player_module(void);
void hx_player_get_snapshot(HxPlaybackSnapshot *snapshot);
bool hx_player_export(const wchar_t *path, wchar_t *error_text, size_t error_count);
bool hx_player_export_busy(void);
void hx_player_export_finish(void);

enum {
HX_EXPORT_INACTIVE = -3,
HX_EXPORT_PREPARING = -2,
HX_EXPORT_FINALIZING = -1
};
static int hx_player_export_progress(void);

void hx_player_play(void);
void hx_player_pause_toggle(void);
void hx_player_stop(void);
void hx_player_restart(void);
void hx_player_seek_order(int order);
void hx_player_previous_order(void);
void hx_player_next_order(void);
void hx_player_set_repeat_song(bool enabled);
void hx_player_set_repeat_pattern(bool enabled);
void hx_player_toggle_mute(unsigned channel);
void hx_player_toggle_solo(unsigned channel);
void hx_player_clear_mutes_and_solos(void);
void hx_player_set_master_volume(unsigned volume);
void hx_player_set_volume_boost(unsigned volume_boost);

#endif

#ifndef HX_VISUALIZERS_H
#define HX_VISUALIZERS_H

#include <windows.h>
#include <stdint.h>
#include <stddef.h>


typedef struct HxVisualizerRects {
RECT sample;
RECT spectrum;
RECT vu;
RECT radial;
RECT background;
} HxVisualizerRects;

void hx_visualizers_reset(void);
void hx_visualizers_draw(uint32_t *pixels, int width, int height,
const HxModule *module, const HxPlaybackSnapshot *snapshot,
const HxVisualizerRects *rects, ULONGLONG now_ms,
uint32_t background, uint32_t primary, uint32_t dim);
void hx_visualizers_draw_starfield_background(uint32_t *pixels,
int width, int height, const RECT *rect, uint32_t color);
void hx_visualizers_sample_label(char *text, size_t count);

#endif

#define APP_CLASS_NAME L"HyperXMPlayerWindow"
#define APP_TITLE L"HyperXMPlayer"
#define WM_AUDIO_UPDATE (WM_APP + 1)
#define WM_EXPORT_FINISHED (WM_APP + 2)
#define FONT_WIDTH 1024
#define FONT_HEIGHT 10
#define GLYPH_WIDTH 8
#define PATTERN_X_SCALE_UNIT 1024
#define HX_DISPLAY_NOTE_OFF 97u
#define HX_BORDERLESS_WIDTH 1920
#define HX_BORDERLESS_HEIGHT 1080
#define HX_EXPORT_FPS 30u
#define HX_BORDERLESS_STYLE (WS_POPUP | WS_CLIPCHILDREN)
#define TOP_SAMPLE_LEFT_INSET 2
#define HX_WINDOWED_STYLE (WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN)
#define SAMPLE_RETRIGGER_BLINK_MS 50u

extern const uint8_t font1BMP[3272];



static const uint8_t font1_widths[128] = {
8,8,4,6,7,6,7,6,6,6,6,6,6,6,8,8,
6,9,8,8,7,7,7,7,7,8,7,7,8,8,8,8,
4,3,8,8,8,8,8,4,5,5,8,7,4,7,3,8,
7,7,7,7,7,7,7,7,7,7,3,8,8,8,8,8,
8,8,8,8,8,8,8,8,8,3,8,8,8,9,9,8,
8,8,8,8,9,8,8,9,9,9,8,8,8,8,4,8,
8,7,7,7,7,7,5,7,7,3,5,7,3,9,7,7,
7,7,5,7,5,7,8,9,8,7,7,8,2,6,7,1
};

typedef struct BackBuffer {
HDC dc;
HBITMAP bitmap;
HGDIOBJ old_bitmap;
uint32_t *pixels;
int width;
int height;
} BackBuffer;

typedef struct ChannelLayout {
int panel_x;
int panel_width;
int pattern_x;
int pattern_y;
int pattern_width;
int pattern_height;
int groups;
int channels_per_group;
int group_height;
int channel_width;
int header_height;
int scope_height;
int row_height;
int visible_rows;
int pattern_scale;
int pattern_font_height;
int density;
int row_number_width;
} ChannelLayout;

typedef enum SliderDrag {
SLIDER_DRAG_NONE,
SLIDER_DRAG_POSITION,
SLIDER_DRAG_VOLUME,
SLIDER_DRAG_VOLBOOST
} SliderDrag;

typedef struct AppState {
HWND window;
UINT dpi;
bool fullscreen;
bool framed_window;
BackBuffer back;
uint8_t *font;
uint32_t *logo_pixels;
UINT logo_width;
UINT logo_height;
RECT order_slider;
RECT volume_slider;
RECT volume_boost_slider;
SliderDrag slider_drag;
RECT quit_button;
RECT export_button;
RECT panel_scrollbar_track;
RECT panel_scrollbar_thumb;
ChannelLayout layout;
int panel_scroll;
int panel_total_lines;
int panel_max_scroll;
int panel_scroll_drag_offset;
bool panel_scroll_dragging;
uint32_t last_trigger_serial[HX_MAX_CHANNELS];
ULONGLONG sample_blink_until[HX_MAX_INSTRUMENTS + 1];
bool sample_active_last_frame[HX_MAX_INSTRUMENTS + 1];
bool sample_trigger_tracking_initialized;
unsigned focused_channel;
wchar_t pending_path[MAX_PATH];
bool player_started;
} AppState;

static AppState live_app;
static _Thread_local AppState *render_app;
#define app (*(render_app != NULL ? render_app : &live_app))

typedef struct HxExportDisplay HxExportDisplay;
static HxExportDisplay *create_export_display(void);
static const uint32_t *render_export_display(HxExportDisplay *display,
const HxModule *module, const HxPlaybackSnapshot *snapshot, uint64_t frame_number);
static void destroy_export_display(HxExportDisplay *display);

static const uint32_t HX_COLOR_BACKGROUND = 0x00070B12;
static const uint32_t COLOR_PANEL = 0x000D1420;
static const uint32_t COLOR_PANEL_ALT = 0x00111B2A;
static const uint32_t COLOR_PATTERN_START = 0x001B2D45;
static const uint32_t COLOR_BORDER = 0x00374A63;
static const uint32_t COLOR_TEXT = 0x00C7D6E8;
static const uint32_t COLOR_DIM = 0x006A7B90;
static const uint32_t COLOR_ACCENT = 0x004BFFFF;
static const uint32_t COLOR_TITLE = 0x0092B7FF;
static const uint32_t COLOR_ACTIVE = 0x005F8DE7;
static const uint32_t COLOR_VOLUME_SLIDER = 0x0077FFB0;
static const uint32_t COLOR_CURRENT = 0x00203854;
static const uint32_t COLOR_CURRENT_EDGE = 0x005397FF;
static const uint32_t COLOR_MUTED = 0x00605A63;
static const uint32_t COLOR_SOLO = 0x00FFD060;
static const uint32_t COLOR_SCOPE = 0x005F8DE7;
static const uint32_t COLOR_SCOPE_GRID = 0x00203342;
static const uint32_t COLOR_SAMPLE_SCROLL = 0x00444444;

static int scale_px(int value)
{
return MulDiv(value, (int)app.dpi, 96);
}

static int clamp_i(int value, int low, int high)
{
if (value < low) return low;
if (value > high) return high;
return value;
}

static bool point_in_rect(const RECT *rect, int x, int y)
{
return x >= rect->left && x < rect->right && y >= rect->top && y < rect->bottom;
}

static void destroy_logo(void)
{
free(app.logo_pixels);
app.logo_pixels = NULL;
app.logo_width = 0;
app.logo_height = 0;
}

static bool load_logo(HINSTANCE instance)
{
HRSRC resource;
HGLOBAL loaded_resource;
HGLOBAL stream_memory = NULL;
const void *resource_data;
void *stream_data;
DWORD resource_size;
IStream *stream = NULL;
GpImage *image = NULL;
GdiplusStartupInput startup_input;
ULONG_PTR gdiplus_token = 0;
UINT width = 0;
UINT height = 0;
GpRect rectangle;
BitmapData bitmap_data;
uint32_t *pixels = NULL;
bool bits_locked = false;
bool success = false;
UINT y;
resource = FindResourceW(instance, MAKEINTRESOURCEW(IDR_LOGO_PNG), RT_RCDATA);
if (resource == NULL)
goto cleanup;
resource_size = SizeofResource(instance, resource);
loaded_resource = LoadResource(instance, resource);
resource_data = loaded_resource == NULL ? NULL : LockResource(loaded_resource);
if (resource_size == 0 || resource_data == NULL)
goto cleanup;
stream_memory = GlobalAlloc(GMEM_MOVEABLE, resource_size);
if (stream_memory == NULL)
goto cleanup;
stream_data = GlobalLock(stream_memory);
if (stream_data == NULL)
goto cleanup;
memcpy(stream_data, resource_data, resource_size);
GlobalUnlock(stream_memory);
if (CreateStreamOnHGlobal(stream_memory, TRUE, &stream) != S_OK)
goto cleanup;
stream_memory = NULL;
memset(&startup_input, 0, sizeof(startup_input));
startup_input.GdiplusVersion = 1;
if (GdiplusStartup(&gdiplus_token, &startup_input, NULL) != Ok)
goto cleanup;
if (GdipLoadImageFromStream(stream, &image) != Ok || image == NULL)
goto cleanup;
if (GdipGetImageWidth(image, &width) != Ok ||
GdipGetImageHeight(image, &height) != Ok || width == 0 || height == 0 ||
width > INT_MAX || height > INT_MAX ||
(size_t)height > SIZE_MAX / sizeof(uint32_t) / width)
goto cleanup;
pixels = (uint32_t *)malloc((size_t)width * height * sizeof(uint32_t));
if (pixels == NULL)
goto cleanup;
rectangle.X = 0;
rectangle.Y = 0;
rectangle.Width = (INT)width;
rectangle.Height = (INT)height;
memset(&bitmap_data, 0, sizeof(bitmap_data));
if (GdipBitmapLockBits((GpBitmap *)image, &rectangle, ImageLockModeRead,
PixelFormat32bppPARGB, &bitmap_data) != Ok || bitmap_data.Scan0 == NULL)
goto cleanup;
bits_locked = true;
for (y = 0; y < height; ++y) {
const uint8_t *source = (const uint8_t *)bitmap_data.Scan0 +
(ptrdiff_t)y * bitmap_data.Stride;
memcpy(pixels + (size_t)y * width, source,
(size_t)width * sizeof(uint32_t));
}
app.logo_pixels = pixels;
app.logo_width = width;
app.logo_height = height;
pixels = NULL;
success = true;

cleanup:
if (bits_locked)
(void)GdipBitmapUnlockBits((GpBitmap *)image, &bitmap_data);
free(pixels);
if (image != NULL)
(void)GdipDisposeImage(image);
if (gdiplus_token != 0)
GdiplusShutdown(gdiplus_token);
if (stream != NULL)
IStream_Release(stream);
if (stream_memory != NULL)
GlobalFree(stream_memory);
return success;
}

static void destroy_back_buffer(void)
{
if (app.back.dc != NULL) {
if (app.back.old_bitmap != NULL)
SelectObject(app.back.dc, app.back.old_bitmap);
if (app.back.bitmap != NULL)
DeleteObject(app.back.bitmap);
DeleteDC(app.back.dc);
}
memset(&app.back, 0, sizeof(app.back));
}

static bool resize_back_buffer(HWND window, int width, int height)
{
BITMAPINFO info;
HDC window_dc;
HDC new_dc;
HBITMAP new_bitmap;
HGDIOBJ old_bitmap;
void *pixels = NULL;
if (width <= 0 || height <= 0)
return false;
if (app.back.width == width && app.back.height == height && app.back.pixels != NULL)
return true;
memset(&info, 0, sizeof(info));
info.bmiHeader.biSize = sizeof(info.bmiHeader);
info.bmiHeader.biWidth = width;
info.bmiHeader.biHeight = -height;
info.bmiHeader.biPlanes = 1;
info.bmiHeader.biBitCount = 32;
info.bmiHeader.biCompression = BI_RGB;
window_dc = GetDC(window);
if (window_dc == NULL)
return false;
new_dc = CreateCompatibleDC(window_dc);
new_bitmap = CreateDIBSection(window_dc, &info, DIB_RGB_COLORS, &pixels, NULL, 0);
ReleaseDC(window, window_dc);
if (new_dc == NULL || new_bitmap == NULL || pixels == NULL) {
if (new_bitmap != NULL) DeleteObject(new_bitmap);
if (new_dc != NULL) DeleteDC(new_dc);
return false;
}
old_bitmap = SelectObject(new_dc, new_bitmap);
destroy_back_buffer();
app.back.dc = new_dc;
app.back.bitmap = new_bitmap;
app.back.old_bitmap = old_bitmap;
app.back.pixels = (uint32_t *)pixels;
app.back.width = width;
app.back.height = height;
return true;
}

static void fill_rect(int x, int y, int width, int height, uint32_t color)
{
int x0 = clamp_i(x, 0, app.back.width);
int y0 = clamp_i(y, 0, app.back.height);
int x1 = clamp_i(x + width, 0, app.back.width);
int y1 = clamp_i(y + height, 0, app.back.height);
int py;
if (x1 <= x0 || y1 <= y0)
return;
for (py = y0; py < y1; ++py) {
uint32_t *row = app.back.pixels + (size_t)py * app.back.width + x0;
int px;
for (px = x0; px < x1; ++px)
*row++ = color;
}
}

static void blend_rect(int x, int y, int width, int height,
uint32_t color, unsigned alpha)
{
int x0 = clamp_i(x, 0, app.back.width);
int y0 = clamp_i(y, 0, app.back.height);
int x1 = clamp_i(x + width, 0, app.back.width);
int y1 = clamp_i(y + height, 0, app.back.height);
unsigned inverse;
int py;
if (x1 <= x0 || y1 <= y0 || alpha == 0)
return;
if (alpha > 255) alpha = 255;
inverse = 255u - alpha;
for (py = y0; py < y1; ++py) {
uint32_t *row = app.back.pixels + (size_t)py * app.back.width + x0;
int px;
for (px = x0; px < x1; ++px) {
uint32_t old = *row;
unsigned red = ((((old >> 16) & 255u) * inverse) +
(((color >> 16) & 255u) * alpha)) / 255u;
unsigned green = ((((old >> 8) & 255u) * inverse) +
(((color >> 8) & 255u) * alpha)) / 255u;
unsigned blue = (((old & 255u) * inverse) +
((color & 255u) * alpha)) / 255u;
*row++ = (red << 16) | (green << 8) | blue;
}
}
}

static void draw_hline(int x, int y, int width, uint32_t color)
{
fill_rect(x, y, width, 1, color);
}

static void draw_vline(int x, int y, int height, uint32_t color)
{
fill_rect(x, y, 1, height, color);
}

static void draw_frame(int x, int y, int width, int height, uint32_t color)
{
if (width <= 1 || height <= 1)
return;
draw_hline(x, y, width, color);
draw_hline(x, y + height - 1, width, color);
draw_vline(x, y, height, color);
draw_vline(x + width - 1, y, height, color);
}

static void draw_line(int x0, int y0, int x1, int y1, uint32_t color)
{
int dx = abs(x1 - x0);
int sx = x0 < x1 ? 1 : -1;
int dy = -abs(y1 - y0);
int sy = y0 < y1 ? 1 : -1;
int error = dx + dy;
for (;;) {
if (x0 >= 0 && x0 < app.back.width && y0 >= 0 && y0 < app.back.height)
app.back.pixels[(size_t)y0 * app.back.width + x0] = color;
if (x0 == x1 && y0 == y1)
break;
{
int twice = error * 2;
if (twice >= dy) { error += dy; x0 += sx; }
if (twice <= dx) { error += dx; y0 += sy; }
}
}
}

static void draw_logo(void)
{
const int destination_x = 8;
const int destination_y = 3;
UINT source_y;
if (app.logo_pixels == NULL)
return;
for (source_y = 0; source_y < app.logo_height; ++source_y) {
int y = destination_y + (int)source_y;
UINT source_x;
if (y < 0 || y >= app.back.height)
continue;
for (source_x = 0; source_x < app.logo_width; ++source_x) {
int x = destination_x + (int)source_x;
uint32_t source;
uint32_t alpha;
uint32_t inverse_alpha;
uint32_t destination;
uint32_t red;
uint32_t green;
uint32_t blue;
if (x < 0 || x >= app.back.width)
continue;
source = app.logo_pixels[(size_t)source_y * app.logo_width + source_x];
alpha = source >> 24;
if (alpha == 0)
continue;
if (alpha == 255) {
app.back.pixels[(size_t)y * app.back.width + x] = source & 0x00FFFFFFu;
continue;
}
destination = app.back.pixels[(size_t)y * app.back.width + x];
inverse_alpha = 255u - alpha;
blue = (source & 0xFFu) +
((destination & 0xFFu) * inverse_alpha + 127u) / 255u;
green = ((source >> 8) & 0xFFu) +
(((destination >> 8) & 0xFFu) * inverse_alpha + 127u) / 255u;
red = ((source >> 16) & 0xFFu) +
(((destination >> 16) & 0xFFu) * inverse_alpha + 127u) / 255u;
app.back.pixels[(size_t)y * app.back.width + x] =
(red << 16) | (green << 8) | blue;
}
}
}

static void draw_quit_button(void)
{
int inset;
int size = scale_px(16);
app.quit_button.right = app.back.width - scale_px(3);
app.quit_button.left = app.quit_button.right - size;
app.quit_button.top = scale_px(2);
app.quit_button.bottom = app.quit_button.top + size;
fill_rect(app.quit_button.left, app.quit_button.top, size, size,
COLOR_PANEL_ALT);
draw_frame(app.quit_button.left, app.quit_button.top, size, size,
COLOR_ACTIVE);
inset = scale_px(4);
draw_line(app.quit_button.left + inset, app.quit_button.top + inset,
app.quit_button.right - inset - 1,
app.quit_button.bottom - inset - 1, COLOR_TEXT);
draw_line(app.quit_button.right - inset - 1,
app.quit_button.top + inset, app.quit_button.left + inset,
app.quit_button.bottom - inset - 1, COLOR_TEXT);
}

#pragma pack(push, 1)
typedef struct EmbeddedBitmapHeader {
uint8_t signature[2];
uint32_t file_size;
uint16_t reserved1;
uint16_t reserved2;
uint32_t pixel_offset;
uint32_t dib_size;
int32_t width;
int32_t height;
uint16_t planes;
uint16_t bits;
uint32_t compression;
uint32_t image_size;
int32_t x_ppm;
int32_t y_ppm;
uint32_t colors_used;
uint32_t colors_important;
} EmbeddedBitmapHeader;
#pragma pack(pop)

static uint8_t *decode_embedded_font(const uint8_t *bitmap,
size_t bitmap_size, int width, int height)
{
const EmbeddedBitmapHeader *header;
const uint8_t *source;
uint8_t *font;
uint8_t palette[16] = {0};
int x = 0;
int y;
unsigned palette_count;
unsigned i;
if (bitmap == NULL || bitmap_size < sizeof(*header))
return NULL;
header = (const EmbeddedBitmapHeader *)bitmap;
if (header->signature[0] != 'B' || header->signature[1] != 'M' ||
header->width != width || header->height != height ||
header->bits != 4 || header->compression != 2 ||
header->pixel_offset >= bitmap_size)
return NULL;
palette_count = header->colors_used == 0 ? 16u : header->colors_used;
if (palette_count > 16 || 54u + palette_count * 4u > bitmap_size)
return NULL;
for (i = 0; i < palette_count; ++i) {
const uint8_t *entry = bitmap + 54 + i * 4;
palette[i] = (entry[0] | entry[1] | entry[2]) != 0 ? 1u : 0u;
}
font = (uint8_t *)calloc((size_t)width * height, 1);
if (font == NULL)
return NULL;
source = bitmap + header->pixel_offset;
y = height - 1;
while (source < bitmap + bitmap_size && y >= 0) {
uint8_t count = *source++;
if (source >= bitmap + bitmap_size)
break;
if (count == 0) {
uint8_t command = *source++;
if (command == 0) {
x = 0;
--y;
} else if (command == 1) {
return font;
} else if (command == 2) {
if (source + 2 > bitmap + bitmap_size) break;
x += *source++;
y -= *source++;
} else {
unsigned pixels = command;
unsigned bytes = (pixels + 1u) / 2u;
unsigned p;
if (source + bytes > bitmap + bitmap_size) break;
for (p = 0; p < pixels; ++p) {
uint8_t packed = source[p / 2];
uint8_t index = (p & 1u) == 0 ? packed >> 4 : packed & 15u;
if (x >= 0 && x < width && y >= 0 && y < height)
font[y * width + x] = palette[index];
++x;
}
source += bytes;
if ((bytes & 1u) != 0) ++source;
}
} else {
uint8_t packed = *source++;
unsigned p;
for (p = 0; p < count; ++p) {
uint8_t index = (p & 1u) == 0 ? packed >> 4 : packed & 15u;
if (x >= 0 && x < width && y >= 0 && y < height)
font[y * width + x] = palette[index];
++x;
}
}
}
free(font);
return NULL;
}

static bool load_tracker_font(void)
{
app.font = decode_embedded_font(font1BMP, sizeof(font1BMP),
FONT_WIDTH, FONT_HEIGHT);
return app.font != NULL;
}

static void destroy_tracker_fonts(void)
{
free(app.font);
app.font = NULL;
}

static void draw_char_clipped(int x, int y, int scale, unsigned char character,
uint32_t color, int clip_right)
{
int gy;
if (app.font == NULL || scale < 1 || character == ' ')
return;
character &= 0x7Fu;
for (gy = 0; gy < FONT_HEIGHT; ++gy) {
int gx;
const uint8_t *source = app.font + gy * FONT_WIDTH + character * GLYPH_WIDTH;
for (gx = 0; gx < GLYPH_WIDTH; ++gx) {
if (source[gx] != 0 && x + gx * scale < clip_right)
fill_rect(x + gx * scale, y + gy * scale, scale, scale, color);
}
}
}

static int glyph_advance(unsigned char character)
{
return font1_widths[character & 0x7Fu];
}

static int text_pixel_width(const char *text, int scale)
{
int width = 0;
if (text == NULL || scale < 1)
return 0;
while (*text != '\0') {
width += glyph_advance((unsigned char)*text) * scale;
++text;
}
if (width > 0)
width -= scale;
return width;
}

static void draw_text_clipped(int x, int y, int scale, const char *text,
uint32_t color, int clip_right)
{
if (text == NULL)
return;
while (*text != '\0' && x < clip_right) {
draw_char_clipped(x, y, scale, (unsigned char)*text, color, clip_right);
x += glyph_advance((unsigned char)*text) * scale;
++text;
}
}

static void draw_text(int x, int y, int scale, const char *text, uint32_t color)
{
draw_text_clipped(x, y, scale, text, color, app.back.width);
}

static int pattern_font_pixels(int units, int scale)
{
if (units <= 0 || scale <= 0)
return 0;
return (int)(((int64_t)units * scale + PATTERN_X_SCALE_UNIT / 2) /
PATTERN_X_SCALE_UNIT);
}

static int pattern_text_width_units(const char *text)
{
int width = 0;
if (text == NULL)
return 0;
while (*text != '\0') {
width += glyph_advance((unsigned char)*text);
++text;
}
if (width > 0)
--width;
return width;
}

static int pattern_cell_width_units(int density);

static bool pattern_scale_fits(int pattern_width, int group_height,
int scope_height, int channels_per_group, int density, int scale)
{
int row_number_width = pattern_font_pixels(pattern_text_width_units("000"),
scale) + scale_px(8);
int cell_width = pattern_font_pixels(pattern_cell_width_units(density),
scale) + scale_px(5);
int font_height = pattern_font_pixels(FONT_HEIGHT, scale);
int header_height = font_height + scale_px(6);
int row_height = font_height + scale_px(2);
int row_space = group_height - header_height - scope_height - scale_px(10);
int64_t required_width = row_number_width +
(int64_t)channels_per_group * cell_width;
return required_width <= pattern_width && row_height > 0 &&
row_space / row_height >= 5;
}

static int largest_pattern_scale(int pattern_width, int group_height,
int scope_height, int channels_per_group, int density, int baseline_scale)
{
int low = baseline_scale;
int high = 64 * PATTERN_X_SCALE_UNIT;
while (low < high) {
int middle = low + (high - low + 1) / 2;
if (pattern_scale_fits(pattern_width, group_height, scope_height,
channels_per_group, density, middle))
low = middle;
else
high = middle - 1;
}
return low;
}

static ChannelLayout calculate_layout(int width, int height, unsigned channels)
{
ChannelLayout layout;
int best_score = -1000000;
int groups;
int base_scale = app.dpi >= 144 ? 2 : 1;
int margin = scale_px(8);
int top = scale_px(132);
bool use_dynamic_pattern_scale = channels >= 2 && channels <= 12;
memset(&layout, 0, sizeof(layout));
layout.panel_width = clamp_i(scale_px(360), scale_px(280), width * 42 / 100);
if (width - layout.panel_width < scale_px(280))
layout.panel_width = clamp_i(width - scale_px(280), scale_px(210), width / 2);
layout.panel_x = width - layout.panel_width;
layout.pattern_x = margin;
layout.pattern_y = top;
layout.pattern_width = layout.panel_x - margin * 2;
layout.pattern_height = height - top - margin;
layout.pattern_scale = base_scale * PATTERN_X_SCALE_UNIT;
layout.row_number_width = text_pixel_width("000", base_scale) + scale_px(8);
if (channels == 0)
channels = 8;
for (groups = 1; groups <= (int)channels && groups <= 8; ++groups) {
int per_group = ((int)channels + groups - 1) / groups;
int group_height = layout.pattern_height / groups;
int header_height = FONT_HEIGHT * base_scale + scale_px(6);
int scope_height = clamp_i(group_height / 6, scale_px(10), scale_px(34));
int row_height = FONT_HEIGHT * base_scale + scale_px(2);
int rows = (group_height - header_height - scope_height - scale_px(10)) / row_height;
int channel_width = (layout.pattern_width - layout.row_number_width) / per_group;
int density;
int score;
if (channel_width >= text_pixel_width("C-4 01 40 A03", base_scale) + scale_px(6)) density = 3;
else if (channel_width >= text_pixel_width("C-4 01 A03", base_scale) + scale_px(6)) density = 2;
else if (channel_width >= text_pixel_width("C-4 01", base_scale) + scale_px(4)) density = 1;
else continue;
if (rows < 5)
continue;
if ((rows & 1) == 0) --rows;
score = density * 500 + rows * 5 - groups * 80;


if (channels >= 25 && groups == 2 && per_group <= 16)
score += 400;
if (score > best_score) {
best_score = score;
layout.groups = groups;
layout.channels_per_group = per_group;
layout.group_height = group_height;
layout.channel_width = channel_width;
layout.header_height = header_height;
layout.scope_height = scope_height;
layout.row_height = row_height;
layout.visible_rows = rows;
layout.density = density;
}
}
if (layout.groups == 0) {
layout.pattern_scale = PATTERN_X_SCALE_UNIT;
layout.row_number_width = 25;
layout.groups = clamp_i(((int)channels + 7) / 8, 1, 8);
layout.channels_per_group = ((int)channels + layout.groups - 1) / layout.groups;
layout.group_height = layout.pattern_height / layout.groups;
layout.channel_width = (layout.pattern_width - layout.row_number_width) /
layout.channels_per_group;
layout.header_height = 14;
layout.scope_height = clamp_i(layout.group_height / 6, 8, 24);
layout.row_height = 11;
layout.visible_rows = clamp_i((layout.group_height - layout.header_height -
layout.scope_height - 6) / layout.row_height, 1, 63);
if ((layout.visible_rows & 1) == 0 && layout.visible_rows > 1)
--layout.visible_rows;
layout.density = layout.channel_width >=
text_pixel_width("C-4 01 A03", 1) + 6 ? 2 : 1;
}
if (use_dynamic_pattern_scale) {
int baseline_pattern_scale = layout.pattern_scale;
layout.pattern_scale = largest_pattern_scale(layout.pattern_width,
layout.group_height, layout.scope_height, layout.channels_per_group,
layout.density, layout.pattern_scale);
if (channels == 2)
layout.pattern_scale /= 2;
else if (channels == 4 || channels == 6)
layout.pattern_scale = layout.pattern_scale * 2 / 3;
if (layout.pattern_scale < baseline_pattern_scale)
layout.pattern_scale = baseline_pattern_scale;
layout.pattern_font_height = pattern_font_pixels(FONT_HEIGHT,
layout.pattern_scale);
layout.row_number_width = pattern_font_pixels(
pattern_text_width_units("000"), layout.pattern_scale) + scale_px(8);
layout.channel_width = (layout.pattern_width - layout.row_number_width) /
layout.channels_per_group;
layout.header_height = layout.pattern_font_height + scale_px(6);
layout.row_height = layout.pattern_font_height + scale_px(2);
layout.visible_rows = (layout.group_height - layout.header_height -
layout.scope_height - scale_px(10)) / layout.row_height;
if ((layout.visible_rows & 1) == 0 && layout.visible_rows > 1)
--layout.visible_rows;
}
if (layout.pattern_font_height == 0)
layout.pattern_font_height = pattern_font_pixels(FONT_HEIGHT,
layout.pattern_scale);
return layout;
}

static void arrange_controls(int content_width)
{
int position_label_width = text_pixel_width("POSITION 255", 1);
int volume_label_width = text_pixel_width("VOLUME 100", 1);
int boost_label_width = text_pixel_width("VOLBOOST 200", 1);
int band_top = scale_px(116);
int band_bottom = scale_px(130);
int label_gap = scale_px(4);
int group_gap = scale_px(10);
int left = scale_px(8);
int right = content_width - scale_px(8);
int track_width = (right - left - position_label_width -
volume_label_width - boost_label_width - label_gap * 3 -
group_gap * 2) / 3;
if (track_width < scale_px(40))
track_width = scale_px(40);

app.order_slider.left = left + position_label_width + label_gap;
app.order_slider.top = band_top;
app.order_slider.right = app.order_slider.left + track_width;
app.order_slider.bottom = band_bottom;
app.volume_slider.left = app.order_slider.right + group_gap +
volume_label_width + label_gap;
app.volume_slider.top = band_top;
app.volume_slider.right = app.volume_slider.left + track_width;
app.volume_slider.bottom = band_bottom;
app.volume_boost_slider.left = app.volume_slider.right + group_gap +
boost_label_width + label_gap;
app.volume_boost_slider.top = band_top;
app.volume_boost_slider.right = app.volume_boost_slider.left + track_width;
app.volume_boost_slider.bottom = band_bottom;
}

static void wide_to_display(const wchar_t *source, char *destination, size_t count)
{
int result;
if (count == 0)
return;
destination[0] = '\0';
if (source == NULL)
return;
result = WideCharToMultiByte(CP_ACP, 0, source, -1, destination,
(int)count, "?", NULL);
if (result == 0)
destination[0] = '\0';
destination[count - 1] = '\0';
}

static void format_time(uint64_t frames, char *text, size_t count)
{
uint64_t seconds = frames / 48000u;
unsigned hours = (unsigned)(seconds / 3600u);
unsigned minutes = (unsigned)((seconds / 60u) % 60u);
unsigned secs = (unsigned)(seconds % 60u);
(void)snprintf(text, count, "%02u:%02u:%02u", hours, minutes, secs);
}

static void draw_slider(const RECT *rect, int value, int maximum, uint32_t color)
{
int width = rect->right - rect->left;
int height = rect->bottom - rect->top;
int track_height;
int thumb_x;
if (width <= 1 || height <= 1)
return;
track_height = clamp_i(scale_px(2), 2, height);
fill_rect(rect->left, rect->top + (height - track_height) / 2,
width, track_height, COLOR_PANEL_ALT);
draw_frame(rect->left, rect->top + (height - track_height) / 2,
width, track_height, COLOR_BORDER);
if (maximum < 1) maximum = 1;
value = clamp_i(value, 0, maximum);
thumb_x = rect->left + value * (width - scale_px(8)) / maximum;
fill_rect(thumb_x, rect->top, scale_px(8), height, color);
draw_frame(thumb_x, rect->top, scale_px(8), height, COLOR_TEXT);
}

static int top_visualizer_start(int content_width)
{
int start = content_width * 501 / 1560;
return clamp_i(start, scale_px(320), content_width - scale_px(420));
}

static HxVisualizerRects calculate_top_visualizer_rects(int content_width)
{
HxVisualizerRects rects;
int start = top_visualizer_start(content_width);
int available = content_width - start;
int bottom = scale_px(116);
rects.sample.left = start + TOP_SAMPLE_LEFT_INSET;
rects.sample.top = 0;
rects.sample.right = start + available * 252 / 1059;
rects.sample.bottom = bottom;
rects.spectrum.left = rects.sample.right;
rects.spectrum.top = 0;
rects.spectrum.right = start + available * 579 / 1059;
rects.spectrum.bottom = bottom;
rects.vu.left = rects.spectrum.right;
rects.vu.top = 0;
rects.vu.right = start + available * 851 / 1059;
rects.vu.bottom = bottom;
rects.radial.left = rects.vu.right;
rects.radial.top = 0;
rects.radial.right = content_width;
rects.radial.bottom = bottom;
rects.background.left = app.layout.pattern_x;
rects.background.top = app.layout.pattern_y;
rects.background.right = app.layout.pattern_x + app.layout.pattern_width;
rects.background.bottom = app.layout.pattern_y + app.layout.pattern_height;
return rects;
}

static void draw_top_visualizers(const HxModule *module,
const HxPlaybackSnapshot *snapshot, int content_width, ULONGLONG now)
{
HxVisualizerRects rects = calculate_top_visualizer_rects(content_width);
const RECT *panels[4] = {
&rects.sample, &rects.spectrum, &rects.vu, &rects.radial
};
char sample_label[112];
char display_label[128];
int i;
for (i = 0; i < 4; ++i) {
int width = panels[i]->right - panels[i]->left;
int height = panels[i]->bottom - panels[i]->top;
fill_rect(panels[i]->left, panels[i]->top, width, height,
HX_COLOR_BACKGROUND);
}
hx_visualizers_draw(app.back.pixels, app.back.width, app.back.height,
module, snapshot, &rects, now, HX_COLOR_BACKGROUND,
COLOR_ACTIVE, COLOR_DIM);
hx_visualizers_draw_starfield_background(app.back.pixels, app.back.width,
app.back.height, &rects.background, COLOR_DIM);
for (i = 0; i < 4; ++i) {
int width = panels[i]->right - panels[i]->left;
int height = panels[i]->bottom - panels[i]->top;
draw_frame(panels[i]->left, panels[i]->top, width, height,
COLOR_BORDER);
}
hx_visualizers_sample_label(sample_label, sizeof(sample_label));
if (sample_label[0] != '\0') {
(void)snprintf(display_label, sizeof(display_label), "SAMPLE %s",
sample_label);
draw_text_clipped(rects.sample.left + scale_px(4), scale_px(3), 1,
display_label, COLOR_TITLE, rects.sample.right - scale_px(4));
}
}

static void draw_top(const HxModule *module, const HxPlaybackSnapshot *snapshot,
int content_width)
{
char line[512];
char control_label[32];
char file_name[MAX_PATH * 2];
char elapsed[32];
int text_right = top_visualizer_start(content_width) +
TOP_SAMPLE_LEFT_INSET - scale_px(8);
const char *state = snapshot->paused ? "PAUSED" :
(snapshot->playing ? "PLAYING" : (snapshot->loaded ? "STOPPED" : "NO MODULE"));
arrange_controls(content_width);
fill_rect(0, 0, content_width, scale_px(132), COLOR_PANEL);
draw_hline(0, scale_px(131), content_width, COLOR_BORDER);
if (module != NULL) {
wide_to_display(module->file_name, file_name, sizeof(file_name));
(void)snprintf(line, sizeof(line), "%s  [%s]", module->title, file_name);
draw_text_clipped(scale_px(8), scale_px(39), 2, line, COLOR_TITLE,
text_right);
}
format_time(snapshot->elapsed_frames, elapsed, sizeof(elapsed));
(void)snprintf(line, sizeof(line),
"%s  TIME %s  ORD %03u/%03u",
state, elapsed, snapshot->order,
module == NULL || module->song_length == 0 ? 0 : module->song_length - 1);
draw_text_clipped(scale_px(8), scale_px(module == NULL ? 51 : 63), 2, line,
snapshot->playing ? COLOR_ACTIVE : COLOR_TEXT, text_right);
(void)snprintf(line, sizeof(line),
"PAT %03u  ROW %03u  SPD %02u  BPM %03u",
snapshot->pattern, snapshot->row, snapshot->speed, snapshot->bpm);
draw_text_clipped(scale_px(8), scale_px(module == NULL ? 75 : 87), 2, line,
snapshot->playing ? COLOR_ACTIVE : COLOR_TEXT, text_right);

(void)snprintf(control_label, sizeof(control_label), "POSITION %03u",
snapshot->order);
draw_text(app.order_slider.left - scale_px(4) -
text_pixel_width(control_label, 1), scale_px(118), 1,
control_label, COLOR_DIM);
draw_slider(&app.order_slider, snapshot->order,
module == NULL || module->song_length < 2 ? 1 : module->song_length - 1,
COLOR_ACCENT);
(void)snprintf(control_label, sizeof(control_label), "VOLUME %03u",
snapshot->master_volume);
draw_text(app.volume_slider.left - scale_px(4) -
text_pixel_width(control_label, 1), scale_px(118), 1,
control_label, COLOR_DIM);
draw_slider(&app.volume_slider, snapshot->master_volume, 100, COLOR_VOLUME_SLIDER);
(void)snprintf(control_label, sizeof(control_label), "VOLBOOST %03u",
snapshot->volume_boost);
draw_text(app.volume_boost_slider.left - scale_px(4) -
text_pixel_width(control_label, 1), scale_px(118), 1,
control_label, COLOR_DIM);
draw_slider(&app.volume_boost_slider, snapshot->volume_boost, 200,
COLOR_VOLUME_SLIDER);
}

static void format_note(uint8_t note, char output[4])
{
static const char names[12][3] = {
"C-", "C#", "D-", "D#", "E-", "F-",
"F#", "G-", "G#", "A-", "A#", "B-"
};
if (note == 0) {
memcpy(output, "...", 4);
} else if (note == HX_DISPLAY_NOTE_OFF) {
memcpy(output, "===", 4);
} else if (note <= 96) {
unsigned value = note - 1;
output[0] = names[value % 12][0];
output[1] = names[value % 12][1];
output[2] = (char)('0' + value / 12);
output[3] = '\0';
} else {
memcpy(output, "???", 4);
}
}

static char effect_character(uint8_t effect)
{
static const char extended[] = "GHKLP R T X";
if (effect < 10) return (char)('0' + effect);
if (effect < 16) return (char)('A' + effect - 10);
switch (effect) {
case 0x10: return 'G';
case 0x11: return 'H';
case 0x14: return 'K';
case 0x15: return 'L';
case 0x19: return 'P';
case 0x1B: return 'R';
case 0x1D: return 'T';
case 0x21: return 'X';
default: (void)extended; return '?';
}
}

static void format_cell_fields(const HxNote *note, char note_text[4],
char instrument[3], char volume[3], char effect[4])
{
format_note(note->note, note_text);
if (note->instrument == 0) memcpy(instrument, "..", 3);
else (void)snprintf(instrument, 3, "%02X", note->instrument);
if (note->volume == 0) memcpy(volume, "..", 3);
else (void)snprintf(volume, 3, "%02X", note->volume);
if (note->effect == 0 && note->parameter == 0) memcpy(effect, "...", 4);
else (void)snprintf(effect, 4, "%c%02X",
effect_character(note->effect), note->parameter);
}

static int text_advance_width(const char *text, int scale)
{
int width = 0;
while (*text != '\0') {
width += glyph_advance((unsigned char)*text) * scale;
++text;
}
return width;
}

typedef struct PatternFieldMetrics {
int note_width;
int hex_width;
int effect_width;
bool initialized;
} PatternFieldMetrics;

typedef struct PatternFieldPositions {
int note_x;
int instrument_x;
int volume_x;
int effect_x;
} PatternFieldPositions;

typedef struct PatternDisplayPosition {
uint16_t order_position;
uint16_t pattern_number;
uint16_t row;
} PatternDisplayPosition;

static PatternFieldMetrics pattern_field_metrics;

static void initialize_pattern_field_metrics(void)
{
unsigned value;
char text[4];
if (pattern_field_metrics.initialized)
return;
for (value = 0; value <= 255; ++value) {
int width;
format_note((uint8_t)value, text);
width = text_advance_width(text, 1);
if (width > pattern_field_metrics.note_width)
pattern_field_metrics.note_width = width;
}
memcpy(text, "..", 3);
pattern_field_metrics.hex_width = text_advance_width(text, 1);
for (value = 1; value <= 255; ++value) {
int width;
(void)snprintf(text, sizeof(text), "%02X", value);
width = text_advance_width(text, 1);
if (width > pattern_field_metrics.hex_width)
pattern_field_metrics.hex_width = width;
}
memcpy(text, "...", 4);
pattern_field_metrics.effect_width = text_advance_width(text, 1);
for (value = 0; value <= 255; ++value) {
int width;
(void)snprintf(text, sizeof(text), "%cFF",
effect_character((uint8_t)value));
width = text_advance_width(text, 1);
if (width > pattern_field_metrics.effect_width)
pattern_field_metrics.effect_width = width;
}
pattern_field_metrics.initialized = true;
}

static int pattern_cell_width_units(int density)
{
int width;
initialize_pattern_field_metrics();
width = pattern_field_metrics.note_width + 1 +
pattern_field_metrics.hex_width;
if (density >= 3)
width += 1 + pattern_field_metrics.hex_width + 1 +
pattern_field_metrics.effect_width;
else if (density == 2)
width += 1 + pattern_field_metrics.effect_width;
return width;
}

static void draw_pattern_char_clipped(int x, int y, int scale,
unsigned char character, uint32_t color, int clip_right)
{
int gy;
if (app.font == NULL || scale < 1 || character == ' ')
return;
character &= 0x7Fu;
for (gy = 0; gy < FONT_HEIGHT; ++gy) {
int gx;
int pixel_y = y + pattern_font_pixels(gy, scale);
int pixel_bottom = y + pattern_font_pixels(gy + 1, scale);
const uint8_t *source = app.font + gy * FONT_WIDTH +
character * GLYPH_WIDTH;
for (gx = 0; gx < GLYPH_WIDTH; ++gx) {
int pixel_x = x + pattern_font_pixels(gx, scale);
int pixel_right = x + pattern_font_pixels(gx + 1, scale);
if (pixel_right > clip_right)
pixel_right = clip_right;
if (source[gx] != 0 && pixel_x < clip_right && pixel_right > pixel_x &&
pixel_bottom > pixel_y)
fill_rect(pixel_x, pixel_y, pixel_right - pixel_x,
pixel_bottom - pixel_y, color);
}
}
}

static void draw_pattern_text_clipped(int x, int y, int scale,
const char *text, uint32_t color, int clip_right)
{
int units = 0;
if (text == NULL)
return;
while (*text != '\0' && x + pattern_font_pixels(units, scale) <
clip_right) {
draw_pattern_char_clipped(x + pattern_font_pixels(units, scale), y,
scale, (unsigned char)*text, color, clip_right);
units += glyph_advance((unsigned char)*text);
++text;
}
}

static void calculate_pattern_field_positions(int scale, int density,
PatternFieldPositions *positions)
{
int instrument_units;
int volume_units;
int effect_units;
initialize_pattern_field_metrics();
positions->note_x = 0;
instrument_units = pattern_field_metrics.note_width + 1;
positions->instrument_x = pattern_font_pixels(instrument_units, scale);
positions->volume_x = 0;
positions->effect_x = 0;
if (density >= 3) {
volume_units = instrument_units + pattern_field_metrics.hex_width + 1;
effect_units = volume_units + pattern_field_metrics.hex_width + 1;
positions->volume_x = pattern_font_pixels(volume_units, scale);
positions->effect_x = pattern_font_pixels(effect_units, scale);
} else if (density == 2) {
effect_units = instrument_units + pattern_field_metrics.hex_width + 1;
positions->effect_x = pattern_font_pixels(effect_units, scale);
}
}

static void draw_pattern_cell(int x, int y, int scale, int density,
const PatternFieldPositions *positions, const HxNote *note,
uint32_t data_color, int clip_right)
{
char note_text[4];
char instrument[3];
char volume[3];
char effect[4];
format_cell_fields(note, note_text, instrument, volume, effect);
draw_pattern_text_clipped(x + positions->note_x, y, scale, note_text,
note->note == 0 ? COLOR_DIM : data_color, clip_right);
draw_pattern_text_clipped(x + positions->instrument_x, y, scale,
instrument,
note->instrument == 0 ? COLOR_DIM : data_color, clip_right);
if (density >= 3) {
draw_pattern_text_clipped(x + positions->volume_x, y, scale, volume,
note->volume == 0 ? COLOR_DIM : data_color, clip_right);
draw_pattern_text_clipped(x + positions->effect_x, y, scale, effect,
note->effect == 0 && note->parameter == 0 ? COLOR_DIM : data_color,
clip_right);
} else if (density == 2) {
draw_pattern_text_clipped(x + positions->effect_x, y, scale, effect,
note->effect == 0 && note->parameter == 0 ? COLOR_DIM : data_color,
clip_right);
}
}

static void draw_scope(const RECT *rect, const HxChannelSnapshot *channel)
{
int width = rect->right - rect->left;
int height = rect->bottom - rect->top;
int middle = rect->top + height / 2;
int vertical_extent = height / 2 - 3;
int minimum_y = rect->top + 2;
int maximum_y = rect->bottom - 3;
int x;
uint32_t color = channel->muted ? COLOR_MUTED :
(channel->soloed ? COLOR_SOLO : COLOR_SCOPE);
blend_rect(rect->left, rect->top, width, height,
HX_COLOR_BACKGROUND, 196);
draw_hline(rect->left, middle, width, COLOR_SCOPE_GRID);
draw_frame(rect->left, rect->top, width, height, COLOR_BORDER);
if (width <= 3 || height <= 6)
return;
for (x = 1; x < width - 2; ++x) {
unsigned index0 = (unsigned)(x - 1) * (HX_SCOPE_SAMPLES - 1u) /
(unsigned)(width - 3);
unsigned index1 = (unsigned)x * (HX_SCOPE_SAMPLES - 1u) /
(unsigned)(width - 3);
float sample0 = (float)channel->scope[index0] * channel->scope_scale;
float sample1 = (float)channel->scope[index1] * channel->scope_scale;
int y0;
int y1;
sample0 = sample0 < -32768.0f ? -32768.0f :
(sample0 > 32767.0f ? 32767.0f : sample0);
sample1 = sample1 < -32768.0f ? -32768.0f :
(sample1 > 32767.0f ? 32767.0f : sample1);
y0 = middle - (int)(sample0 * (float)vertical_extent / 32768.0f);
y1 = middle - (int)(sample1 * (float)vertical_extent / 32768.0f);
y0 = clamp_i(y0, minimum_y, maximum_y);
y1 = clamp_i(y1, minimum_y, maximum_y);
draw_line(rect->left + x, y0, rect->left + x + 1, y1, color);
}
}

static uint16_t pattern_display_row_count(const HxModule *module,
uint16_t pattern_number)
{
if (pattern_number < module->pattern_count &&
module->patterns[pattern_number].rows > 0) {
return module->patterns[pattern_number].rows;
}



return 64;
}

static bool move_pattern_display_position(const HxModule *module,
PatternDisplayPosition *position, int direction)
{
uint16_t row_count;
if (module == NULL || position == NULL || module->song_length == 0 ||
position->order_position >= module->song_length) {
return false;
}

row_count = pattern_display_row_count(module, position->pattern_number);
if (direction > 0) {
if ((uint32_t)position->row + 1u < row_count) {
++position->row;
return true;
}
if ((uint32_t)position->order_position + 1u >= module->song_length)
return false;
++position->order_position;
position->pattern_number = module->orders[position->order_position];
position->row = 0;
return true;
}

if (direction < 0) {
if (position->row > 0) {
--position->row;
return true;
}
if (position->order_position == 0)
return false;
--position->order_position;
position->pattern_number = module->orders[position->order_position];
position->row = pattern_display_row_count(module,
position->pattern_number) - 1u;
return true;
}

return true;
}

static bool first_visible_pattern_position(const HxModule *module,
const HxPlaybackSnapshot *snapshot, int visible_rows,
PatternDisplayPosition *first_position)
{
PatternDisplayPosition cursor;
uint16_t row_count;
int available_rows = 1;
int i;
if (module == NULL || snapshot == NULL || first_position == NULL ||
module->song_length == 0 || snapshot->order >= module->song_length ||
visible_rows <= 0) {
return false;
}

first_position->order_position = snapshot->order;
first_position->pattern_number = snapshot->pattern;
first_position->row = snapshot->row;
row_count = pattern_display_row_count(module,
first_position->pattern_number);
if (first_position->row >= row_count)
return false;



for (i = 0; i < visible_rows / 2; ++i) {
cursor = *first_position;
if (!move_pattern_display_position(module, &cursor, -1))
break;
*first_position = cursor;
}

cursor = *first_position;
while (available_rows < visible_rows) {
if (!move_pattern_display_position(module, &cursor, 1))
break;
++available_rows;
}




while (available_rows < visible_rows) {
cursor = *first_position;
if (!move_pattern_display_position(module, &cursor, -1))
break;
*first_position = cursor;
++available_rows;
}
return true;
}

static void draw_pattern_groups(const HxModule *module,
const HxPlaybackSnapshot *snapshot)
{
const ChannelLayout *layout = &app.layout;
static const HxNote empty_note = { 0, 0, 0, 0, 0 };
PatternDisplayPosition first_position = { 0, 0, 0 };
bool have_first_position;
int group;
PatternFieldPositions field_positions;
if (module == NULL) {
int x = layout->pattern_x + scale_px(20);
int y = layout->pattern_y + scale_px(30);
draw_frame(layout->pattern_x, layout->pattern_y,
layout->pattern_width, layout->pattern_height, COLOR_BORDER);
draw_text(x, y, 1, "NO XM MODULE LOADED", COLOR_DIM);
draw_text(x, y + scale_px(20), 1,
"CTRL+O TO OPEN - OR DRAG AND DROP AN .XM FILE", COLOR_TEXT);
return;
}
calculate_pattern_field_positions(layout->pattern_scale, layout->density,
&field_positions);
have_first_position = first_visible_pattern_position(module, snapshot,
layout->visible_rows, &first_position);

for (group = 0; group < layout->groups; ++group) {
int group_y = layout->pattern_y + group * layout->group_height;
int group_bottom = group == layout->groups - 1 ?
layout->pattern_y + layout->pattern_height : group_y + layout->group_height;
int scope_y = group_y + layout->header_height;
int rows_y = scope_y + layout->scope_height + scale_px(3);
int first_channel = group * layout->channels_per_group;
int last_channel = first_channel + layout->channels_per_group;
int channel_row_x = layout->pattern_x + layout->row_number_width;
int channel_row_width;
int visible_index;
int row_index;
PatternDisplayPosition row_position = first_position;
bool have_row_position = have_first_position;
if (last_channel > module->channel_count)
last_channel = module->channel_count;
channel_row_width = (last_channel - first_channel) * layout->channel_width;
draw_frame(layout->pattern_x, group_y, layout->pattern_width,
group_bottom - group_y, COLOR_BORDER);
blend_rect(layout->pattern_x, group_y, layout->row_number_width,
group_bottom - group_y, COLOR_PANEL, 184);

for (visible_index = 0; first_channel + visible_index < last_channel;
++visible_index) {
int channel_number = first_channel + visible_index;
int cell_x = layout->pattern_x + layout->row_number_width +
visible_index * layout->channel_width;
RECT scope_rect;
char header[32];
uint32_t header_color = COLOR_TEXT;
if ((unsigned)channel_number == app.focused_channel)
blend_rect(cell_x, group_y, layout->channel_width,
layout->header_height, 0x00213950, 200);
if (snapshot->channels[channel_number].muted) header_color = COLOR_MUTED;
if (snapshot->channels[channel_number].soloed) header_color = COLOR_SOLO;
(void)snprintf(header, sizeof(header), "CH%02d%s%s",
channel_number + 1,
snapshot->channels[channel_number].muted ? " M" : "",
snapshot->channels[channel_number].soloed ? " S" : "");
draw_pattern_text_clipped(cell_x + scale_px(3),
group_y + (layout->header_height - layout->pattern_font_height) / 2,
layout->pattern_scale, header, header_color,
cell_x + layout->channel_width - 2);
scope_rect.left = cell_x + 2;
scope_rect.right = cell_x + layout->channel_width - 2;
scope_rect.top = scope_y + 1;
scope_rect.bottom = scope_y + layout->scope_height - 1;
draw_scope(&scope_rect, &snapshot->channels[channel_number]);
}

for (row_index = 0; row_index < layout->visible_rows; ++row_index) {
const HxPattern *pattern;
uint16_t pattern_row;
bool current_row;
int y = rows_y + row_index * layout->row_height;
char row_text[8];
if (y + layout->row_height > group_bottom)
break;
if (!have_row_position)
break;
pattern_row = row_position.row;
pattern = row_position.pattern_number < module->pattern_count ?
&module->patterns[row_position.pattern_number] : NULL;
current_row = row_position.order_position == snapshot->order &&
row_position.pattern_number == snapshot->pattern &&
pattern_row == snapshot->row;



if (pattern_row == 0 && channel_row_width > 0) {
blend_rect(channel_row_x, y, channel_row_width,
layout->row_height, COLOR_PATTERN_START, 208);
}
if (current_row) {
blend_rect(layout->pattern_x, y, layout->pattern_width,
layout->row_height, COLOR_CURRENT, 208);
draw_hline(layout->pattern_x, y, layout->pattern_width, COLOR_CURRENT_EDGE);
} else if (pattern_row != 0 && (pattern_row & 3) == 0) {
blend_rect(layout->pattern_x, y, layout->pattern_width,
layout->row_height, 0x000A111B, 152);
}
(void)snprintf(row_text, sizeof(row_text), "%02X", pattern_row & 255);
draw_pattern_text_clipped(layout->pattern_x + scale_px(4),
y + (layout->row_height - layout->pattern_font_height) / 2,
layout->pattern_scale, row_text,
current_row ? COLOR_ACCENT : COLOR_DIM,
layout->pattern_x + layout->row_number_width - 2);
for (visible_index = 0; first_channel + visible_index < last_channel;
++visible_index) {
int channel_number = first_channel + visible_index;
int cell_x = layout->pattern_x + layout->row_number_width +
visible_index * layout->channel_width;
const HxNote *note = pattern == NULL ? &empty_note :
&pattern->cells[(size_t)pattern_row * module->channel_count +
channel_number];
uint32_t color = note->note == 0 && note->instrument == 0 &&
note->volume == 0 && note->effect == 0 && note->parameter == 0 ?
COLOR_DIM : COLOR_TEXT;
if (snapshot->channels[channel_number].muted)
color = COLOR_MUTED;
else if (snapshot->channels[channel_number].soloed)
color = COLOR_SOLO;
else if (current_row && note->note != 0 &&
note->note == snapshot->channels[channel_number].note)
color = COLOR_ACTIVE;
draw_pattern_cell(cell_x + scale_px(3),
y + (layout->row_height - layout->pattern_font_height) / 2,
layout->pattern_scale, layout->density, &field_positions,
note, color,
cell_x + layout->channel_width - 2);
}
have_row_position = move_pattern_display_position(module,
&row_position, 1);
}
draw_hline(layout->pattern_x, rows_y - 1, layout->pattern_width, COLOR_BORDER);
for (visible_index = 0; first_channel + visible_index < last_channel;
++visible_index) {
int cell_x = layout->pattern_x + layout->row_number_width +
visible_index * layout->channel_width;
draw_vline(cell_x, group_y, group_bottom - group_y, COLOR_BORDER);
}
draw_frame(layout->pattern_x, group_y, layout->pattern_width,
group_bottom - group_y, COLOR_BORDER);
}
}

static bool instrument_active(const HxPlaybackSnapshot *snapshot, unsigned instrument)
{
unsigned i;
for (i = 0; i < snapshot->channel_count; ++i) {
if (snapshot->channels[i].active && snapshot->channels[i].instrument == instrument)
return true;
}
return false;
}

static void reset_sample_trigger_tracking(void)
{
memset(app.last_trigger_serial, 0, sizeof(app.last_trigger_serial));
memset(app.sample_blink_until, 0, sizeof(app.sample_blink_until));
memset(app.sample_active_last_frame, 0,
sizeof(app.sample_active_last_frame));
app.sample_trigger_tracking_initialized = false;
}

static void update_sample_trigger_blinks(const HxPlaybackSnapshot *snapshot,
ULONGLONG now)
{
bool active_now[HX_MAX_INSTRUMENTS + 1] = { false };
unsigned channel_number;
unsigned instrument;
for (channel_number = 0; channel_number < snapshot->channel_count;
++channel_number) {
const HxChannelSnapshot *channel_snapshot =
&snapshot->channels[channel_number];
instrument = channel_snapshot->instrument;
if (channel_snapshot->active && instrument > 0 &&
instrument <= HX_MAX_INSTRUMENTS)
active_now[instrument] = true;
}
if (!app.sample_trigger_tracking_initialized) {
for (channel_number = 0; channel_number < snapshot->channel_count;
++channel_number) {
app.last_trigger_serial[channel_number] =
snapshot->channels[channel_number].trigger_serial;
}
memcpy(app.sample_active_last_frame, active_now,
sizeof(app.sample_active_last_frame));
app.sample_trigger_tracking_initialized = true;
return;
}
for (channel_number = 0; channel_number < snapshot->channel_count;
++channel_number) {
const HxChannelSnapshot *channel_snapshot =
&snapshot->channels[channel_number];
if (channel_snapshot->trigger_serial ==
app.last_trigger_serial[channel_number])
continue;
app.last_trigger_serial[channel_number] = channel_snapshot->trigger_serial;
instrument = channel_snapshot->instrument;
if (instrument > 0 && instrument <= HX_MAX_INSTRUMENTS &&
active_now[instrument] &&
(app.sample_active_last_frame[instrument] ||
app.sample_blink_until[instrument] > now)) {
app.sample_blink_until[instrument] =
now + SAMPLE_RETRIGGER_BLINK_MS;
}
}
memcpy(app.sample_active_last_frame, active_now,
sizeof(app.sample_active_last_frame));
}

static void panel_line(int logical_line, int *visible_y, int content_top,
int content_bottom, const char *text, uint32_t color, uint32_t background,
int scale)
{
int line_height = FONT_HEIGHT * scale + scale_px(3);
if (logical_line < app.panel_scroll)
return;
if (*visible_y + line_height > content_bottom)
return;
fill_rect(app.layout.panel_x + 3, *visible_y,
app.layout.panel_width - scale_px(14), line_height, background);
draw_text_clipped(app.layout.panel_x + scale_px(7),
*visible_y + (line_height - FONT_HEIGHT * scale) / 2,
scale, text, color,
app.layout.panel_x + app.layout.panel_width - scale_px(14));
*visible_y += line_height;
(void)content_top;
}

static void draw_instrument_panel(const HxModule *module,
const HxPlaybackSnapshot *snapshot, ULONGLONG now)
{
int x = app.layout.panel_x;
int width = app.layout.panel_width;
int header_height = scale_px(20);
int content_top = header_height + scale_px(5);
int content_bottom = app.back.height - scale_px(6);
int y = content_top;
int logical_line = 0;
int text_scale = app.dpi >= 168 ? 2 : 1;
int line_height = FONT_HEIGHT * text_scale + scale_px(3);
unsigned i;
SetRectEmpty(&app.panel_scrollbar_track);
SetRectEmpty(&app.panel_scrollbar_thumb);
app.panel_max_scroll = 0;
update_sample_trigger_blinks(snapshot, now);
fill_rect(x, 0, width, app.back.height, COLOR_PANEL);
draw_vline(x, 0, app.back.height, COLOR_BORDER);
fill_rect(x + 1, 0, width - 1, header_height, COLOR_PANEL_ALT);
draw_text(x + scale_px(7), scale_px(6), 1,
"SAMPLE LIST", COLOR_ACTIVE);
draw_hline(x, header_height - 1, width, COLOR_BORDER);
if (module == NULL) {
draw_text(x + scale_px(8), content_top + scale_px(8), 1,
"NO MODULE", COLOR_DIM);
app.panel_total_lines = 0;
app.panel_scroll = 0;
return;
}
for (i = 0; i < module->instrument_count; ++i) {
const HxInstrument *instrument = &module->instruments[i];
bool active_instrument = instrument_active(snapshot, i + 1);
bool show_highlight = active_instrument &&
now >= app.sample_blink_until[i + 1];
const char *display_name = instrument->name;
char line[256];
if (display_name[0] == '\0' && instrument->sample_count > 0)
display_name = instrument->samples[0].name;
if (display_name[0] == '\0')
display_name = " ";
(void)snprintf(line, sizeof(line), "[%02X] %s", i + 1, display_name);
panel_line(logical_line++, &y, content_top, content_bottom, line,
show_highlight ? COLOR_ACTIVE : COLOR_TEXT,
show_highlight ? 0x001A2A3A : COLOR_PANEL, text_scale);
}
app.panel_total_lines = logical_line;
{
int visible_lines = (content_bottom - content_top) / line_height;
int max_scroll = logical_line > visible_lines ? logical_line - visible_lines : 0;
int scrollbar_x = x + width - scale_px(9);
int scrollbar_height = content_bottom - content_top;
int thumb_height;
int thumb_y;
app.panel_scroll = clamp_i(app.panel_scroll, 0, max_scroll);
app.panel_max_scroll = max_scroll;
app.panel_scrollbar_track.left = scrollbar_x;
app.panel_scrollbar_track.top = content_top;
app.panel_scrollbar_track.right = scrollbar_x + scale_px(6);
app.panel_scrollbar_track.bottom = content_top + scrollbar_height;
fill_rect(app.panel_scrollbar_track.left, app.panel_scrollbar_track.top,
app.panel_scrollbar_track.right - app.panel_scrollbar_track.left,
app.panel_scrollbar_track.bottom - app.panel_scrollbar_track.top,
HX_COLOR_BACKGROUND);
if (logical_line > 0) {
thumb_height = clamp_i(scrollbar_height * visible_lines / logical_line,
scale_px(16), scrollbar_height);
thumb_y = content_top + (max_scroll == 0 ? 0 :
app.panel_scroll * (scrollbar_height - thumb_height) / max_scroll);
app.panel_scrollbar_thumb.left = scrollbar_x;
app.panel_scrollbar_thumb.top = thumb_y;
app.panel_scrollbar_thumb.right = scrollbar_x + scale_px(6);
app.panel_scrollbar_thumb.bottom = thumb_y + thumb_height;
fill_rect(app.panel_scrollbar_thumb.left,
app.panel_scrollbar_thumb.top,
app.panel_scrollbar_thumb.right - app.panel_scrollbar_thumb.left,
app.panel_scrollbar_thumb.bottom - app.panel_scrollbar_thumb.top,
COLOR_SAMPLE_SCROLL);
}
}
}

static void draw_export_button(bool enabled)
{
static const char label[] = "MP4 Export";
RECT *button = &app.export_button;
int label_width = text_pixel_width(label, 1);
int width = label_width + scale_px(12);
int height = scale_px(16);
button->right = app.quit_button.left - scale_px(4);
button->left = button->right - width;
button->top = app.quit_button.top;
button->bottom = button->top + height;
fill_rect(button->left, button->top, width, height, COLOR_PANEL_ALT);
draw_frame(button->left, button->top, width, height,
enabled ? COLOR_ACTIVE : COLOR_BORDER);
draw_text(button->left + (width - label_width) / 2,
button->top + (height - FONT_HEIGHT) / 2, 1, label,
enabled ? COLOR_TEXT : COLOR_DIM);
}

static void draw_export_progress(int progress, ULONGLONG now)
{
char label[32];
int width = clamp_i(scale_px(720), 0, app.back.width * 3 / 4);
int height = clamp_i(scale_px(56), 0, app.back.height / 5);
int left = (app.back.width - width) / 2;
int top = (app.back.height - height) / 2;
int text_scale;
int text_x;
if (width <= 2 || height < FONT_HEIGHT + 4)
return;
text_scale = clamp_i(scale_px(2), 1, height / (FONT_HEIGHT + 4));

fill_rect(left, top, width, height, HX_COLOR_BACKGROUND);
if (progress == HX_EXPORT_PREPARING) {
int segment = (width - 2) / 4;
int position = (int)((now % 2000u) * (unsigned)(width + segment) / 2000u) - segment;
int start = clamp_i(position, 0, width - 2);
int end = clamp_i(position + segment, 0, width - 2);
fill_rect(left + 1 + start, top + 1, end - start, height - 2, COLOR_CURRENT);
(void)snprintf(label, sizeof(label), "Preparing MP4");
} else if (progress == HX_EXPORT_FINALIZING) {
fill_rect(left + 1, top + 1, width - 2, height - 2, COLOR_CURRENT);
(void)snprintf(label, sizeof(label), "Finishing MP4");
} else {
fill_rect(left + 1, top + 1, (width - 2) * progress / 100, height - 2, COLOR_CURRENT);
(void)snprintf(label, sizeof(label), "Exporting MP4 %d%%", progress);
}
draw_frame(left, top, width, height, COLOR_ACTIVE);
text_x = left + clamp_i((width - text_pixel_width(label, text_scale)) / 2, 1, width);
draw_text_clipped(text_x, top + (height - FONT_HEIGHT * text_scale) / 2,
text_scale, label, COLOR_TEXT, left + width - 1);
}

static void render_player_display(const HxModule *module,
const HxPlaybackSnapshot *snapshot, ULONGLONG now, bool export_enabled)
{
fill_rect(0, 0, app.back.width, app.back.height, HX_COLOR_BACKGROUND);
app.layout = calculate_layout(app.back.width, app.back.height,
module == NULL ? 0u : module->channel_count);
draw_top(module, snapshot, app.layout.panel_x);
draw_top_visualizers(module, snapshot, app.layout.panel_x, now);
draw_pattern_groups(module, snapshot);
draw_instrument_panel(module, snapshot, now);
draw_logo();
draw_quit_button();
draw_export_button(export_enabled);
}

static void render_frame(void)
{
HxPlaybackSnapshot snapshot;
const HxModule *module = hx_player_module();
ULONGLONG now = GetTickCount64();
int progress = hx_player_export_progress();
hx_player_get_snapshot(&snapshot);
render_player_display(module, &snapshot, now, module != NULL && progress == HX_EXPORT_INACTIVE);
if (progress != HX_EXPORT_INACTIVE)
draw_export_progress(progress, now);
}

static void update_window_title(void)
{
const HxModule *module = hx_player_module();
wchar_t title[512];
if (module == NULL) {
SetWindowTextW(app.window, APP_TITLE);
return;
}
(void)swprintf(title, sizeof(title) / sizeof(title[0]),
L"HyperXMPlayer - %ls", module->file_name);
title[(sizeof(title) / sizeof(title[0])) - 1] = L'\0';
SetWindowTextW(app.window, title);
}

static bool load_xm_file(const wchar_t *path)
{
wchar_t error[512];
if (!hx_player_load(path, error, sizeof(error) / sizeof(error[0]))) {
wchar_t message[1024];
(void)swprintf(message, sizeof(message) / sizeof(message[0]),
L"Could not load:\n%ls\n\n%ls", path, error);
message[(sizeof(message) / sizeof(message[0])) - 1] = L'\0';
MessageBoxW(app.window, message, L"HyperXMPlayer - XM load error",
MB_OK | MB_ICONERROR);
return false;
}
app.panel_scroll = 0;
app.focused_channel = 0;
reset_sample_trigger_tracking();
hx_visualizers_reset();
update_window_title();
InvalidateRect(app.window, NULL, FALSE);
return true;
}

static void open_xm_dialog(void)
{
OPENFILENAMEW dialog;
wchar_t path[MAX_PATH] = L"";
static const wchar_t filter[] =
L"FastTracker II modules (*.xm)\0*.xm\0All files (*.*)\0*.*\0\0";
memset(&dialog, 0, sizeof(dialog));
dialog.lStructSize = sizeof(dialog);
dialog.hwndOwner = app.window;
dialog.lpstrFilter = filter;
dialog.lpstrFile = path;
dialog.nMaxFile = MAX_PATH;
dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST |
OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
dialog.lpstrDefExt = L"xm";
if (GetOpenFileNameW(&dialog))
(void)load_xm_file(path);
}

static void open_export_dialog(void)
{
static const wchar_t filter[] = L"MP4 video (*.mp4)\0*.mp4\0\0";
static const wchar_t extension[] = L".mp4";
const HxModule *module = hx_player_module();
OPENFILENAMEW dialog = {0};
wchar_t path[MAX_PATH];
wchar_t error[512];
wchar_t *suffix;
size_t length;
if (module == NULL || hx_player_export_busy())
return;
wcsncpy(path, module->file_name, MAX_PATH - 1);
path[MAX_PATH - 1] = L'\0';
suffix = wcsrchr(path, L'.');
length = suffix != NULL ? (size_t)(suffix - path) : wcslen(path);
if (length > MAX_PATH - 5)
length = MAX_PATH - 5;
memcpy(path + length, extension, sizeof(extension));

dialog.lStructSize = sizeof(dialog);
dialog.hwndOwner = app.window;
dialog.lpstrFilter = filter;
dialog.lpstrFile = path;
dialog.nMaxFile = MAX_PATH;
dialog.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR |
OFN_HIDEREADONLY;
dialog.lpstrDefExt = L"mp4";
if (!GetSaveFileNameW(&dialog))
return;
suffix = wcsrchr(path + dialog.nFileOffset, L'.');
if (suffix == NULL || _wcsicmp(suffix, extension) != 0) {
length = wcslen(path);
if (length > MAX_PATH - 5) {
MessageBoxW(app.window, L"The file name is too long to add the .mp4 extension.",
L"MP4 Export", MB_OK | MB_ICONERROR);
return;
}
memcpy(path + length, extension, sizeof(extension));
if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES &&
MessageBoxW(app.window, L"The .mp4 file already exists. Replace it?",
L"MP4 Export", MB_YESNO | MB_ICONQUESTION) != IDYES)
return;
}
if (!hx_player_export(path, error, sizeof(error) / sizeof(error[0])))
MessageBoxW(app.window, error, L"MP4 Export", MB_OK | MB_ICONERROR);
InvalidateRect(app.window, NULL, FALSE);
}

static bool get_monitor_details(HMONITOR monitor_handle, MONITORINFO *monitor)
{
if (monitor == NULL)
return false;
memset(monitor, 0, sizeof(*monitor));
monitor->cbSize = sizeof(*monitor);
return monitor_handle != NULL && GetMonitorInfoW(monitor_handle, monitor) != 0;
}

static HMONITOR get_startup_monitor(void)
{
POINT point = { 0, 0 };
if (!GetCursorPos(&point)) {
point.x = 0;
point.y = 0;
}
return MonitorFromPoint(point, MONITOR_DEFAULTTOPRIMARY);
}

static bool monitor_uses_framed_window(const MONITORINFO *monitor)
{
int width;
int height;
if (monitor == NULL)
return false;
width = monitor->rcMonitor.right - monitor->rcMonitor.left;
height = monitor->rcMonitor.bottom - monitor->rcMonitor.top;
return width >= HX_BORDERLESS_WIDTH && height >= HX_BORDERLESS_HEIGHT &&
(width > HX_BORDERLESS_WIDTH || height > HX_BORDERLESS_HEIGHT);
}

static bool get_window_outer_size(bool framed, UINT window_dpi,
int *outer_width, int *outer_height)
{
RECT rectangle = { 0, 0, HX_BORDERLESS_WIDTH, HX_BORDERLESS_HEIGHT };
if (outer_width == NULL || outer_height == NULL)
return false;
if (!framed) {
*outer_width = HX_BORDERLESS_WIDTH;
*outer_height = HX_BORDERLESS_HEIGHT;
return true;
}
if (window_dpi == 0)
window_dpi = 96;
if (!AdjustWindowRectExForDpi(&rectangle, HX_WINDOWED_STYLE, FALSE,
WS_EX_APPWINDOW, window_dpi))
return false;
*outer_width = rectangle.right - rectangle.left;
*outer_height = rectangle.bottom - rectangle.top;
return *outer_width > 0 && *outer_height > 0;
}

static void apply_window_mode(HWND window, HMONITOR monitor_handle,
bool framed, UINT window_dpi, const POINT *requested_position)
{
MONITORINFO monitor;
RECT client;
RECT placement;
LONG_PTR old_style;
LONG_PTR new_style;
DWORD base_style = framed ? HX_WINDOWED_STYLE : HX_BORDERLESS_STYLE;
int outer_width;
int outer_height;
int client_width;
int client_height;
int x;
int y;
UINT position_flags;
if (window == NULL || !get_monitor_details(monitor_handle, &monitor) ||
!get_window_outer_size(framed, window_dpi, &outer_width, &outer_height))
return;

placement = framed ? monitor.rcWork : monitor.rcMonitor;
if (requested_position != NULL) {
x = requested_position->x;
y = requested_position->y;
} else {
x = placement.left + ((placement.right - placement.left) - outer_width) / 2;
y = placement.top + ((placement.bottom - placement.top) - outer_height) / 2;
if (!framed && placement.right - placement.left < outer_width)
x = placement.left;
if (!framed && placement.bottom - placement.top < outer_height)
y = placement.top;
}

app.framed_window = framed;
app.fullscreen = !framed;


app.dpi = framed ? 96u : window_dpi;
if (app.dpi == 0)
app.dpi = 96;

old_style = GetWindowLongPtrW(window, GWL_STYLE);
new_style = (LONG_PTR)base_style | (old_style & WS_VISIBLE);
SetWindowLongPtrW(window, GWL_STYLE, new_style);
SetWindowLongPtrW(window, GWL_EXSTYLE, (LONG_PTR)WS_EX_APPWINDOW);
position_flags = SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE |
SWP_FRAMECHANGED;
SetWindowPos(window, NULL, x, y, outer_width, outer_height, position_flags);



if (framed && GetClientRect(window, &client)) {
client_width = client.right - client.left;
client_height = client.bottom - client.top;
if (client_width != HX_BORDERLESS_WIDTH ||
client_height != HX_BORDERLESS_HEIGHT) {
outer_width += HX_BORDERLESS_WIDTH - client_width;
outer_height += HX_BORDERLESS_HEIGHT - client_height;
if (requested_position == NULL) {
x = placement.left +
((placement.right - placement.left) - outer_width) / 2;
y = placement.top +
((placement.bottom - placement.top) - outer_height) / 2;
}
SetWindowPos(window, NULL, x, y, outer_width, outer_height,
position_flags);
}
}
InvalidateRect(window, NULL, FALSE);
}

static void apply_resolution_based_window_mode(HWND window,
HMONITOR monitor_handle)
{
MONITORINFO monitor;
UINT window_dpi;
if (!get_monitor_details(monitor_handle, &monitor))
return;
window_dpi = GetDpiForWindow(window);
if (window_dpi == 0)
window_dpi = 96;
apply_window_mode(window, monitor_handle,
monitor_uses_framed_window(&monitor), window_dpi, NULL);
}

static void enforce_borderless_1080p(void)
{
HMONITOR monitor_handle = MonitorFromWindow(app.window,
MONITOR_DEFAULTTOPRIMARY);
UINT window_dpi = GetDpiForWindow(app.window);
if (window_dpi == 0)
window_dpi = 96;
apply_window_mode(app.window, monitor_handle, false, window_dpi, NULL);
}

static int channel_at_point(int x, int y, bool require_header)
{
const HxModule *module = hx_player_module();
int group;
int group_y;
int relative_x;
int in_group;
int channel;
if (module == NULL || x < app.layout.pattern_x + app.layout.row_number_width ||
x >= app.layout.pattern_x + app.layout.pattern_width ||
y < app.layout.pattern_y || y >= app.layout.pattern_y + app.layout.pattern_height)
return -1;
group = (y - app.layout.pattern_y) / app.layout.group_height;
if (group >= app.layout.groups)
group = app.layout.groups - 1;
group_y = app.layout.pattern_y + group * app.layout.group_height;
if (require_header && y >= group_y + app.layout.header_height)
return -1;
relative_x = x - app.layout.pattern_x - app.layout.row_number_width;
in_group = relative_x / app.layout.channel_width;
if (in_group < 0 || in_group >= app.layout.channels_per_group)
return -1;
channel = group * app.layout.channels_per_group + in_group;
return channel < module->channel_count ? channel : -1;
}

static void set_order_from_mouse(int x)
{
const HxModule *module = hx_player_module();
int width = app.order_slider.right - app.order_slider.left;
int order;
if (module == NULL || width <= 1)
return;
order = (x - app.order_slider.left) * (module->song_length - 1) /
(width - 1);
hx_player_seek_order(clamp_i(order, 0, module->song_length - 1));
}

static void set_volume_from_mouse(int x)
{
int width = app.volume_slider.right - app.volume_slider.left;
int volume;
if (width <= 1)
return;
volume = (x - app.volume_slider.left) * 100 / (width - 1);
hx_player_set_master_volume((unsigned)clamp_i(volume, 0, 100));
}

static void set_volume_boost_from_mouse(int x)
{
int width = app.volume_boost_slider.right - app.volume_boost_slider.left;
int volume_boost;
if (width <= 1)
return;
volume_boost = (x - app.volume_boost_slider.left) * 200 / (width - 1);
hx_player_set_volume_boost((unsigned)clamp_i(volume_boost, 0, 200));
}

static void update_slider_drag(int x)
{
switch (app.slider_drag) {
case SLIDER_DRAG_POSITION: set_order_from_mouse(x); break;
case SLIDER_DRAG_VOLUME: set_volume_from_mouse(x); break;
case SLIDER_DRAG_VOLBOOST: set_volume_boost_from_mouse(x); break;
default: break;
}
}

static void begin_slider_drag(SliderDrag slider, int x)
{
app.slider_drag = slider;
update_slider_drag(x);
SetCapture(app.window);
if (GetCapture() != app.window)
app.slider_drag = SLIDER_DRAG_NONE;
}

static void cancel_slider_drag(void)
{
app.slider_drag = SLIDER_DRAG_NONE;
}

static void finish_slider_drag(void)
{
cancel_slider_drag();
if (GetCapture() == app.window)
ReleaseCapture();
}

static bool begin_panel_scrollbar_drag(int x, int y)
{
if (app.panel_max_scroll <= 0 ||
!point_in_rect(&app.panel_scrollbar_thumb, x, y)) {
return false;
}

app.panel_scroll_drag_offset = y - app.panel_scrollbar_thumb.top;
app.panel_scroll_dragging = true;
SetCapture(app.window);
if (GetCapture() != app.window) {
app.panel_scroll_dragging = false;
app.panel_scroll_drag_offset = 0;
return false;
}
return true;
}

static int panel_scroll_from_drag_y(int mouse_y)
{
int thumb_height;
int track_travel;
int thumb_top;
thumb_height = app.panel_scrollbar_thumb.bottom -
app.panel_scrollbar_thumb.top;
track_travel = (app.panel_scrollbar_track.bottom -
app.panel_scrollbar_track.top) - thumb_height;
if (thumb_height <= 0 || track_travel <= 0 || app.panel_max_scroll <= 0)
return clamp_i(app.panel_scroll, 0, app.panel_max_scroll);

thumb_top = clamp_i(mouse_y - app.panel_scroll_drag_offset,
app.panel_scrollbar_track.top,
app.panel_scrollbar_track.bottom - thumb_height);
return (int)(((int64_t)(thumb_top - app.panel_scrollbar_track.top) *
app.panel_max_scroll + track_travel / 2) / track_travel);
}

static void update_panel_scrollbar_drag(int mouse_y)
{
int new_scroll;
if (!app.panel_scroll_dragging)
return;

new_scroll = panel_scroll_from_drag_y(mouse_y);
new_scroll = clamp_i(new_scroll, 0, app.panel_max_scroll);
if (new_scroll != app.panel_scroll) {
app.panel_scroll = new_scroll;
InvalidateRect(app.window, NULL, FALSE);
}
}

static void cancel_panel_scrollbar_drag(void)
{
app.panel_scroll_dragging = false;
app.panel_scroll_drag_offset = 0;
}

static void finish_panel_scrollbar_drag(void)
{
cancel_panel_scrollbar_drag();
if (GetCapture() == app.window)
ReleaseCapture();
}

static bool logo_at_point(int x, int y)
{
RECT logo;
if (app.logo_pixels == NULL || app.logo_width == 0 || app.logo_height == 0)
return false;
logo.left = 8;
logo.top = 3;
logo.right = logo.left + (int)app.logo_width;
logo.bottom = logo.top + (int)app.logo_height;
return point_in_rect(&logo, x, y);
}

static void open_logo_url(void)
{
HINSTANCE result = ShellExecuteW(app.window, L"open",
L"https://www.youtube.com/hyperunknown/videos", NULL, NULL,
SW_SHOWNORMAL);
if ((INT_PTR)result <= 32) {
MessageBoxW(app.window,
L"Could not open https://www.youtube.com/hyperunknown/videos",
APP_TITLE, MB_OK | MB_ICONERROR);
}
}

static void handle_left_button(int x, int y)
{
int channel;
if (begin_panel_scrollbar_drag(x, y))
return;
if (point_in_rect(&app.quit_button, x, y)) {
DestroyWindow(app.window);
return;
}
if (point_in_rect(&app.export_button, x, y)) {
open_export_dialog();
return;
}
if (logo_at_point(x, y)) {
open_logo_url();
return;
}
if (point_in_rect(&app.order_slider, x, y)) {
begin_slider_drag(SLIDER_DRAG_POSITION, x);
return;
}
if (point_in_rect(&app.volume_slider, x, y)) {
begin_slider_drag(SLIDER_DRAG_VOLUME, x);
return;
}
if (point_in_rect(&app.volume_boost_slider, x, y)) {
begin_slider_drag(SLIDER_DRAG_VOLBOOST, x);
return;
}
channel = channel_at_point(x, y, true);
if (channel >= 0) {
app.focused_channel = (unsigned)channel;
hx_player_toggle_mute((unsigned)channel);
InvalidateRect(app.window, NULL, FALSE);
return;
}
channel = channel_at_point(x, y, false);
if (channel >= 0) {
app.focused_channel = (unsigned)channel;
InvalidateRect(app.window, NULL, FALSE);
}
}

static void handle_key_down(WPARAM key)
{
HxPlaybackSnapshot snapshot;
bool control = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
hx_player_get_snapshot(&snapshot);
if (control && (key == 'O' || key == 'o')) {
open_xm_dialog();
return;
}
switch (key) {
case VK_SPACE:
if (!snapshot.playing) hx_player_play();
else hx_player_pause_toggle();
break;
case VK_ESCAPE: hx_player_stop(); break;
case VK_HOME: hx_player_restart(); break;
case VK_LEFT: hx_player_previous_order(); break;
case VK_RIGHT: hx_player_next_order(); break;
case VK_F11: enforce_borderless_1080p(); break;
case 'M': hx_player_toggle_mute(app.focused_channel); break;
case 'S': hx_player_toggle_solo(app.focused_channel); break;
case 'R': hx_player_set_repeat_song(!snapshot.repeat_song); break;
case 'P': hx_player_set_repeat_pattern(!snapshot.repeat_pattern); break;
case 'C': hx_player_clear_mutes_and_solos(); break;
default: return;
}
InvalidateRect(app.window, NULL, FALSE);
}

static LRESULT CALLBACK window_proc(HWND window, UINT message,
WPARAM w_param, LPARAM l_param)
{
switch (message) {
case WM_CREATE:
{
wchar_t error[512];
UINT window_dpi;
app.window = window;
window_dpi = GetDpiForWindow(window);
if (window_dpi == 0) window_dpi = 96;
app.dpi = app.framed_window ? 96u : window_dpi;
DragAcceptFiles(window, TRUE);
if (!hx_player_init(window, error, sizeof(error) / sizeof(error[0]))) {
MessageBoxW(window, error, L"HyperXMPlayer - audio initialization error",
MB_OK | MB_ICONERROR);
return -1;
}
app.player_started = true;
(void)SetTimer(window, 1, 33, NULL);
return 0;
}
case WM_GETMINMAXINFO:
{
MINMAXINFO *info = (MINMAXINFO *)l_param;
UINT window_dpi = GetDpiForWindow(window);
int outer_width = HX_BORDERLESS_WIDTH;
int outer_height = HX_BORDERLESS_HEIGHT;
if (window_dpi == 0) window_dpi = 96;
(void)get_window_outer_size(app.framed_window, window_dpi,
&outer_width, &outer_height);
info->ptMinTrackSize.x = outer_width;
info->ptMinTrackSize.y = outer_height;
if (!app.framed_window) {
info->ptMaxTrackSize.x = outer_width;
info->ptMaxTrackSize.y = outer_height;
}
return 0;
}
case WM_DPICHANGED:
{
RECT *suggested = (RECT *)l_param;
POINT position = { suggested->left, suggested->top };
HMONITOR monitor_handle = MonitorFromRect(suggested,
MONITOR_DEFAULTTONEAREST);
apply_window_mode(window, monitor_handle, app.framed_window,
HIWORD(w_param), &position);
return 0;
}
case WM_DISPLAYCHANGE:
apply_resolution_based_window_mode(window,
MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY));
return 0;
case WM_SIZE:
InvalidateRect(window, NULL, FALSE);
return 0;
case WM_ERASEBKGND:
return 1;
case WM_PAINT:
{
PAINTSTRUCT paint;
RECT client;
HDC dc = BeginPaint(window, &paint);
GetClientRect(window, &client);
if (resize_back_buffer(window, HX_BORDERLESS_WIDTH,
HX_BORDERLESS_HEIGHT)) {
render_frame();
BitBlt(dc, 0, 0, app.back.width, app.back.height,
app.back.dc, 0, 0, SRCCOPY);
if (client.right > app.back.width) {
PatBlt(dc, app.back.width, 0,
client.right - app.back.width, client.bottom, BLACKNESS);
}
if (client.bottom > app.back.height) {
PatBlt(dc, 0, app.back.height,
client.right, client.bottom - app.back.height, BLACKNESS);
}
} else {
PatBlt(dc, 0, 0, client.right, client.bottom, BLACKNESS);
}
EndPaint(window, &paint);
return 0;
}
case WM_LBUTTONDOWN:
SetFocus(window);
handle_left_button(GET_X_LPARAM(l_param), GET_Y_LPARAM(l_param));
return 0;
case WM_LBUTTONUP:
if (app.panel_scroll_dragging) {
update_panel_scrollbar_drag(GET_Y_LPARAM(l_param));
finish_panel_scrollbar_drag();
return 0;
}
if (app.slider_drag != SLIDER_DRAG_NONE) {
update_slider_drag(GET_X_LPARAM(l_param));
finish_slider_drag();
return 0;
}
return DefWindowProcW(window, message, w_param, l_param);
case WM_RBUTTONDOWN:
{
int channel = channel_at_point(GET_X_LPARAM(l_param), GET_Y_LPARAM(l_param), true);
if (channel >= 0) {
app.focused_channel = (unsigned)channel;
hx_player_toggle_solo((unsigned)channel);
InvalidateRect(window, NULL, FALSE);
}
return 0;
}
case WM_MOUSEMOVE:
if (app.panel_scroll_dragging) {
update_panel_scrollbar_drag(GET_Y_LPARAM(l_param));
return 0;
}
if (app.slider_drag != SLIDER_DRAG_NONE) {
update_slider_drag(GET_X_LPARAM(l_param));
return 0;
}
return 0;
case WM_CANCELMODE:
if (app.panel_scroll_dragging) {
finish_panel_scrollbar_drag();
return 0;
}
if (app.slider_drag != SLIDER_DRAG_NONE) {
finish_slider_drag();
return 0;
}
return DefWindowProcW(window, message, w_param, l_param);
case WM_CAPTURECHANGED:
if (app.panel_scroll_dragging) {
cancel_panel_scrollbar_drag();
return 0;
}
if (app.slider_drag != SLIDER_DRAG_NONE) {
cancel_slider_drag();
return 0;
}
return DefWindowProcW(window, message, w_param, l_param);
case WM_MOUSEWHEEL:
{
POINT point;
int delta = GET_WHEEL_DELTA_WPARAM(w_param) / WHEEL_DELTA;
point.x = GET_X_LPARAM(l_param);
point.y = GET_Y_LPARAM(l_param);
ScreenToClient(window, &point);
if (point.x >= app.layout.panel_x) {
app.panel_scroll -= delta * 3;
if (app.panel_scroll < 0) app.panel_scroll = 0;
InvalidateRect(window, NULL, FALSE);
}
return 0;
}
case WM_KEYDOWN:
handle_key_down(w_param);
return 0;
case WM_DROPFILES:
{
HDROP drop = (HDROP)w_param;
wchar_t path[MAX_PATH];
if (DragQueryFileW(drop, 0, path, MAX_PATH) != 0)
(void)load_xm_file(path);
DragFinish(drop);
return 0;
}
case WM_EXPORT_FINISHED:
hx_player_export_finish();
InvalidateRect(window, NULL, FALSE);
return 0;
case WM_TIMER:
case WM_AUDIO_UPDATE:
InvalidateRect(window, NULL, FALSE);
return 0;
case WM_CLOSE:
DestroyWindow(window);
return 0;
case WM_DESTROY:
if (app.panel_scroll_dragging)
finish_panel_scrollbar_drag();
KillTimer(window, 1);
DragAcceptFiles(window, FALSE);
if (app.player_started) {
hx_player_shutdown();
app.player_started = false;
}
destroy_back_buffer();
destroy_tracker_fonts();
destroy_logo();
PostQuitMessage(0);
return 0;
default:
return DefWindowProcW(window, message, w_param, l_param);
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous_instance,
PWSTR command_line, int show_command)
{
WNDCLASSEXW window_class;
HWND window;
HMONITOR startup_monitor;
MONITORINFO startup_monitor_info;
MSG message;
DWORD initial_style;
int initial_x = 0;
int initial_y = 0;
int argc = 0;
wchar_t **argv;
(void)previous_instance;
(void)command_line;
(void)show_command;
memset(&app, 0, sizeof(app));
app.dpi = 96;
(void)SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
startup_monitor = get_startup_monitor();
if (get_monitor_details(startup_monitor, &startup_monitor_info)) {
app.framed_window = monitor_uses_framed_window(&startup_monitor_info);
initial_x = startup_monitor_info.rcMonitor.left;
initial_y = startup_monitor_info.rcMonitor.top;
} else {
app.framed_window = false;
}
app.fullscreen = !app.framed_window;
initial_style = app.framed_window ? HX_WINDOWED_STYLE : HX_BORDERLESS_STYLE;
if (!load_tracker_font()) {
MessageBoxW(NULL, L"The embedded FT2 tracker font could not be loaded.",
APP_TITLE, MB_OK | MB_ICONERROR);
return 1;
}
if (!load_logo(instance)) {
destroy_tracker_fonts();
MessageBoxW(NULL, L"The embedded HyperXMPlayer logo could not be loaded.",
APP_TITLE, MB_OK | MB_ICONERROR);
return 1;
}
argv = CommandLineToArgvW(GetCommandLineW(), &argc);
if (argv != NULL && argc > 1) {
wcsncpy(app.pending_path, argv[1], MAX_PATH - 1);
app.pending_path[MAX_PATH - 1] = L'\0';
}
if (argv != NULL)
LocalFree(argv);

memset(&window_class, 0, sizeof(window_class));
window_class.cbSize = sizeof(window_class);
window_class.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
window_class.lpfnWndProc = window_proc;
window_class.hInstance = instance;
window_class.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_APP_ICON));
window_class.hIconSm = LoadIconW(instance, MAKEINTRESOURCEW(IDI_APP_ICON));
window_class.hCursor = LoadCursorW(NULL, IDC_ARROW);
window_class.lpszClassName = APP_CLASS_NAME;
if (RegisterClassExW(&window_class) == 0) {
destroy_tracker_fonts();
destroy_logo();
MessageBoxW(NULL, L"Could not register the main window class.",
APP_TITLE, MB_OK | MB_ICONERROR);
return 1;
}
window = CreateWindowExW(WS_EX_APPWINDOW, APP_CLASS_NAME, APP_TITLE,
initial_style, initial_x, initial_y,
HX_BORDERLESS_WIDTH, HX_BORDERLESS_HEIGHT,
NULL, NULL, instance, NULL);
if (window == NULL) {
destroy_tracker_fonts();
destroy_logo();
MessageBoxW(NULL, L"Could not create the main application window.",
APP_TITLE, MB_OK | MB_ICONERROR);
return 1;
}
apply_resolution_based_window_mode(window, startup_monitor);
ShowWindow(window, SW_SHOW);
UpdateWindow(window);
if (app.pending_path[0] != L'\0')
(void)load_xm_file(app.pending_path);
while (GetMessageW(&message, NULL, 0, 0) > 0) {
TranslateMessage(&message);
DispatchMessageW(&message);
}
return (int)message.wParam;
}









#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <wchar.h>
#include <math.h>


#define HX_AUDIO_RATE 48000u
#define HX_AUDIO_FRAMES 1024u
#define HX_AUDIO_BUFFERS 4u
#define HX_SCOPE_RING 256u
#define HX_MAX_FILE_SIZE (512u * 1024u * 1024u)
#define HX_NOTE_OFF 97u
#define HX_PI 3.14159265358979323846
#define HX_WM_AUDIO_UPDATE (WM_APP + 1)

typedef struct HxReader {
const uint8_t *data;
size_t size;
size_t position;
const wchar_t *stage;
} HxReader;

typedef struct HxPendingInstrument {
uint8_t file_sample_count;
uint32_t file_lengths[32];
uint8_t file_flags[32];
uint8_t file_reserved[32];
} HxPendingInstrument;

static void set_error(wchar_t *text, size_t count, const wchar_t *format, ...)
{
va_list args;
if (text == NULL || count == 0)
return;
va_start(args, format);
(void)vswprintf(text, count, format, args);
va_end(args);
text[count - 1] = L'\0';
}

static bool add_size(size_t a, size_t b, size_t *result)
{
if (a > SIZE_MAX - b)
return false;
*result = a + b;
return true;
}

static bool mul_size(size_t a, size_t b, size_t *result)
{
if (a != 0 && b > SIZE_MAX / a)
return false;
*result = a * b;
return true;
}

static bool reader_has(const HxReader *reader, size_t bytes)
{
size_t end;
return add_size(reader->position, bytes, &end) && end <= reader->size;
}

static bool reader_seek(HxReader *reader, size_t position)
{
if (position > reader->size)
return false;
reader->position = position;
return true;
}

static bool reader_skip(HxReader *reader, size_t bytes)
{
size_t position;
if (!add_size(reader->position, bytes, &position))
return false;
return reader_seek(reader, position);
}

static bool reader_u8(HxReader *reader, uint8_t *value)
{
if (!reader_has(reader, 1))
return false;
*value = reader->data[reader->position++];
return true;
}

static bool reader_u16(HxReader *reader, uint16_t *value)
{
if (!reader_has(reader, 2))
return false;
*value = (uint16_t)(reader->data[reader->position] |
((uint16_t)reader->data[reader->position + 1] << 8));
reader->position += 2;
return true;
}

static bool reader_u32(HxReader *reader, uint32_t *value)
{
if (!reader_has(reader, 4))
return false;
*value = (uint32_t)reader->data[reader->position] |
((uint32_t)reader->data[reader->position + 1] << 8) |
((uint32_t)reader->data[reader->position + 2] << 16) |
((uint32_t)reader->data[reader->position + 3] << 24);
reader->position += 4;
return true;
}

static uint16_t memory_u16(const uint8_t *p)
{
return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t memory_u32(const uint8_t *p)
{
return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void copy_xm_text(char *destination, size_t destination_size,
const uint8_t *source, size_t source_size)
{
size_t n = source_size;
if (destination_size == 0)
return;
if (n >= destination_size)
n = destination_size - 1;
memcpy(destination, source, n);
destination[n] = '\0';
while (n > 0 && (destination[n - 1] == ' ' ||
(uint8_t)destination[n - 1] == 0x1A || destination[n - 1] == '\0')) {
destination[--n] = '\0';
}
}

void hx_free_module(HxModule *module)
{
unsigned i;
unsigned j;
if (module == NULL)
return;
for (i = 0; i < HX_MAX_PATTERNS; ++i) {
free(module->patterns[i].cells);
module->patterns[i].cells = NULL;
}
for (i = 0; i < HX_MAX_INSTRUMENTS; ++i) {
for (j = 0; j < HX_MAX_SAMPLES; ++j) {
free(module->instruments[i].samples[j].pcm);
module->instruments[i].samples[j].pcm = NULL;
}
}
free(module);
}

static bool unpack_pattern(HxReader *reader, HxPattern *pattern,
unsigned channels, uint16_t packed_size, wchar_t *error_text,
size_t error_count)
{
size_t cell_count;
size_t allocation_size;
size_t packed_end;
size_t i;

if (!add_size(reader->position, packed_size, &packed_end) ||
packed_end > reader->size) {
set_error(error_text, error_count,
L"XM pattern data extends beyond the file.");
return false;
}
if (!mul_size(pattern->rows, channels, &cell_count) ||
!mul_size(cell_count, sizeof(HxNote), &allocation_size)) {
set_error(error_text, error_count, L"XM pattern allocation overflow.");
return false;
}
pattern->cells = (HxNote *)calloc(1, allocation_size);
if (pattern->cells == NULL) {
set_error(error_text, error_count, L"Not enough memory for XM patterns.");
return false;
}
if (packed_size == 0)
return true;

for (i = 0; i < cell_count; ++i) {
uint8_t byte;
HxNote *note = &pattern->cells[i];
if (reader->position >= packed_end) {
set_error(error_text, error_count, L"Truncated XM pattern data.");
return false;
}
byte = reader->data[reader->position++];
if ((byte & 0x80u) != 0) {
if ((byte & 0x01u) != 0) {
if (reader->position >= packed_end) goto truncated;
note->note = reader->data[reader->position++];
}
if ((byte & 0x02u) != 0) {
if (reader->position >= packed_end) goto truncated;
note->instrument = reader->data[reader->position++];
}
if ((byte & 0x04u) != 0) {
if (reader->position >= packed_end) goto truncated;
note->volume = reader->data[reader->position++];
}
if ((byte & 0x08u) != 0) {
if (reader->position >= packed_end) goto truncated;
note->effect = reader->data[reader->position++];
}
if ((byte & 0x10u) != 0) {
if (reader->position >= packed_end) goto truncated;
note->parameter = reader->data[reader->position++];
}
} else {
if (packed_end - reader->position < 4) goto truncated;
note->note = byte;
note->instrument = reader->data[reader->position++];
note->volume = reader->data[reader->position++];
note->effect = reader->data[reader->position++];
note->parameter = reader->data[reader->position++];
}
if (note->note > HX_NOTE_OFF || note->instrument > HX_MAX_INSTRUMENTS) {
set_error(error_text, error_count, L"Invalid note or instrument in XM pattern.");
return false;
}
}
reader->position = packed_end;
return true;

truncated:
set_error(error_text, error_count, L"Truncated packed XM pattern cell.");
return false;
}

static bool parse_patterns(HxReader *reader, HxModule *module,
wchar_t *error_text, size_t error_count)
{
unsigned i;
for (i = 0; i < module->pattern_count; ++i) {
size_t header_start = reader->position;
size_t header_end;
uint32_t header_size;
uint8_t packing_type;
uint16_t rows;
uint16_t packed_size;

reader->stage = L"pattern header";
if (!reader_u32(reader, &header_size) || !reader_u8(reader, &packing_type))
goto truncated;
if (module->version == 0x0102u) {
uint8_t short_rows;
if (!reader_u8(reader, &short_rows) || !reader_u16(reader, &packed_size))
goto truncated;
rows = (uint16_t)short_rows + 1u;
if (header_size < 8u)
goto invalid;
} else {
if (!reader_u16(reader, &rows) || !reader_u16(reader, &packed_size))
goto truncated;
if (header_size < 9u)
goto invalid;
}
if (packing_type != 0 || rows == 0 || rows > 256)
goto invalid;
if (!add_size(header_start, header_size, &header_end) ||
header_end > reader->size || !reader_seek(reader, header_end))
goto truncated;
module->patterns[i].rows = rows;
reader->stage = L"pattern data";
if (!unpack_pattern(reader, &module->patterns[i],
module->channel_count, packed_size, error_text, error_count))
return false;
}
return true;

truncated:
set_error(error_text, error_count, L"Truncated XM %ls.", reader->stage);
return false;
invalid:
set_error(error_text, error_count, L"Invalid XM pattern header.");
return false;
}

static bool parse_instrument_header(HxReader *reader, HxModule *module,
unsigned instrument_index, HxPendingInstrument *pending,
wchar_t *error_text, size_t error_count)
{
size_t start = reader->position;
size_t header_end;
uint32_t instrument_size;
uint16_t file_sample_count;
uint32_t sample_header_size;
HxInstrument *instrument = &module->instruments[instrument_index];
unsigned i;

reader->stage = L"instrument header";
if (!reader_has(reader, 29) || !reader_u32(reader, &instrument_size))
goto truncated;
if (instrument_size == 0)
instrument_size = 263;
if (instrument_size < 29 || !add_size(start, instrument_size, &header_end) ||
header_end > reader->size)
goto invalid;
copy_xm_text(instrument->name, sizeof(instrument->name),
&reader->data[start + 4], 22);
file_sample_count = memory_u16(&reader->data[start + 27]);
if (file_sample_count > 32)
goto invalid;
pending->file_sample_count = (uint8_t)file_sample_count;
instrument->sample_count = (uint8_t)(file_sample_count > HX_MAX_SAMPLES ?
HX_MAX_SAMPLES : file_sample_count);
if (file_sample_count == 0)
return reader_seek(reader, header_end);
if (instrument_size < 241)
goto invalid;





sample_header_size = 40;
memcpy(instrument->note_to_sample, &reader->data[start + 33], 96);
for (i = 0; i < 12; ++i) {
instrument->volume_envelope[i][0] = memory_u16(&reader->data[start + 129 + i * 4]);
instrument->volume_envelope[i][1] = memory_u16(&reader->data[start + 131 + i * 4]);
instrument->panning_envelope[i][0] = memory_u16(&reader->data[start + 177 + i * 4]);
instrument->panning_envelope[i][1] = memory_u16(&reader->data[start + 179 + i * 4]);
if (instrument->volume_envelope[i][0] > 32767)
instrument->volume_envelope[i][0] = 32767;
if (instrument->panning_envelope[i][0] > 32767)
instrument->panning_envelope[i][0] = 32767;
if (instrument->volume_envelope[i][1] > 64)
instrument->volume_envelope[i][1] = 64;
if (instrument->panning_envelope[i][1] > 63)
instrument->panning_envelope[i][1] = 63;
}
instrument->volume_points = reader->data[start + 225] > 12 ? 12 : reader->data[start + 225];
instrument->panning_points = reader->data[start + 226] > 12 ? 12 : reader->data[start + 226];
instrument->volume_sustain = reader->data[start + 227] > 11 ? 11 : reader->data[start + 227];
instrument->volume_loop_start = reader->data[start + 228] > 11 ? 11 : reader->data[start + 228];
instrument->volume_loop_end = reader->data[start + 229] > 11 ? 11 : reader->data[start + 229];
instrument->panning_sustain = reader->data[start + 230] > 11 ? 11 : reader->data[start + 230];
instrument->panning_loop_start = reader->data[start + 231] > 11 ? 11 : reader->data[start + 231];
instrument->panning_loop_end = reader->data[start + 232] > 11 ? 11 : reader->data[start + 232];
instrument->volume_type = reader->data[start + 233] & 7u;
instrument->panning_type = reader->data[start + 234] & 7u;
instrument->vibrato_type = reader->data[start + 235] <= 3 ?
reader->data[start + 235] : 0;
instrument->vibrato_sweep = reader->data[start + 236];
instrument->vibrato_depth = reader->data[start + 237] > 15 ? 15 : reader->data[start + 237];
instrument->vibrato_rate = reader->data[start + 238] > 63 ? 63 : reader->data[start + 238];
instrument->fadeout = memory_u16(&reader->data[start + 239]);
if (!reader_seek(reader, header_end))
goto truncated;
reader->stage = L"sample header";
for (i = 0; i < file_sample_count; ++i) {
const uint8_t *header;
HxSample *sample = i < HX_MAX_SAMPLES ? &instrument->samples[i] : NULL;
if (!reader_has(reader, sample_header_size))
goto truncated;
header = &reader->data[reader->position];
pending->file_lengths[i] = memory_u32(header);
pending->file_flags[i] = header[14];
pending->file_reserved[i] = header[17];
if (sample != NULL) {
sample->source_bytes = pending->file_lengths[i];
sample->loop_start = memory_u32(header + 4);
sample->loop_length = memory_u32(header + 8);
sample->volume = header[12] > 64 ? 64 : header[12];
sample->finetune = (int8_t)header[13];
sample->loop_type = header[14] & 3u;
if (sample->loop_type == 3u)
sample->loop_type = 2u;
sample->bit_depth = (header[14] & 16u) != 0 ? 16u : 8u;
sample->panning = header[15];
sample->relative_note = (int8_t)header[16];
if (sample->relative_note < -48) sample->relative_note = -48;
if (sample->relative_note > 71) sample->relative_note = 71;
copy_xm_text(sample->name, sizeof(sample->name), header + 18, 22);
}
if (!reader_skip(reader, sample_header_size))
goto truncated;
}
for (i = 0; i < 96; ++i) {
if (instrument->sample_count == 0)
instrument->note_to_sample[i] = 0;
else if (instrument->note_to_sample[i] >= instrument->sample_count)
instrument->note_to_sample[i] = (uint8_t)(instrument->sample_count - 1);
}
return true;

truncated:
set_error(error_text, error_count, L"Truncated XM %ls.", reader->stage);
return false;
invalid:
set_error(error_text, error_count, L"Invalid XM instrument or sample header.");
return false;
}

static void calculate_sample_levels(HxSample *sample)
{
uint32_t window;
uint32_t i;
uint32_t peak = 0;
uint64_t sum = 0;
uint64_t maximum;
if (sample == NULL || sample->pcm == NULL || sample->length == 0)
return;
window = sample->length < HX_MIX_SAMPLES ?
sample->length : HX_MIX_SAMPLES;
for (i = 0; i < window; ++i) {
int32_t value = sample->pcm[i];
uint32_t absolute = (uint32_t)(value < 0 ? -value : value);
sum += absolute;
if (absolute > peak)
peak = absolute;
}
maximum = sum;
for (i = window; i < sample->length; ++i) {
int32_t added = sample->pcm[i];
int32_t removed = sample->pcm[i - window];
uint32_t absolute = (uint32_t)(added < 0 ? -added : added);
sum += absolute;
sum -= (uint32_t)(removed < 0 ? -removed : removed);
if (sum > maximum)
maximum = sum;
if (absolute > peak)
peak = absolute;
}
sample->peak_window_level = (float)maximum /
((float)window * 32768.0f);
sample->peak_amplitude = (uint16_t)peak;
}

static bool decode_sample(const uint8_t *source, size_t available,
HxSample *sample, uint8_t flags, uint8_t reserved,
size_t *consumed, wchar_t *error_text, size_t error_count)
{
bool is_16_bit = (flags & 16u) != 0;
bool is_stereo = (flags & 32u) != 0;
bool is_adpcm = reserved == 0xADu && !is_16_bit && !is_stereo;
size_t source_bytes = sample->source_bytes;
size_t units;
size_t frames;
size_t allocation_size;
size_t i;

*consumed = source_bytes;
if (source_bytes == 0) {
sample->length = 0;
sample->loop_start = 0;
sample->loop_length = 0;
sample->loop_type = 0;
return true;
}
if (is_adpcm) {
if (!add_size(16, (source_bytes + 1) / 2, consumed) || *consumed > available)
goto truncated;
frames = source_bytes;
} else {
if (source_bytes > available)
goto truncated;
if (is_16_bit && (source_bytes & 1u) != 0)
goto invalid;
units = is_16_bit ? source_bytes / 2 : source_bytes;
if (is_stereo && (units & 1u) != 0)
goto invalid;
frames = is_stereo ? units / 2 : units;
}
if (frames > UINT32_MAX || !mul_size(frames, sizeof(int16_t), &allocation_size))
goto invalid;
sample->pcm = (int16_t *)malloc(allocation_size);
if (sample->pcm == NULL) {
set_error(error_text, error_count, L"Not enough memory for XM sample data.");
return false;
}
sample->length = (uint32_t)frames;

if (is_adpcm) {
int8_t accumulator = 0;
const int8_t *table = (const int8_t *)source;
const uint8_t *packed = source + 16;
for (i = 0; i < frames; ++i) {
uint8_t byte = packed[i >> 1];
uint8_t nibble = (i & 1u) != 0 ? (byte >> 4) : (byte & 15u);
accumulator = (int8_t)(accumulator + table[nibble]);
sample->pcm[i] = (int16_t)((int32_t)accumulator * 256);
}
} else if (is_16_bit) {
uint16_t accumulator_left = 0;
uint16_t accumulator_right = 0;
size_t right_offset = frames * 2;
for (i = 0; i < frames; ++i) {
accumulator_left = (uint16_t)(accumulator_left + memory_u16(source + i * 2));
if (is_stereo) {
int32_t mixed;
accumulator_right = (uint16_t)(accumulator_right +
memory_u16(source + right_offset + i * 2));
mixed = (int16_t)accumulator_left + (int16_t)accumulator_right;
sample->pcm[i] = (int16_t)(mixed / 2);
} else {
sample->pcm[i] = (int16_t)accumulator_left;
}
}
} else {
uint8_t accumulator_left = 0;
uint8_t accumulator_right = 0;
size_t right_offset = frames;
for (i = 0; i < frames; ++i) {
accumulator_left = (uint8_t)(accumulator_left + source[i]);
if (is_stereo) {
int32_t mixed;
accumulator_right = (uint8_t)(accumulator_right + source[right_offset + i]);
mixed = ((int32_t)(int8_t)accumulator_left * 256) +
((int32_t)(int8_t)accumulator_right * 256);
sample->pcm[i] = (int16_t)(mixed / 2);
} else {
sample->pcm[i] = (int16_t)((int32_t)(int8_t)accumulator_left * 256);
}
}
}

{
uint32_t divisor = (is_16_bit ? 2u : 1u) * (is_stereo ? 2u : 1u);
uint64_t loop_end_bytes = (uint64_t)sample->loop_start + sample->loop_length;
sample->loop_start /= divisor;
sample->loop_length /= divisor;
if (sample->loop_type == 0 || sample->loop_length < 2 ||
loop_end_bytes > source_bytes ||
(uint64_t)sample->loop_start + sample->loop_length > sample->length) {
sample->loop_type = 0;
sample->loop_start = 0;
sample->loop_length = 0;
}
}
calculate_sample_levels(sample);
return true;

truncated:
set_error(error_text, error_count, L"Truncated XM sample data.");
return false;
invalid:
set_error(error_text, error_count, L"Invalid XM sample length or format.");
return false;
}

static bool load_instrument_samples(HxReader *reader, HxModule *module,
unsigned instrument_index, const HxPendingInstrument *pending,
wchar_t *error_text, size_t error_count)
{
unsigned i;
HxInstrument *instrument = &module->instruments[instrument_index];
reader->stage = L"sample data";
for (i = 0; i < pending->file_sample_count; ++i) {
size_t consumed;
if (i < HX_MAX_SAMPLES) {
if (!decode_sample(reader->data + reader->position,
reader->size - reader->position, &instrument->samples[i],
pending->file_flags[i], pending->file_reserved[i], &consumed,
error_text, error_count))
return false;
} else {
consumed = pending->file_lengths[i];
if (pending->file_reserved[i] == 0xADu &&
(pending->file_flags[i] & (16u | 32u)) == 0) {
if (!add_size(16, (consumed + 1) / 2, &consumed)) {
set_error(error_text, error_count, L"XM sample size overflow.");
return false;
}
}
}
if (!reader_skip(reader, consumed)) {
set_error(error_text, error_count, L"Truncated XM sample data.");
return false;
}
}
return true;
}

HxModule *hx_parse_module(const uint8_t *data, size_t size,
const wchar_t *path, wchar_t *error_text, size_t error_count)
{
HxReader reader;
HxModule *module;
HxPendingInstrument *pending;
uint32_t header_size;
size_t header_end;
unsigned i;

if (size < 80 || memcmp(data, "Extended Module: ", 17) != 0 || data[37] != 0x1A) {
set_error(error_text, error_count, L"Not a valid XM file (signature/header stage).");
return NULL;
}
module = (HxModule *)calloc(1, sizeof(*module));
pending = (HxPendingInstrument *)calloc(HX_MAX_INSTRUMENTS, sizeof(*pending));
if (module == NULL || pending == NULL) {
free(module);
free(pending);
set_error(error_text, error_count, L"Not enough memory for the XM module.");
return NULL;
}
copy_xm_text(module->title, sizeof(module->title), data + 17, 20);
copy_xm_text(module->tracker, sizeof(module->tracker), data + 38, 20);
module->version = memory_u16(data + 58);
header_size = memory_u32(data + 60);
if (module->version < 0x0102u || module->version > 0x0104u ||
header_size < 20 || !add_size(60, header_size, &header_end) || header_end > size) {
set_error(error_text, error_count, L"Unsupported or invalid XM version/header size.");
goto fail;
}
module->song_length = memory_u16(data + 64);
module->restart_position = memory_u16(data + 66);
module->channel_count = memory_u16(data + 68);
module->pattern_count = memory_u16(data + 70);
module->instrument_count = memory_u16(data + 72);
module->linear_periods = (memory_u16(data + 74) & 1u) != 0;
module->initial_speed = memory_u16(data + 76);
module->initial_bpm = memory_u16(data + 78);
if (module->song_length == 0 || module->song_length > 256 ||
module->restart_position >= module->song_length ||
module->channel_count < 2 || module->channel_count > HX_MAX_CHANNELS ||
module->pattern_count == 0 || module->pattern_count > HX_MAX_PATTERNS ||
module->instrument_count > HX_MAX_INSTRUMENTS ||
module->initial_speed > 31 ||
module->initial_bpm < 32 || module->initial_bpm > 255 ||
header_size < 20u + module->song_length) {
set_error(error_text, error_count, L"XM header contains unsupported or invalid counts/timing.");
goto fail;
}
if (module->initial_speed == 0)
module->initial_speed = 1;
memcpy(module->orders, data + 80, module->song_length);



if (wcslen(path) >= MAX_PATH) {
set_error(error_text, error_count, L"XM path is too long.");
goto fail;
}
wcsncpy(module->file_path, path, MAX_PATH - 1);
module->file_path[MAX_PATH - 1] = L'\0';
{
const wchar_t *name = wcsrchr(path, L'\\');
const wchar_t *slash = wcsrchr(path, L'/');
if (slash != NULL && (name == NULL || slash > name))
name = slash;
name = name == NULL ? path : name + 1;
wcsncpy(module->file_name, name, MAX_PATH - 1);
module->file_name[MAX_PATH - 1] = L'\0';
}

reader.data = data;
reader.size = size;
reader.position = header_end;
reader.stage = L"module body";
if (module->version < 0x0104u) {
for (i = 0; i < module->instrument_count; ++i) {
if (!parse_instrument_header(&reader, module, i, &pending[i],
error_text, error_count))
goto fail;
}
if (!parse_patterns(&reader, module, error_text, error_count))
goto fail;
for (i = 0; i < module->instrument_count; ++i) {
if (!load_instrument_samples(&reader, module, i, &pending[i],
error_text, error_count))
goto fail;
}
} else {
if (!parse_patterns(&reader, module, error_text, error_count))
goto fail;
for (i = 0; i < module->instrument_count; ++i) {
if (!parse_instrument_header(&reader, module, i, &pending[i],
error_text, error_count) ||
!load_instrument_samples(&reader, module, i, &pending[i],
error_text, error_count))
goto fail;
}
}
free(pending);
return module;

fail:
free(pending);
hx_free_module(module);
return NULL;
}









#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "hx_ft2_adapter.h"
#include "xm_normalization.h"
#include "hx_mp4_timeline.h"
#include "hx_mp4_encoder.h"

#define HX_AUDIO_RATE 48000u
#define HX_AUDIO_FRAMES 1024u
#define HX_AUDIO_BUFFERS 4u
#define HX_MAX_FILE_SIZE (512u * 1024u * 1024u)
#define HX_WM_AUDIO_UPDATE (WM_APP + 1)
#define HX_EXPORT_FRAME_SAMPLES (HX_AUDIO_RATE / HX_EXPORT_FPS)
#define HX_EXPORT_HOLD_FRAMES (2u * HX_EXPORT_FPS)

#define HX_FT2_AMP 10
#define HX_FT2_MIX_SCALE (HX_FT2_AMP / 32.0f)
#define HX_SCOPE_MINIMUM_PEAK 16u
#define SMP_DAT_OFFSET ((MAX_LEFT_TAPS * 2) + 1)
#define SAMPLE_PAD_LENGTH (SMP_DAT_OFFSET + (MAX_RIGHT_TAPS * 2))

_Static_assert(HX_AUDIO_RATE == HX_NORMALIZATION_RATE, "Loudness meter rate must match playback");
_Static_assert(HX_AUDIO_RATE == HX_MP4_AUDIO_RATE && HX_EXPORT_FPS == HX_MP4_FPS &&
HX_BORDERLESS_WIDTH == HX_MP4_WIDTH && HX_BORDERLESS_HEIGHT == HX_MP4_HEIGHT &&
HX_AUDIO_RATE % HX_EXPORT_FPS == 0, "Encoder format must match the export renderer");

typedef struct HxPublishedSnapshot {
volatile LONG sequence;
HxPlaybackSnapshot data;
} HxPublishedSnapshot;

typedef struct HxFt2Core {
instr_t *instruments[MAX_INST + 4];
note_t *patterns[MAX_PATTERNS];
int16_t rows[MAX_PATTERNS];
} HxFt2Core;

typedef struct HxLoadedTrack {
volatile LONG references;
HxModule *module;
HxFt2Core core;
PTP_WORK normalization_work;
HANDLE normalization_ready;
volatile LONG normalization_cancelled;
float normalization_gain;
} HxLoadedTrack;

typedef struct HxPlaybackState {
float normalization_gain;
bool paused;
bool repeat_song;
bool repeat_pattern;
bool end_pending;
bool muted[HX_MAX_CHANNELS];
bool soloed[HX_MAX_CHANNELS];
uint32_t trigger_serial[HX_MAX_CHANNELS];
uint16_t master_volume;
uint16_t volume_boost;
uint64_t elapsed_frames;
int16_t analyzer_buffer[HX_AUDIO_FRAMES * 2];
int16_t mix_mono[HX_MIX_SAMPLES];
float mix_level;
uint32_t audio_serial;
float dither_l, dither_r;
uint32_t dither_seed;
} HxPlaybackState;

typedef struct HxExportJob {
HxLoadedTrack *track;
HxExportDisplay *display;
HANDLE cancelled;
HANDLE thread;
HWND notify_window;
uint64_t total_frames;
volatile LONG progress;
bool completed;
wchar_t path[32768];
wchar_t error[512];
} HxExportJob;

typedef struct HxRuntime {
CRITICAL_SECTION lock;
bool lock_initialized;
HWND notify_window;
HANDLE stop_event;
HANDLE audio_event;
HANDLE ready_event;
HANDLE audio_thread;
bool audio_ok;
wchar_t audio_error[256];
HWAVEOUT wave_out;
WAVEHDR headers[HX_AUDIO_BUFFERS];
int16_t buffers[HX_AUDIO_BUFFERS][HX_AUDIO_FRAMES * 2];

HxLoadedTrack *track;
HxPlaybackState playback;
HxExportJob *export_job;
bool normalization_pending;
bool play_pending;

HxPublishedSnapshot published[3];
volatile LONG published_index;
} HxRuntime;


extern HxModule *hx_parse_module(const uint8_t *data, size_t size,
const wchar_t *path, wchar_t *error_text, size_t error_count);
extern void hx_free_module(HxModule *module);


HxFt2State hx_ft2_playback_state;
_Thread_local HxFt2State *hx_ft2_thread_state;
float *fSinc[3], *fSinc8[3], *fSinc16[3];
uint64_t sincRatio1, sincRatio2;

static HxRuntime runtime;
static _Thread_local HxPlaybackState *export_playback;
static float ft2_sqrt_panning[257];

static void runtime_set_error(wchar_t *text, size_t count, const wchar_t *format, ...)
{
va_list args;
if (text == NULL || count == 0)
return;
va_start(args, format);
(void)vswprintf(text, count, format, args);
va_end(args);
text[count - 1] = L'\0';
}

void lockAudio(void)
{
EnterCriticalSection(&runtime.lock);
HX_FT2.audio.locked = true;
}

void unlockAudio(void)
{
HX_FT2.audio.locked = false;
LeaveCriticalSection(&runtime.lock);
}

void stopVoice(int32_t i)
{
voice_t *v;
if (i < 0 || i >= MAX_CHANNELS)
return;
v = &HX_FT2.voice[i];
memset(v, 0, sizeof(*v));
v->panning = 128;
v = &HX_FT2.voice[MAX_CHANNELS + i];
memset(v, 0, sizeof(*v));
v->panning = 128;
}

void stopAllScopes(void) { }

void resetAudioDither(void)
{
HxPlaybackState *playback = export_playback;
if (playback == NULL && hx_ft2_thread_state != NULL)
return;
if (playback == NULL)
playback = &runtime.playback;
playback->dither_seed = 0x12345000u;
playback->dither_l = playback->dither_r = 0.0f;
}

void lockMixerCallback(void)
{
if (!HX_FT2.audio.locked)
lockAudio();
HX_FT2.audio.resetSyncTickTimeFlag = true;
stopVoices();
}

void unlockMixerCallback(void)
{
stopVoices();
if (HX_FT2.audio.locked)
unlockAudio();
}

void pauseAudio(void)
{
if (HX_FT2.audioPaused) {
stopVoices();
return;
}
lockAudio();
HX_FT2.audio.resetSyncTickTimeFlag = true;
stopVoices();
HX_FT2.audioPaused = true;
unlockAudio();
}

void resumeAudio(void)
{
HX_FT2.audioPaused = false;
}

void calcPanningTable(void)
{
int32_t i;
for (i = 0; i <= 256; ++i) {
int32_t ft2_pan = (int32_t)round(65536.0 * sqrt(i / 256.0));
ft2_sqrt_panning[i] = (float)ft2_pan / 65536.0f;
}
}

void setMixerBPM(int32_t bpm)
{
int32_t index;
if (bpm < MIN_BPM || bpm > MAX_BPM)
return;
index = bpm - MIN_BPM;
HX_FT2.audio.samplesPerTickInt = HX_FT2.audio.samplesPerTickIntTab[index];
HX_FT2.audio.samplesPerTickFrac = HX_FT2.audio.samplesPerTickFracTab[index];
if (HX_FT2.audio.samplesPerTickInt != 0)
HX_FT2.audio.fSamplesPerTickIntMul = 1.0f / HX_FT2.audio.samplesPerTickInt;
}

static void voice_update_volumes(int32_t index, uint8_t status)
{
voice_t *v = &HX_FT2.voice[index];
bool triggered;
v->fTargetVolumeL = v->fVolume * ft2_sqrt_panning[256 - v->panning];
v->fTargetVolumeR = v->fVolume * ft2_sqrt_panning[v->panning];
if (!HX_FT2.audio.volumeRampingFlag) {
v->fCurrVolumeL = v->fTargetVolumeL;
v->fCurrVolumeR = v->fTargetVolumeR;
v->volumeRampLength = 0;
return;
}

triggered = (status & CS_TRIGGER_VOICE) != 0;
if (triggered) {
if (v->fCurrVolumeL > 0.0f || v->fCurrVolumeR > 0.0f) {
voice_t *fade = &HX_FT2.voice[MAX_CHANNELS + index];
*fade = *v;
fade->volumeRampLength = HX_FT2.audio.quickVolRampSamples;
fade->fVolumeLDelta = -fade->fCurrVolumeL * HX_FT2.audio.fQuickVolRampSamplesMul;
fade->fVolumeRDelta = -fade->fCurrVolumeR * HX_FT2.audio.fQuickVolRampSamplesMul;
fade->isFadeOutVoice = true;
}
v->fCurrVolumeL = v->fCurrVolumeR = 0.0f;
}

if (!triggered && v->fTargetVolumeL == v->fCurrVolumeL &&
v->fTargetVolumeR == v->fCurrVolumeR) {
v->volumeRampLength = 0;
} else {
float multiplier;
if ((status & CS_USE_QUICK_VOLRAMP) != 0) {
v->volumeRampLength = HX_FT2.audio.quickVolRampSamples;
multiplier = HX_FT2.audio.fQuickVolRampSamplesMul;
} else {
v->volumeRampLength = HX_FT2.audio.samplesPerTickInt;
multiplier = HX_FT2.audio.fSamplesPerTickIntMul;
}
v->fVolumeLDelta = (v->fTargetVolumeL - v->fCurrVolumeL) * multiplier;
v->fVolumeRDelta = (v->fTargetVolumeR - v->fCurrVolumeR) * multiplier;
}
}

static void voice_trigger(int32_t channel_index, sample_t *sample, int32_t position)
{
voice_t *v = &HX_FT2.voice[channel_index];
int32_t loop_end;
uint8_t loop_type;
bool sample_16bit;
if (sample == NULL || sample->dataPtr == NULL || sample->length < 1) {
v->active = false;
return;
}
loop_end = sample->loopStart + sample->loopLength;
loop_type = GET_LOOPTYPE(sample->flags);
if (sample->loopLength < 1)
loop_type = LOOP_DISABLED;
sample_16bit = (sample->flags & SAMPLE_16BIT) != 0;
if (sample_16bit) {
v->base16 = (const int16_t *)sample->dataPtr;
v->revBase16 = &v->base16[sample->loopStart + loop_end];
v->leftEdgeTaps16 = sample->leftEdgeTapSamples16 + MAX_LEFT_TAPS;
} else {
v->base8 = sample->dataPtr;
v->revBase8 = &v->base8[sample->loopStart + loop_end];
v->leftEdgeTaps8 = sample->leftEdgeTapSamples8 + MAX_LEFT_TAPS;
}
v->hasLooped = false;
v->samplingBackwards = false;
v->loopType = loop_type;
v->sampleEnd = loop_type == LOOP_DISABLED ? sample->length : loop_end;
v->loopStart = sample->loopStart;
v->loopLength = sample->loopLength;
v->position = position;
v->positionFrac = 0;
if (v->position < 0 || v->position >= v->sampleEnd) {
v->active = false;
return;
}
v->mixFuncOffset = (uint8_t)((sample_16bit ? 15 : 0) +
HX_FT2.audio.interpolationType * 3 + loop_type);
v->active = true;
}

static void reset_ramp_volumes(void)
{
int32_t i;
for (i = 0; i < HX_FT2.song.numChannels; ++i) {
HX_FT2.voice[i].fCurrVolumeL = HX_FT2.voice[i].fTargetVolumeL;
HX_FT2.voice[i].fCurrVolumeR = HX_FT2.voice[i].fTargetVolumeR;
HX_FT2.voice[i].volumeRampLength = 0;
}
}

static void update_voices(uint32_t *trigger_serial)
{
int32_t i;
for (i = 0; i < HX_FT2.song.numChannels; ++i) {
channel_t *ch = &HX_FT2.channel[i];
voice_t *v = &HX_FT2.voice[i];
uint8_t status = ch->tmpStatus = ch->status;
if (status == 0)
continue;
ch->status = 0;
if (ch->dontRenderThisChannel)
continue;
if ((status & CS_UPDATE_VOL) != 0) {
v->fVolume = ch->fFinalVol;
v->scopeVolume = (uint8_t)((ch->fFinalVol * (36.0f * 4.0f)) + 0.5f);
}
if ((status & CS_UPDATE_PAN) != 0)
v->panning = ch->finalPan;
if ((status & (CS_UPDATE_VOL | CS_UPDATE_PAN)) != 0)
voice_update_volumes(i, status);
if ((status & CF_UPDATE_PERIOD) != 0)
v->delta = period2VoiceDelta(ch->finalPeriod);
if ((status & CS_TRIGGER_VOICE) != 0) {
if (trigger_serial != NULL)
trigger_serial[i]++;
voice_trigger(i, ch->smpPtr, ch->smpStartPos);
}
}
}

static void mix_channels(int32_t samples_to_mix)
{
const int32_t ramp_offset = 3 * NUM_INTERPOLATORS * 2;
int32_t i;
for (i = 0; i < HX_FT2.song.numChannels; ++i) {
voice_t *v = &HX_FT2.voice[i];
voice_t *fade = &HX_FT2.voice[MAX_CHANNELS + i];
if (v->active) {
bool ramp = v->volumeRampLength > 0;
if (!ramp && v->fCurrVolumeL == 0.0f && v->fCurrVolumeR == 0.0f)
silenceMixRoutine(v, samples_to_mix);
else
mixFuncTab[(ramp ? ramp_offset : 0) + v->mixFuncOffset]
(v, 0, (uint32_t)samples_to_mix);
}
if (fade->active)
mixFuncTab[ramp_offset + fade->mixFuncOffset]
(fade, 0, (uint32_t)samples_to_mix);
}
}

static void advance_audio_tick(bool *end_pending, bool repeat, uint32_t *trigger_serial)
{
audio_t *mixer = &HX_FT2.audio;
if (*end_pending) {
*end_pending = false;
HX_FT2.songPlaying = false;
HX_FT2.playMode = PLAYMODE_IDLE;
stopVoices();
} else {
HX_FT2.replayerBusy = true;
if (mixer->volumeRampingFlag)
reset_ramp_volumes();
tickReplayer();
update_voices(trigger_serial);
HX_FT2.replayerBusy = false;
if (HX_FT2.editor.wavReachedEndFlag) {
HX_FT2.editor.wavReachedEndFlag = false;
*end_pending = !repeat;
}
}
mixer->tickSampleCounter = (int32_t)mixer->samplesPerTickInt;
mixer->tickSampleCounterFrac += mixer->samplesPerTickFrac;
if (mixer->tickSampleCounterFrac >= BPM_FRAC_SCALE) {
mixer->tickSampleCounterFrac &= BPM_FRAC_MASK;
mixer->tickSampleCounter++;
}
}

static int32_t dither_random(HxPlaybackState *playback)
{
playback->dither_seed = playback->dither_seed * 134775813u + 1u;
return (int32_t)playback->dither_seed;
}

static int16_t saturate_s16(float value)
{
if (!isfinite(value))
return 0;
if (value >= (float)INT16_MAX)
return INT16_MAX;
if (value <= (float)INT16_MIN)
return INT16_MIN;
return (int16_t)(int32_t)value;
}

static void output_16bit(HxPlaybackState *playback, int16_t *output,
int16_t *analyzer_output, uint32_t frames)
{
const float master = (float)playback->master_volume / 100.0f;
const float sample_gain = (HX_FT2_MIX_SCALE * master * 32768.0f) *
playback->normalization_gain;
const float output_gain = 1.0f + (float)playback->volume_boost / 100.0f;
audio_t *mixer = &HX_FT2.audio;
uint32_t i;
for (i = 0; i < frames; ++i) {
float noise = (float)dither_random(playback) * (1.0f / ((float)UINT32_MAX + 1.0f));
float value = (mixer->fMixBufferL[i] * sample_gain + noise) - playback->dither_l;
playback->dither_l = noise;
analyzer_output[i * 2] = saturate_s16(value);
output[i * 2] = saturate_s16(value * output_gain);

noise = (float)dither_random(playback) * (1.0f / ((float)UINT32_MAX + 1.0f));
value = (mixer->fMixBufferR[i] * sample_gain + noise) - playback->dither_r;
playback->dither_r = noise;
analyzer_output[i * 2 + 1] = saturate_s16(value);
output[i * 2 + 1] = saturate_s16(value * output_gain);
mixer->fMixBufferL[i] = mixer->fMixBufferR[i] = 0.0f;
}
}

static void update_mix_visual(HxPlaybackState *playback, const int16_t *output, unsigned frames)
{
unsigned retained;
unsigned copied;
unsigned i;
uint64_t absolute_sum = 0;
if (output == NULL || frames == 0) {
memset(playback->mix_mono, 0, sizeof(playback->mix_mono));
playback->mix_level = 0.0f;
playback->audio_serial++;
return;
}
copied = frames > HX_MIX_SAMPLES ? HX_MIX_SAMPLES : frames;
retained = HX_MIX_SAMPLES - copied;
if (retained > 0) {
memmove(playback->mix_mono, playback->mix_mono + copied,
retained * sizeof(playback->mix_mono[0]));
}
output += (frames - copied) * 2u;
for (i = 0; i < copied; ++i) {
int32_t mixed = (int32_t)output[i * 2u] + output[i * 2u + 1u];
playback->mix_mono[retained + i] = (int16_t)(mixed / 2);
}
for (i = 0; i < HX_MIX_SAMPLES; ++i) {
int32_t sample = playback->mix_mono[i];
absolute_sum += (uint32_t)(sample < 0 ? -sample : sample);
}
playback->mix_level = (float)absolute_sum /
((float)HX_MIX_SAMPLES * 32768.0f);
playback->audio_serial++;
}

static void set_channel_mute_locked(unsigned index, bool off)
{
channel_t *ch;
if (index >= MAX_CHANNELS)
return;
ch = &HX_FT2.channel[index];
HX_FT2.editor.channelMuted[index] = off;
ch->channelOff = off;
if (off) {
ch->efx = ch->efxData = 0;
ch->realVol = ch->outVol = ch->oldVol = 0;
ch->fFinalVol = 0.0f;
ch->outPan = ch->oldPan = ch->finalPan = 128;
ch->status = CS_UPDATE_VOL;
ch->keyOff = true;
}
}

static void apply_channel_modes_locked(void)
{
bool has_solo = false;
unsigned i;
for (i = 0; i < (unsigned)HX_FT2.song.numChannels; ++i)
has_solo |= runtime.playback.soloed[i];
for (i = 0; i < (unsigned)HX_FT2.song.numChannels; ++i)
set_channel_mute_locked(i, runtime.playback.muted[i] ||
(has_solo && !runtime.playback.soloed[i]));
}

static int16_t scope_sample_at(const voice_t *source, int32_t position)
{
if (source->base16 != NULL)
return source->base16[position];
if (source->base8 != NULL)
return (int16_t)((int32_t)source->base8[position] * 256);
return 0;
}

static void fill_scope_snapshot(unsigned index, bool paused, HxChannelSnapshot *destination)
{
const voice_t *source = &HX_FT2.voice[index];
int32_t position = source->position;
uint64_t fraction = source->positionFrac;
bool backwards = source->samplingBackwards;
unsigned i;
if (!source->active || HX_FT2.channel[index].channelOff || paused) {
memset(destination->scope, 0, sizeof(destination->scope));
return;
}
for (i = 0; i < HX_SCOPE_SAMPLES; ++i) {
float scaled = scope_sample_at(source, position) * HX_FT2.channel[index].fFinalVol;
destination->scope[i] = (int16_t)CLAMP((int32_t)scaled, INT16_MIN, INT16_MAX);
fraction += source->delta;
{
uint32_t steps = (uint32_t)(fraction >> MIXER_FRAC_BITS);
fraction &= MIXER_FRAC_MASK;
while (steps-- > 0) {
position += backwards ? -1 : 1;
if (source->loopType == LOOP_DISABLED) {
if (position >= source->sampleEnd) {
for (++i; i < HX_SCOPE_SAMPLES; ++i)
destination->scope[i] = 0;
return;
}
} else if (source->loopType == LOOP_FORWARD) {
if (position >= source->sampleEnd)
position = source->loopStart;
} else {
if (!backwards && position >= source->sampleEnd) {
position = source->sampleEnd - 1;
backwards = true;
} else if (backwards && position < source->loopStart) {
position = source->loopStart;
backwards = false;
}
}
}
}
}
}

static float scope_scale_for_channel(const HxModule *module, const channel_t *source)
{
const HxInstrument *instrument;
const HxSample *sample;
uint16_t peak;
if (module == NULL || source->instrNum == 0 || source->instrNum > module->instrument_count)
return 0.0f;
instrument = &module->instruments[source->instrNum - 1u];
if (source->smpNum >= instrument->sample_count)
return 0.0f;
sample = &instrument->samples[source->smpNum];
peak = sample->peak_amplitude;
if (peak <= HX_SCOPE_MINIMUM_PEAK)
return 0.0f;
return 32767.0f / (float)peak;
}

static void fill_playback_snapshot(const HxPlaybackState *playback, const HxModule *module,
HxPlaybackSnapshot *snapshot)
{
unsigned i;
memset(snapshot, 0, sizeof(*snapshot));
snapshot->loaded = module != NULL;
snapshot->playing = HX_FT2.songPlaying;
snapshot->paused = playback->paused;
snapshot->repeat_song = playback->repeat_song;
snapshot->repeat_pattern = playback->repeat_pattern;
snapshot->master_volume = playback->master_volume;
snapshot->volume_boost = playback->volume_boost;
snapshot->elapsed_frames = playback->elapsed_frames;
snapshot->audio_serial = playback->audio_serial;
snapshot->mix_level = playback->mix_level;
memcpy(snapshot->mix_mono, playback->mix_mono, sizeof(snapshot->mix_mono));
if (module != NULL) {
snapshot->order = HX_FT2.song.curReplayerSongPos;
snapshot->pattern = HX_FT2.song.curReplayerPattNum;
snapshot->row = HX_FT2.song.curReplayerRow;
snapshot->tick = HX_FT2.song.curReplayerTick;
if (!HX_FT2.songPlaying) {
snapshot->order = (uint16_t)CLAMP(HX_FT2.song.songPos, 0, 255);
snapshot->pattern = (uint16_t)CLAMP(HX_FT2.song.pattNum, 0, 255);
snapshot->row = (uint16_t)CLAMP(HX_FT2.song.row, 0, 255);
snapshot->tick = 0;
}
snapshot->speed = HX_FT2.song.speed;
snapshot->bpm = HX_FT2.song.BPM;
snapshot->global_volume = HX_FT2.song.globalVolume;
snapshot->channel_count = (uint16_t)HX_FT2.song.numChannels;
}
for (i = 0; i < snapshot->channel_count; ++i) {
HxChannelSnapshot *out = &snapshot->channels[i];
channel_t *ch = &HX_FT2.channel[i];
voice_t *v = &HX_FT2.voice[i];
out->note = ch->noteNum;
out->instrument = ch->instrNum;
out->sample = ch->smpNum;
out->volume = (uint8_t)CLAMP(ch->outVol, 0, 64);
out->panning = ch->finalPan;
out->effect = ch->efx;
out->parameter = ch->efxData;
out->muted = playback->muted[i];
out->soloed = playback->soloed[i];
out->active = v->active && ch->fFinalVol > 0.0f && !ch->channelOff;
out->sample_position = v->active && v->position >= 0 ? (uint32_t)v->position : 0;
out->trigger_serial = playback->trigger_serial[i];
out->scope_scale = scope_scale_for_channel(module, ch);
fill_scope_snapshot(i, playback->paused, out);
}
}

static void publish_snapshot_locked(void)
{
LONG current = InterlockedCompareExchange(&runtime.published_index, 0, 0);
LONG next = (current + 1) % 3;
HxPublishedSnapshot *published = &runtime.published[next];
InterlockedIncrement(&published->sequence);
fill_playback_snapshot(&runtime.playback, hx_player_module(), &published->data);
MemoryBarrier();
InterlockedIncrement(&published->sequence);
InterlockedExchange(&runtime.published_index, next);
}

static HxMp4TimelineResult prepare_audio_tick(HxPlaybackState *playback, HxMp4Timeline *timeline)
{
if (HX_FT2.audio.tickSampleCounter > 0)
return HX_MP4_TIMELINE_CONTINUE;
if (timeline != NULL) {
HxMp4TimelineResult result;
if (playback->end_pending)
return HX_MP4_TIMELINE_END;
result = hx_mp4_timeline_visit(timeline, &HX_FT2);
if (result != HX_MP4_TIMELINE_CONTINUE)
return result;
}
advance_audio_tick(&playback->end_pending, playback->repeat_song || playback->repeat_pattern,
playback->trigger_serial);
return HX_MP4_TIMELINE_CONTINUE;
}

static unsigned render_mix(HxPlaybackState *playback, int16_t *output, unsigned frames,
HxMp4Timeline *timeline, HxMp4TimelineResult *result)
{
unsigned position = 0;
while (position < frames) {
uint32_t samples_to_mix;
HxMp4TimelineResult tick_result = prepare_audio_tick(playback, timeline);
if (tick_result != HX_MP4_TIMELINE_CONTINUE) {
*result = tick_result;
break;
}
samples_to_mix = frames - position;
if (HX_FT2.audio.tickSampleCounter > 0 &&
samples_to_mix > (uint32_t)HX_FT2.audio.tickSampleCounter)
samples_to_mix = (uint32_t)HX_FT2.audio.tickSampleCounter;
if (HX_FT2.songPlaying || HX_FT2.voice[0].active) {
mix_channels((int32_t)samples_to_mix);
output_16bit(playback, output + position * 2,
playback->analyzer_buffer + position * 2, samples_to_mix);
} else {
memset(output + position * 2, 0, samples_to_mix * 2 * sizeof(*output));
memset(playback->analyzer_buffer + position * 2, 0,
samples_to_mix * 2 * sizeof(playback->analyzer_buffer[0]));
}
HX_FT2.audio.tickSampleCounter -= (int32_t)samples_to_mix;
position += samples_to_mix;
if (HX_FT2.songPlaying)
playback->elapsed_frames += samples_to_mix;
}
if (position != 0)
update_mix_visual(playback, playback->analyzer_buffer, position);
return position;
}

static void render_audio(int16_t *output, unsigned frames)
{
lockAudio();
if (runtime.track == NULL || runtime.normalization_pending || runtime.playback.paused ||
HX_FT2.audioPaused) {
memset(output, 0, frames * 2 * sizeof(*output));
update_mix_visual(&runtime.playback, NULL, 0);
} else {
(void)render_mix(&runtime.playback, output, frames, NULL, NULL);
}
publish_snapshot_locked();
unlockAudio();
}

static DWORD WINAPI audio_thread_proc(LPVOID parameter)
{
WAVEFORMATEX format;
MMRESULT result;
unsigned prepared = 0;
unsigned i;
HANDLE waits[2];
(void)parameter;
(void)SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
memset(&format, 0, sizeof(format));
format.wFormatTag = WAVE_FORMAT_PCM;
format.nChannels = 2;
format.nSamplesPerSec = HX_AUDIO_RATE;
format.wBitsPerSample = 16;
format.nBlockAlign = 4;
format.nAvgBytesPerSec = HX_AUDIO_RATE * 4;
result = waveOutOpen(&runtime.wave_out, WAVE_MAPPER, &format,
(DWORD_PTR)runtime.audio_event, 0, CALLBACK_EVENT);
if (result != MMSYSERR_NOERROR) {
runtime_set_error(runtime.audio_error, 256, L"waveOutOpen failed (MMRESULT %u).",
(unsigned)result);
runtime.audio_ok = false;
SetEvent(runtime.ready_event);
return 1;
}
for (i = 0; i < HX_AUDIO_BUFFERS; ++i) {
WAVEHDR *header = &runtime.headers[i];
memset(header, 0, sizeof(*header));
header->lpData = (LPSTR)runtime.buffers[i];
header->dwBufferLength = sizeof(runtime.buffers[i]);
result = waveOutPrepareHeader(runtime.wave_out, header, sizeof(*header));
if (result != MMSYSERR_NOERROR)
goto startup_failure;
prepared++;
render_audio(runtime.buffers[i], HX_AUDIO_FRAMES);
result = waveOutWrite(runtime.wave_out, header, sizeof(*header));
if (result != MMSYSERR_NOERROR)
goto startup_failure;
}
runtime.audio_ok = true;
SetEvent(runtime.ready_event);
waits[0] = runtime.stop_event;
waits[1] = runtime.audio_event;
for (;;) {
DWORD wait_result = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
if (wait_result == WAIT_OBJECT_0)
break;
if (wait_result != WAIT_OBJECT_0 + 1)
break;
for (i = 0; i < HX_AUDIO_BUFFERS; ++i) {
WAVEHDR *header = &runtime.headers[i];
if ((header->dwFlags & WHDR_DONE) != 0) {
render_audio(runtime.buffers[i], HX_AUDIO_FRAMES);
if (waveOutWrite(runtime.wave_out, header, sizeof(*header)) != MMSYSERR_NOERROR)
SetEvent(runtime.stop_event);
if (runtime.notify_window != NULL)
(void)PostMessageW(runtime.notify_window, HX_WM_AUDIO_UPDATE, 0, 0);
}
}
}
(void)waveOutReset(runtime.wave_out);
for (i = 0; i < prepared; ++i)
(void)waveOutUnprepareHeader(runtime.wave_out, &runtime.headers[i], sizeof(runtime.headers[i]));
(void)waveOutClose(runtime.wave_out);
runtime.wave_out = NULL;
return 0;

startup_failure:
runtime_set_error(runtime.audio_error, 256, L"Could not initialize waveOut buffers (MMRESULT %u).",
(unsigned)result);
runtime.audio_ok = false;
SetEvent(runtime.ready_event);
(void)waveOutReset(runtime.wave_out);
for (i = 0; i < prepared; ++i)
(void)waveOutUnprepareHeader(runtime.wave_out, &runtime.headers[i], sizeof(runtime.headers[i]));
(void)waveOutClose(runtime.wave_out);
runtime.wave_out = NULL;
return 1;
}

static void free_core(HxFt2Core *core)
{
unsigned i, j;
if (core == NULL)
return;
for (i = 0; i < MAX_PATTERNS; ++i) {
free(core->patterns[i]);
core->patterns[i] = NULL;
}
for (i = 0; i < MAX_INST + 4; ++i) {
instr_t *ins = core->instruments[i];
if (ins == NULL)
continue;
for (j = 0; j < MAX_SMP_PER_INST; ++j)
free(ins->smp[j].origDataPtr);
free(ins);
core->instruments[i] = NULL;
}
}

static bool prepare_sample(sample_t *destination, const HxSample *source)
{
size_t pcm_bytes;
size_t allocation_bytes;
int16_t first, edge;
int32_t loop_end;
memset(destination, 0, sizeof(*destination));
memcpy(destination->name, source->name, sizeof(source->name));
destination->volume = source->volume;
destination->panning = source->panning;
destination->finetune = source->finetune;
destination->relativeNote = source->relative_note;
destination->length = (int32_t)source->length;
destination->loopStart = (int32_t)source->loop_start;
destination->loopLength = (int32_t)source->loop_length;
destination->flags = SAMPLE_16BIT | (source->loop_type & 3u);
if (source->length == 0 || source->pcm == NULL)
return true;


if (source->length > HX_MAX_FILE_SIZE)
return false;
pcm_bytes = (size_t)source->length * sizeof(int16_t);
allocation_bytes = pcm_bytes + SAMPLE_PAD_LENGTH;
destination->origDataPtr = (int8_t *)calloc(1, allocation_bytes);
if (destination->origDataPtr == NULL)
return false;
destination->dataPtr = destination->origDataPtr + SMP_DAT_OFFSET;
memcpy(destination->dataPtr, source->pcm, pcm_bytes);
memcpy(&first, destination->dataPtr, sizeof(first));
memcpy(destination->dataPtr - sizeof(first), &first, sizeof(first));
loop_end = destination->loopStart + destination->loopLength;
if (GET_LOOPTYPE(destination->flags) == LOOP_FORWARD) {
memcpy(&edge, destination->dataPtr + destination->loopStart * 2, sizeof(edge));
memcpy(destination->dataPtr + loop_end * 2, &edge, sizeof(edge));
} else if (GET_LOOPTYPE(destination->flags) == LOOP_PINGPONG) {
memcpy(&edge, destination->dataPtr + (loop_end - 1) * 2, sizeof(edge));
memcpy(destination->dataPtr + loop_end * 2, &edge, sizeof(edge));
} else {
memcpy(&edge, destination->dataPtr + (destination->length - 1) * 2, sizeof(edge));
memcpy(destination->dataPtr + destination->length * 2, &edge, sizeof(edge));
}
return true;
}

static bool build_core(const HxModule *module, HxFt2Core *core,
wchar_t *error_text, size_t error_count)
{
unsigned i, j;
memset(core, 0, sizeof(*core));
core->instruments[0] = (instr_t *)calloc(1, sizeof(instr_t));
if (core->instruments[0] == NULL)
goto memory_failure;
for (j = 0; j < MAX_SMP_PER_INST; ++j)
core->instruments[0]->smp[j].panning = 128;
for (i = 0; i < module->pattern_count; ++i) {
const HxPattern *source = &module->patterns[i];
size_t cells = (size_t)source->rows * MAX_CHANNELS;
core->rows[i] = (int16_t)source->rows;
core->patterns[i] = (note_t *)calloc(cells, sizeof(note_t));
if (core->patterns[i] == NULL)
goto memory_failure;
for (j = 0; j < source->rows; ++j) {
unsigned ch;
for (ch = 0; ch < module->channel_count; ++ch) {
const HxNote *from = &source->cells[(size_t)j * module->channel_count + ch];
note_t *to = &core->patterns[i][(size_t)j * MAX_CHANNELS + ch];
to->note = from->note;
to->instr = from->instrument;
to->vol = from->volume;
to->efx = from->effect;
to->efxData = from->parameter;
}
}
}
for (i = 0; i < module->instrument_count; ++i) {
const HxInstrument *source = &module->instruments[i];
instr_t *destination = (instr_t *)calloc(1, sizeof(instr_t));
if (destination == NULL)
goto memory_failure;
core->instruments[i + 1] = destination;
destination->numSamples = source->sample_count;
memcpy(destination->note2SampleLUT, source->note_to_sample, 96);
destination->volEnvLength = source->volume_points;
destination->panEnvLength = source->panning_points;
destination->volEnvSustain = source->volume_sustain;
destination->volEnvLoopStart = source->volume_loop_start;
destination->volEnvLoopEnd = source->volume_loop_end;
destination->panEnvSustain = source->panning_sustain;
destination->panEnvLoopStart = source->panning_loop_start;
destination->panEnvLoopEnd = source->panning_loop_end;
destination->volEnvFlags = source->volume_type;
destination->panEnvFlags = source->panning_type;
destination->autoVibType = source->vibrato_type;
destination->autoVibSweep = source->vibrato_sweep;
destination->autoVibDepth = source->vibrato_depth;
destination->autoVibRate = source->vibrato_rate;
destination->fadeout = source->fadeout;
for (j = 0; j < 12; ++j) {
destination->volEnvPoints[j][0] = (int16_t)source->volume_envelope[j][0];
destination->volEnvPoints[j][1] = (int16_t)source->volume_envelope[j][1];
destination->panEnvPoints[j][0] = (int16_t)source->panning_envelope[j][0];
destination->panEnvPoints[j][1] = (int16_t)source->panning_envelope[j][1];
}
for (j = 0; j < source->sample_count; ++j) {
if (!prepare_sample(&destination->smp[j], &source->samples[j]))
goto memory_failure;
}
for (; j < MAX_SMP_PER_INST; ++j)
destination->smp[j].panning = 128;
}
for (i = module->pattern_count; i < MAX_PATTERNS; ++i)
core->rows[i] = 64;
return true;

memory_failure:
free_core(core);
runtime_set_error(error_text, error_count, L"Not enough memory for the historical FT2 playback structures.");
return false;
}

static void install_decoder(const HxModule *module, const HxFt2Core *core)
{
unsigned i;
memset(&HX_FT2.song, 0, sizeof(HX_FT2.song));
memset(&HX_FT2.editor, 0, sizeof(HX_FT2.editor));
memset(&HX_FT2.ui, 0, sizeof(HX_FT2.ui));
memset(&HX_FT2.cursor, 0, sizeof(HX_FT2.cursor));
memset(HX_FT2.channel, 0, sizeof(HX_FT2.channel));
memset(HX_FT2.voice, 0, sizeof(HX_FT2.voice));
memcpy(HX_FT2.instr, core->instruments, sizeof(core->instruments));
memcpy(HX_FT2.pattern, core->patterns, sizeof(core->patterns));
memcpy(HX_FT2.patternNumRows, core->rows, sizeof(core->rows));
memcpy(HX_FT2.song.name, module->title, sizeof(module->title));
for (i = 0; i < module->instrument_count; ++i)
memcpy(HX_FT2.song.instrName[i + 1], module->instruments[i].name,
sizeof(module->instruments[i].name));
HX_FT2.song.songLength = module->song_length;
HX_FT2.song.songLoopStart = module->restart_position;
HX_FT2.song.numChannels = module->channel_count;
HX_FT2.song.BPM = module->initial_bpm;
HX_FT2.song.speed = HX_FT2.song.initialSpeed = module->initial_speed;
HX_FT2.song.globalVolume = 64;
HX_FT2.song.tick = 1;
memcpy(HX_FT2.song.orders, module->orders, sizeof(HX_FT2.song.orders));
HX_FT2.song.songPos = 0;
HX_FT2.song.pattNum = HX_FT2.song.orders[0];
HX_FT2.song.currNumRows = HX_FT2.patternNumRows[HX_FT2.song.pattNum];
HX_FT2.song.row = 0;
HX_FT2.song.curReplayerSongPos = 0;
HX_FT2.song.curReplayerPattNum = (uint8_t)HX_FT2.song.pattNum;
HX_FT2.song.curReplayerRow = 0;
HX_FT2.editor.BPM = HX_FT2.song.BPM;
HX_FT2.editor.speed = HX_FT2.song.speed;
HX_FT2.editor.globalVolume = 64;
HX_FT2.editor.editPattern = (uint16_t)HX_FT2.song.pattNum;
HX_FT2.editor.tmpPattern = (uint16_t)HX_FT2.song.pattNum;
HX_FT2.audio.linearPeriodsFlag = module->linear_periods;
HX_FT2.note2PeriodLUT = module->linear_periods ? linearPeriodLUT : amigaPeriodLUT;
resetChannels();
setMixerBPM(HX_FT2.song.BPM);
HX_FT2.playMode = PLAYMODE_IDLE;
HX_FT2.songPlaying = false;
HX_FT2.musicPaused = false;
HX_FT2.audio.tickSampleCounter = 0;
HX_FT2.audio.tickSampleCounterFrac = 0;
}

static void install_core_locked(const HxModule *module, const HxFt2Core *core)
{
install_decoder(module, core);
HX_FT2.audioPaused = false;
runtime.playback.normalization_gain = 1.0f;
runtime.normalization_pending = true;
runtime.play_pending = false;
runtime.playback.paused = false;
runtime.playback.end_pending = false;
runtime.playback.elapsed_frames = 0;
memset(runtime.playback.muted, 0, sizeof(runtime.playback.muted));
memset(runtime.playback.soloed, 0, sizeof(runtime.playback.soloed));
resetAudioDither();
}

static void init_private_decoder(HxFt2State *decoder, const HxLoadedTrack *track,
float *left, float *right)
{
decoder->hpcFreq.freq64 = hx_ft2_playback_state.hpcFreq.freq64;
decoder->config.specialFlags2 = hx_ft2_playback_state.config.specialFlags2;
decoder->audio.freq = hx_ft2_playback_state.audio.freq;
decoder->audio.interpolationType = hx_ft2_playback_state.audio.interpolationType;
decoder->audio.volumeRampingFlag = hx_ft2_playback_state.audio.volumeRampingFlag;
decoder->audio.fMixBufferL = left;
decoder->audio.fMixBufferR = right;
decoder->audio.locked = true;
hx_ft2_thread_state = decoder;
calcMiscReplayerVars();
calcReplayerVars(FT2_REF_AUDIO_RATE, decoder->audio.freq);
install_decoder(track->module, &track->core);
}

static void request_playback_locked(void)
{
if (runtime.normalization_pending) {
runtime.play_pending = true;
return;
}
if (runtime.playback.paused) {
runtime.playback.paused = false;
return;
}
if (!HX_FT2.songPlaying) {
HX_FT2.editor.songPos = HX_FT2.song.songPos;
startPlayingLocked(runtime.playback.repeat_pattern ? PLAYMODE_PATT : PLAYMODE_SONG, HX_FT2.song.row);
}
runtime.playback.end_pending = false;
}

static void CALLBACK normalization_worker(PTP_CALLBACK_INSTANCE instance, void *context,
PTP_WORK work)
{
HxLoadedTrack *track = context;
HxFt2State decoder = {0};
HxLoudnessScan scan = {0};
float left[HX_AUDIO_FRAMES] = {0};
float right[HX_AUDIO_FRAMES] = {0};
bool end_pending = false;
float gain;
(void)instance;
(void)work;

if (InterlockedCompareExchange(&track->normalization_cancelled, 0, 0) != 0)
return;
init_private_decoder(&decoder, track, left, right);
startPlayingLocked(PLAYMODE_SONG, 0);

while (scan.frames < HX_NORMALIZATION_MAX_FRAMES &&
InterlockedCompareExchange(&track->normalization_cancelled, 0, 0) == 0) {
unsigned frames = HX_AUDIO_FRAMES - scan.frames % HX_AUDIO_FRAMES;
if (decoder.audio.tickSampleCounter <= 0) {
if (end_pending)
break;
advance_audio_tick(&end_pending, false, NULL);
}
if (frames > (unsigned)decoder.audio.tickSampleCounter)
frames = (unsigned)decoder.audio.tickSampleCounter;
if (frames > HX_NORMALIZATION_MAX_FRAMES - scan.frames)
frames = HX_NORMALIZATION_MAX_FRAMES - scan.frames;
mix_channels((int32_t)frames);
hx_loudness_scan_add(&scan, left, right, frames, HX_FT2_MIX_SCALE);
memset(left, 0, frames * sizeof(left[0]));
memset(right, 0, frames * sizeof(right[0]));
decoder.audio.tickSampleCounter -= (int32_t)frames;
}
gain = hx_loudness_scan_gain(&scan);
hx_ft2_thread_state = NULL;

lockAudio();
if (InterlockedCompareExchange(&track->normalization_cancelled, 0, 0) == 0) {
track->normalization_gain = gain;
if (runtime.track == track) {
runtime.playback.normalization_gain = gain;
runtime.normalization_pending = false;
if (runtime.play_pending) {
runtime.play_pending = false;
request_playback_locked();
}
publish_snapshot_locked();
}
SetEvent(track->normalization_ready);
}
unlockAudio();
}

static void release_track(HxLoadedTrack *track)
{
if (track == NULL || InterlockedDecrement(&track->references) != 0)
return;
if (track->normalization_work != NULL) {
InterlockedExchange(&track->normalization_cancelled, 1);
WaitForThreadpoolWorkCallbacks(track->normalization_work, TRUE);
CloseThreadpoolWork(track->normalization_work);
}
if (track->normalization_ready != NULL)
CloseHandle(track->normalization_ready);
free_core(&track->core);
hx_free_module(track->module);
free(track);
}

static void cancel_export(void);

bool hx_player_init(HWND notify_window, wchar_t *error_text, size_t error_count)
{
LARGE_INTEGER frequency;
memset(&runtime, 0, sizeof(runtime));
memset(&hx_ft2_playback_state, 0, sizeof(hx_ft2_playback_state));
InitializeCriticalSection(&runtime.lock);
runtime.lock_initialized = true;
runtime.notify_window = notify_window;
runtime.playback.master_volume = 100;
runtime.playback.volume_boost = 0;
runtime.playback.normalization_gain = 1.0f;
runtime.stop_event = CreateEventW(NULL, TRUE, FALSE, NULL);
runtime.audio_event = CreateEventW(NULL, FALSE, FALSE, NULL);
runtime.ready_event = CreateEventW(NULL, TRUE, FALSE, NULL);
HX_FT2.audio.fMixBufferL = (float *)calloc(HX_AUDIO_FRAMES, sizeof(float));
HX_FT2.audio.fMixBufferR = (float *)calloc(HX_AUDIO_FRAMES, sizeof(float));
if (runtime.stop_event == NULL || runtime.audio_event == NULL ||
runtime.ready_event == NULL ||
HX_FT2.audio.fMixBufferL == NULL ||
HX_FT2.audio.fMixBufferR == NULL) {
runtime_set_error(error_text, error_count, L"Could not allocate audio synchronization or mix buffers.");
hx_player_shutdown();
return false;
}
if (QueryPerformanceFrequency(&frequency))
HX_FT2.hpcFreq.freq64 = (uint64_t)frequency.QuadPart;
else
HX_FT2.hpcFreq.freq64 = 10000000u;
HX_FT2.audio.freq = HX_AUDIO_RATE;
HX_FT2.audio.interpolationType = INTERPOLATION_LINEAR;
HX_FT2.audio.volumeRampingFlag = true;
calcPanningTable();
calcMiscReplayerVars();
calcReplayerVars(FT2_REF_AUDIO_RATE, HX_AUDIO_RATE);
setMixerBPM(125);
resetAudioDither();
publish_snapshot_locked();
runtime.audio_thread = CreateThread(NULL, 0, audio_thread_proc, NULL, 0, NULL);
if (runtime.audio_thread == NULL) {
runtime_set_error(error_text, error_count, L"Could not create the waveOut render thread.");
hx_player_shutdown();
return false;
}
if (WaitForSingleObject(runtime.ready_event, 10000) != WAIT_OBJECT_0 || !runtime.audio_ok) {
runtime_set_error(error_text, error_count, L"%ls", runtime.audio_error[0] != L'\0' ?
runtime.audio_error : L"Audio device initialization timed out.");
hx_player_shutdown();
return false;
}
return true;
}

void hx_player_shutdown(void)
{
HxLoadedTrack *track = NULL;
if (runtime.stop_event != NULL)
SetEvent(runtime.stop_event);
cancel_export();
if (runtime.lock_initialized) {
lockAudio();
track = runtime.track;
runtime.track = NULL;
runtime.play_pending = false;
unlockAudio();
}
release_track(track);
if (runtime.audio_thread != NULL) {
(void)WaitForSingleObject(runtime.audio_thread, 10000);
CloseHandle(runtime.audio_thread);
runtime.audio_thread = NULL;
}
if (runtime.ready_event != NULL) { CloseHandle(runtime.ready_event); runtime.ready_event = NULL; }
if (runtime.audio_event != NULL) { CloseHandle(runtime.audio_event); runtime.audio_event = NULL; }
if (runtime.stop_event != NULL) { CloseHandle(runtime.stop_event); runtime.stop_event = NULL; }
free(HX_FT2.audio.fMixBufferL);
free(HX_FT2.audio.fMixBufferR);
HX_FT2.audio.fMixBufferL = HX_FT2.audio.fMixBufferR = NULL;
if (runtime.lock_initialized) {
DeleteCriticalSection(&runtime.lock);
runtime.lock_initialized = false;
}
}

bool hx_player_load(const wchar_t *path, wchar_t *error_text, size_t error_count)
{
HANDLE file;
LARGE_INTEGER file_size;
uint8_t *data;
DWORD bytes_read;
HxModule *module;
HxLoadedTrack *track;
HxLoadedTrack *old_track;
if (path == NULL || path[0] == L'\0') {
runtime_set_error(error_text, error_count, L"No XM file was selected.");
return false;
}
file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
if (file == INVALID_HANDLE_VALUE) {
runtime_set_error(error_text, error_count, L"Could not open the XM file (Windows error %lu).",
GetLastError());
return false;
}
if (!GetFileSizeEx(file, &file_size) || file_size.QuadPart <= 0 ||
file_size.QuadPart > HX_MAX_FILE_SIZE || file_size.QuadPart > UINT32_MAX) {
CloseHandle(file);
runtime_set_error(error_text, error_count, L"XM file size is invalid or exceeds 512 MiB.");
return false;
}
data = (uint8_t *)malloc((size_t)file_size.QuadPart);
if (data == NULL) {
CloseHandle(file);
runtime_set_error(error_text, error_count, L"Not enough memory to read the XM file.");
return false;
}
if (!ReadFile(file, data, (DWORD)file_size.QuadPart, &bytes_read, NULL) ||
bytes_read != (DWORD)file_size.QuadPart) {
DWORD error = GetLastError();
CloseHandle(file);
free(data);
runtime_set_error(error_text, error_count,
L"Could not read the complete XM file (Windows error %lu).", error);
return false;
}
CloseHandle(file);
module = hx_parse_module(data, (size_t)file_size.QuadPart, path,
error_text, error_count);
free(data);
if (module == NULL)
return false;
track = calloc(1, sizeof(*track));
if (track == NULL) {
hx_free_module(module);
runtime_set_error(error_text, error_count, L"Not enough memory to load the XM.");
return false;
}
track->references = 1;
track->module = module;
if (!build_core(module, &track->core, error_text, error_count)) {
release_track(track);
return false;
}
track->normalization_ready = CreateEventW(NULL, TRUE, FALSE, NULL);
track->normalization_work = CreateThreadpoolWork(normalization_worker, track, NULL);
if (track->normalization_ready == NULL || track->normalization_work == NULL) {
runtime_set_error(error_text, error_count, L"Could not initialize the XM decoder.");
release_track(track);
return false;
}

lockAudio();
old_track = runtime.track;
runtime.track = track;
install_core_locked(module, &track->core);
publish_snapshot_locked();
unlockAudio();
SubmitThreadpoolWork(track->normalization_work);
release_track(old_track);
return true;
}

const HxModule *hx_player_module(void)
{
return runtime.track != NULL ? runtime.track->module : NULL;
}

void hx_player_get_snapshot(HxPlaybackSnapshot *snapshot)
{
unsigned attempt;
if (snapshot == NULL)
return;
for (attempt = 0; attempt < 8; ++attempt) {
LONG index = InterlockedCompareExchange(&runtime.published_index, 0, 0);
HxPublishedSnapshot *published = &runtime.published[index];
LONG before = InterlockedCompareExchange(&published->sequence, 0, 0);
LONG after;
if ((before & 1) != 0)
continue;
MemoryBarrier();
memcpy(snapshot, &published->data, sizeof(*snapshot));
MemoryBarrier();
after = InterlockedCompareExchange(&published->sequence, 0, 0);
if (before == after && (after & 1) == 0)
return;
}
memset(snapshot, 0, sizeof(*snapshot));
}

void hx_player_play(void)
{
lockAudio();
if (runtime.track != NULL)
request_playback_locked();
publish_snapshot_locked();
unlockAudio();
}

void hx_player_pause_toggle(void)
{
lockAudio();
if (HX_FT2.songPlaying)
runtime.playback.paused = !runtime.playback.paused;
publish_snapshot_locked();
unlockAudio();
}

static void reset_song_state(HxPlaybackState *playback, const HxModule *module)
{
stopVoices();
HX_FT2.playMode = PLAYMODE_IDLE;
HX_FT2.songPlaying = false;
playback->paused = false;
playback->end_pending = false;
playback->elapsed_frames = 0;
HX_FT2.song.speed = HX_FT2.song.initialSpeed;
HX_FT2.song.BPM = module->initial_bpm;
HX_FT2.song.globalVolume = 64;
HX_FT2.song.playbackSeconds = 0;
HX_FT2.song.playbackSecondsFrac = 0;
HX_FT2.song.tick = 1;
HX_FT2.editor.songPos = 0;
HX_FT2.editor.row = 0;
setSongPos(0, 0, RESET_SONG_TICK);
HX_FT2.song.curReplayerSongPos = 0;
HX_FT2.song.curReplayerPattNum = (uint8_t)HX_FT2.song.pattNum;
HX_FT2.song.curReplayerRow = 0;
HX_FT2.song.curReplayerTick = 0;
setMixerBPM(HX_FT2.song.BPM);
HX_FT2.audio.tickSampleCounter = 0;
HX_FT2.audio.tickSampleCounterFrac = 0;
}

void hx_player_stop(void)
{
lockAudio();
runtime.play_pending = false;
if (runtime.track != NULL)
reset_song_state(&runtime.playback, runtime.track->module);
publish_snapshot_locked();
unlockAudio();
}

void hx_player_restart(void)
{
lockAudio();
if (runtime.track != NULL) {
reset_song_state(&runtime.playback, runtime.track->module);
request_playback_locked();
}
publish_snapshot_locked();
unlockAudio();
}

void hx_player_seek_order(int order)
{
bool keep_playing;
const HxModule *module = hx_player_module();
if (module == NULL)
return;
lockAudio();
keep_playing = HX_FT2.songPlaying;
order = CLAMP(order, 0, module->song_length - 1);
stopVoices();
setNewSongPos(order);
HX_FT2.editor.songPos = (int16_t)order;
HX_FT2.song.curReplayerSongPos = (uint8_t)order;
HX_FT2.song.curReplayerPattNum = (uint8_t)HX_FT2.song.pattNum;
HX_FT2.song.curReplayerRow = 0;
HX_FT2.audio.tickSampleCounter = 0;
HX_FT2.audio.tickSampleCounterFrac = 0;
HX_FT2.songPlaying = keep_playing;
runtime.playback.paused = false;
runtime.playback.end_pending = false;
publish_snapshot_locked();
unlockAudio();
}

void hx_player_previous_order(void)
{
hx_player_seek_order(HX_FT2.song.songPos > 0 ? HX_FT2.song.songPos - 1 : 0);
}

void hx_player_next_order(void)
{
int next = HX_FT2.song.songPos + 1;
const HxModule *module = hx_player_module();
if (module != NULL && next >= module->song_length)
next = module->song_length - 1;
hx_player_seek_order(next);
}

void hx_player_set_repeat_song(bool enabled)
{
lockAudio();
runtime.playback.repeat_song = enabled;
if (enabled)
runtime.playback.end_pending = false;
publish_snapshot_locked();
unlockAudio();
}

void hx_player_set_repeat_pattern(bool enabled)
{
lockAudio();
runtime.playback.repeat_pattern = enabled;
if (HX_FT2.songPlaying)
HX_FT2.playMode = enabled ? PLAYMODE_PATT : PLAYMODE_SONG;
publish_snapshot_locked();
unlockAudio();
}

void hx_player_toggle_mute(unsigned index)
{
lockAudio();
if (runtime.track != NULL && index < runtime.track->module->channel_count) {
runtime.playback.muted[index] = !runtime.playback.muted[index];
apply_channel_modes_locked();
}
publish_snapshot_locked();
unlockAudio();
}

void hx_player_toggle_solo(unsigned index)
{
lockAudio();
if (runtime.track != NULL && index < runtime.track->module->channel_count) {
runtime.playback.soloed[index] = !runtime.playback.soloed[index];
apply_channel_modes_locked();
}
publish_snapshot_locked();
unlockAudio();
}

void hx_player_clear_mutes_and_solos(void)
{
lockAudio();
memset(runtime.playback.muted, 0, sizeof(runtime.playback.muted));
memset(runtime.playback.soloed, 0, sizeof(runtime.playback.soloed));
apply_channel_modes_locked();
publish_snapshot_locked();
unlockAudio();
}

void hx_player_set_master_volume(unsigned volume)
{
if (volume > 100)
volume = 100;
lockAudio();
runtime.playback.master_volume = (uint16_t)volume;
publish_snapshot_locked();
unlockAudio();
}

void hx_player_set_volume_boost(unsigned volume_boost)
{
if (volume_boost > 200)
volume_boost = 200;
lockAudio();
runtime.playback.volume_boost = (uint16_t)volume_boost;
publish_snapshot_locked();
unlockAudio();
}

static bool write_export_frame(HxExportJob *job, HxMp4Encoder *encoder,
const HxPlaybackSnapshot *snapshot, uint64_t frame, const int16_t *audio_samples,
unsigned audio_frames)
{
const uint32_t *pixels;
int progress;
if (WaitForSingleObject(job->cancelled, 0) == WAIT_OBJECT_0)
return false;
pixels = render_export_display(job->display, job->track->module, snapshot, frame);
if (!hx_mp4_encoder_video(encoder, pixels) ||
!hx_mp4_encoder_audio(encoder, audio_samples, audio_frames))
return false;
progress = (int)((frame + 1) * 100.0 / job->total_frames);
InterlockedExchange(&job->progress, progress < 99 ? progress : 99);
return true;
}

static bool write_export_hold(HxExportJob *job, HxMp4Encoder *encoder,
HxPlaybackState *playback, uint64_t *frame)
{
const int16_t silence[HX_EXPORT_FRAME_SAMPLES * 2] = {0};
HxPlaybackSnapshot snapshot;
unsigned i;
for (i = 0; i < HX_EXPORT_HOLD_FRAMES; ++i) {
update_mix_visual(playback, NULL, 0);
fill_playback_snapshot(playback, job->track->module, &snapshot);
if (!write_export_frame(job, encoder, &snapshot, (*frame)++, silence, HX_EXPORT_FRAME_SAMPLES))
return false;
}
return true;
}

static bool write_export_playthrough(HxExportJob *job, HxMp4Encoder *encoder,
HxPlaybackState *playback, HxMp4Timeline *timeline, uint64_t *frame)
{
HxMp4TimelineResult result;
int16_t audio_samples[HX_EXPORT_FRAME_SAMPLES * 2];
startPlayingLocked(PLAYMODE_SONG, 0);
for (;;) {
HxPlaybackSnapshot snapshot;
unsigned position = 0;
result = prepare_audio_tick(playback, timeline);
if (result != HX_MP4_TIMELINE_CONTINUE)
break;


fill_playback_snapshot(playback, job->track->module, &snapshot);
while (position < HX_EXPORT_FRAME_SAMPLES && result == HX_MP4_TIMELINE_CONTINUE) {
unsigned count = HX_EXPORT_FRAME_SAMPLES - position;
if (count > HX_AUDIO_FRAMES)
count = HX_AUDIO_FRAMES;
position += render_mix(playback, audio_samples + position * 2, count, timeline, &result);
}
if (result == HX_MP4_TIMELINE_NO_MEMORY)
break;
if (!write_export_frame(job, encoder, &snapshot, (*frame)++, audio_samples, position))
return false;
if (result == HX_MP4_TIMELINE_END)
break;
}
if (result == HX_MP4_TIMELINE_NO_MEMORY) {
runtime_set_error(job->error, 512, L"Not enough memory to track the XM arrangement during export.");
return false;
}
return true;
}

static bool count_export_frames(HxExportJob *job, HxPlaybackState *playback)
{
HxMp4Timeline timeline = {0};
HxMp4TimelineResult result = HX_MP4_TIMELINE_CONTINUE;
uint64_t samples = 0;
startPlayingLocked(PLAYMODE_SONG, 0);

while (WaitForSingleObject(job->cancelled, 0) != WAIT_OBJECT_0) {
result = prepare_audio_tick(playback, &timeline);
if (result != HX_MP4_TIMELINE_CONTINUE)
break;
samples += (unsigned)HX_FT2.audio.tickSampleCounter;
HX_FT2.audio.tickSampleCounter = 0;
}
hx_mp4_timeline_free(&timeline);
if (result == HX_MP4_TIMELINE_NO_MEMORY)
runtime_set_error(job->error, 512, L"Not enough memory to track the XM arrangement during export.");
if (result != HX_MP4_TIMELINE_END)
return false;
job->total_frames = 2 * HX_EXPORT_HOLD_FRAMES + samples / HX_EXPORT_FRAME_SAMPLES +
(samples % HX_EXPORT_FRAME_SAMPLES != 0);
return true;
}

static DWORD WINAPI export_worker(void *parameter)
{
HxExportJob *job = parameter;
HxMp4Encoder encoder = {0};
HxMp4Timeline timeline = {0};
HxFt2State decoder = {0};
HxPlaybackState playback = {0};
float left[HX_AUDIO_FRAMES] = {0}, right[HX_AUDIO_FRAMES] = {0};
HANDLE waits[] = {job->cancelled, job->track->normalization_ready};
uint64_t frame = 0;
DWORD wait = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
if (wait != WAIT_OBJECT_0 + 1) {
if (wait != WAIT_OBJECT_0)
runtime_set_error(job->error, 512, L"Could not wait for XM normalization.");
goto done;
}
export_playback = &playback;
init_private_decoder(&decoder, job->track, left, right);
if (!count_export_frames(job, &playback))
goto done;
memset(&decoder, 0, sizeof(decoder));
memset(&playback, 0, sizeof(playback));
playback.master_volume = 100;
playback.normalization_gain = job->track->normalization_gain;
init_private_decoder(&decoder, job->track, left, right);
if (!hx_mp4_encoder_open(&encoder, job->path, job->cancelled, job->error, 512))
goto done;
InterlockedExchange(&job->progress, 0);
if (write_export_hold(job, &encoder, &playback, &frame) &&
write_export_playthrough(job, &encoder, &playback, &timeline, &frame)) {

playback.end_pending = true;
advance_audio_tick(&playback.end_pending, false, playback.trigger_serial);
if (write_export_hold(job, &encoder, &playback, &frame)) {
InterlockedExchange(&job->progress, HX_EXPORT_FINALIZING);
job->completed = hx_mp4_encoder_finish(&encoder, job->error, 512);
}
}
if (job->error[0] == L'\0' && encoder.write_error != ERROR_SUCCESS &&
WaitForSingleObject(job->cancelled, 0) != WAIT_OBJECT_0)
(void)hx_mp4_encoder_finish(&encoder, job->error, 512);

done:
hx_ft2_thread_state = NULL;
export_playback = NULL;
hx_mp4_timeline_free(&timeline);
hx_mp4_encoder_close(&encoder);
if (job->notify_window != NULL && WaitForSingleObject(job->cancelled, 0) != WAIT_OBJECT_0)
(void)PostMessageW(job->notify_window, WM_EXPORT_FINISHED, 0, 0);
return 0;
}

static void free_export_job(HxExportJob *job)
{
if (job->thread != NULL)
CloseHandle(job->thread);
if (job->cancelled != NULL)
CloseHandle(job->cancelled);
destroy_export_display(job->display);
release_track(job->track);
free(job);
}

bool hx_player_export_busy(void)
{
return runtime.export_job != NULL;
}

static int hx_player_export_progress(void)
{
HxExportJob *job = runtime.export_job;
return job != NULL ? (int)InterlockedCompareExchange(&job->progress, 0, 0) : HX_EXPORT_INACTIVE;
}

bool hx_player_export(const wchar_t *path, wchar_t *error, size_t count)
{
HxExportJob *job;
size_t length = path != NULL ? wcslen(path) : 0;
if (runtime.track == NULL || runtime.export_job != NULL) {
runtime_set_error(error, count, L"Load an XM and wait for any active export to finish.");
return false;
}
if (length == 0 || length >= sizeof(job->path) / sizeof(job->path[0])) {
runtime_set_error(error, count, L"The MP4 destination path is invalid.");
return false;
}
job = calloc(1, sizeof(*job));
if (job == NULL) {
runtime_set_error(error, count, L"Not enough memory to start the MP4 export.");
return false;
}
wmemcpy(job->path, path, length + 1);
job->display = create_export_display();
job->cancelled = CreateEventW(NULL, TRUE, FALSE, NULL);
job->notify_window = runtime.notify_window;
job->progress = HX_EXPORT_PREPARING;
if (job->display == NULL || job->cancelled == NULL) {
runtime_set_error(error, count, L"Could not allocate the MP4 export renderer.");
free_export_job(job);
return false;
}
job->track = runtime.track;
InterlockedIncrement(&job->track->references);
job->thread = CreateThread(NULL, 0, export_worker, job, 0, NULL);
if (job->thread == NULL) {
runtime_set_error(error, count, L"Could not start the MP4 export worker.");
free_export_job(job);
return false;
}
runtime.export_job = job;
return true;
}

void hx_player_export_finish(void)
{
HxExportJob *job = runtime.export_job;
wchar_t error[512];
bool completed;
if (job == NULL)
return;
(void)WaitForSingleObject(job->thread, INFINITE);
memcpy(error, job->error, sizeof(error));
completed = job->completed;
runtime.export_job = NULL;
free_export_job(job);
if (error[0] != L'\0')
MessageBoxW(runtime.notify_window, error, L"HyperXMPlayer - MP4 export error", MB_OK | MB_ICONERROR);
else if (completed && runtime.notify_window != NULL)
MessageBoxW(runtime.notify_window, L"MP4 export is complete.", L"MP4 Export", MB_OK | MB_ICONINFORMATION);
}

static void cancel_export(void)
{
HxExportJob *job = runtime.export_job;
if (job == NULL)
return;
SetEvent(job->cancelled);
(void)WaitForSingleObject(job->thread, INFINITE);
runtime.export_job = NULL;
free_export_job(job);
}


void resetPlaybackTime(void)
{
HX_FT2.song.playbackSeconds = 0;
HX_FT2.song.playbackSecondsFrac = 0;
if (export_playback != NULL)
export_playback->elapsed_frames = 0;
else if (hx_ft2_thread_state == NULL)
runtime.playback.elapsed_frames = 0;
}
void freeWindowedSincTables(void) { }
void showErrorMsgBox(const char *fmt, ...) { (void)fmt; }
void checkMarkLimits(void) { }
void updateSampleEditorSample(void) { }
void drawSampleC4Hz(void) { }
void updateAdvEdit(void) { }
void updateNewInstrument(void) { }
void updateNewSample(void) { }
void updateTextBoxPointers(void) { }
void setConfigAudioRadioButtonStates(void) { }
void setScrollBarEnd(uint16_t id, uint32_t end) { (void)id; (void)end; }
void setScrollBarPageLength(uint16_t id, uint32_t length) { (void)id; (void)length; }
void setScrollBarPos(uint16_t id, uint32_t pos, bool trigger) { (void)id; (void)pos; (void)trigger; }
void showScrollBar(uint16_t id) { (void)id; }
void hideScrollBar(uint16_t id) { (void)id; }
void showPushButton(uint16_t id) { (void)id; }
void hidePushButton(uint16_t id) { (void)id; }
uint8_t getMaxVisibleChannels(void) { return MAX_CHANNELS; }
void pbSwapInstrBank(void) { }
void killPatternIfUnused(uint16_t pattNum) { (void)pattNum; }
void freeSmpData(sample_t *sample)
{
if (sample == NULL)
return;
free(sample->origDataPtr);
sample->origDataPtr = sample->dataPtr = NULL;
sample->isFixed = false;
}















#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define HX_FFT_SIZE HX_MIX_SAMPLES
#define HX_SPECTRUM_BANDS 32
#define HX_RADIAL_BANDS 48
#define HX_SAMPLE_PREVIEW 512
#define HX_RADIAL_STAR_COUNT 240
#define HX_BACKGROUND_STAR_COUNT 480
#define HX_MAX_STAR_COUNT HX_BACKGROUND_STAR_COUNT
#define HX_STAR_REFERENCE_WIDTH 208.0f
#define HX_PI 3.14159265358979323846
#define HX_FT2_DISPLAY_GAIN (10.0f / 32.0f)

typedef struct HxCanvas {
uint32_t *pixels;
int width;
int height;
} HxCanvas;

typedef struct HxStar {
float x;
float y;
float z;
float speed;
float brightness;
float size;
} HxStar;

typedef struct HxStarfield {
HxStar stars[HX_MAX_STAR_COUNT];
unsigned count;
int width;
int height;
bool ready;
} HxStarfield;

typedef struct HxVisualizerState {
bool fft_ready;
double window[HX_FFT_SIZE];
double real[HX_FFT_SIZE];
double imaginary[HX_FFT_SIZE];
double magnitudes[HX_FFT_SIZE / 2];
int spectrum_edges[HX_SPECTRUM_BANDS + 1];
int radial_edges[HX_RADIAL_BANDS + 1];
double spectrum_eq[HX_SPECTRUM_BANDS];
float spectrum[HX_SPECTRUM_BANDS];
float radial[HX_RADIAL_BANDS];
float radial_energy;
float radial_bass;
float radial_treble;
float beat_flash;
float agc_gain;
float vu_level;
float vu_reference_level;
const HxModule *vu_module;
double rotation;
uint32_t last_audio_serial;
bool have_audio_serial;
ULONGLONG last_frame_ms;

const HxModule *sample_module;
unsigned sample_slot;
unsigned sample_instrument;
unsigned sample_index;
ULONGLONG next_sample_ms;
int16_t preview_min[HX_SAMPLE_PREVIEW];
int16_t preview_max[HX_SAMPLE_PREVIEW];
char sample_label[96];

HxStarfield radial_stars;
HxStarfield background_stars;
uint32_t random_state;
} HxVisualizerState;

static HxVisualizerState live_visualizers;
static _Thread_local HxVisualizerState *render_visualizers;
#define visualizers (*(render_visualizers != NULL ? render_visualizers : &live_visualizers))

struct HxExportDisplay {
AppState player;
HxVisualizerState effects;
};

static float clamp_f(float value, float low, float high)
{
if (value < low) return low;
if (value > high) return high;
return value;
}

static double clamp_d(double value, double low, double high)
{
if (value < low) return low;
if (value > high) return high;
return value;
}

static float lerp_f(float a, float b, float amount)
{
return a + ((b - a) * amount);
}

static bool rect_contains(const RECT *clip, int x, int y)
{
return x >= clip->left && x < clip->right &&
y >= clip->top && y < clip->bottom;
}

static void put_pixel(HxCanvas *canvas, const RECT *clip, int x, int y,
uint32_t color)
{
if (canvas == NULL || canvas->pixels == NULL ||
x < 0 || y < 0 || x >= canvas->width || y >= canvas->height ||
!rect_contains(clip, x, y))
return;
canvas->pixels[(size_t)y * (size_t)canvas->width + (size_t)x] = color;
}

static void blend_pixel(HxCanvas *canvas, const RECT *clip, int x, int y,
uint32_t color, unsigned alpha)
{
uint32_t old;
unsigned inverse;
unsigned red;
unsigned green;
unsigned blue;
if (canvas == NULL || canvas->pixels == NULL || alpha == 0 ||
x < 0 || y < 0 || x >= canvas->width || y >= canvas->height ||
!rect_contains(clip, x, y))
return;
if (alpha > 255) alpha = 255;
old = canvas->pixels[(size_t)y * (size_t)canvas->width + (size_t)x];
inverse = 255u - alpha;
red = ((((old >> 16) & 255u) * inverse) +
(((color >> 16) & 255u) * alpha)) / 255u;
green = ((((old >> 8) & 255u) * inverse) +
(((color >> 8) & 255u) * alpha)) / 255u;
blue = (((old & 255u) * inverse) + ((color & 255u) * alpha)) / 255u;
canvas->pixels[(size_t)y * (size_t)canvas->width + (size_t)x] =
(red << 16) | (green << 8) | blue;
}

static void fill_clipped(HxCanvas *canvas, const RECT *clip,
int x, int y, int width, int height, uint32_t color)
{
int left = x > clip->left ? x : clip->left;
int top = y > clip->top ? y : clip->top;
int right = x + width < clip->right ? x + width : clip->right;
int bottom = y + height < clip->bottom ? y + height : clip->bottom;
int yy;
if (canvas == NULL || canvas->pixels == NULL || width <= 0 || height <= 0)
return;
if (left < 0) left = 0;
if (top < 0) top = 0;
if (right > canvas->width) right = canvas->width;
if (bottom > canvas->height) bottom = canvas->height;
for (yy = top; yy < bottom; ++yy) {
uint32_t *row = canvas->pixels + (size_t)yy * (size_t)canvas->width;
int xx;
for (xx = left; xx < right; ++xx)
row[xx] = color;
}
}

static uint32_t scale_color(uint32_t color, float scale)
{
unsigned red;
unsigned green;
unsigned blue;
scale = clamp_f(scale, 0.0f, 1.5f);
red = (unsigned)clamp_f((float)((color >> 16) & 255u) * scale, 0.0f, 255.0f);
green = (unsigned)clamp_f((float)((color >> 8) & 255u) * scale, 0.0f, 255.0f);
blue = (unsigned)clamp_f((float)(color & 255u) * scale, 0.0f, 255.0f);
return (red << 16) | (green << 8) | blue;
}

static void visualizer_draw_line(HxCanvas *canvas, const RECT *clip,
int x0, int y0, int x1, int y1, uint32_t color, int thickness,
unsigned alpha)
{
int dx = abs(x1 - x0);
int sx = x0 < x1 ? 1 : -1;
int dy = -abs(y1 - y0);
int sy = y0 < y1 ? 1 : -1;
int error = dx + dy;
int radius = thickness > 1 ? thickness / 2 : 0;
for (;;) {
int yy;
for (yy = -radius; yy <= radius; ++yy) {
int xx;
for (xx = -radius; xx <= radius; ++xx) {
if (alpha >= 255)
put_pixel(canvas, clip, x0 + xx, y0 + yy, color);
else
blend_pixel(canvas, clip, x0 + xx, y0 + yy, color, alpha);
}
}
if (x0 == x1 && y0 == y1)
break;
{
int twice = error * 2;
if (twice >= dy) {
error += dy;
x0 += sx;
}
if (twice <= dx) {
error += dx;
y0 += sy;
}
}
}
}

static int reverse_bits(int value, int bits)
{
int result = 0;
int i;
for (i = 0; i < bits; ++i) {
result = (result * 2) + (value & 1);
value >>= 1;
}
return result;
}

static void fft_inplace(double *real, double *imaginary, int count)
{
int bits = 0;
int temporary = count;
int i;
while (temporary > 1) {
++bits;
temporary >>= 1;
}
for (i = 0; i < count; ++i) {
int other = reverse_bits(i, bits);
if (other > i) {
double tr = real[i];
double ti = imaginary[i];
real[i] = real[other];
imaginary[i] = imaginary[other];
real[other] = tr;
imaginary[other] = ti;
}
}
{
int length;
for (length = 2; length <= count; length *= 2) {
double angle = -2.0 * HX_PI / (double)length;
double step_cos = cos(angle);
double step_sin = sin(angle);
int base;
for (base = 0; base < count; base += length) {
double wave_cos = 1.0;
double wave_sin = 0.0;
int half = length / 2;
int index;
for (index = 0; index < half; ++index) {
double upper_real = real[base + index];
double upper_imaginary = imaginary[base + index];
double lower_real =
(real[base + index + half] * wave_cos) -
(imaginary[base + index + half] * wave_sin);
double lower_imaginary =
(real[base + index + half] * wave_sin) +
(imaginary[base + index + half] * wave_cos);
double next_cos;
double next_sin;
real[base + index] = upper_real + lower_real;
imaginary[base + index] = upper_imaginary + lower_imaginary;
real[base + index + half] = upper_real - lower_real;
imaginary[base + index + half] =
upper_imaginary - lower_imaginary;
next_cos = (wave_cos * step_cos) - (wave_sin * step_sin);
next_sin = (wave_cos * step_sin) + (wave_sin * step_cos);
wave_cos = next_cos;
wave_sin = next_sin;
}
}
}
}
}

static int hz_to_bin(double frequency)
{
int bin = (int)floor((frequency / (double)HX_OUTPUT_RATE) *
(double)HX_FFT_SIZE + 0.5);
if (bin < 1) bin = 1;
if (bin > HX_FFT_SIZE / 2) bin = HX_FFT_SIZE / 2;
return bin;
}

static void build_log_edges(int *edges, int bands, double minimum,
double maximum)
{
double log_minimum = log(minimum);
double log_maximum = log(maximum);
int i;
for (i = 0; i <= bands; ++i) {
double amount = (double)i / (double)bands;
edges[i] = hz_to_bin(exp(log_minimum +
((log_maximum - log_minimum) * amount)));
}
}

static void ensure_fft(void)
{
int i;
if (visualizers.fft_ready)
return;
for (i = 0; i < HX_FFT_SIZE; ++i) {
visualizers.window[i] = 0.5 * (1.0 - cos((2.0 * HX_PI * (double)i) /
(double)(HX_FFT_SIZE - 1)));
}
build_log_edges(visualizers.spectrum_edges, HX_SPECTRUM_BANDS,
80.0, 11000.0);
build_log_edges(visualizers.radial_edges, HX_RADIAL_BANDS,
50.0, 9000.0);
for (i = 0; i < HX_SPECTRUM_BANDS; ++i) {
double amount = (double)i / (double)(HX_SPECTRUM_BANDS - 1);
visualizers.spectrum_eq[i] = 0.24 + ((0.50 - 0.24) * amount);
}
visualizers.agc_gain = 1.0f;
visualizers.fft_ready = true;
}

static double band_average(const int *edges, int index)
{
int first = edges[index];
int last = edges[index + 1] - 1;
int count = 0;
double sum = 0.0;
int bin;
if (last < first) last = first;
if (last > HX_FFT_SIZE / 2) last = HX_FFT_SIZE / 2;
for (bin = first; bin <= last; ++bin) {
sum += visualizers.magnitudes[bin - 1];
++count;
}
return count > 0 ? sum / (double)count : 0.0;
}

static double band_peak_average(const int *edges, int index)
{
int first = edges[index];
int last = edges[index + 1] - 1;
int count = 0;
double sum = 0.0;
double peak = 0.0;
int bin;
if (last < first) last = first;
if (last > HX_FFT_SIZE / 2) last = HX_FFT_SIZE / 2;
for (bin = first; bin <= last; ++bin) {
double magnitude = visualizers.magnitudes[bin - 1];
sum += magnitude;
if (magnitude > peak) peak = magnitude;
++count;
}
return (peak * 0.65) + ((count > 0 ? sum / (double)count : 0.0) * 0.35);
}

static void update_fft_bars(const HxPlaybackSnapshot *snapshot, double dt)
{
bool playing = snapshot != NULL && snapshot->loaded && snapshot->playing &&
!snapshot->paused;
float mean_raw = 0.0f;
float frame_energy = 0.0f;
float bass = 0.0f;
float treble = 0.0f;
int i;
ensure_fft();
for (i = 0; i < HX_FFT_SIZE; ++i) {
double mono = snapshot == NULL ? 0.0 :
(double)snapshot->mix_mono[i] / 32768.0;
visualizers.real[i] = mono * visualizers.window[i];
visualizers.imaginary[i] = 0.0;
}
fft_inplace(visualizers.real, visualizers.imaginary, HX_FFT_SIZE);
for (i = 0; i < HX_FFT_SIZE / 2; ++i) {
double real = visualizers.real[i];
double imaginary = visualizers.imaginary[i];
visualizers.magnitudes[i] = sqrt((real * real) +
(imaginary * imaginary)) + 1.0e-12;
}

for (i = 0; i < HX_SPECTRUM_BANDS; ++i) {
double raw = band_peak_average(visualizers.spectrum_edges, i);
float target;
raw *= visualizers.spectrum_eq[i];
raw = log(1.0 + (raw * 3.0)) / log(4.0);
target = (float)clamp_d(raw * 0.38, 0.0, 1.0);
if (!playing) target = 0.0f;
if (target > visualizers.spectrum[i])
visualizers.spectrum[i] = lerp_f(visualizers.spectrum[i], target, 0.68f);
else
visualizers.spectrum[i] = lerp_f(visualizers.spectrum[i], target, 0.24f);
}

if (playing) {
for (i = 20; i < HX_RADIAL_BANDS; ++i)
mean_raw += log10f(1.0f + ((float)band_average(
visualizers.radial_edges, i) * 4.2f));
mean_raw /= (float)(HX_RADIAL_BANDS - 20);
{
float target_gain = mean_raw > 0.0001f ? 0.18f / mean_raw : 1.0f;
target_gain = clamp_f(target_gain, 0.16f, 3.2f);
visualizers.agc_gain = lerp_f(visualizers.agc_gain, target_gain, 0.45f);
}
}
for (i = 0; i < HX_RADIAL_BANDS; ++i) {
float raw = log10f(1.0f + ((float)band_average(
visualizers.radial_edges, i) * 4.2f));
float high = (float)i / (float)(HX_RADIAL_BANDS - 1);
float high_boost = 1.0f + (powf(high, 1.8f) * 1.0f);
float target = playing ? raw * visualizers.agc_gain * high_boost : 0.0f;
target = powf(clamp_f(target, 0.0f, 1.0f), 1.10f);
if (i < HX_RADIAL_BANDS / 5)
target *= 1.12f;
target = clamp_f(target, 0.0f, 1.0f);
if (target > visualizers.radial[i])
visualizers.radial[i] = lerp_f(visualizers.radial[i], target,
i < 20 ? 1.0f : 0.98f);
else
visualizers.radial[i] = lerp_f(visualizers.radial[i], target, 0.82f);
visualizers.radial[i] -= (float)(dt * 3.96);
if (visualizers.radial[i] < 0.0f) visualizers.radial[i] = 0.0f;
frame_energy += visualizers.radial[i];
}
frame_energy /= (float)HX_RADIAL_BANDS;
for (i = 0; i < HX_RADIAL_BANDS / 6; ++i)
bass += visualizers.radial[i];
bass /= (float)(HX_RADIAL_BANDS / 6);
for (i = (HX_RADIAL_BANDS * 3) / 4; i < HX_RADIAL_BANDS; ++i)
treble += visualizers.radial[i];
treble /= (float)(HX_RADIAL_BANDS - ((HX_RADIAL_BANDS * 3) / 4));
{
float old_bass = visualizers.radial_bass;
visualizers.radial_energy = lerp_f(visualizers.radial_energy,
playing ? clamp_f(frame_energy, 0.0f, 1.0f) : 0.0f,
playing ? 0.72f : 0.55f);
visualizers.radial_bass = lerp_f(visualizers.radial_bass,
playing ? clamp_f(bass, 0.0f, 1.0f) : 0.0f,
playing ? 0.82f : 0.60f);
visualizers.radial_treble = lerp_f(visualizers.radial_treble,
playing ? clamp_f(treble, 0.0f, 1.0f) : 0.0f,
playing ? 0.72f : 0.55f);
if (playing && visualizers.radial_bass - old_bass > 0.012f &&
visualizers.radial_bass > 0.03f)
visualizers.beat_flash = 1.0f;
}
visualizers.beat_flash *= 0.72f;
}

static unsigned random_u32(void)
{
visualizers.random_state = visualizers.random_state * 1664525u + 1013904223u;
return visualizers.random_state;
}

static float random_unit(void)
{
return (float)((random_u32() >> 8) & 0x00FFFFFFu) /
(float)0x01000000u;
}

static float random_range(float low, float high)
{
return low + ((high - low) * random_unit());
}

static void reset_star(HxStarfield *field, unsigned index)
{
HxStar *star = &field->stars[index];
float speed_scale = (float)field->width / HX_STAR_REFERENCE_WIDTH;
star->x = random_range((float)-field->width, (float)field->width);
star->y = random_range((float)-field->height, (float)field->height);
star->z = random_range(1.0f, (float)field->width);
star->speed = random_range(20.0f, 150.0f) * speed_scale;
star->brightness = random_range(0.25f, 1.0f);
star->size = random_range(1.0f, 3.0f);
}

static void ensure_stars(HxStarfield *field, unsigned count,
int width, int height)
{
unsigned i;
if (field == NULL || count == 0 || count > HX_MAX_STAR_COUNT ||
width < 1 || height < 1)
return;
if (field->ready && field->count == count &&
field->width == width && field->height == height)
return;
field->count = count;
field->width = width;
field->height = height;
field->ready = true;
for (i = 0; i < field->count; ++i)
reset_star(field, i);
}

static void update_stars(HxStarfield *field, double dt)
{
unsigned i;
if (field == NULL || !field->ready)
return;
for (i = 0; i < field->count; ++i) {
HxStar *star = &field->stars[i];
star->z -= star->speed * 0.36f * (float)dt;
if (star->z < 1.0f) {
reset_star(field, i);
continue;
}
star->brightness += (random_unit() - 0.5f) * 0.05f;
star->brightness = clamp_f(star->brightness, 0.15f, 1.0f);
}
}

static unsigned nonempty_sample_count(const HxModule *module)
{
unsigned count = 0;
unsigned instrument;
if (module == NULL)
return 0;
for (instrument = 0; instrument < module->instrument_count; ++instrument) {
const HxInstrument *source = &module->instruments[instrument];
unsigned sample;
for (sample = 0; sample < source->sample_count; ++sample) {
if (source->samples[sample].pcm != NULL &&
source->samples[sample].length > 0)
++count;
}
}
return count;
}

static const HxSample *sample_at_slot(const HxModule *module, unsigned slot,
unsigned *instrument_index, unsigned *sample_index)
{
unsigned current = 0;
unsigned instrument;
if (module == NULL)
return NULL;
for (instrument = 0; instrument < module->instrument_count; ++instrument) {
const HxInstrument *source = &module->instruments[instrument];
unsigned sample;
for (sample = 0; sample < source->sample_count; ++sample) {
const HxSample *candidate = &source->samples[sample];
if (candidate->pcm == NULL || candidate->length == 0)
continue;
if (current == slot) {
if (instrument_index != NULL) *instrument_index = instrument;
if (sample_index != NULL) *sample_index = sample;
return candidate;
}
++current;
}
}
return NULL;
}

static void make_sample_preview(const HxSample *sample)
{
unsigned column;
if (sample == NULL || sample->pcm == NULL || sample->length == 0) {
memset(visualizers.preview_min, 0, sizeof(visualizers.preview_min));
memset(visualizers.preview_max, 0, sizeof(visualizers.preview_max));
return;
}
for (column = 0; column < HX_SAMPLE_PREVIEW; ++column) {
uint64_t first = ((uint64_t)sample->length * column) / HX_SAMPLE_PREVIEW;
uint64_t last = ((uint64_t)sample->length * (column + 1u)) /
HX_SAMPLE_PREVIEW;
uint64_t span;
uint64_t step;
uint64_t position;
int16_t minimum = INT16_MAX;
int16_t maximum = INT16_MIN;
if (last <= first) last = first + 1;
if (last > sample->length) last = sample->length;
span = last - first;
step = span > 256u ? (span + 255u) / 256u : 1u;
for (position = first; position < last; position += step) {
int16_t value = sample->pcm[position];
if (value < minimum) minimum = value;
if (value > maximum) maximum = value;
}
visualizers.preview_min[column] = minimum == INT16_MAX ? 0 : minimum;
visualizers.preview_max[column] = maximum == INT16_MIN ? 0 : maximum;
}
}

static void select_sample(const HxModule *module, ULONGLONG now_ms)
{
unsigned count = nonempty_sample_count(module);
const HxSample *sample;
unsigned instrument = 0;
unsigned index = 0;
if (count == 0) {
visualizers.sample_instrument = 0;
visualizers.sample_index = 0;
visualizers.sample_label[0] = '\0';
make_sample_preview(NULL);
return;
}
if (visualizers.sample_slot >= count)
visualizers.sample_slot = 0;
sample = sample_at_slot(module, visualizers.sample_slot, &instrument, &index);
if (sample == NULL)
return;
visualizers.sample_instrument = instrument + 1u;
visualizers.sample_index = index + 1u;
if (sample->name[0] != '\0') {
(void)snprintf(visualizers.sample_label,
sizeof(visualizers.sample_label), "%02X:%02X  %s",
visualizers.sample_instrument, visualizers.sample_index, sample->name);
} else {
(void)snprintf(visualizers.sample_label,
sizeof(visualizers.sample_label), "%02X:%02X",
visualizers.sample_instrument, visualizers.sample_index);
}
visualizers.sample_label[sizeof(visualizers.sample_label) - 1] = '\0';
make_sample_preview(sample);
visualizers.next_sample_ms = now_ms + 2000u;
}

static void update_sample_cycle(const HxModule *module, ULONGLONG now_ms)
{
if (module == NULL) {
visualizers.sample_module = NULL;
visualizers.sample_label[0] = '\0';
return;
}
if (visualizers.sample_module != module || visualizers.next_sample_ms == 0) {
visualizers.sample_module = module;
visualizers.sample_slot = 0;
select_sample(module, now_ms);
} else if (now_ms >= visualizers.next_sample_ms) {
unsigned count = nonempty_sample_count(module);
if (count > 0)
visualizers.sample_slot = (visualizers.sample_slot + 1u) % count;
select_sample(module, now_ms);
}
}

static float calculate_module_vu_reference(const HxModule *module)
{
float loudest = 0.0f;
unsigned instrument;
if (module == NULL)
return 0.10f;
for (instrument = 0; instrument < module->instrument_count; ++instrument) {
const HxInstrument *source = &module->instruments[instrument];
unsigned sample;
for (sample = 0; sample < source->sample_count; ++sample) {
const HxSample *candidate = &source->samples[sample];
float pan;
float pan_gain;
float level;
if (candidate->pcm == NULL || candidate->length == 0)
continue;
pan = (float)candidate->panning / 256.0f;
pan_gain = (sqrtf(1.0f - pan) + sqrtf(pan)) * 0.5f;
level = candidate->peak_window_level *
((float)candidate->volume / 64.0f) * pan_gain *
HX_FT2_DISPLAY_GAIN;
if (level > loudest)
loudest = level;
}
}
if (loudest < 0.01f)
loudest = 0.01f;


return loudest * 0.90f;
}

static void draw_sample_preview(HxCanvas *canvas, const RECT *rect,
uint32_t primary, uint32_t dim)
{
RECT clip = *rect;
int left = rect->left + 3;
int right = rect->right - 3;
int top = rect->top + 15;
int bottom = rect->bottom - 3;
int middle = top + (bottom - top) / 2;
int width = right - left;
int previous_top = middle;
int previous_bottom = middle;
bool have_previous = false;
int x;
if (width <= 0 || bottom <= top)
return;
visualizer_draw_line(canvas, &clip, left, middle, right - 1, middle,
scale_color(dim, 0.55f), 1, 255);
if (visualizers.sample_instrument == 0)
return;
for (x = 0; x < width; ++x) {
unsigned first = (unsigned)((uint64_t)x * HX_SAMPLE_PREVIEW /
(unsigned)width);
unsigned last = (unsigned)((uint64_t)(x + 1) * HX_SAMPLE_PREVIEW /
(unsigned)width);
int16_t minimum = INT16_MAX;
int16_t maximum = INT16_MIN;
int half = (bottom - top) / 2;
int y1;
int y2;
unsigned preview;
if (last <= first) last = first + 1u;
if (last > HX_SAMPLE_PREVIEW) last = HX_SAMPLE_PREVIEW;
for (preview = first; preview < last; ++preview) {
if (visualizers.preview_min[preview] < minimum)
minimum = visualizers.preview_min[preview];
if (visualizers.preview_max[preview] > maximum)
maximum = visualizers.preview_max[preview];
}
y1 = middle - (int)lroundf(((float)maximum / 32768.0f) *
(float)half * 0.90f);
y2 = middle - (int)lroundf(((float)minimum / 32768.0f) *
(float)half * 0.90f);
if (have_previous) {
visualizer_draw_line(canvas, &clip, left + x - 1, previous_top,
left + x, y1, primary, 1, 255);
visualizer_draw_line(canvas, &clip, left + x - 1, previous_bottom,
left + x, y2, primary, 1, 255);
}
visualizer_draw_line(canvas, &clip, left + x, y1, left + x, y2,
primary, 1, 255);
previous_top = y1;
previous_bottom = y2;
have_previous = true;
}
}

static void draw_spectrum(HxCanvas *canvas, const RECT *rect,
uint32_t primary, uint32_t dim)
{
RECT clip = *rect;
int inner_left = rect->left + 4;
int inner_top = rect->top + 4;
int inner_right = rect->right - 4;
int inner_bottom = rect->bottom - 4;
int available = inner_right - inner_left;
int step = available / HX_SPECTRUM_BANDS;
int gap = step >= 5 ? 2 : 1;
int bar_width;
int i;
if (step < 2 || inner_bottom <= inner_top)
return;
bar_width = step - gap;
for (i = 0; i < HX_SPECTRUM_BANDS; ++i) {
int x = inner_left + (i * step);
int maximum_height = inner_bottom - inner_top;
int height = (int)lroundf(visualizers.spectrum[i] * maximum_height);
int drawn = 0;
fill_clipped(canvas, &clip, x, inner_top, bar_width, maximum_height,
scale_color(dim, 0.18f));
while (drawn < height) {
int piece = height - drawn > 3 ? 3 : height - drawn;
float brightness = 0.58f +
(0.42f * (float)drawn / (float)(maximum_height > 0 ? maximum_height : 1));
fill_clipped(canvas, &clip, x, inner_bottom - drawn - piece,
bar_width, piece, scale_color(primary, brightness));
drawn += 5;
}
}
}

static void draw_vu(HxCanvas *canvas, const RECT *rect,
uint32_t primary, uint32_t dim)
{
const int count = 23;
RECT clip = *rect;
int left = rect->left + 5;
int top = rect->top + 8;
int right = rect->right - 5;
int bottom = rect->bottom - 8;
int step = (right - left) / count;
int gap = step >= 5 ? 2 : 1;
int box_width = step - gap;
int lit = (int)lroundf(visualizers.vu_level * count);
int i;
if (step < 2 || bottom <= top)
return;
for (i = 0; i < count; ++i) {
int x = left + i * step;
fill_clipped(canvas, &clip, x, top, box_width, bottom - top,
scale_color(dim, 0.20f));
if (i < lit) {
float brightness = 0.52f + (0.48f * (float)i / (float)(count - 1));
int y;
for (y = top; y < bottom; ++y) {
int xx;
for (xx = 0; xx < box_width; ++xx)
blend_pixel(canvas, &clip, x + xx, y,
scale_color(primary, brightness), 150);
}
}
}
}

static void draw_radial_aura(HxCanvas *canvas, const RECT *clip,
int center_x, int center_y, int radius_x, int radius_y,
uint32_t color)
{
int top = center_y - radius_y;
int bottom = center_y + radius_y;
int y;
if (radius_x <= 0 || radius_y <= 0)
return;
for (y = top; y <= bottom; ++y) {
int x;
for (x = center_x - radius_x; x <= center_x + radius_x; ++x) {
float dx = (float)(x - center_x) / (float)radius_x;
float dy = (float)(y - center_y) / (float)radius_y;
float distance = sqrtf((dx * dx) + (dy * dy));
if (distance <= 1.0f) {
float glow = (1.0f - distance) *
(0.18f + visualizers.radial_energy * 0.28f +
visualizers.beat_flash * 0.12f);
blend_pixel(canvas, clip, x, y, color,
(unsigned)clamp_f(glow * 255.0f, 0.0f, 90.0f));
}
}
}
}

static void draw_stars(HxCanvas *canvas, const RECT *rect,
const HxStarfield *field, uint32_t color, int size_scale)
{
RECT clip = *rect;
float field_width = (float)(rect->right - rect->left);
float field_height = (float)(rect->bottom - rect->top);
float field_of_view = field_width * 0.5f;
unsigned i;
if (field == NULL || !field->ready)
return;
if (size_scale < 1)
size_scale = 1;
for (i = 0; i < field->count; ++i) {
const HxStar *star = &field->stars[i];
float projection = field_of_view / star->z;
float projected_x = (star->x * projection) + (field_width * 0.5f);
float projected_y = (star->y * projection) + (field_height * 0.5f);
float brightness;
int size;
int x;
int y;
if (projected_x <= 0.0f || projected_x >= field_width ||
projected_y <= 0.0f || projected_y >= field_height)
continue;
brightness = 1.0f - (star->z / field_width);
brightness = clamp_f(brightness, 0.0f, 1.0f) * star->brightness;
if (brightness < 0.05f)
continue;
size = brightness > 0.78f ? 3 : (brightness > 0.40f ? 2 : 1);
size *= size_scale;
x = rect->left + (int)lroundf(projected_x);
y = rect->top + (int)lroundf(projected_y);
fill_clipped(canvas, &clip, x, y, size, size,
scale_color(color, 0.35f + brightness * 0.65f));
}
}

static void draw_radial(HxCanvas *canvas, const RECT *rect,
uint32_t primary, uint32_t dim)
{
RECT clip = *rect;
int width = rect->right - rect->left;
int height = rect->bottom - rect->top;
int center_x = rect->left + width / 2;
int center_y = rect->top + height / 2;
int minimum = width < height ? width : height;
int inner_radius = minimum / 2 - 23;
int i;
if (inner_radius < 11) inner_radius = 11;
draw_radial_aura(canvas, &clip, center_x, center_y,
inner_radius + 18, (inner_radius * 3) / 4 + 13, primary);
draw_stars(canvas, rect, &visualizers.radial_stars,
scale_color(dim, 1.15f), 1);
for (i = 0; i < HX_RADIAL_BANDS; ++i) {
float amount = (float)i / (float)HX_RADIAL_BANDS;
float angle = (float)(visualizers.rotation +
(amount * 2.0 * HX_PI) - (HX_PI * 0.5));
float amplitude = clamp_f(visualizers.radial[i], 0.0f, 1.0f);
float high = (float)i / (float)(HX_RADIAL_BANDS - 1);
float length_boost = 1.0f + (powf(high, 1.6f) * 0.63f);
float length = 2.0f + ((amplitude * (float)minimum * 0.16f +
visualizers.radial_bass * 4.0f) * length_boost);
int start_x = center_x + (int)lroundf(cosf(angle) * inner_radius);
int start_y = center_y + (int)lroundf(sinf(angle) * inner_radius);
int end_x = center_x + (int)lroundf(cosf(angle) *
((float)inner_radius + length));
int end_y = center_y + (int)lroundf(sinf(angle) *
((float)inner_radius + length));
uint32_t color = scale_color(primary, 0.48f + amplitude * 0.52f);
int thickness = amplitude > 0.78f ? 3 : (amplitude > 0.40f ? 2 : 1);
if (amplitude > 0.08f)
visualizer_draw_line(canvas, &clip, start_x, start_y, end_x, end_y,
color, thickness + 2, 42);
visualizer_draw_line(canvas, &clip, start_x, start_y, end_x, end_y,
color, thickness, 255);
}
}

void hx_visualizers_reset(void)
{
memset(&visualizers, 0, sizeof(visualizers));
visualizers.random_state = 0xA341316Cu;
visualizers.agc_gain = 1.0f;
}

void hx_visualizers_draw(uint32_t *pixels, int width, int height,
const HxModule *module, const HxPlaybackSnapshot *snapshot,
const HxVisualizerRects *rects, ULONGLONG now_ms,
uint32_t background, uint32_t primary, uint32_t dim)
{
HxCanvas canvas;
double dt;
float target_level = 0.0f;
float smoothing;
(void)background;
if (pixels == NULL || width <= 0 || height <= 0 || rects == NULL)
return;
canvas.pixels = pixels;
canvas.width = width;
canvas.height = height;
if (visualizers.random_state == 0)
visualizers.random_state = 0xA341316Cu;
if (visualizers.last_frame_ms == 0 || now_ms <= visualizers.last_frame_ms)
dt = 1.0 / 30.0;
else
dt = (double)(now_ms - visualizers.last_frame_ms) / 1000.0;
visualizers.last_frame_ms = now_ms;
dt = clamp_d(dt, 0.0, 0.1);

update_sample_cycle(module, now_ms);
if (visualizers.vu_module != module) {
visualizers.vu_module = module;
visualizers.vu_reference_level = calculate_module_vu_reference(module);
visualizers.vu_level = 0.0f;
}
ensure_stars(&visualizers.radial_stars, HX_RADIAL_STAR_COUNT,
rects->radial.right - rects->radial.left,
rects->radial.bottom - rects->radial.top);
ensure_stars(&visualizers.background_stars, HX_BACKGROUND_STAR_COUNT,
rects->background.right - rects->background.left,
rects->background.bottom - rects->background.top);
update_stars(&visualizers.background_stars, dt);
if (module != NULL) {
update_stars(&visualizers.radial_stars, dt);
}
if (snapshot != NULL && (!visualizers.have_audio_serial ||
snapshot->audio_serial != visualizers.last_audio_serial)) {
update_fft_bars(snapshot, dt);
visualizers.last_audio_serial = snapshot->audio_serial;
visualizers.have_audio_serial = true;
}
if (snapshot != NULL && snapshot->loaded && snapshot->playing &&
!snapshot->paused) {
float reference = visualizers.vu_reference_level > 0.0f ?
visualizers.vu_reference_level : 0.10f;
float normalized = snapshot->mix_level / reference;
if (normalized > 0.0001f) {


target_level = clamp_f(1.0f +
(20.0f * log10f(normalized) / 40.0f), 0.0f, 1.0f);
}
}
smoothing = target_level > visualizers.vu_level ?
(float)(1.0 - pow(1.0 - 0.50, dt / (1.0 / 60.0))) :
(float)(1.0 - pow(1.0 - 0.08, dt / (1.0 / 60.0)));
visualizers.vu_level = lerp_f(visualizers.vu_level, target_level,
clamp_f(smoothing, 0.0f, 1.0f));
visualizers.rotation += dt *
((snapshot != NULL && snapshot->playing && !snapshot->paused) ?
(0.20 + visualizers.radial_energy * 0.36) : 0.06);

draw_sample_preview(&canvas, &rects->sample, primary, dim);
draw_spectrum(&canvas, &rects->spectrum, primary, dim);
draw_vu(&canvas, &rects->vu, primary, dim);
if (module != NULL)
draw_radial(&canvas, &rects->radial, primary, dim);
}

void hx_visualizers_draw_starfield_background(uint32_t *pixels,
int width, int height, const RECT *rect, uint32_t color)
{
HxCanvas canvas;
if (pixels == NULL || width <= 0 || height <= 0 || rect == NULL)
return;
canvas.pixels = pixels;
canvas.width = width;
canvas.height = height;
draw_stars(&canvas, rect, &visualizers.background_stars,
scale_color(color, 1.15f), 2);
}

void hx_visualizers_sample_label(char *text, size_t count)
{
if (text == NULL || count == 0)
return;
(void)snprintf(text, count, "%s", visualizers.sample_label);
text[count - 1] = '\0';
}

static HxExportDisplay *create_export_display(void)
{
HxExportDisplay *display = calloc(1, sizeof(*display));
if (display == NULL)
return NULL;
display->player.back.pixels = malloc((size_t)HX_BORDERLESS_WIDTH *
HX_BORDERLESS_HEIGHT * sizeof(*display->player.back.pixels));
if (display->player.back.pixels == NULL) {
free(display);
return NULL;
}
display->player.back.width = HX_BORDERLESS_WIDTH;
display->player.back.height = HX_BORDERLESS_HEIGHT;
display->player.dpi = live_app.dpi != 0 ? live_app.dpi : 96;
display->player.font = live_app.font;
display->player.logo_pixels = live_app.logo_pixels;
display->player.logo_width = live_app.logo_width;
display->player.logo_height = live_app.logo_height;
display->player.focused_channel = live_app.focused_channel;
display->player.panel_scroll = live_app.panel_scroll;
display->effects.random_state = 0xA341316Cu;
display->effects.agc_gain = 1.0f;
initialize_pattern_field_metrics();
return display;
}

static const uint32_t *render_export_display(HxExportDisplay *display,
const HxModule *module, const HxPlaybackSnapshot *snapshot, uint64_t frame_number)
{

ULONGLONG now = 1 + frame_number * 1000 / HX_EXPORT_FPS;
render_app = &display->player;
render_visualizers = &display->effects;
render_player_display(module, snapshot, now, true);
render_visualizers = NULL;
render_app = NULL;
return display->player.back.pixels;
}

static void destroy_export_display(HxExportDisplay *display)
{
if (display == NULL)
return;
free(display->player.back.pixels);
free(display);
}
